Attribute VB_Name = "Fonctions"


Public fMainForm As frmMain

Sub FctMain()
Dim bLoadLanguage As Boolean
Dim iLanguageId As Integer
Dim szLanguage As String
Dim szDefLanguage As String

    Dim fLogin As New frmLogin
    Dim stDem As DEVIODBDEMARRET
    Dim NbArg As Integer
    Dim ArgArray() As Variant
    Dim ChArgument As String
    
    Unload frmLance
    stDem.pszPathExe = App.Path
    
    'par défaut on est en version de develloppement
    G_usFctDevioStudio = FCT_DEVELLOPPEMENT
    
    ArgArray() = GetCommandLine(NbArg)

    G_CheminFicZip = CHAINE_VIDE
    G_CheminFicLogo = CHAINE_VIDE
    G_ExtFicZip = CHAINE_VIDE
    
    G_bNoLogin = False
    G_bNoLogo = False
    G_bRdsStudio = False
    G_bDebug = False
    
    G_szApplicationTitle = ""
    
    
    '@@CT multilangue
    'chargement de la langue
    bLoadLanguage = LoadLanguage(App.Path, szLanguage)
    If bLoadLanguage = False Then
        If szLanguage = "" Then
            MsgBox DllLoadResString(5563) & Chr(13) & DllLoadResString(5564) & DEF_LANGUAGE, vbExclamation, App.EXEName
        Else
            MsgBox DllLoadResString(5563) & CHAINE_ESPACE & CH_SPACE & CH_2POINTS & CH_SPACE & CHAINE_ESPACE & CH_GUILEMET & szLanguage & CH_GUILEMET & Chr(13) & DllLoadResString(5564) & DEF_LANGUAGE, vbExclamation, App.EXEName
        End If
    End If
    
    
    If (szLanguage <> CHAINE_VIDE) Then
        App.HelpFile = App.Path & CH_BACKSLASH & App.EXEName & CH_HELP & szLanguage & HELP_EXT
    Else
        App.HelpFile = App.Path & CH_BACKSLASH & App.EXEName & CH_HELP & DEF_LANGUAGE & HELP_EXT
    End If
    
    'verifier si fichier d'aide present
    If (Not (VerifFichierExiste(App.HelpFile))) Then
        'fichier d'aide pas present
        msg = DllLoadResString(CLng(5150)) & Chr(13) & App.HelpFile
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbError
        reponse = MsgBox(msg, style, titre)
    End If
    
    i = 1
    'pour tous les arguments
    While (i <= NbArg)
        'on recupere un argument
        ChArgument = ArgArray(i)
        
        'CT24/01/06: le 1er arg peut être le nom d'un fichier.pro
        'cas de l'ouverture par (dbl)clic sur le fichier
        If (i = 1 And Right(ChArgument, Len(EXT_PRO)) = EXT_PRO) Then
            G_CheminFicZip = ArgArray(i)
        Else
            'On n'est pas case sensitive
            'si arg -EXPLOITATION
            If (UCase(ChArgument) = ARG_EXPLOITATION) Then
                'on est en version d'exploitation
                G_usFctDevioStudio = FCT_EXPLOITATION
            'On n'est pas case sensitive
            'si arg -ZIP
            'ElseIf (UCase(ChArgument) = ARG_ZIP) Then
            'CT 24/01/06: l'argument -ZIP peut être substitue par -FILE
            '-FILE accepte un fichier .zip ou .pro
            ElseIf (UCase(ChArgument) = ARG_ZIP) Or (UCase(ChArgument) = ARG_FILE) Then
                i = i + 1
                'securite
                If (i <= NbArg) Then
                    'on recupere le chemin complet du fichier zip
                    G_CheminFicZip = ArgArray(i)
                End If
            'On n'est pas case sensitive
            'si arg -NOLOGIN
            ElseIf (UCase(ChArgument) = ARG_NOLOGIN) Then
                'pas de fenetre de login
                G_bNoLogin = True
            'On n'est pas case sensitive
            'si arg -NOLOGO
            ElseIf (UCase(ChArgument) = ARG_NOLOGO) Then
                'pas de splash
                G_bNoLogo = True
            'On n'est pas case sensitive
            'si arg -LOGO
            ElseIf (UCase(ChArgument) = ARG_LOGO) Then
                i = i + 1
                'securite
                If (i <= NbArg) Then
                    'on recupere le chemin complet du fichier logo
                    G_CheminFicLogo = ArgArray(i)
                End If
            'On n'est pas case sensitive
            'si arg -RDSSTUDIO
            ElseIf (UCase(ChArgument) = ARG_RDSSTUDIO) Then
                'Lance par RDSSTUDIO
                G_bRdsStudio = True
            
            'On n'est pas case sensitive
            'si arg -TITLE
            ElseIf (UCase(ChArgument) = ARG_TITLE) Then
                i = i + 1
                'securite
                If (i <= NbArg) Then
                    'on recup le titre a donner a l'appli
                    G_szApplicationTitle = ArgArray(i)
                End If
            ElseIf (UCase(ChArgument) = ARG_DEBUG) Then
                'mode debug
                G_bDebug = True
            End If
        End If
        
        i = i + 1
        
        DoEvents
    Wend
    
    bContinuer = True
    
    If (G_usFctDevioStudio = FCT_DEVELLOPPEMENT) Then
        'si prog pas deja lance
        If DevIODBVBTRDebutProg(stDem) Then
            bContinuer = True
        Else
            bContinuer = False
            msg = DllLoadResString(CLng(5413))
            titre = DllLoadResString(CLng(5001))
            style = vbOKOnly + vbError
            reponse = MsgBox(msg, style, titre)
        End If
    End If
    
    If (bContinuer = True) Then
        If (G_bNoLogin = False) Then
            fLogin.Show vbModal
            If Not fLogin.OK Then
                'L'ouverture de session a échoué. Application terminée
                End
            End If
            Unload fLogin
        End If
        
        Call LoadResProjectTree
        
        Call TraiterFichierIni
        
        Set fMainForm = New frmMain
        Load fMainForm
        
        'lancer un timer pour afficher pendant une seconde le splash
        fMainForm.TimerSplash.Enabled = True
    End If
    
    'menu DEBUG
    fMainForm.menuDebug.Visible = G_bDebug
    
    'init du repertoire de selection de fichier
    G_CommonDialogInitDir = App.Path

End Sub

Sub LoadResProjectTree()

    SERVER = CH_DEF_SERVER_NAME
    CARTES = DllLoadResString(CLng(5483))
    INTERFCANAL = DllLoadResString(CLng(5484))
    CANAL = DllLoadResString(CLng(5485))
    PARAMCANAL = DllLoadResString(CLng(5486))
    INTERFEQ = DllLoadResString(CLng(5487))
    EQ = DllLoadResString(CLng(5488))
    BLOC = DllLoadResString(CLng(5489))
    DONNEES = DllLoadResString(CLng(5490))
    DONNEES_E = DllLoadResString(CLng(5491))
    DONNEES_S = DllLoadResString(CLng(5492))
    DONNEES_ES = DllLoadResString(CLng(5493))
    HISTO = DllLoadResString(CLng(5494))
    FICHIERS = DllLoadResString(CLng(5495))
    DATATION = DllLoadResString(CLng(5496))
    VAR = DllLoadResString(CLng(5497))
    VAR_LOG = DllLoadResString(CLng(5498))
    VAR_ALARM = DllLoadResString(CLng(5567))
    VAR_CHRONO = DllLoadResString(CLng(5499))
    VAR_COMPT = DllLoadResString(CLng(5500))
    VAR_PHYS = DllLoadResString(CLng(5501))
    VAR_SCRIPT = DllLoadResString(CLng(5502))
    VAR_TACHE = DllLoadResString(CLng(5503))
    UF = DllLoadResString(CLng(5504))
    CONTEXTE = DllLoadResString(CLng(5505))
    ALGORITHME = DllLoadResString(CLng(5506))
    INTERPOLATION = DllLoadResString(CLng(5507))
    ABAQUE = DllLoadResString(CLng(5508))
    VAR_EQ = DllLoadResString(CLng(5579))
    UF_EQ = DllLoadResString(5538)
    APPLEXT = DllLoadResString(5606)
    TASK_INHIBITION = DllLoadResString(5230)
    TASK_PROGRAM = DllLoadResString(5253)
    TASK_SCRIPT = DllLoadResString(5254)
    TASK_CONNECTION = DllLoadResString(5718)
    TASK_ACQUISITION = DllLoadResString(5640)

End Sub

Sub LoadResStrings(frm As Form)
    On Error Resume Next


    Dim Ctl As Control
    Dim obj As Object
    Dim fnt As Object
    Dim sCtlType As String
    Dim nVal As Integer


    'Définit la légende de la feuille
    frm.Caption = LoadResString(CInt(frm.Tag))
    
    'Définit la police
    Set fnt = frm.Font

    'Définit les légendes des contrôles en utilisant la
    'propriété caption pour les éléments de menu et la propriété Tag
    'pour tous les autres contrôles
    For Each Ctl In frm.Controls
        Set Ctl.Font = fnt
        sCtlType = TypeName(Ctl)
        If sCtlType = "Label" Then
            Ctl.Caption = LoadResString(CInt(Ctl.Tag))
        ElseIf sCtlType = "Menu" Then
            Ctl.Caption = LoadResString(CInt(Ctl.Caption))
        ElseIf sCtlType = "TabStrip" Then
            For Each obj In Ctl.Tabs
                obj.Caption = LoadResString(CInt(obj.Tag))
                obj.ToolTipText = LoadResString(CInt(obj.ToolTipText))
            Next
        ElseIf sCtlType = "Toolbar" Then
            For Each obj In Ctl.Buttons
                obj.ToolTipText = LoadResString(CInt(obj.ToolTipText))
            Next
        ElseIf sCtlType = "ListView" Then
            For Each obj In Ctl.ColumnHeaders
                obj.Text = LoadResString(CInt(obj.Tag))
            Next
        Else
            nVal = 0
            nVal = Val(Ctl.Tag)
            If nVal > 0 Then
                Ctl.Caption = LoadResString(nVal)
            End If
            
            'nVal = 0
            'nVal = Val(ctl.ToolTipText)
            'If nVal > 0 Then
            '    ctl.ToolTipText = LoadResString(nVal)
            'End If
            
        End If
    Next


End Sub


Function GetCommandLine(NbArg As Integer, Optional MaxArgs)
   'Declare variables.
   Dim c, CmdLine, CmdLnLen, InArg, i, NumArgs
   Dim bDebut As Boolean
   
    NbArg = 0
   'See if MaxArgs was provided.
   If IsMissing(MaxArgs) Then MaxArgs = 10
   'Make array of the correct size.
   ReDim ArgArray(MaxArgs)
   NumArgs = 0: InArg = False
   'Get command line arguments.
   CmdLine = Command()
   CmdLnLen = Len(CmdLine)
   'Go thru command line one character
   'at a time.
   bDebut = False
   For i = 1 To CmdLnLen
      c = Mid(CmdLine, i, 1)
      If (c = CH_GUILEMET) Then
        If (bDebut = True) Then
            bDebut = False
            'Found a space or tab.
            'Set InArg flag to False.
            InArg = False
        Else
            bDebut = True
        End If
      Else
        If (bDebut = True) Then
            'Neither space nor tab.
            'Test if already in argument.
            If Not InArg Then
            'New argument begins.
            'Test for too many arguments.
               If NumArgs = MaxArgs Then Exit For
               NumArgs = NumArgs + 1
               NbArg = NumArgs
               InArg = True
            End If
            'Concatenate character to current argument.
            ArgArray(NumArgs) = ArgArray(NumArgs) & c
        Else
            'Test for space or tab.
            If (c <> CHAINE_ESPACE And c <> vbTab) Then
               'Neither space nor tab.
               'Test if already in argument.
               If Not InArg Then
               'New argument begins.
               'Test for too many arguments.
                  If NumArgs = MaxArgs Then Exit For
                  NumArgs = NumArgs + 1
                  NbArg = NumArgs
                  InArg = True
               End If
               'Concatenate character to current argument.
               ArgArray(NumArgs) = ArgArray(NumArgs) & c
            Else
               'Found a space or tab.
               'Set InArg flag to False.
               InArg = False
            End If
        End If
      End If
   Next i
   'Resize array just enough to hold arguments.
   ReDim Preserve ArgArray(NumArgs)
   'Return Array in Function name.
   GetCommandLine = ArgArray()
End Function

Public Sub DeleteAFile(filespec)
   Dim fso, f, msg, titre, style, reponse
   Set fso = CreateObject("Scripting.FileSystemObject")

   On Error GoTo ErreurDeleteFile
   fso.DeleteFile (filespec)
   fso.Execute
   On Error GoTo 0
   GoTo FinDeleteFile
ErreurDeleteFile:
'Msg d'erreur Impossible de creer le rep
'Msg = "Impossible to delete file : " & filespec
'titre = "Error"
'Style = vbOKOnly + vbCritical
'reponse = MsgBox(Msg, Style, titre)
FinDeleteFile:
   
End Sub

Public Sub DeleteAFolder(filespec)
   Dim fso, f, msg, titre, style, reponse
   Set fso = CreateObject("Scripting.FileSystemObject")

   On Error GoTo ErreurDeleteFolder
   fso.DeleteFolder (filespec)
   fso.Execute
   On Error GoTo 0
   GoTo FinDeleteFolder
ErreurDeleteFolder:
'Msg d'erreur Impossible de creer le rep
'Msg = "Impossible to delete directory : " & filespec
'titre = "Error"
'Style = vbOKOnly + vbCritical
'reponse = MsgBox(Msg, Style, titre)
FinDeleteFolder:
   
End Sub

Public Sub CreateAFolder(filespec)
   Dim fso, f, msg, titre, style, reponse
   Set fso = CreateObject("Scripting.FileSystemObject")
   On Error GoTo ErreurFolder
   fso.CreateFolder (filespec)
   fso.Execute
   On Error GoTo 0
   GoTo FinFolder
ErreurFolder:
''Msg d'erreur Impossible de creer le rep
'Msg = "Impossible to create directory : " & filespec
'titre = "Error"
'Style = vbOKOnly + vbCritical
'reponse = MsgBox(Msg, Style, titre)
FinFolder:
End Sub

Public Sub CopyAFile(filesource, filedesti)
   Dim fso, f, msg, titre, style, reponse
   Set fso = CreateObject("Scripting.FileSystemObject")

   On Error GoTo ErreurCopyFile
   fso.CopyFile filesource, filedesti
   fso.Execute
   On Error GoTo 0
   GoTo FinCopyFile
ErreurCopyFile:
''erreur Impossible de copier le fichier
'msg = DllLoadResString(CLng(5005)) + filedesti
'titre = "Error"
'Style = vbOKOnly + vbCritical
'reponse = MsgBox(Msg, Style, titre)
FinCopyFile:

End Sub

'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
'
'''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Function VerifCaracMnemo(ByVal chaine As String, ByVal LngChaine As Integer)
Dim bRetour As Boolean
Dim Ind As Integer
Dim c As String

Ind = 1
bRetour = True
While (Ind <= LngChaine) And bRetour = True
    c = Mid(chaine, Ind, 1)
    If ((c >= "A") And (c <= "Z")) Or ((c >= "a") And (c <= "z")) Or _
        ((c >= "0") And (c <= "9")) Or _
        (c = "_") Then
        bRetour = True
    Else
        bRetour = False
    End If
    Ind = Ind + 1
Wend
VerifCaracMnemo = bRetour
End Function

Public Function VerifMnemoUnique(ByVal Table As String, _
                                ByVal ColMnemo As String, _
                                ByVal ColID As String, _
                                ByVal Mnemo As String, _
                                ByVal IDMnemo As Long, _
                                ByVal TypeEntite As Integer, _
                                ByVal TypeTable As Integer, _
                                ByVal ColIDEq As String, _
                                ByVal IDEq As Long)
Dim VntTempo As Variant
Dim chMnemoTable As String
Dim usIDMnemo As Long
Dim bUnique As Boolean
Dim Texte As String

    If (IDEq > 0) Then
        If Table = TABLE_VARLOG Or Table = TABLE_VARCOMPTEUR _
        Or Table = TABLE_VARPHYSI Or Table = TABLE_VARCHRONO _
        Or Table = TABLE_VARALARM Or Table = TABLE_UF _
        Then
            Texte = "SELECT * FROM " & Table & " WHERE " & ColIDEq & " = " & IDEq _
                    & " OR " & ColIDEq & "=0"
        Else
            Texte = "SELECT * FROM " & Table & " WHERE " & ColIDEq & " = " & IDEq
        End If
    Else
        Texte = Table
    End If
    bUnique = True
    'ouvrir la table
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(ColMnemo)
            chMnemoTable = CStr(VntTempo)
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(ColID)
            usIDMnemo = CLng(VntTempo)

            If (UCase(chMnemoTable) = UCase(Mnemo)) Then
                If (usIDMnemo = IDMnemo) And (TypeTable = TypeEntite) Then
                    bUnique = True
                Else
                    bUnique = False
                    Exit For
                End If
            Else
                bUnique = True
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
VerifMnemoUnique = bUnique
End Function
Public Function VerifMnemoUniqueBD(ByVal Mnemo As String, _
                                ByVal IDMnemo As Long, ByVal TypeEntite As Integer)
Dim bUnique As Boolean
   
    bUnique = True
    
    'Verif differente pour APPLEXT
    If TypeEntite <> ID_ENTITE_APPLEXT Then
        
        If (VerifMnemoUnique(TABLE_VARLOG, COL_MNEMO_VARLOG, COL_ID_VARLOG, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_VAR_LOG, COL_IDEQ_VARLOG, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
            bUnique = True
        Else
            bUnique = False
        End If
        
        If (VerifMnemoUnique(TABLE_VARALARM, COL_MNEMO_VARALARM, COL_ID_VARALARM, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_VAR_ALARM, COL_IDEQ_VARALARM, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
            bUnique = True
        Else
            bUnique = False
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_VARPHYSI, COL_MNEMO_VARPHYSI, COL_ID_VARPHYSI, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_VAR_PHYS, COL_IDEQ_VARPHYSI, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
                    
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_VARCOMPTEUR, COL_MNEMO_VARCOMPTEUR, COL_ID_VARCOMPTEUR, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_VAR_COMPT, COL_IDEQ_VARCOMPTEUR, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_VARCHRONO, COL_MNEMO_VARCHRONO, COL_ID_VARCHRONO, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_VAR_CHRONO, COL_IDEQ_VARCHRONO, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_UF, COL_MNEMO_UF, COL_ID_UF, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_UF, COL_IDEQ_UF, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_DONNEES, COL_MNEMO_DONNEES, COL_ID_DONNEES, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_DONNEES_ES, COL_IDEQ_DONNEES, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_FICHIERS, COL_MNEMO_FICHIERS, COL_ID_FICHIERS, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_FICHIERS, COL_IDEQ_FICHIERS, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_DATATION, COL_MNEMO_DATATION, COL_ID_DATATION, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_DATATION, COL_IDEQ_DATATION, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_HISTO, COL_MNEMO_HISTO, COL_ID_HISTO, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_HISTO, COL_IDEQ_HISTO, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_BLOCS, COL_MNEMO_BLOCS, COL_ID_BLOCS, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_BLOC, COL_IDEQ_BLOCS, G_TabProjets(G_IndProjetSelect).lIDEq)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
    
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_EQ, COL_MNEMO_EQ, COL_ID_EQ, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_EQ, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_INTERFEQ, COL_MNEMO_INTERFEQ, COL_ID_INTERFEQ, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_INTERFEQ, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_CARTES, COL_MNEMO_CARTES, COL_ID_CARTES, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_CARTES, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_CANAL, COL_MNEMO_CANAL, COL_ID_CANAL, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_CANAL, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_INTERFCANAL, COL_MNEMO_INTERFCANAL, COL_ID_INTERFCANAL, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_INTERFCANAL, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_PARAMCANAL, COL_MNEMO_PARAMCANAL, COL_ID_PARAMCANAL, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_PARAMCANAL, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_SCRIPT, COL_MNEMO_SCRIPT, COL_ID_SCRIPT, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_SCRIPT, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_TACHES, COL_MNEMO_TACHES, COL_ID_TACHES, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_TACHE, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        'If (bUnique = True) Then
        '    If (VerifMnemoUnique(TABLE_UF, COL_MNEMO_UF, COL_ID_UF, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_UF, CHAINE_VIDE, 0)) Then
        '        bUnique = True
        '    Else
        '        bUnique = False
        '    End If
        'End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_CONTEXTE, COL_MNEMO_CONTEXTE, COL_ID_CONTEXTE, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_CONTEXTE, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_INTERPOLATION, COL_MNEMO_INTERPOLATION, COL_ID_INTERPOLATION, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_INTERPOLATION, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
        
        If (bUnique = True) Then
            If (VerifMnemoUnique(TABLE_ABAQUE, COL_MNEMO_ABAQUE, COL_ID_ABAQUE, Mnemo, IDMnemo, TypeEntite, ID_ENTITE_ABAQUE, CHAINE_VIDE, 0)) Then
                bUnique = True
            Else
                bUnique = False
            End If
        End If
       
        If (bUnique = True) Then
            'ouvrir la table des instructions du compilateur
            'pour verifier si le mnemo n'est pas  identique a une instruction
            Set G_RstDevioStudio = _
            G_DbDevioStudio.OpenRecordset(TABLE_INSTRUCTIONS)
            CptInstructions = G_RstDevioStudio.RecordCount
            If (CptInstructions > 0) Then
                G_RstDevioStudio.MoveLast
                CptInstructions = G_RstDevioStudio.RecordCount
                G_RstDevioStudio.MoveFirst
            End If
            For i = 1 To CptInstructions
                'recupere le mnemo
                VntTempo = G_RstDevioStudio(COL_MNEMO_INSTRUCTIONS)
                If IsNull(VntTempo) Then
                    chMnemoTable = CHAINE_VIDE
                Else
                    chMnemoTable = (CStr(VntTempo))
                End If
                If (UCase(chMnemoTable) = UCase(Mnemo)) Then
                    bUnique = False
                    Exit For
                Else
                    bUnique = True
                End If
                
                G_RstDevioStudio.MoveNext
            Next i
        
            'verif si c'est pas un mnemo automatique (sauf pour les donnees)
            If bUnique = True Then
                If TypeEntite <> ID_ENTITE_DONNEES_E And TypeEntite <> ID_ENTITE_DONNEES_S And TypeEntite <> ID_ENTITE_DONNEES_ES Then
                    If UCase(Mnemo) = UCase(AUTO_MNEMO_CNXCMD) Or UCase(Mnemo) = UCase(AUTO_MNEMO_CNXIN) _
                    Or UCase(Mnemo) = UCase(AUTO_MNEMO_CNXOUT) Or UCase(Mnemo) = UCase(AUTO_MNEMO_CNXSTATE) _
                    Or UCase(Mnemo) = UCase(AUTO_MNEMO_CNX_CHANNEL) Or UCase(Mnemo) = UCase(AUTO_MNEMO_POLLING) _
                    Or UCase(Mnemo) = UCase(AUTO_MNEMO_IOCTRL_COMMAND) Or UCase(Mnemo) = UCase(AUTO_MNEMO_IOCTRL_STATE) _
                    Or UCase(Mnemo) = UCase(AUTO_MNEMO_EQPT_BEGIN_DATE) Or UCase(Mnemo) = UCase(AUTO_MNEMO_EQPT_END_DATE) _
                    Then
                        bUnique = False
                    End If
                End If
            End If
        
        End If
    Else
        'appl unique dans sa table
        bUnique = CheckUnicApplExt(Mnemo, CInt(IDMnemo))
    End If
    
    VerifMnemoUniqueBD = bUnique
    
End Function


Public Function CreateFicInterv(ChNom As String, stInterv As TableInterv)
 Dim bRetour As Boolean

    bRetour = True
    'ouverture du fichier en ecriture pour sauvegarder le symptome, l'action et la solution
    FicInterv = G_TabProjets(G_IndProjetSelect).CheminInterv _
                & CH_BACKSLASH & ChNom & EXT_INT

    On Error GoTo ErreurOuvFic
    Open FicInterv For Output Shared As #1
    On Error GoTo 0

    'constuire le fichier
    ligne = CLE_SYMPTOME & CH_SEPARATEUR _
            & stInterv.Symptome
    Write #1, ligne

    ligne = CLE_ACTION & CH_SEPARATEUR _
            & stInterv.Action
    Write #1, ligne

    ligne = CLE_SOLUTION & CH_SEPARATEUR _
            & stInterv.Solution
    Write #1, ligne

    Close #1

    GoTo fin

ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicInterv
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
bRetour = False
fin:
CreateFicInterv = bRetour
End Function


Public Function VerifFichierExiste(ByVal chFichier As String)
Dim bExiste As Boolean
bExiste = True

    'on tente d'ouvrir le fichier pour savoir si il existe
    On Error GoTo ErreurOuvFic
    Open chFichier For Input Shared As #1
    On Error GoTo 0
    Close #1
    GoTo fin
ErreurOuvFic:
bExiste = False
fin:
VerifFichierExiste = bExiste
End Function


Public Function RechercheNouvMnemo(ByVal MnemoOri As String, _
                                    ByVal NomTable As String, _
                                    ByVal NomColMnemo As String, _
                                    ByVal NomColID As String)
Dim NouvMnemo As String
Dim LngMnemoOri As Integer
Dim Num As String
Dim Position  As Integer
Dim ChAv As String
Dim ChAp As String
Dim NumTmp As String

    NouvMnemo = CHAINE_VIDE

    'recherche dans la chaine le dernier carac numerique
    LngMnemoOri = Len(MnemoOri)
    Position = 0
    PositionPremierNb = 0
    Num = CHAINE_VIDE
    NumTmp = CHAINE_VIDE
    For i = 1 To LngMnemoOri
        c = Mid(MnemoOri, i, 1)
        If ((c >= "0") And (c <= "9")) Then
            If (Num = CHAINE_VIDE) Then
                PositionPremierNb = i
            End If
            'num
            Num = Num & c
            Position = i
        Else
            If (Num <> CHAINE_VIDE) Then
                NumTmp = Num
            End If
            Num = CHAINE_VIDE
        End If
    Next i

    If (Num = CHAINE_VIDE) Then
        If (NumTmp <> CHAINE_VIDE) Then
            Num = NumTmp
        End If
    End If
    
    'si carac numerique trouve dans la chaine
    If (Position > 0) Then
        'si num contient plus de 8 caract on tronque
        If (Len(Num) > 8) Then
            Num = Mid(Num, 1, 8)
        End If
        ChAv = Mid(MnemoOri, 1, PositionPremierNb - 1)
        ChAp = Mid(MnemoOri, Position + 1, LngMnemoOri)
        Num = Num + 1
        
        NouvMnemo = ChAv & CStr(Num) & ChAp
        
    Else
        NouvMnemo = MnemoOri & CStr(Position)
        ChAv = MnemoOri
        ChAp = CHAINE_VIDE
    End If
    
    'test la lng du nouveau pseudo
    If (Len(NouvMnemo) > MAX_CAR_MNEMO) Then
        '@@ BG impossible de creer un nouveau mnemo dynamiquement
        NouvMnemo = CHAINE_VIDE
    End If

    While (Not (VerifMnemoUniqueBD(NouvMnemo, 0, ID_ENTITE_DONNEES_ES)) And _
                NouvMnemo <> CHAINE_VIDE)
        'si carac numerique trouve dans la chaine
        If (Position > 0) Then
            If (ChAv <> CHAINE_VIDE) Then
                ChAv = Mid(MnemoOri, 1, Position - 1)
            End If
            ChAp = Mid(MnemoOri, Position + 1, LngMnemoOri)

            'construit le nouveau mnemo
            Num = Num + 1
            NouvMnemo = ChAv & CStr(Num) & ChAp
        Else
            Position = Position + 1
            NouvMnemo = MnemoOri & CStr(Position)
            ChAv = MnemoOri
            ChAp = CHAINE_VIDE
        End If
        'test la lng du nouveau pseudo
        If (Len(NouvMnemo) > MAX_CAR_MNEMO) Then
            '@@ BG impossible de creer un nouveau mnemo dynamiquement
            NouvMnemo = CHAINE_VIDE
        End If
    Wend

RechercheNouvMnemo = NouvMnemo

End Function

Public Function LectureFicEtatEq()
Dim EtatEq As Integer

    FicPathEtat = G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT
    On Error GoTo ErreurOuvFicEtat
    Open FicPathEtat For Input Shared As #1
    On Error GoTo 0
    
    On Error GoTo FinNormal
    Input #1, LigneFic
    EtatEq = CInt(LigneFic)
    On Error GoTo 0
    Close #1
GoTo FinNormal

ErreurOuvFicEtat:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & FicPathEtat
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
EtatEq = 1
FinNormal:

LectureFicEtatEq = EtatEq
End Function
Public Sub ChargeDLLProto()
Dim bCharge, bTrouve As Boolean
Dim CptEq, i, Y As Integer
Dim VntTempo As Variant
Dim ChProtoExe As String
Dim NomDLL  As String
Dim chTmp1, chTmp2 As String
Dim usLng, usInd As Integer
Dim c

    'ouvrir la table des interf eq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
    CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptEq > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptEq = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To CptEq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
            If IsNull(VntTempo) Then
                G_TabProjets(G_IndProjetSelect).stProto(i - 1).lIDInterfEq = 0
            Else
                G_TabProjets(G_IndProjetSelect).stProto(i - 1).lIDInterfEq = CLng(VntTempo)
            End If
        
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
            If IsNull(VntTempo) Then
                ChProtoExe = CHAINE_VIDE
            Else
                ChProtoExe = CStr(VntTempo)
            End If
            
            ' si l'exe du proto est renseigne
            If (ChProtoExe <> CHAINE_VIDE) Then
                NomDLL = CHAINE_VIDE
                'extraire le nom de l'exe
                bTrouve = False
                chTmp1 = ChProtoExe
                usLng = Len(chTmp1)
                usInd = usLng
                While (usInd > 0) And (bTrouve = False)
                    c = Mid(chTmp1, usInd, 1)
                    If (c = CH_BACKSLASH) Then
                        bTrouve = True
                    End If
                    usInd = usInd - 1
                Wend
                chTmp1 = Mid(ChProtoExe, usInd + 2, usLng)
                
                'retire l'extention EXE pour ajouter l'extention DLL
                bTrouve = False
                chTmp2 = chTmp1
                usLng = Len(chTmp2)
                usInd = usLng
                While (usInd > 0) And (bTrouve = False)
                    c = Mid(chTmp1, usInd, 1)
                    If (c = CH_POINT) Then
                        bTrouve = True
                    End If
                    usInd = usInd - 1
                Wend
                chTmp2 = Mid(chTmp1, 1, usInd)
                
                NomDLL = chTmp2 + EXT_DLL
                'Attention on est limite a 50 protos par projet
                If ((i - 1) < 50) Then
                    'securite
                    If (NomDLL <> CHAINE_VIDE) Then
                        'il faut s'assurer qu'une interf eq n'a pas deja ce proto
                        bCharge = False
                        For Y = 0 To 50
                            If (NomDLL = G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL) Then
                                bCharge = True
                                Exit For
                            End If
                        Next Y
                        If (bCharge = False) Then
                            'on tente de charger la DLL de verif liee au proto
                            Retour = DevIOProtoVBChargementDLL(NomDLL)
                            If (Retour = DEVIO_RETOUR_OK) Then
                                G_TabProjets(G_IndProjetSelect).stProto(i - 1).NomProtoDLL = NomDLL
                                'indiquer la langue utilise a la DLL
                                Retour = DevIOProtoVBLangue(NomDLL, ID_FR)
                            Else
                                G_TabProjets(G_IndProjetSelect).stProto(i - 1).NomProtoDLL = CHAINE_VIDE
                            End If
                        Else
                            G_TabProjets(G_IndProjetSelect).stProto(i - 1).NomProtoDLL = NomDLL
                        End If
                    End If
                End If
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
End Sub

Public Function VerifAdr(usType As Integer, Adr As String)
Dim bRetour As Boolean
Dim Texte As String
Dim VntTempo As Variant
Dim IDInterfEq As Long
Dim bCharge As Boolean
Dim Y As Integer

    bRetour = True
    'les adresses inconnues sont valides pas de verif
    If (Adr <> ADRESSE_INCONNUE) Then
        'recherche l'id de l'interf EQ
        'select des param pour cet indice
        Texte = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
                & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'retrouver si une verif est possible
            bCharge = False
            For Y = 0 To 50
                If (IDInterfEq = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
                    If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                        bCharge = True
                        Exit For
                    End If
                End If
            Next Y
            
            If (bCharge = True) Then
                Retour = DevIOProtoVBValideAddress(G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL, _
                                                    usType, Adr)
                If (Retour <> DEVIO_RETOUR_OK) Then
                    bRetour = False
                End If
            End If
        End If
    End If
    
VerifAdr = bRetour
End Function

Public Sub AfficheAide(usType As Integer)
Dim Texte As String
Dim VntTempo As Variant
Dim IDInterfEq As Long
Dim bCharge As Boolean
Dim Y As Integer
Dim ChAideC As String
Dim ChAide As String
Dim Retour As Integer

    'init de la chaine aide a Aucune aide dispo
    ChAide = DllLoadResString(CLng(5205))
    
    'recherche l'id de l'interf EQ
    'select des param pour cet indice
    Texte = "SELECT " & COL_IDINTERFEQ_EQ & " FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ)
        If IsNull(VntTempo) Then
            IDInterfEq = 0
        Else
            IDInterfEq = CLng(VntTempo)
        End If
        
        'retrouver si une verif est possible
        bCharge = False
        For Y = 0 To 50
            If (IDInterfEq = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
                If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                    bCharge = True
                    Exit For
                End If
            End If
        Next Y
        If (bCharge = True) Then
            'init de la chaine a 256 caract
            ChAideC = String(256, "a")
            Retour = DevIOProtoVBHelp(G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL, usType, ChAideC)
            If (Retour = DEVIO_RETOUR_OK) Then
                Call TraiteChaineC(ChAideC, ChAide)
                If (ChAide = CHAINE_VIDE) Then
                    ChAide = DllLoadResString(CLng(5205))
                End If
            End If
        End If
    End If
    'message d'aide
    titre = DllLoadResString(CLng(5206))
    style = vbOKOnly + vbQuestion
    reponse = MsgBox(ChAide, style, titre)
End Sub

Public Sub TraiteChaineC(ChaineC As String, ChaineVB As String)
Dim LngChaine As String
Dim c
    LngChaine = Len(ChaineC)
    For i = 1 To LngChaine
        c = Mid(ChaineC, i, 1)
        If (c = Chr(0)) Then
            'on retire deriere la chaine en C tous les caract indesirables
            ChaineVB = Mid(ChaineC, 1, i - 1)
            Exit For
        End If
    Next i
End Sub

Public Function VerifAdrEq(usType As Integer, Adr As String, lIDInterfEq As Long)
Dim bRetour As Boolean
Dim bCharge As Boolean
Dim Y As Integer

    bRetour = True
    'les adresses inconnues sont valides pas de verif
    If (Adr <> ADRESSE_INCONNUE) Then
        'retrouver si une verif est possible
        bCharge = False
        For Y = 0 To 50
            If (lIDInterfEq = G_TabProjets(G_IndProjetSelect).stProto(Y).lIDInterfEq) Then
                If (G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL <> CHAINE_VIDE) Then
                    bCharge = True
                    Exit For
                End If
            End If
        Next Y
        
        If (bCharge = True) Then
            Retour = DevIOProtoVBValideAddress(G_TabProjets(G_IndProjetSelect).stProto(Y).NomProtoDLL, _
                                                usType, Adr)
            If (Retour <> DEVIO_RETOUR_OK) Then
                bRetour = False
            End If
        End If
    End If
    
VerifAdrEq = bRetour
End Function

Sub FctBtEvt(frm As Form, usID As Long, usEvt As Integer, ByRef bEvt As Boolean, ByRef bVerifValEvt As Boolean)
    bEvt = True
    frm.Check1.Visible = False
    frm.Check2.Visible = False
    frm.Check3.Visible = False
    frm.Check4.Visible = False
    frm.Option1.Visible = True
    frm.Option2.Visible = True
    frm.Option3.Visible = True
    frm.ChValeurEvt.Visible = True
    frm.chValeurDem.Visible = False
    frm.Frame1.Caption = DllLoadResString(CLng(5020))
    frm.Option1.Caption = DllLoadResString(CLng(5021))
    frm.Option2.Caption = DllLoadResString(CLng(5022))
    frm.Option3.Caption = DllLoadResString(CLng(5023))
    'suivant la valeur de l'evt
    Select Case usEvt
        Case 0
            frm.Option2.value = True
            frm.ChValeurEvt.Enabled = False
        Case 255
            frm.Option1.value = True
            frm.ChValeurEvt.Enabled = False
        Case Else
            frm.ChValeurEvt.Enabled = True
            bVerifValEvt = False
            frm.ChValeurEvt.Text = CStr(usEvt)
            bVerifValEvt = True
            frm.Option3.value = True
            frm.ChValeurEvt.SetFocus
            frm.ChValeurEvt.BackColor = vbWhite
    End Select
End Sub

Sub FctBtDemarrage(frm As Form, usID As Long, usDem As Integer, dValInit As Double, ByRef bEvt As Boolean)
    bEvt = False
    frm.Check1.Visible = False
    frm.Check2.Visible = False
    frm.Check3.Visible = False
    frm.Check4.Visible = False
    frm.Option1.Visible = True
    frm.Option2.Visible = True
    frm.Option3.Visible = True
    frm.ChValeurEvt.Visible = False
    frm.chValeurDem.Visible = True
    frm.Frame1.Caption = DllLoadResString(CLng(5013))
    frm.Option1.Caption = DllLoadResString(CLng(5024))
    frm.Option2.Caption = DllLoadResString(CLng(5025))
    frm.Option3.Caption = DllLoadResString(CLng(5026))
    'suivant la valeur de l'evt
    Select Case usDem
        Case 0
            frm.Option1.value = True
            frm.chValeurDem.Text = 0
            frm.chValeurDem.Enabled = False
        Case 1
            frm.Option2.value = True
            frm.chValeurDem.Text = 0
            frm.chValeurDem.Enabled = False
        Case 2
            frm.chValeurDem.Enabled = True
            frm.Option3.value = True
            frm.chValeurDem.Text = CStr(dValInit)
            frm.chValeurDem.SetFocus
            frm.chValeurDem.BackColor = vbWhite
    End Select
End Sub

Sub FctBtAbonne(frm As Form)
    frm.Check1.Visible = True
    frm.Check2.Visible = True
    frm.Check3.Visible = True
    frm.Check4.Visible = True
    frm.Option1.Visible = False
    frm.Option2.Visible = False
    frm.Option3.Visible = False
    frm.ChValeurEvt.Visible = False
    frm.chValeurDem.Visible = False
    frm.Frame1.Caption = DllLoadResString(CLng(5011))
    frm.Check1.Caption = DllLoadResString(CLng(5029))
    frm.Check2.Caption = DllLoadResString(CLng(5030))
    frm.Check3.Caption = DllLoadResString(CLng(5031))
    frm.Check4.Caption = DllLoadResString(CLng(5272))
End Sub

Sub FctChValeurEvt_Change(frm As Form, ByRef usEvt As Integer, ByRef bVerifValEvt As Boolean)
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean

    If (bVerifValEvt = True) Then
        ' si pas chaine vide
        If (frm.ChValeurEvt.Text <> CHAINE_VIDE) Then
            'verifier que le carac saisie est un numerique (0 à 9)
            lng = Len(frm.ChValeurEvt.Text)
            chTmp = frm.ChValeurEvt.Text
            For i = 1 To lng
                c = Mid(chTmp, i, 1)
                If (c < "0") Or (c > "9") Then
                    'carac
                    bCaracInterdit = True
                End If
            Next i
            If (bCaracInterdit = False) Then
                If (CInt(frm.ChValeurEvt.Text) < 1) Or (CInt(frm.ChValeurEvt.Text) > 254) Then
                    'message d'erreur
                    msg = DllLoadResString(CLng(5027))
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                    bVerifValEvt = False
                    frm.ChValeurEvt.Text = 1
                    bVerifValEvt = True
                End If
            Else
                'message d'erreur
                msg = DllLoadResString(CLng(5028))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
                bVerifValEvt = False
                frm.ChValeurEvt.Text = 1
                bVerifValEvt = True
            End If
            usEvt = CInt(frm.ChValeurEvt.Text)
        End If
    End If
End Sub

Sub FctchValeurDem_Change(frm As Form, ByRef dValInit As Double)
Dim lng As Integer
Dim chTmp As String
Dim bCaracInterdit As Boolean
Dim NbVirgule As Integer

    'verifier si il existe une virgule
    lng = Len(frm.chValeurDem.Text)
    chTmp = frm.chValeurDem.Text
    NbVirgule = 0
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (c = CH_VIRGULE) Then
            'virgule presente
            NbVirgule = NbVirgule + 1
        End If
    Next i

    'verifier que le carac saisie est un numerique (0 à 9) + virgule
    lng = Len(frm.chValeurDem.Text)
    chTmp = frm.chValeurDem.Text
    For i = 1 To lng
        c = Mid(chTmp, i, 1)
        If (NbVirgule > 1) Then
            If ((c < "0") Or (c > "9")) Then
                'carac
                bCaracInterdit = True
            End If
        Else
            If ((c < "0") Or (c > "9")) And (c <> CH_VIRGULE) Then
                'carac
                bCaracInterdit = True
            End If
        End If
    Next i
    If (bCaracInterdit = True) Then
        'message d'erreur
        msg = DllLoadResString(CLng(5028))
        titre = DllLoadResString(CLng(5001))
        style = vbOKOnly + vbCritical
        reponse = MsgBox(msg, style, titre)
        frm.chValeurDem.Text = 0
    End If
    If (frm.chValeurDem.Text <> CHAINE_VIDE) Then
        dValInit = CDbl(frm.chValeurDem.Text)
    Else
        dValInit = 0
    End If
End Sub

Sub FctOption1_Click(frm As Form, bEvt As Boolean, ByRef usEvt As Integer, ByRef bVerifValEvt As Boolean, ByRef usDem As Integer)
    frm.ChValeurEvt.Enabled = False
    frm.chValeurDem.Enabled = False
    frm.ChValeurEvt.BackColor = vbGrayText
    frm.chValeurDem.BackColor = vbGrayText
    If (bEvt = True) Then
        usEvt = 255
        bVerifValEvt = False
        frm.ChValeurEvt.Text = usEvt
        bVerifValEvt = True
    Else
        usDem = 0
    End If
End Sub

Sub FctOption2_Click(frm As Form, bEvt As Boolean, ByRef usEvt As Integer, ByRef bVerifValEvt As Boolean, ByRef usDem As Integer)
    frm.ChValeurEvt.Enabled = False
    frm.chValeurDem.Enabled = False
    frm.ChValeurEvt.BackColor = vbGrayText
    frm.chValeurDem.BackColor = vbGrayText
    If (bEvt = True) Then
        usEvt = 0
        bVerifValEvt = False
        frm.ChValeurEvt.Text = usEvt
        bVerifValEvt = True
    Else
        usDem = 1
    End If
End Sub

Sub FctOption3_Click(frm As Form, bEvt As Boolean, ByRef usEvt As Integer, ByRef bVerifValEvt As Boolean, ByRef usDem As Integer)
    If (bEvt = True) Then
        frm.ChValeurEvt.Enabled = True
        frm.ChValeurEvt.SetFocus
        frm.ChValeurEvt.BackColor = vbWhite
        If (frm.ChValeurEvt.Text <> CHAINE_VIDE) Then
            If (usEvt = 255) Or (usEvt = 0) Then
                usEvt = 1
                bVerifValEvt = False
                frm.ChValeurEvt.Text = usEvt
                bVerifValEvt = True
            Else
                usEvt = CInt(frm.ChValeurEvt.Text)
            End If
        Else
            usEvt = 1
            bVerifValEvt = False
            frm.ChValeurEvt.Text = usEvt
            bVerifValEvt = True
        End If
    Else
        frm.chValeurDem.Enabled = True
        frm.chValeurDem.SetFocus
        frm.chValeurDem.BackColor = vbWhite
        usDem = 2
    End If
End Sub

Sub FctInitLoadFrmEntite(frm As Form, ByRef usEvt As Integer, ByRef bVerifValEvt As Boolean)
    frm.Check1.value = False
    frm.Check2.value = False
    frm.Check3.value = False
    frm.Check4.value = False
    frm.Option1.value = True
    frm.chValeurDem.Text = 0
    bVerifValEvt = False
    frm.ChValeurEvt.Text = 255
    bVerifValEvt = True

    frm.BtDoc.Enabled = False
    frm.BtInterv.Enabled = False
    usEvt = 255
End Sub

Public Sub StopServer()
Dim Retour As Integer

    'si le server a été démarré
    If (G_TabProjets(G_IndProjetSelect).bStart = True) Then
        Retour = DevIOEXPVBStop()
        If (Retour = DEVIO_RETOUR_OK) Then
            G_TabProjets(i).frmD.TimerMsgInfo.Enabled = False
            G_TabProjets(i).frmD.TimerVerifVersionBase.Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_START).Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_STOP).Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_RESTART).Enabled = True
            fMainForm.tbToolBar.Buttons(BUTTON_SCAN).Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_MANUAL).Enabled = False
            fMainForm.mnuSuivi.Enabled = False
            fMainForm.mnuActiviteEntite.Enabled = False
            fMainForm.mnuSuiviEvt.Enabled = False
            fMainForm.mnuStop.Enabled = False
            fMainForm.mnuStart.Enabled = False
            fMainForm.mnuRestart.Enabled = True
            fMainForm.menuAlarms.Enabled = False
            G_TabProjets(G_IndProjetSelect).bStart = False
        End If
    End If
End Sub

Public Sub StartServer()
Dim Retour As Integer
Dim stStart As DEVIOEXPSTART
Dim stInit As DEVIOEXPINIT
Dim Texte As String
Dim cpt As Integer
Dim msg, titre, style, reponse
Dim szArgOption As String

    'si version bd bin Ok
    '@@ BG 29/08/06 plus de verification avec la version tps reel
    'If (VerifVersionBDBin()) Then
        stInit.pszRebBin = G_TabProjets(G_IndProjetSelect).szRepCompile
        stInit.iModeServer = MODE_LOCAL
        Retour = DevIOEXPVBInit(stInit)
        If (Retour = DEVIO_RETOUR_OK) Then
            Call MajFamilleEvt
            'init struct
            stStart.iInitialisationType = DEVIO_START_COLD
            stStart.pszArg = ""
            stStart.pszNomServeur = ""
            
            'on recherche les param de lancement
            'Texte = "SELECT * " & " FROM " & TABLE_OPTIONSEXP _
            '        & " WHERE " & COL_ID_OPTIONSEXP & " = 1"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
            'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset (Texte)
            
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INIT_OPTIONSEXP)
                If IsNull(VntTempo) Then
                    'stStart.iInitialisationType = DEVIO_START_COLD
                Else
                    stStart.iInitialisationType = CInt(VntTempo)
                End If
                
                'arguments services
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EXP_SERVICE)
                If IsNull(VntTempo) Then
                    'stStart.pszArg = CHAINE_VIDE
                Else
                    stStart.pszArg = CStr(VntTempo)
                    
                    If CInt(VntTempo) = ARG_DEF_SERVICE Then
                        stStart.pszArg = ""
                    Else
                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EXP_IE)
                        If IsNull(VntTempo) Or VntTempo = "" Then
                            stStart.pszArg = ARG_SERVICE_ALL & CH_SPACE & stStart.pszArg
                        Else
                            stStart.pszArg = ARG_SERVICE_IE & CH_SPACE & stStart.pszArg & CH_SPACE & CStr(VntTempo)
                        End If
                    End If
                End If
                
                'arguments complementaires
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_OPTIONSEXP)
                If IsNull(VntTempo) Then
                    'stStart.pszArg = CHAINE_VIDE
                Else
                    If stStart.pszArg <> "" Then
                        stStart.pszArg = stStart.pszArg & CH_SPACE
                    End If
                    
                    stStart.pszArg = CStr(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NOMSERVEUR_OPTIONSEXP)
                If IsNull(VntTempo) Then
                    'stStart.pszNomServeur = CHAINE_VIDE
                Else
                    stStart.pszNomServeur = CStr(VntTempo)
                End If
                
                If (stStart.pszNomServeur = CHAINE_ESPACE) Then
                    stStart.pszNomServeur = CHAINE_VIDE
                End If
                
                'arguments optionnels
                szArgOption = ReadExpArgOption
                
                If szArgOption <> "" Then
                    If stStart.pszArg <> "" Then
                        stStart.pszArg = stStart.pszArg & CH_SPACE
                    End If
                    stStart.pszArg = stStart.pszArg & szArgOption
                End If
            End If
            
            Retour = DevIOEXPVBStart(stStart)
            If (Retour = DEVIO_RETOUR_OK) Then
                G_TabProjets(i).frmD.TimerMsgInfo.Enabled = True
                G_TabProjets(i).frmD.TimerVerifVersionBase.Enabled = True
                fMainForm.tbToolBar.Buttons(BUTTON_START).Enabled = False
                fMainForm.tbToolBar.Buttons(BUTTON_STOP).Enabled = True
                fMainForm.tbToolBar.Buttons(BUTTON_RESTART).Enabled = False
                fMainForm.tbToolBar.Buttons(BUTTON_SCAN).Enabled = True
                fMainForm.tbToolBar.Buttons(BUTTON_MANUAL).Enabled = True
                fMainForm.mnuSuivi.Enabled = True
                fMainForm.mnuActiviteEntite.Enabled = True
                fMainForm.mnuSuiviEvt.Enabled = True
                fMainForm.mnuStop.Enabled = True
                fMainForm.mnuStart.Enabled = False
                fMainForm.mnuRestart.Enabled = False
                fMainForm.menuAlarms.Enabled = True
                G_TabProjets(G_IndProjetSelect).bStart = True
            Else
                'Msg d'erreur impossible de demarrer le serveur DEVIO
                msg = DllLoadResString(CLng(5465)) & CStr(Retour)
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        End If
'    Else
'        'Msg d'erreur Version bd bin pas ok
'        '(recompiler la bd)
'        msg = DllLoadResString(CLng(5411))
'        titre = DllLoadResString(CLng(5001))
'        style = vbOKOnly + vbCritical
'        reponse = MsgBox(msg, style, titre)
'    End If
End Sub

Public Sub RestartServer()
Dim Retour As Integer
Dim stStart As DEVIOEXPSTART
Dim stInit As DEVIOEXPINIT

    stInit.pszRebBin = G_TabProjets(G_IndProjetSelect).CheminComplet & BD
    stInit.iModeServer = MODE_LOCAL
    Retour = DevIOEXPVBInit(stInit)
    If (Retour = DEVIO_RETOUR_OK) Then
        stStart.iInitialisationType = DEVIO_START_COLD
        'appeller DevIOEXPVBRestart
        'Retour = DevIOEXPVBStart(stStart)
        If (Retour = DEVIO_RETOUR_OK) Then
            G_TabProjets(i).frmD.TimerMsgInfo.Enabled = True
            fMainForm.tbToolBar.Buttons(BUTTON_START).Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_STOP).Enabled = True
            fMainForm.tbToolBar.Buttons(BUTTON_RESTART).Enabled = True
            fMainForm.tbToolBar.Buttons(BUTTON_SCAN).Enabled = False
            fMainForm.tbToolBar.Buttons(BUTTON_MANUAL).Enabled = True
            fMainForm.mnuSuivi.Enabled = True
            fMainForm.mnuActiviteEntite.Enabled = True
            fMainForm.mnuSuiviEvt.Enabled = True
            fMainForm.mnuStop.Enabled = True
            fMainForm.mnuStart.Enabled = False
            fMainForm.mnuRestart.Enabled = False
            fMainForm.menuAlarms.Enabled = True
            G_TabProjets(G_IndProjetSelect).bStart = True
        End If
    End If
End Sub

Public Sub TraiteLigneEvt(szLigne As String, szHorodatage As String, szFamille As String, szMnemo As String, _
                            szHandle As String, szType As String, szEtat As String, szValeur As String)

Dim lng, i, iIndArg As Integer
Dim c As String

    lng = Len(szLigne)
    iIndArg = 1
    For i = 1 To lng
      c = Mid(szLigne, i, 1)
      If (c = CH_SEPARATEUR) Then
        iIndArg = iIndArg + 1
      Else
        'suivant l'indice arg
        Select Case (iIndArg)
        Case 1
            'Arg Horodatage
            szHorodatage = szHorodatage + c
        Case 2
            'Arg famille
            szFamille = szFamille + c
        Case 3
            'Arg mnemo
            szMnemo = szMnemo + c
        Case 4
            'Arg handle
            szHandle = szHandle + c
        Case 5
            'Arg type
            szType = szType + c
        Case 6
            'Arg etat
            szEtat = szEtat + c
        Case Else
            'Arg valeur
            szValeur = szValeur + c
        End Select
      End If
    Next i
End Sub

Public Sub MajListeInfo(ListeInfo As ListBox, _
                        szEtat As String, _
                        szEtatCarte As String, _
                        szEtatInterfCanal As String, _
                        szEtatCanal As String, _
                        szEtatInterfEq As String, _
                        szEtatEq As String, _
                        lTpsTraitement As Long)
                        
    ListeInfo.Clear
    ListeInfo.AddItem DllLoadResString(CLng(5372)) & (szEtat)
    ListeInfo.AddItem DllLoadResString(CLng(5373)) & CStr(lTpsTraitement)
    ListeInfo.AddItem DllLoadResString(CLng(5374)) & (szEtatEq)
    ListeInfo.AddItem DllLoadResString(CLng(5375)) & (szEtatInterfEq)
    ListeInfo.AddItem DllLoadResString(CLng(5376)) & (szEtatCanal)
    ListeInfo.AddItem DllLoadResString(CLng(5377)) & (szEtatInterfCanal)
    ListeInfo.AddItem DllLoadResString(CLng(5378)) & (szEtatCarte)
End Sub

Public Sub MajFamilleEvt()
Dim Texte  As String
Dim cpt, i As Integer
Dim usID As Integer
Dim bFlag As Boolean
Dim Retour As Integer

    'lancement des famille d'evenement
    Texte = "SELECT * FROM " & TABLE_EVTFAMILLE
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 1 To cpt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EVTFAMILLE)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FLAG_EVTFAMILLE)
            If IsNull(VntTempo) Then
                bFlag = False
            Else
                bFlag = CBool(VntTempo)
            End If
            If (bFlag) Then
                'démarrage de la famille
                Retour = DevIOEXPVBStartEvent(usID)
            Else
                'arret de la famille d'evt
                Retour = DevIOEXPVBStopEvent(usID)
            End If
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
End Sub
Public Function VerifVersionBDBin()
Dim bRetour As Boolean
Dim szFichierVersionBin, LigneVerionBDBin As String
    bRetour = True
        
    'ouverture du fichier version bin
    szFichierVersionBin = G_TabProjets(G_IndProjetSelect).szRepCompile & _
                        CH_BACKSLASH & FIC_VERSION_BD_BIN
    On Error GoTo ErreurOuvFic
    Open szFichierVersionBin For Input Shared As #1
    On Error GoTo 0
    Input #1, LigneVerionBDBin
    If (LigneVerionBDBin = _
        CStr(G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin)) Then
        bRetour = True
    Else
        bRetour = False
    End If
    Close #1
    GoTo fin
    
ErreurOuvFic:
bRetour = False
fin:
VerifVersionBDBin = bRetour
End Function

Public Function VerifVersionBase()
Dim bRetour As Boolean
Dim chProjet As String
Dim szLine1 As String
Dim szLine2 As String
Dim szLine3 As String

    chProjet = G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_PRO
    'recupere les infos utiles dans le fichier pro
    On Error GoTo ErreurOuvFic
    Open chProjet For Input Shared As #1
    On Error GoTo 0
    
    On Error Resume Next
    Input #1, szLine1
    Input #1, szLine2
    Input #1, szLine3
    
    If szLine3 <> "" Then
        LigneVersionBDBin = szLine3
    Else
        If szLine1 = "" Then
            szLine1 = VERSION_BD_BIN_ORI
        End If
        LigneVersionBDBin = szLine1
    End If
    
    Close #1
    
    If (LigneVersionBDBin = _
        CStr(G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin)) Then
        bRetour = True
    Else
        bRetour = False
    End If
    GoTo fin
    
ErreurOuvFic:
    bRetour = False

fin:
    VerifVersionBase = bRetour

End Function
Public Sub IncrementeVersion()

    If (G_TabProjets(G_IndProjetSelect).bModif = False) Then
        G_TabProjets(G_IndProjetSelect).bModif = True
        'on incremente la version BD bin
        G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin = _
            G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin + 1
        
            'on enregistre dans le fichier pro
            On Error GoTo ErreurOuvFic
            chNomFic = G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_PRO
            Open (chNomFic) For Output Shared As #1
            On Error GoTo 0
            Print #1, CStr(G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin)
            Close #1
    End If
    
ErreurOuvFic:
End Sub
Public Sub MajTableSnmp(lNumType As Long, usType As Integer, szAdr As String)

    'On enregistre le nouveau
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SNMP)
    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_SNMP) = lNumType
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_SNMP) = usType
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADR_SNMP) = szAdr
    G_TabProjets(G_IndProjetSelect).RstProjet.Update

End Sub

Public Function RecupIDSnmp()
Dim Texte As String
Dim cpt As Long
Dim lID  As Long

    'recuperer le Id du dernier
    'Texte = "Select * from " & TABLE_OPTIONSEXP & " WHERE " & COL_ID_OPTIONSEXP & "=1"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset (Texte)
    
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        lID = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CPTSNMP_OPTIONSEXP)
        G_TabProjets(G_IndProjetSelect).RstProjet.Close
        lID = lID + 1
    End If
    
    'on met a jour la table TABLE_OPTIONSEXP
    'Texte = "SELECT * FROM " & TABLE_OPTIONSEXP & " WHERE " _
    '        & COL_ID_OPTIONSEXP & "= 1"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
    'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset (Texte)
    
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If cpt > 0 Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CPTSNMP_OPTIONSEXP) = lID
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    End If
    
RecupIDSnmp = lID
End Function

Public Function RecupAdrSnmp(lNumType As Long, usType As Integer)
Dim Texte As String
Dim cpt As Long
Dim szAdr As String

    'recuperer le Id du dernier
    Texte = "Select * from " & TABLE_SNMP & " WHERE " & COL_NUMTYPE_SNMP & " =" & lNumType _
            & " AND " & COL_TYPE_SNMP & " = " & usType
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        szAdr = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADR_SNMP)
        G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Else
        szAdr = CHAINE_VIDE
    End If
    
RecupAdrSnmp = szAdr
End Function

Public Sub SupprimeAdrSnmp(lNumType As Long, usType As Integer)
Dim Texte As String
Dim cpt As Long
Dim szAdr As String

    'supprime l'enreg
    Texte = "DELETE * from " & TABLE_SNMP & " WHERE " & COL_NUMTYPE_SNMP & " =" & lNumType _
            & " AND " & COL_TYPE_SNMP & " = " & usType
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
End Sub


Public Function VerifExisteIhm(lIDInterf As Long, ByRef szFichierIhm As String, usTypeIhm As Integer, Optional vIHMActiveX, Optional bChannel As Boolean)
Dim bExiste As Boolean
Dim cpt As Integer
Dim Texte As String
Dim rstTmp As Recordset
Dim VntTempo As Variant
Dim szFichierInterf As String
Dim lng  As Long
Dim ChaineTmp As String
Dim lngAretirer As Integer
Dim ChNomProjet As String
'Dim sIhmSupported As DEVIO_SUPPORTED_IHM
Dim sIhmSupported As S_IHM_SUPPORTED
Dim objetIhm As Object
Dim msg, style, titre, reponse
Dim bReturn As Boolean
Dim szTable As String
Dim szID As String
Dim iReturn As Integer
Dim bDLL As Boolean

    bExiste = False
    bDLL = False
    
    'If (G_usFctDevioStudio <> FCT_EXPLOITATION) Then
        If G_bWindowClasic = False Then
            'si ce n'est pas l'interf eq null
            If (lIDInterf > 1) Then
                
                If bChannel = False Then
                'If IsMissing(szIHMActiveX) Then
                    szTable = TABLE_INTERFEQ
                    szID = COL_ID_INTERFEQ
                    szFile = COL_FICHIER_INTERFEQ
                Else
                    szTable = TABLE_INTERFCANAL
                    szID = COL_ID_INTERFCANAL
                    szFile = COL_FICHIER_INTERFCANAL
                End If
                
                'select des param pour cet indice
                Texte = "SELECT * " & " FROM " & szTable _
                        & " WHERE " & szID & " = " & lIDInterf
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(szFile)
                    If IsNull(VntTempo) Then
                        szFichierInterf = CHAINE_VIDE
                    Else
                        szFichierInterf = CStr(VntTempo)
                    End If
                End If
                
                If (szFichierInterf <> CHAINE_VIDE) Then
                    ' verifier si chemin complet + exe
                    bTrouve = False
                    chTmp2 = szFichierInterf
                    usLng = Len(chTmp2)
                    usInd = usLng
                    While (usInd > 0) And (bTrouve = False)
                        c = Mid(chTmp2, usInd, 1)
                        If (c = CH_BACKSLASH) Then
                            'si on trouve un back slash on considere que c'est un chemin complet
                            bTrouve = True
                        End If
                        usInd = usInd - 1
                    Wend
                    
                    If (bTrouve = False) Then
                        'on ajoute app.path (chemin complet des bin)
                        chTmp2 = App.Path & CH_BACKSLASH & szFichierInterf
                        szFichierInterf = chTmp2
                    End If
                    
                    'construit le chemin + fichier IHM Eq
                    lngAretirer = CalculLngExtention(szFichierInterf)
                    szFichierIhm = Mid(szFichierInterf, 1, Len(szFichierInterf) - lngAretirer)
                    'teste exsitence fichier plutot que ouverture
                    'en vue des Active X sous forme DLL par visual .NET
                    'szFichierIhm = szFichierIhm & CH_IHM & EXT_EXE
                    'ouverture du fichier pour savoir si il existe
                    'On Error GoTo FinVerifExisteIhm
                    'Open szFichierIhm For Input Shared As #1
                    'On Error GoTo 0
                    'Close #1
                    If fsoFileExists(szFichierIhm & CH_IHM & EXT_EXE) = False Then
                        If fsoFileExists(szFichierIhm & CH_IHM & EXT_DLL) = False Then
                            GoTo FinVerifExisteIhm
                        Else
                            szFichierIhm = szFichierIhm & CH_IHM & EXT_DLL
                            bDLL = True
                        End If
                    Else
                        szFichierIhm = szFichierIhm & CH_IHM & EXT_EXE
                    End If
                    
                    ''''''''''''''''''''''''''''''''''''''''''''''
                    'on extrait le nom du fichier sans extention
                    ''''''''''''''''''''''''''''''''''''''''''''''
                    lngAretirer = CalculLngExtention(szFichierIhm)
                    ChaineTmp = Mid(szFichierIhm, 1, (Len(szFichierIhm) - lngAretirer))
                    
                    bTrouve = False
                    chTmp2 = ChaineTmp
                    usLng = Len(chTmp2)
                    usInd = usLng
                    While (usInd > 0) And (bTrouve = False)
                        c = Mid(chTmp2, usInd, 1)
                        If (c = CH_BACKSLASH) Then
                            bTrouve = True
                        End If
                        usInd = usInd - 1
                    Wend
                    
                    ChNomProjet = Mid(szFichierIhm, usInd + 2, usLng)
                    
                    'retirer l'extention et ajouter la classe
                    lngAretirer = CalculLngExtention(ChNomProjet)
                    ChNomProjet = Mid(ChNomProjet, 1, Len(ChNomProjet) - lngAretirer)
                    
                    szFichierIhm = ChNomProjet
                    
                    'on ajoute la classe
                    If bDLL = True Then
                        '"nom du fichier".Cl"nom du fichier"
                        szFichierClasse = ChNomProjet & CLASS_NAME_AX_EI & ChNomProjet
                        'limite en taille
                        szFichierClasse = Left(szFichierClasse, LEN_CLASS_ACTIVEX)
                    Else
                        '"nom du fichier".ClassDevioEI
                        szFichierClasse = ChNomProjet & CLASS_NAME_DEVIO_ACTIVEX_EXE
                    End If
    
                    'recherche si l'objet n'a pas deja ete cree
                    iReturn = GetObjectIndex(ChNomProjet)
                    'si pas trouve
                    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
                        On Error GoTo FinVerifExisteIhm
                        Set objetIhm = CreateObject(szFichierClasse)
                        On Error GoTo 0
                    Else
                        Set objetIhm = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
                    End If
                    
                    On Error GoTo FinVerifExisteIhm
                    If bChannel = False Then
                    'If IsMissing(szIHMActiveX) Then
                        'bReturn = objetIhm.DevioCheckSupportedIhm(G_iCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel)
                        bReturn = objetIhm.DevioCheckSupportedIhm(G_szCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel, sIhmSupported.bIHMChannelParam)
                    Else
                        vIHMActiveX = ""
                        'bReturn = objetIhm.DevioCheckSupportedIhm(G_iCurrentLanguage, vIHMActiveX, sIhmSupported.bIHMChannel)
                        bReturn = objetIhm.DevioCheckSupportedIhm(G_szCurrentLanguage, vIHMActiveX, sIhmSupported.bIHMChannel, sIhmSupported.bIHMChannelParam)
                    End If
                    
                    On Error GoTo 0
                    
                    If bReturn = True Then
                        'suivant le type d'ihm
                        Select Case usTypeIhm
                            Case ID_ENTITE_EQ
                                bExiste = sIhmSupported.bIHMEquipment
                            Case ID_ENTITE_BLOC
                                bExiste = sIhmSupported.bIHMBloc
                            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                                bExiste = sIhmSupported.bIHMData
                            Case ID_ENTITE_FICHIERS
                                bExiste = sIhmSupported.bIHMFile
                            Case ID_ENTITE_HISTO
                                bExiste = sIhmSupported.bIHMHistory
                            Case ID_ENTITE_DATATION
                                bExiste = sIhmSupported.bIHMDate
                            
                            'canal
                            Case ID_ENTITE_CANAL
                                If vIHMActiveX <> "" Then
                                    'charge un autre active X qui gere peut etre le canal
                                    Set objetIhm = Nothing
                                    
                                    szFichierClasse = vIHMActiveX & CLASS_NAME_DEVIO_ACTIVEX_EXE
    
                                    'recherche si l'objet n'a pas deja ete cree
                                    iReturn = GetObjectIndex(CStr(vIHMActiveX))
                                    'si pas trouve
                                    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
                                        On Error GoTo FinVerifExisteIhm
                                        Set objetIhm = CreateObject(szFichierClasse)
                                        On Error GoTo 0
                                    Else
                                        Set objetIhm = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
                                    End If
                                    
                                    'bReturn = objetIhm.DevioCheckSupportedIhm(G_iCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel)
                                    bReturn = objetIhm.DevioCheckSupportedIhm(G_szCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel, sIhmSupported.bIHMChannelParam)
                                    bExiste = sIhmSupported.bIHMChannel
                                    
                                    ChNomProjet = vIHMActiveX
                                Else
                                    bExiste = sIhmSupported.bIHMChannel
                                End If
    
                            'Param canal
                            Case ID_ENTITE_PARAMCANAL
                                If vIHMActiveX <> "" Then
                                    'charge un autre active X qui gere peut etre le canal
                                    Set objetIhm = Nothing
                                    
                                    szFichierClasse = vIHMActiveX & CLASS_NAME_DEVIO_ACTIVEX_EXE
    
                                    'recherche si l'objet n'a pas deja ete cree
                                    iReturn = GetObjectIndex(CStr(vIHMActiveX))
                                    'si pas trouve
                                    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
                                        On Error GoTo FinVerifExisteIhm
                                        Set objetIhm = CreateObject(szFichierClasse)
                                        On Error GoTo 0
                                    Else
                                        Set objetIhm = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
                                    End If
                                    
                                    'bReturn = objetIhm.DevioCheckSupportedIhm(G_iCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel)
                                    bReturn = objetIhm.DevioCheckSupportedIhm(G_szCurrentLanguage, sIhmSupported.bIHMEquipment, sIhmSupported.bIHMBloc, sIhmSupported.bIHMData, sIhmSupported.bIHMFile, sIhmSupported.bIHMHistory, sIhmSupported.bIHMDate, sIhmSupported.bIHMChannel, sIhmSupported.bIHMChannelParam)
                                    bExiste = sIhmSupported.bIHMChannelParam
                                    
                                    ChNomProjet = vIHMActiveX
                                Else
                                    bExiste = sIhmSupported.bIHMChannelParam
                                End If
    
                            Case Else
                                bExiste = False
                            
                        End Select
                        
                        If (bExiste) Then
                            '@@ BG 03 06 2005 modif arret des activeX
                            Call AjoutActiveXExecuter(ChNomProjet, objetIhm)
                        End If
                    Else
                        'pour un pb de langue, on utilise l'ihm classique
                        bExiste = False
                    End If
                    
                End If
            End If
        End If
    'End If
    
FinVerifExisteIhm:
VerifExisteIhm = bExiste

End Function

Public Function CalculLngExtention(chaine As String)
Dim lngori, lng As Integer
Dim bTrouve  As Boolean
Dim lngAretirer  As Integer

    'calcul du nb de caract pour retirer l'extension
    lngAretirer = 0
    lngori = Len(chaine)
    lng = lngori
    bTrouve = False
    While ((lng > 0) And (bTrouve = False))
        c = Mid(chaine, lng, 1)
        If (c = CH_POINT) Then
            bTrouve = True
        End If
        lng = lng - 1
    Wend
    If (bTrouve) Then
        lngAretirer = lngori - lng
    Else
        lngAretirer = 0
    End If
CalculLngExtention = lngAretirer
End Function

Public Function TraiteIhmChannelPerso(lIdChannel As Long, szFichierClasse As String)
Dim bRetour As Boolean
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioChannelIhm As S_IHM_CHANNEL
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim ChCanal As String
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim szArgIChannel As String
Dim iIndex As Integer
Dim iReturn As Integer
Dim InfoDico As INFO_DICO
Dim bSnmpOri As Boolean

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    sDevioChannelIhm.usIDInterfCanal = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    
    
    'renseigne la liste 1 des canaux
    '================================================================
    'rechercher les canaux situés sur la meme carte que l'interf eq select.
    '================================================================
    'IDCarte = 0
    szArgIChannel = CHAINE_VIDE
    'rechercher l'id de la carte et chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFCANAL _
            & " WHERE " & COL_ID_INTERFCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL)
        If IsNull(VntTempo) Then
            szArgIChannel = CHAINE_VIDE
        Else
            szArgIChannel = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgIChannel
    
    bSnmpOri = False
    
    'si canal existant
    If (lIdChannel > 0) Then
        'recuperer les param du canal
        Texte = "SELECT * FROM " & TABLE_CANAL _
                & " WHERE " & COL_ID_CANAL & " = " & lIdChannel
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.szNom = CHAINE_VIDE
            Else
                sDevioChannelIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.szDescription = CHAINE_VIDE
            Else
                sDevioChannelIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioChannelIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.szArguments = CHAINE_VIDE
            Else
                sDevioChannelIhm.szArguments = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.szParameter = CHAINE_VIDE
            Else
                sDevioChannelIhm.szParameter = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.bEcran = True
            Else
                sDevioChannelIhm.bEcran = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.usIDCartes = 0
            Else
                sDevioChannelIhm.usIDCartes = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL)
            If IsNull(VntTempo) Then
                sDevioChannelIhm.usIDParamCanal = 0
            Else
                sDevioChannelIhm.usIDParamCanal = CInt(VntTempo)
            End If
            
            For iIndex = 0 To MAX_INTERFEQ - 1
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE_CANAL & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    sDevioChannelIhm.sCallIE(iIndex).lIDIE = 0
                Else
                    sDevioChannelIhm.sCallIE(iIndex).lIDIE = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE_CANAL & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    sDevioChannelIhm.sCallIE(iIndex).szParamIE = CHAINE_VIDE
                Else
                    sDevioChannelIhm.sCallIE(iIndex).szParamIE = CStr(VntTempo)
                End If
            Next iIndex
            
            InfoDico.szMnemo = sDevioChannelIhm.szNom
            InfoDico.lNumEq = 0
            Retour = RechercheInfoDico(InfoDico)
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_CHANNEL
    End If
    
    sDevioChannelIhm.usIDCanal = lIdChannel
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        'ecriture base
        IHMWriteChannel sDevioCommonIhm, sDevioChannelIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        Call c.DevioChannelIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadChannel sDevioCommonIhm, sDevioChannelIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioChannelIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioChannelIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioChannelIhm.szNom, lIdChannel, ID_ENTITE_CANAL)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioChannelIhm.szAdresse <> CHAINE_VIDE) Then
                            
                                'sauvegarde du nom de l'eq
                                'G_TabProjets(G_IndProjetSelect).szNomcanal = sDevioChannelIhm.szNom
                                
                                'si existant
                                If (lIdChannel > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                                            & COL_ID_CANAL & "= " & lIdChannel
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL) = sDevioChannelIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL) = sDevioChannelIhm.szDescription
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL) = sDevioChannelIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL) = sDevioChannelIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL) = sDevioChannelIhm.szArguments
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL) = sDevioChannelIhm.bEcran
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL) = sDevioChannelIhm.usIDCartes
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL) = sDevioChannelIhm.usIDParamCanal
                                        
                                        For iIndex = 0 To MAX_INTERFEQ - 1
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE_CANAL & CStr(iIndex + 1)) = sDevioChannelIhm.sCallIE(iIndex).lIDIE
                                        
                                            If sDevioChannelIhm.sCallIE(iIndex).szParamIE = CHAINE_VIDE Then
                                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE_CANAL & CStr(iIndex + 1)) = Null
                                            Else
                                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE_CANAL & CStr(iIndex + 1)) = sDevioChannelIhm.sCallIE(iIndex).szParamIE
                                            End If
                                        Next iIndex
                                        
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL) = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        'maj dico
                                        InfoDico.szDescription = sDevioChannelIhm.szDescription
                                        InfoDico.szMnemo = sDevioChannelIhm.szNom
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = 0
                                        InfoDico.lNumTypeInterne = lIdChannel
                                        Retour = MajInfoDico(InfoDico, False)
                                        
                                        'quitte en modification
                                        bFin = True
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL) = sDevioChannelIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL) = sDevioChannelIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_CANAL) = sDevioChannelIhm.szAdresse
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_CANAL) = sDevioChannelIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_CANAL) = sDevioChannelIhm.szArguments
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_CANAL) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_CANAL) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_CANAL) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_CANAL) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_CANAL) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ECRAN_CANAL) = sDevioChannelIhm.bEcran
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCARTE_CANAL) = sDevioChannelIhm.usIDCartes
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_CANAL) = sDevioChannelIhm.usIDParamCanal
                                    
                                    For iIndex = 0 To MAX_INTERFEQ - 1
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE_CANAL & CStr(iIndex + 1)) = sDevioChannelIhm.sCallIE(iIndex).lIDIE
                                        
                                        If sDevioChannelIhm.sCallIE(iIndex).szParamIE = CHAINE_VIDE Then
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE_CANAL & CStr(iIndex + 1)) = Null
                                        Else
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE_CANAL & CStr(iIndex + 1)) = sDevioChannelIhm.sCallIE(iIndex).szParamIE
                                        End If
                                    Next iIndex
                                    
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFCANAL_CANAL) = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
                                    
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    '=========================================
                                    'Maj DICO
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL & " WHERE " _
                                            & COL_MNEMO_CANAL & "='" & sDevioChannelIhm.szNom & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = 0
                                    InfoDico.lNumTypeInterne = lNumType
                                    
                                    InfoDico.szMnemo = sDevioChannelIhm.szNom
                                    InfoDico.szDescription = sDevioChannelIhm.szDescription
                                    InfoDico.usType = DEVIO_CHANNEL
                                    InfoDico.lNumEq = 0
                                    If (RechercheIndiceDico(InfoDico)) Then
                                        Retour = MajInfoDico(InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                    '=========================================
                                    
                                End If
                                'maj de la bd bin
                                Retour = MajBDBinCanal(InfoDico)
            
                                If (sDevioAdvanceIhm.bSnmp = True) Then
                                    If (lIdChannel > 0) Then
                                        lNumType = lIdChannel
                                    Else
                                    '''''''''''''''''''''''''''''''''''''
                                    'creation d'une nouvelle adresse SNMP
                                    '''''''''''''''''''''''''''''''''''''
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL & " WHERE " _
                                            & COL_MNEMO_CANAL & " = '" & sDevioChannelIhm.szNom & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    End If
                                    
                                    'si chgt de type ou nouveau SNMP
                                    If (bSnmpOri = False) Then
                                    'recup l ID Snmp
                                    lIDSnmp = RecupIDSnmp()
                                    
                                    'affectation de l'adr snmp
                                    szAdrSnmp = CStr(lIDSnmp)
                                    Call MajTableSnmp(lNumType, DEVIO_CHANNEL, szAdrSnmp)
                                End If
                                Else
                                    If (lIdChannel > 0) Then
                                        Call SupprimeAdrSnmp(lIdChannel, DEVIO_CHANNEL)
                                        bSnmpOri = False
                                    End If
                                End If
                                
                                Call IncrementeVersion
                                bFin = True
                                    
                            Else
                                'message d'erreur le champ adresse doit etre renseigne.
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
            'G_TabProjets(G_IndProjetSelect).szNomCanal = CHAINE_VIDE
        End If
    
    Loop Until (bFin = True)
    
fin:
    
    TraiteIhmChannelPerso = bRetour
    
End Function

Public Function TraiteIhmPChannelPerso(lIdPChannel As Long, szFichierClasse As String)
Dim bRetour As Boolean
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioPChannelIhm As S_IHM_PCHANNEL
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim ChCanal As String
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim szArgIChannel As String
Dim iIndex As Integer
Dim iReturn As Integer
Dim InfoDico As INFO_DICO

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    sDevioPChannelIhm.usIDIC = G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    
    
    'renseigne la liste 1 des canaux
    '================================================================
    'rechercher les canaux situés sur la meme carte que l'interf eq select.
    '================================================================
    'IDCarte = 0
    szArgIChannel = CHAINE_VIDE
    'rechercher l'id de la carte et chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFCANAL _
            & " WHERE " & COL_ID_INTERFCANAL & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfCanal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFCANAL)
        If IsNull(VntTempo) Then
            szArgIChannel = CHAINE_VIDE
        Else
            szArgIChannel = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgIChannel
    
    'si canal existant
    If (lIdPChannel > 0) Then
        'recuperer les param canal
        Texte = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_ID_PARAMCANAL & " = " & lIdPChannel
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.szNom = CHAINE_VIDE
            Else
                sDevioPChannelIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_CANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.szDescription = CHAINE_VIDE
            Else
                sDevioPChannelIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bCtsFlowControl = False
            Else
                sDevioPChannelIhm.bCtsFlowControl = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bDsrFlowControl = False
            Else
                sDevioPChannelIhm.bDsrFlowControl = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bDsrSensitivity = False
            Else
                sDevioPChannelIhm.bDsrSensitivity = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bOutXonXoff = False
            Else
                sDevioPChannelIhm.bOutXonXoff = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bInXonXoff = False
            Else
                sDevioPChannelIhm.bInXonXoff = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bErrorChar = False
            Else
                sDevioPChannelIhm.bErrorChar = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.bNull = False
            Else
                sDevioPChannelIhm.bNull = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.TXContinueOnXoff = False
            Else
                sDevioPChannelIhm.TXContinueOnXoff = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usParity = 0
            Else
                sDevioPChannelIhm.usParity = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usStopBit = 0
            Else
                sDevioPChannelIhm.usStopBit = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usData = 0
            Else
                sDevioPChannelIhm.usData = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.ulInactivite = 0
            Else
                sDevioPChannelIhm.ulInactivite = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.ulTimeOut = 0
            Else
                sDevioPChannelIhm.ulTimeOut = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usXonLimit = 0
            Else
                sDevioPChannelIhm.usXonLimit = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usXoffLimit = 0
            Else
                sDevioPChannelIhm.usXoffLimit = CLng(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byRtsControl = 0
            Else
                sDevioPChannelIhm.byRtsControl = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byDtrFlowControl = 0
            Else
                sDevioPChannelIhm.byDtrFlowControl = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byXonChar = 0
            Else
                sDevioPChannelIhm.byXonChar = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byXoffChar = 0
            Else
                sDevioPChannelIhm.byXoffChar = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byErrorChar = 0
            Else
                sDevioPChannelIhm.byErrorChar = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byEofChar = 0
            Else
                sDevioPChannelIhm.byEofChar = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.byEvtChar = 0
            Else
                sDevioPChannelIhm.byEvtChar = CByte(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.usSpeed = 0
            Else
                sDevioPChannelIhm.usSpeed = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL)
            If IsNull(VntTempo) Then
                sDevioPChannelIhm.szParam = ""
            Else
                sDevioPChannelIhm.szParam = CInt(VntTempo)
            End If
        
            InfoDico.szMnemo = sDevioPChannelIhm.szNom
            InfoDico.lNumEq = 0
            Retour = RechercheInfoDico(InfoDico)
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = 0
    End If
    
    sDevioPChannelIhm.usIDParamCanal = lIdPChannel
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        'ecriture base
        IHMWritePChannel sDevioCommonIhm, sDevioPChannelIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        Call c.DevioChannelParamIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadPChannel sDevioCommonIhm, sDevioPChannelIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioPChannelIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioPChannelIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioPChannelIhm.szNom, lIdPChannel, ID_ENTITE_PARAMCANAL)) Then
                           
                            'sauvegarde du nom de l'eq
                            'G_TabProjets(G_IndProjetSelect).szNomcanal = sDevioChannelIhm.szNom
                            
                            'si existant
                            If (lIdPChannel > 0) Then
                                'maj de la table
                                Texte = SELECTFROM & TABLE_CANAL & WHERE & _
                                        COL_ID_PARAMCANAL & " = " & lIdPChannel
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If cpt > 0 Then
                                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL) = sPChannelIHM.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL) = sPChannelIHM.szParam
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL) = sPChannelIHM.usSpeed
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL) = sPChannelIHM.usParity
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL) = sPChannelIHM.usStopBit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL) = sPChannelIHM.usData
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL) = sPChannelIHM.ulInactivite
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL) = sPChannelIHM.ulTimeOut
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL) = sPChannelIHM.byRtsControl
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL) = sPChannelIHM.bCtsFlowControl
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL) = sPChannelIHM.bDsrFlowControl
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL) = sPChannelIHM.byDtrFlowControl
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL) = sPChannelIHM.bDsrSensitivity
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL) = sPChannelIHM.TXContinueOnXoff
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL) = sPChannelIHM.bOutXonXoff
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL) = sPChannelIHM.bInXonXoff
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL) = sPChannelIHM.bErrorChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL) = sPChannelIHM.bNull
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL) = sPChannelIHM.usXonLimit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL) = sPChannelIHM.usXoffLimit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL) = sPChannelIHM.byXonChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL) = sPChannelIHM.byXoffChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL) = sPChannelIHM.byErrorChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL) = sPChannelIHM.byEofChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL) = sPChannelIHM.byEvtChar
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL) = sPChannelIHM.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIC_PARAMCANAL) = sPChannelIHM.usIDIC
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    'maj dico
                                    InfoDico.szDescription = sDevioPChannelIhm.szDescription
                                    InfoDico.szMnemo = sDevioPChannelIhm.szNom
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = 0
                                    InfoDico.lNumTypeInterne = lIdPChannel
                                    Retour = MajInfoDico(InfoDico, False)
                                    
                                    'quitte en modification
                                    bFin = True
                                End If
                                
                            Else
                                'On enregistre le nouveau
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
                                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_PARAMCANAL) = sPChannelIHM.szNom
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAM_PARAMCANAL) = sPChannelIHM.szParam
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_VITESSE_PARAMCANAL) = sPChannelIHM.usSpeed
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARITE_PARAMCANAL) = sPChannelIHM.usParity
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPBIT_PARAMCANAL) = sPChannelIHM.usStopBit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DATA_PARAMCANAL) = sPChannelIHM.usData
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_PARAMCANAL) = sPChannelIHM.ulInactivite
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_PARAMCANAL) = sPChannelIHM.ulTimeOut
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL) = sPChannelIHM.byRtsControl
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL) = sPChannelIHM.bCtsFlowControl
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL) = sPChannelIHM.bDsrFlowControl
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL) = sPChannelIHM.byDtrFlowControl
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DSRSENSITIVITY_PARAMCANAL) = sPChannelIHM.bDsrSensitivity
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL) = sPChannelIHM.TXContinueOnXoff
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OUTXONXOFF_PARAMCANAL) = sPChannelIHM.bOutXonXoff
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_INXONXOFF_PARAMCANAL) = sPChannelIHM.bInXonXoff
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ERRORCHAR_PARAMCANAL) = sPChannelIHM.bErrorChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_NULL_PARAMCANAL) = sPChannelIHM.bNull
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONLIMIT_PARAMCANAL) = sPChannelIHM.usXonLimit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFLIMIT_PARAMCANAL) = sPChannelIHM.usXoffLimit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_XONCHAR_PARAMCANAL) = sPChannelIHM.byXonChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_XOFFCHAR_PARAMCANAL) = sPChannelIHM.byXoffChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALERRORCHAR_PARAMCANAL) = sPChannelIHM.byErrorChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EOFCHAR_PARAMCANAL) = sPChannelIHM.byEofChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVTCHAR_PARAMCANAL) = sPChannelIHM.byEvtChar
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_PARAMCANAL) = sPChannelIHM.szDescription
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIC_PARAMCANAL) = sPChannelIHM.usIDIC
                                
                                'Maj dans la table
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                
                                '=========================================
                                'Maj DICO
                                'recupere le nouveau id
                                Texte = "SELECT " & COL_ID_PARAMCANAL & " FROM " & TABLE_PARAMCANAL & " WHERE " _
                                        & COL_MNEMO_PARAMCANAL & "='" & sDevioPChannelIhm.szNom & "'"
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If (cpt > 0) Then
                                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                                    If IsNull(VntTempo) Then
                                        lNumType = 0
                                    Else
                                        lNumType = CLng(VntTempo)
                                    End If
                                End If
                                
                                InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                InfoDico.lNumBloc = 0
                                InfoDico.lNumTypeInterne = lNumType
                                
                                InfoDico.szMnemo = sDevioPChannelIhm.szNom
                                InfoDico.szDescription = sDevioPChannelIhm.szDescription
                                InfoDico.usType = DEVIO_CHANNEL_PARAMETERS
                                InfoDico.lNumEq = 0
                                If (RechercheIndiceDico(InfoDico)) Then
                                    Retour = MajInfoDico(InfoDico, True)
                                Else
                                    Retour = MajInfoDico(InfoDico, False)
                                End If
                                '=========================================
                                
                            End If
                            'maj de la bd bin
                            Retour = MajBDBinParamCanal(InfoDico)
        
                            Call IncrementeVersion
                            bFin = True
                                    
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
            'G_TabProjets(G_IndProjetSelect).szNomCanal = CHAINE_VIDE
        End If
    
    Loop Until (bFin = True)
    
fin:
    
    TraiteIhmPChannelPerso = bRetour
    
End Function

Public Function TraiteIhmEqPerso(lIDEq As Long, szFichierClasse As String)
Dim bRetour As Boolean
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioEquipmentIhm As S_IHM_EQUIPMENT
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim ChCanal As String
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim iIndex As Integer
Dim iReturn As Integer
Dim szOldMnemo As String
Dim InfoDico As INFO_DICO
Dim bAutoCreateVar As Boolean
Dim bSnmpOri As Boolean

    bRetour = True
    bFin = False
    
    bAutoCreateVar = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    sDevioEquipmentIhm.usIDInterfEquipements = G_TabProjets(G_IndProjetSelect).lIDInterfEq
    
    'renseigne la liste 1 des canaux
    '================================================================
    'rechercher les canaux situés sur la meme carte que l'interf eq select.
    '================================================================
    'IDCarte = 0
    szArgInterfEq = CHAINE_VIDE
    'rechercher l'id de la carte et chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    bSnmpOri = False
    
    'si eq existant
    If (lIDEq > 0) Then
        'recuperer les param de l'eq
        Texte = "SELECT * " & " FROM " & TABLE_EQ _
                & " WHERE " & COL_ID_EQ & " = " & lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.szNom = CHAINE_VIDE
                szOldMnemo = CHAINE_VIDE
            Else
                sDevioEquipmentIhm.szNom = CStr(VntTempo)
                szOldMnemo = sDevioEquipmentIhm.szNom
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.szDescription = CHAINE_VIDE
            Else
                sDevioEquipmentIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioEquipmentIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.szParameter = CHAINE_VIDE
            Else
                sDevioEquipmentIhm.szParameter = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.bConnectPhysique = True
            Else
                sDevioEquipmentIhm.bConnectPhysique = CBool(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.ulTimeOut = 0
            Else
                sDevioEquipmentIhm.ulTimeOut = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.usMaxTentatives = 0
            Else
                sDevioEquipmentIhm.usMaxTentatives = CInt(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.ulTimeOutSession = 0
            Else
                sDevioEquipmentIhm.ulTimeOutSession = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ)
            If IsNull(VntTempo) Then
                sDevioEquipmentIhm.ulInactivite = 0
            Else
                sDevioEquipmentIhm.ulInactivite = CLng(VntTempo)
            End If
            
            For iIndex = 0 To MAX_EQ_CANAUX - 1
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDCanal = 0
                Else
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDCanal = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDParamCanal = 0
                Else
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDParamCanal = CLng(VntTempo)
                End If
                
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex + 1))
                If IsNull(VntTempo) Then
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).szConnection = ""
                Else
                    sDevioEquipmentIhm.sIhmChannelSelect(iIndex).szConnection = CStr(VntTempo)
                End If
            Next iIndex
            InfoDico.szMnemo = sDevioEquipmentIhm.szNom
            InfoDico.lNumEq = lIDEq
            Retour = RechercheInfoDico(InfoDico)
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        sDevioCommonIhm.szAddressEqpt = sDevioEquipmentIhm.szAdresse
        sDevioCommonIhm.szParametersEqpt = sDevioEquipmentIhm.szParameter
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_EQUIPMENT
    End If
    
    sDevioEquipmentIhm.usIDEq = lIDEq
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        bNew = False
        
        'ecriture base
        IHMWriteEquipment sDevioCommonIhm, sDevioEquipmentIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioEquipmentIhm(sDevioCommonIhm, sDevioEquipmentIhm, sDevioAdvanceIhm)
        Call c.DevioEquipmentIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadEquipment sDevioCommonIhm, sDevioEquipmentIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioEquipmentIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioEquipmentIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioEquipmentIhm.szNom, lIDEq, ID_ENTITE_EQ)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioEquipmentIhm.szAdresse <> CHAINE_VIDE) Then
                            
                                'sauvegarde du nom de l'eq
                                G_TabProjets(G_IndProjetSelect).szNomEq = sDevioEquipmentIhm.szNom
                                
                                'si existant
                                If (lIDEq > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                                            & COL_ID_EQ & "= " & lIDEq
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = sDevioEquipmentIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = sDevioEquipmentIhm.szDescription
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = sDevioEquipmentIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = sDevioEquipmentIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ) = sDevioEquipmentIhm.bConnectPhysique
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = sDevioEquipmentIhm.ulInactivite
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = sDevioEquipmentIhm.ulTimeOutSession
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = sDevioEquipmentIhm.ulTimeOut
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = sDevioEquipmentIhm.usMaxTentatives
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = G_TabProjets(G_IndProjetSelect).lIDInterfEq
                                        For iIndex = 0 To MAX_EQ_CANAUX - 1
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDCanal
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDParamCanal
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).szConnection
                                        Next iIndex
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        'si modif du mnemo
                                        If szOldMnemo <> sDevioEquipmentIhm.szNom Then
                                            FichierTmp = App.Path & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_TMP
                                            Call DevIODBVBTRModifTabFicEqDonnees(szOldMnemo, sDevioEquipmentIhm.szNom, FichierTmp)
                                        End If
                                    
                                        'maj dico
                                        InfoDico.szDescription = sDevioEquipmentIhm.szDescription
                                        InfoDico.szMnemo = sDevioEquipmentIhm.szNom
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = 0
                                        InfoDico.lNumTypeInterne = lIDEq
                                        'EQPT: stocke le n° d'eqpt
                                        InfoDico.lNumEq = InfoDico.lNumTypeInterne
                                        
                                        Retour = MajInfoDico(InfoDico, False)
                                    
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_EQ) = sDevioEquipmentIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_EQ) = sDevioEquipmentIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ) = sDevioEquipmentIhm.szAdresse
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ) = sDevioEquipmentIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_EQ) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_EQ) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_EQ) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_EQ) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_EQ) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTPHYSI_EQ) = sDevioEquipmentIhm.bConnectPhysique
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INACTIVITE_EQ) = sDevioEquipmentIhm.ulInactivite
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUTSESSION_EQ) = sDevioEquipmentIhm.ulTimeOutSession
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_TIMEOUT_EQ) = sDevioEquipmentIhm.ulTimeOut
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MAXTENTATIVE_EQ) = sDevioEquipmentIhm.usMaxTentatives
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDINTERFEQ_EQ) = G_TabProjets(G_IndProjetSelect).lIDInterfEq
                                    For iIndex = 0 To MAX_EQ_CANAUX - 1
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDCANAL_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDCanal
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDPARAMCANAL_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).usIDParamCanal
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_CONNECTION_EQ & CStr(iIndex + 1)) = sDevioEquipmentIhm.sIhmChannelSelect(iIndex).szConnection
                                    Next iIndex
                                    
                                    lIDEq = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                    
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    '=========================================
                                    'Maj DICO
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " _
                                            & COL_MNEMO_EQ & "='" & sDevioEquipmentIhm.szNom & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = 0
                                    InfoDico.lNumTypeInterne = lNumType
                                    
                                    InfoDico.szMnemo = sDevioEquipmentIhm.szNom
                                    InfoDico.szDescription = sDevioEquipmentIhm.szDescription
                                    InfoDico.usType = DEVIO_EQUIPMENT
                                    'InfoDico.lNumEq = 0
                                    'EQPT: stocke le n° d'eqpt
                                    InfoDico.lNumEq = InfoDico.lNumTypeInterne
                                    
                                    If (RechercheIndiceDico(InfoDico)) Then
                                        Retour = MajInfoDico(InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                    '=========================================
                                
                                    If (lIDEq <> 0 And sDevioEquipmentIhm.bModel = False) Then
                                        'creation de donnees automatiques
                                        'Call CreateEqptEntityAutoCNXCMD(lIDEq)
                                        'Call CreateEqptEntityAutoCNXIN(lIDEq)
                                        'Call CreateEqptEntityAutoCNXOUT(lIDEq)
                                        'Call CreateEqptEntityAutoCNXSTATE(lIDEq)
                                        'Call CreateEqptEntityAutoCNXChannel(lIDEq)
                                        'Call CreateEqptEntityAutoPolling(lIDEq)
                                        'Call CreateEqptEntityAutoIOCTRLCommand(lIDEq)
                                        'Call CreateEqptEntityAutoIOCTRLState(lIDEq)
                                        'Call CreateEqptEntityAutoEqptBeginDate(lIDEq)
                                        'Call CreateEqptEntityAutoEqptEndDate(lIDEq)
                                        
                                        'pour autoconf, ces entites doivent etre crees apres la mise a jour du fichier bin
                                        bAutoCreateVar = True
                                    End If
                                    
                                    'lIDEq = 0
                                    
                                End If
            
                                'maj bd bin
                                Retour = MajBDBinEq(InfoDico)

                                If bAutoCreateVar = True Then
                                    'creation de donnees automatiques
                                    Call CreateEqptEntityAutoCNXCMD(lIDEq)
                                    Call CreateEqptEntityAutoCNXIN(lIDEq)
                                    Call CreateEqptEntityAutoCNXOUT(lIDEq)
                                    Call CreateEqptEntityAutoCNXSTATE(lIDEq)
                                    Call CreateEqptEntityAutoCNXChannel(lIDEq)
                                    Call CreateEqptEntityAutoPolling(lIDEq)
                                    Call CreateEqptEntityAutoIOCTRLCommand(lIDEq)
                                    Call CreateEqptEntityAutoIOCTRLState(lIDEq)
                                    'Call CreateEqptEntityAutoEqptBeginDate(lIDEq)
                                    'Call CreateEqptEntityAutoEqptEndDate(lIDEq)
                                    
                                    'pour la suite
                                    lIDEq = 0
                                End If
                                
                                If (sDevioAdvanceIhm.bSnmp = True) Then
                                    If (lIDEq > 0) Then
                                        lNumType = lIDEq
                                    Else
                                    '''''''''''''''''''''''''''''''''''''
                                    'creation d'une nouvelle adresse SNMP
                                    '''''''''''''''''''''''''''''''''''''
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ & " WHERE " _
                                            & COL_MNEMO_EQ & "='" & sDevioEquipmentIhm.szNom & "'"
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    End If
                                    
                                    'si chgt de type ou nouveau SNMP
                                    If (bSnmpOri = False) Then
                                    'recup l ID Snmp
                                    lIDSnmp = RecupIDSnmp()
                                    
                                    'affectation de l'adr snmp
                                    szAdrSnmp = CStr(lIDSnmp)
                                    Call MajTableSnmp(lNumType, DEVIO_EQUIPMENT, szAdrSnmp)
                                End If
                                Else
                                    If (lIDEq > 0) Then
                                        Call SupprimeAdrSnmp(lIDEq, DEVIO_EQUIPMENT)
                                        bSnmpOri = False
                                    End If
                                End If
                                
                                'si type model eq
                                If (sDevioEquipmentIhm.bModel) Then
                                    'il faut sauvegarder
                                    ' - le rep de la base modele
                                    G_TabProjets(G_IndProjetSelect).szRepModel = sDevioEquipmentIhm.szModel
                                    ' - le prefixe
                                    G_TabProjets(G_IndProjetSelect).szPrefixe = sDevioEquipmentIhm.szPrefixe
                                    ' - le nom de l'eq
                                    ' sauvegarder precedement
                                    FrmImportModeleActiveX.Show vbModal
                                    
                                    Call CreateEqptEntityAutoCNXCMD(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoCNXIN(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoCNXOUT(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoCNXSTATE(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoCNXChannel(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoPolling(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoIOCTRLCommand(InfoDico.lNumTypeInterne)
                                    Call CreateEqptEntityAutoIOCTRLState(InfoDico.lNumTypeInterne)
                                    'Call CreateEqptEntityAutoEqptBeginDate(InfoDico.lNumTypeInterne)
                                    'Call CreateEqptEntityAutoEqptEndDate(InfoDico.lNumTypeInterne)
                                End If
                                
                                'If (lIDEq = 0) Then
                                '    'creation de donnees automatiques pour 1 nouvel eqpt
                                '    Call CreateEqptEntityAutoCNXCMD(InfoDico.lNumTypeInterne)
                                '    Call CreateEqptEntityAutoCNXIN(InfoDico.lNumTypeInterne)
                                '    Call CreateEqptEntityAutoCNXOUT(InfoDico.lNumTypeInterne)
                                '    Call CreateEqptEntityAutoCNXSTATE(InfoDico.lNumTypeInterne)
                                '    Call CreateEqptEntityAutoCNXChannel(InfoDico.lNumTypeInterne)
                                'End If
                                
                                Call IncrementeVersion
                                bFin = True
                                    
                            Else
                                'message d'erreur le champ adresse doit etre renseigne.
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
            G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
        End If
    
    Loop Until (bFin = True)
    
    'si type model eq
    'If (sDevioEquipmentIhm.bModel) Then
    '    'il faut sauvegarder
    '    ' - le rep de la base modele
    '    G_TabProjets(G_IndProjetSelect).szRepModel = sDevioEquipmentIhm.szModel
    '    ' - le prefixe
    '    G_TabProjets(G_IndProjetSelect).szPrefixe = sDevioEquipmentIhm.szPrefixe
    '    ' - le nom de l'eq
    '    ' sauvegarder precedement
    '    FrmImportModeleActiveX.Show vbModal
    'End If
    
    
fin:
    
    
TraiteIhmEqPerso = bRetour
End Function

Public Function TraiteIhmBlocPerso(lIDBloc As Long, szFichierClasse As String)
Dim bRetour As Boolean
'Dim sDevioCommonIhm As DEVIO_COMMON_IHM
'Dim sDevioAdvanceIhm As DEVIO_ADVANCE_IHM
'Dim sDevioBlocIhm As DEVIO_BLOC_IHM
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioBlocIhm As S_IHM_BLOC
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim iReturn As Integer
Dim InfoDico As INFO_DICO
Dim bSnmpOri As Boolean
Dim usIDBloc As Long

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    
    szArgInterfEq = CHAINE_VIDE
    'rechercher la chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    'rechercher la chaine adr et param utilise par eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szAddressEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szAddressEqpt = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szParametersEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szParametersEqpt = CStr(VntTempo)
        End If
    End If
    
    bSnmpOri = False
    
    'si bloc existant
    If (lIDBloc > 0) Then
        'recuperer les param du bloc
        Texte = "SELECT * " & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_ID_BLOCS & " = " & lIDBloc
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.szNom = CHAINE_VIDE
            Else
                sDevioBlocIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.szDescription = CHAINE_VIDE
            Else
                sDevioBlocIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioBlocIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.szParameter = CHAINE_VIDE
            Else
                sDevioBlocIhm.szParameter = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.ulPeriode = 0
            Else
                sDevioBlocIhm.ulPeriode = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
            If IsNull(VntTempo) Then
                sDevioBlocIhm.usIOType = 0
            Else
                sDevioBlocIhm.usIOType = CInt(VntTempo)
            End If
            
            'rechercher le nb elt du bloc
            NbEltBloc = RechercheNbEltBloc(lIDBloc)
            'si au moins un elt
            If (NbEltBloc > 0) Then
                InfoDico.szMnemo = sDevioBlocIhm.szNom
                InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                Retour = RechercheInfoDico(InfoDico)
            End If
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_BLOC
    End If
    
    sDevioBlocIhm.usIDBloc = lIDBloc
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        sDevioBlocIhm.usIDEq = G_TabProjets(G_IndProjetSelect).lIDEq
        
        'ecriture base
        IHMWriteBloc sDevioCommonIhm, sDevioBlocIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioBlocIhm(sDevioCommonIhm, sDevioBlocIhm, sDevioAdvanceIhm)
        Call c.DevioBlocIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadBloc sDevioCommonIhm, sDevioBlocIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioBlocIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioBlocIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioBlocIhm.szNom, lIDBloc, ID_ENTITE_BLOC)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioBlocIhm.szAdresse <> CHAINE_VIDE) Then
                                'sauvegarde du nom du bloc
                                G_TabProjets(G_IndProjetSelect).szNomBloc = sDevioBlocIhm.szNom
                            
                                'si existant
                                If (lIDBloc > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                                            & COL_ID_BLOCS & "= " & lIDBloc
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS) = sDevioBlocIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS) = sDevioBlocIhm.szDescription
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS) = sDevioBlocIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS) = sDevioBlocIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS) = sDevioBlocIhm.ulPeriode
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS) = sDevioBlocIhm.usIOType
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS) = G_TabProjets(G_IndProjetSelect).lIDEq
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        'maj de la periode pour les donnees appartenant a ce bloc
                                        Texte = "UPDATE " & TABLE_DONNEES & _
                                                " SET " & COL_PERIODE_DONNEES & " = " & sDevioBlocIhm.ulPeriode & _
                                                " WHERE " & COL_IDBLOC_DONNEES & " = " & lIDBloc
                                        G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                        
                                        'maj de la periode pour les fichiers appartenant a ce bloc
                                        Texte = "UPDATE " & TABLE_FICHIERS & _
                                                " SET " & COL_PERIODE_FICHIERS & " = " & sDevioBlocIhm.ulPeriode & _
                                                " WHERE " & COL_IDBLOC_FICHIERS & " = " & lIDBloc
                                        G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                        
                                        'maj de la periode pour les datation appartenant a ce bloc
                                        Texte = "UPDATE " & TABLE_DATATION & _
                                                " SET " & COL_PERIODE_DATATION & " = " & sDevioBlocIhm.ulPeriode & _
                                                " WHERE " & COL_IDBLOC_DATATION & " = " & lIDBloc
                                        G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                        
                                        'maj dico
                                        InfoDico.szDescription = sDevioBlocIhm.szDescription
                                        InfoDico.szMnemo = sDevioBlocIhm.szNom
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = lIDBloc
                                        InfoDico.lNumTypeInterne = lIDBloc
                                        InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                        Retour = MajInfoDico(InfoDico, False)
                                        
                                        'maj de la bd bin
                                        Retour = MajBDBinBlocSingle(lIDBloc)
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS) = sDevioBlocIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS) = sDevioBlocIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS) = sDevioBlocIhm.szAdresse
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS) = sDevioBlocIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS) = sDevioBlocIhm.ulPeriode
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS) = sDevioBlocIhm.usIOType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS) = G_TabProjets(G_IndProjetSelect).lIDEq
                                    
                                    usIDBloc = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    InfoDico.usType = DEVIO_BLOC
                                    InfoDico.szDescription = sDevioBlocIhm.szDescription
                                    InfoDico.szMnemo = sDevioBlocIhm.szNom
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = usIDBloc
                                    InfoDico.lNumTypeInterne = usIDBloc
                                    InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                    If (RechercheIndiceDico(InfoDico)) Then
                                        Retour = MajInfoDico(InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                    
                                    'maj de la bd bin
                                    Retour = MajBDBinBlocSingle(usIDBloc)
                                End If
            
                                If (sDevioAdvanceIhm.bSnmp = True) Then
                                    If (lIDBloc > 0) Then
                                        lNumType = lIDBloc
                                    Else
                                        '''''''''''''''''''''''''''''''''''''
                                        'creation d'une nouvelle adresse SNMP
                                        '''''''''''''''''''''''''''''''''''''
                                        'recupere le nouveau id
                                        Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS & " WHERE " _
                                                & COL_MNEMO_BLOCS & "='" & sDevioBlocIhm.szNom & "'"
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If (cpt > 0) Then
                                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                                            If IsNull(VntTempo) Then
                                                lNumType = 0
                                            Else
                                                lNumType = CLng(VntTempo)
                                            End If
                                        End If
                                    End If
                                    
                                    'si chgt de type ou nouveau SNMP
                                    If (bSnmpOri = False) Then
                                        'recup l ID Snmp
                                        lIDSnmp = RecupIDSnmp()
                                        
                                        'affectation de l'adr snmp
                                        szAdrSnmp = CStr(lIDSnmp)
                                        Call MajTableSnmp(lNumType, DEVIO_BLOC, szAdrSnmp)
                                    End If
                                Else
                                    If (lIDBloc > 0) Then
                                        Call SupprimeAdrSnmp(lIDBloc, DEVIO_BLOC)
                                        bSnmpOri = False
                                    End If
                                End If
                                
                                Call IncrementeVersion
                                bFin = True
                                    
                            Else
                                'message d'erreur le champ adresse doit etre renseigne
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
            G_TabProjets(G_IndProjetSelect).szNomBloc = CHAINE_VIDE
        End If
    
    Loop Until (bFin = True)
    
    
fin:
    
    
TraiteIhmBlocPerso = bRetour
End Function

Public Function TraiteIhmDonneePerso(lIDDonnee As Long, szFichierClasse As String)
Dim bRetour As Boolean
'Dim sDevioCommonIhm As DEVIO_COMMON_IHM
'Dim sDevioAdvanceIhm As DEVIO_ADVANCE_IHM
'Dim sDevioDonneeIhm As DEVIO_DATA_IHM
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioDonneeIhm As S_IHM_DATA
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim szOldMnemo  As String
Dim usFormatDonnees  As Integer
Dim usTypeDonneesTableDico  As Integer
Dim usIDTypeDonneesOri As Integer
Dim bSnmpOri As Boolean
Dim Retour As Integer
Dim szMnemoLongOld As String
Dim NomEq As String
Dim rstTmp2 As Recordset
Dim CptEq2 As Long
Dim szMnemoLong  As String
Dim bConstruit As Boolean
Dim iTypeVar As Integer
Dim szFormuleIn As String
Dim szFormuleOut As String
Dim iReturn As Integer
Dim InfoDico As INFO_DICO
Dim lIDBlocTmp As Long
Dim usIDBloc As Long
Dim lIdBlocOld As Long
Dim iTypeOld As Integer

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    
    szArgInterfEq = CHAINE_VIDE
    'rechercher la chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    'rechercher la chaine adr et param utilise par eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szAddressEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szAddressEqpt = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szParametersEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szParametersEqpt = CStr(VntTempo)
        End If
    End If
    
    bSnmpOri = False
    usFormatDonnees = 0
    
    sDevioDonneeIhm.usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'si donnee existante
    If (lIDDonnee > 0) Then
        'recuperer les param de la donnnee
        Texte = "SELECT * " & " FROM " & TABLE_DONNEES _
                & " WHERE " & COL_ID_DONNEES & " = " & lIDDonnee
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szNom = CHAINE_VIDE
                szOldMnemo = CHAINE_VIDE
            Else
                sDevioDonneeIhm.szNom = CStr(VntTempo)
                szOldMnemo = sDevioDonneeIhm.szNom
            End If
            G_TabProjets(G_IndProjetSelect).szMnemoOld = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & sDevioDonneeIhm.szNom
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szDescription = CHAINE_VIDE
            Else
                sDevioDonneeIhm.szDescription = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.usTypeDonnees = 0
                usFormatDonnees = 0
            Else
                sDevioDonneeIhm.usTypeDonnees = CLng(VntTempo)
                usFormatDonnees = sDevioDonneeIhm.usTypeDonnees
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szEquationInput = CHAINE_VIDE
            Else
                'sDevioDonneeIhm.szEquationInput = CStr(VntTempo)
                sDevioDonneeIhm.szEquationInput = EquationDataTranscription(CStr(VntTempo), sDevioDonneeIhm.usTypeDonnees, False)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szEquationOutput = CHAINE_VIDE
            Else
                'sDevioDonneeIhm.szEquationOutput = CStr(VntTempo)
                sDevioDonneeIhm.szEquationOutput = EquationDataTranscription(CStr(VntTempo), sDevioDonneeIhm.usTypeDonnees, False)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDem = 0
            Else
                sDevioAdvanceIhm.usDem = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDemValInit = 0
            Else
                sDevioAdvanceIhm.usDemValInit = CDbl(VntTempo)
            End If

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioDonneeIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.szParameter = CHAINE_VIDE
            Else
                sDevioDonneeIhm.szParameter = CStr(VntTempo)
            End If

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.ulPeriode = 0
            Else
                sDevioDonneeIhm.ulPeriode = CLng(VntTempo)
            End If

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.usNbElt = 0
            Else
                sDevioDonneeIhm.usNbElt = CInt(VntTempo)
            End If


            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.fDelta = 0
            Else
                sDevioDonneeIhm.fDelta = CDbl(VntTempo)
            End If

            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
            If IsNull(VntTempo) Then
                sDevioDonneeIhm.usIDBloc = 0
            Else
                sDevioDonneeIhm.usIDBloc = CLng(VntTempo)
            End If
            
            'Modif CF 27/11/07
            'If sDevioDonneeIhm.usTypeDonnees <> DEVIO_DATA_STRING Then
                'If sDevioDonneeIhm.usNbElt > 1 Then
                    'usTypeDonneesTableDico = DEVIO_DATA_ARRAY
                'Else
                    'usTypeDonneesTableDico = sDevioDonneeIhm.usTypeDonnees
                'End If
            'Else
                'usTypeDonneesTableDico = sDevioDonneeIhm.usTypeDonnees
            'End If


        End If
        
        InfoDico.szMnemo = sDevioDonneeIhm.szNom
        InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
        Retour = RechercheInfoDico(InfoDico)
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau
        sDevioCommonIhm.bNew = True
        sDevioDonneeIhm.usTypeDonnees = G_TabProjets(G_IndProjetSelect).usTypeIO
        usFormatDonnees = sDevioDonneeIhm.usTypeDonnees
    End If
    
    sDevioDonneeIhm.usIDDonnees = lIDDonnee
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        sDevioDonneeIhm.usIDEq = G_TabProjets(G_IndProjetSelect).lIDEq
        
        'ecriture base
        IHMWriteData sDevioCommonIhm, sDevioDonneeIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioDataIhm(sDevioCommonIhm, sDevioDonneeIhm, sDevioAdvanceIhm)
        Call c.DevioDataIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadData sDevioCommonIhm, sDevioDonneeIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioDonneeIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioDonneeIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioDonneeIhm.szNom, lIDDonnee, ID_ENTITE_DONNEES_ES)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioDonneeIhm.szAdresse <> CHAINE_VIDE) Then
                                
                                'sauvegarde du nom
                                G_TabProjets(G_IndProjetSelect).szMnemoNew = G_TabProjets(G_IndProjetSelect).szNomEq & SEPARATEUR_NOMLONG & sDevioDonneeIhm.szNom
                                
                                szFormuleIn = ""
                                szFormuleOut = ""
                                
                                Retour = 0
                                If (sDevioDonneeIhm.szEquationInput <> CHAINE_VIDE) Then
                                    If Mid(sDevioDonneeIhm.szEquationInput, 1, Len(EXT_PSD)) = EXT_PSD Then
                                        szFormuleIn = sDevioDonneeIhm.szEquationInput
                                    Else
                                        szFormuleIn = EquationDataTranscription(sDevioDonneeIhm.szEquationInput, sDevioDonneeIhm.usTypeDonnees, True)
                                        'verifie la validite de la formule
                                        Call VerifEq(szFormuleIn, Retour, DONNEES)
                                    End If
                                End If
                                
                                If Retour = 0 Then
                                    If (sDevioDonneeIhm.szEquationOutput <> CHAINE_VIDE) Then
                                        If Mid(sDevioDonneeIhm.szEquationInput, 1, Len(EXT_PSD)) = EXT_PSD Then
                                            szFormuleOut = sDevioDonneeIhm.szEquationOutput
                                        Else
                                            szFormuleOut = EquationDataTranscription(sDevioDonneeIhm.szEquationOutput, sDevioDonneeIhm.usTypeDonnees, True)
                                            'verifie la validite de la formule
                                            Call VerifEq(szFormuleOut, Retour, DONNEES)
                                        End If
                                    End If
                                End If
                                
                                If (Retour = 0) Then
                                    'si existant
                                    If (lIDDonnee > 0) Then
                                        'maj de la table
                                        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                                                & COL_ID_DONNEES & "= " & lIDDonnee
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If cpt > 0 Then
                                            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                            G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = sDevioDonneeIhm.szNom
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = sDevioDonneeIhm.szDescription
                                            'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = sDevioDonneeIhm.szEquationInput
                                            'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = sDevioDonneeIhm.szEquationOutput
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = szFormuleIn
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = szFormuleOut
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = sDevioDonneeIhm.szAdresse
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES) = sDevioDonneeIhm.szParameter
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = sDevioAdvanceIhm.bOpc
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = sDevioAdvanceIhm.bDDE
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = sDevioAdvanceIhm.bArchive
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = sDevioAdvanceIhm.bSnmp
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = sDevioAdvanceIhm.usEvt
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = sDevioAdvanceIhm.usDem
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = sDevioAdvanceIhm.usDemValInit
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = sDevioDonneeIhm.usIDBloc
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = sDevioDonneeIhm.usTypeDonnees
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = sDevioDonneeIhm.usNbElt
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = sDevioDonneeIhm.fDelta
                                            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = sDevioDonneeIhm.ulPeriode
                                            G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                            
                                            'Maj des tables liens (trigger, inhibition ..........)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPESOURCE_TRIGGER, COL_IDSOURCE_TRIGGER, TABLE_TRIGGER, usFormatDonnees)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, usFormatDonnees)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, usFormatDonnees)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, usFormatDonnees)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, usFormatDonnees)
                                            Call MajTableLink(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, COL_TYPEDONNEE_LNKHISTO, COL_IDDONNEE_LNKHISTO, TABLE_LNKHISTO, usFormatDonnees)
                                            Call MajTableLinkAlarmSource(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, usFormatDonnees)
                                            Call MajTableLinkAlarmMask(lIDDonnee, sDevioDonneeIhm.usTypeDonnees, usFormatDonnees)
                                            
                                            'Modif CF 27/11/07
                                            If sDevioDonneeIhm.usTypeDonnees <> DEVIO_DATA_STRING Then
                                                If sDevioDonneeIhm.usNbElt > 1 Then
                                                    usTypeDonneesTableDico = DEVIO_DATA_ARRAY
                                                Else
                                                    usTypeDonneesTableDico = sDevioDonneeIhm.usTypeDonnees
                                                End If
                                            Else
                                                usTypeDonneesTableDico = sDevioDonneeIhm.usTypeDonnees
                                            End If

                                            lIdBlocOld = InfoDico.lNumBloc
                                            usIDBloc = sDevioDonneeIhm.usIDBloc
                                            iTypeOld = InfoDico.usType
                                            
                                            'si le type de donnee change
                                            If (InfoDico.usType <> usTypeDonneesTableDico) Then
                                                'on supprime l'enreg de la table dico
                                                'pour cela on affecte le mnemo a chaine_vide
                                                InfoDico.szMnemo = MNEMO_DICO_SUPPRIME
                                                Retour = MajInfoDico(InfoDico, False)
                                                
                                                InfoDico.szDescription = sDevioDonneeIhm.szDescription
                                                InfoDico.szMnemo = sDevioDonneeIhm.szNom
                                                'Modif CF 27/11/07
                                                'InfoDico.usType = sDevioDonneeIhm.usTypeDonnees
                                                InfoDico.usType = usTypeDonneesTableDico
                                                InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                                InfoDico.lNumBloc = sDevioDonneeIhm.usIDBloc
                                                InfoDico.lNumTypeInterne = lIDDonnee
                                                'rechercher un indice dans le fichier dico
                                                'pour creer un nouvel enreg
                                                If (RechercheIndiceDico(InfoDico)) Then
                                                    Retour = MajInfoDico(InfoDico, True)
                                                Else
                                                    Retour = MajInfoDico(InfoDico, False)
                                                End If
                                            Else
                                                'maj de l'enreg existant
                                                InfoDico.szDescription = sDevioDonneeIhm.szDescription
                                                InfoDico.szMnemo = sDevioDonneeIhm.szNom
                                                InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                                InfoDico.lNumBloc = sDevioDonneeIhm.usIDBloc
                                                InfoDico.lNumTypeInterne = lIDDonnee
                                                Retour = MajInfoDico(InfoDico, False)
                                            End If
                                            
                                            'traitement pour blocs
                                            If usIDBloc <> lIdBlocOld Then
                                                'nouveau bloc
                                                If usIDBloc > 0 Then
                                                    Retour = MajBDBinBlocSingle(usIDBloc)
                                                End If
                                                'ancien bloc
                                                If lIdBlocOld > 0 Then
                                                    Retour = MajBDBinBlocSingle(lIdBlocOld)
                                                End If
                                            Else
                                                'pas de changement de bloc mais presence dans 1 bloc et changement de type de donnee
                                                If (usIDBloc > 0 And iTypeOld <> usTypeDonneesTableDico) Then
                                                    Retour = MajBDBinBlocSingle(usIDBloc)
                                                End If
                                            End If
                                            
                                            'Maj du fichier bin des donnees (databool.dvo, databyte.dvo ....)
                                            InfoDico.szMnemo = sDevioDonneeIhm.szNom
                                            Retour = MajBDBinDonnees(InfoDico)
                                            
                                            'quitte en modification
                                            bFin = True
                                        End If
                                        
                                    Else
                                        'On enregistre le nouveau
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DONNEES)
                                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = sDevioDonneeIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = sDevioDonneeIhm.szDescription
                                        'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = sDevioDonneeIhm.szEquationInput
                                        'G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = sDevioDonneeIhm.szEquationOutput
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = szFormuleIn
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = szFormuleOut
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = sDevioDonneeIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES) = sDevioDonneeIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = sDevioAdvanceIhm.usDem
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = sDevioAdvanceIhm.usDemValInit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = sDevioDonneeIhm.usIDBloc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = sDevioDonneeIhm.usTypeDonnees
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = sDevioDonneeIhm.usNbElt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = sDevioDonneeIhm.fDelta
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = sDevioDonneeIhm.ulPeriode
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES) = G_TabProjets(G_IndProjetSelect).usTypeIO
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES) = G_TabProjets(G_IndProjetSelect).lIDEq
                                        
                                        'Maj dans la table
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        '=========================================
                                        'Maj DICO
                                        'rechercher un indice dans le fichier dico
                                    
                                        'recupere le nouveau id
                                        Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                                                & COL_MNEMO_DONNEES & "='" & sDevioDonneeIhm.szNom & "'" _
                                                & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If (cpt > 0) Then
                                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                                            If IsNull(VntTempo) Then
                                                lNumType = 0
                                            Else
                                                lNumType = CLng(VntTempo)
                                            End If
                                        End If
                                        
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = sDevioDonneeIhm.usIDBloc
                                        InfoDico.lNumTypeInterne = lNumType
                                        
                                        InfoDico.szMnemo = sDevioDonneeIhm.szNom
                                        InfoDico.szDescription = sDevioDonneeIhm.szDescription
                                        'Modif CF 27/11/07
                                        'InfoDico.usType = sDevioDonneeIhm.usTypeDonnees
                                        If sDevioDonneeIhm.usTypeDonnees <> DEVIO_DATA_STRING Then
                                            If sDevioDonneeIhm.usNbElt > 1 Then
                                                InfoDico.usType = DEVIO_DATA_ARRAY
                                            Else
                                                InfoDico.usType = sDevioDonneeIhm.usTypeDonnees
                                            End If
                                        Else
                                            InfoDico.usType = sDevioDonneeIhm.usTypeDonnees
                                        End If
                                        
                                        InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                        If (RechercheIndiceDico(InfoDico)) Then
                                            Retour = MajInfoDico(InfoDico, True)
                                        Else
                                            Retour = MajInfoDico(InfoDico, False)
                                        End If
                                        
                                        'si entite appartient a un bloc
                                        If (sDevioDonneeIhm.usIDBloc > 0) Then
                                            usIDBloc = sDevioDonneeIhm.usIDBloc
                                            Retour = MajBDBinBlocSingle(usIDBloc)
                                        End If
                                        
                                        Retour = MajBDBinDonnees(InfoDico)
                                        
                                    End If
                
                                    If (G_bAppelFrmListeEntite = False) Then
                                        'mise a jour de la liste view
                                        G_TabProjets(G_IndProjetSelect).frmD.MajListeDonnees
                                    End If
                                    'Unload Me
                                    'si type snmp
                                    If (sDevioAdvanceIhm.bSnmp = True) Then
                                        If (lIDDonnee > 0) Then
                                            lNumType = lIDDonnee
                                            'si type de donnees different
                                            If (usFormatDonnees <> sDevioDonneeIhm.usTypeDonnees) Then
                                                usIDTypeDonneesOri = usFormatDonnees
                                                Call SupprimeAdrSnmp(lNumType, usIDTypeDonneesOri)
                                            End If
                                        Else
                                            'recupere le nouveau id
                                            Texte = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                                                    & COL_MNEMO_DONNEES & "='" & sDevioDonneeIhm.szNom & "'" _
                                                    & " AND " & COL_IDEQ_DONNEES & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                            If (cpt > 0) Then
                                                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                                                If IsNull(VntTempo) Then
                                                    lNumType = 0
                                                Else
                                                    lNumType = CLng(VntTempo)
                                                End If
                                            End If
                                        End If
                                        'si chgt de type ou nouveau SNMP
                                        If (usFormatDonnees <> sDevioDonneeIhm.usTypeDonnees) Or (bSnmpOri = False) Then
                                            ''''''''''''''''''''''''''''''''''''
                                            'creation d'un nouvelle adresse SNMP
                                            ''''''''''''''''''''''''''''''''''''
                                            'recup l ID Snmp
                                            lIDSnmp = RecupIDSnmp()
                                            
                                            'affectation de l'adr snmp
                                            szAdrSnmp = CStr(lIDSnmp)
                                            Call MajTableSnmp(lNumType, sDevioDonneeIhm.usTypeDonnees, szAdrSnmp)
                                        End If
                                    Else
                                        If (lIDDonnee > 0) Then
                                            Call SupprimeAdrSnmp(lIDDonnee, sDevioDonneeIhm.usTypeDonnees)
                                            bSnmpOri = False
                                        End If
                                        
                                    End If
                                    
                                    Call IncrementeVersion
                                    
                                    'G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
                                End If
                            Else
                                'message d'erreur le champ adresse doit etre renseigne
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
        End If
    
    Loop Until (bFin = True)
    G_TabProjets(G_IndProjetSelect).lIDDonnees = 0
    
fin:
    
    
TraiteIhmDonneePerso = bRetour
End Function

Public Function TraiteIhmFichierPerso(lIDFichier As Long, szFichierClasse As String)
Dim bRetour As Boolean
'Dim sDevioCommonIhm As DEVIO_COMMON_IHM
'Dim sDevioAdvanceIhm As DEVIO_ADVANCE_IHM
'Dim sDevioFichierIhm As DEVIO_FILE_IHM
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioFichierIhm As S_IHM_FILE
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim usFormatDonnees  As Integer
Dim usIDTypeDonneesOri As Integer
Dim bSnmpOri As Boolean
Dim iReturn As Integer
Dim InfoDico As INFO_DICO
Dim usIDBloc As Long
Dim lIdBlocOld As Long

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    
    szArgInterfEq = CHAINE_VIDE
    'rechercher la chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    'rechercher la chaine adr et param utilise par eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szAddressEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szAddressEqpt = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szParametersEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szParametersEqpt = CStr(VntTempo)
        End If
    End If
    
    bSnmpOri = False
    usFormatDonnees = 0
    
    sDevioFichierIhm.usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'si eq existant
    If (lIDFichier > 0) Then
        'recuperer les param de la donnnee
        Texte = "SELECT * " & " FROM " & TABLE_FICHIERS _
                & " WHERE " & COL_ID_FICHIERS & " = " & lIDFichier
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szNom = CHAINE_VIDE
            Else
                sDevioFichierIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szDescription = CHAINE_VIDE
            Else
                sDevioFichierIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDem = 0
            Else
                sDevioAdvanceIhm.usDem = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDemValInit = 0
            Else
                sDevioAdvanceIhm.usDemValInit = CDbl(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioFichierIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szParameter = CHAINE_VIDE
            Else
                sDevioFichierIhm.szParameter = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.ulPeriode = 0
            Else
                sDevioFichierIhm.ulPeriode = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.usIDBloc = 0
            Else
                sDevioFichierIhm.usIDBloc = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.usIOType = 0
            Else
                sDevioFichierIhm.usIOType = CInt(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szDirSource = CHAINE_VIDE
            Else
                sDevioFichierIhm.szDirSource = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS)
            If IsNull(VntTempo) Then
                sDevioFichierIhm.szDirDesti = CHAINE_VIDE
            Else
                sDevioFichierIhm.szDirDesti = CStr(VntTempo)
            End If
            
            InfoDico.szMnemo = sDevioFichierIhm.szNom
            InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
            Retour = RechercheInfoDico(InfoDico)
            
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_DATA_FILE
    End If
    
    sDevioFichierIhm.usIDFichiers = lIDFichier
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        sDevioFichierIhm.usIDEq = G_TabProjets(G_IndProjetSelect).lIDEq
        
        'ecriture base
        IHMWriteFile sDevioCommonIhm, sDevioFichierIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioFileIhm(sDevioCommonIhm, sDevioFichierIhm, sDevioAdvanceIhm)
        Call c.DevioFileIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadFile sDevioCommonIhm, sDevioFichierIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioFichierIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioFichierIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioFichierIhm.szNom, lIDFichier, ID_ENTITE_FICHIERS)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioFichierIhm.szAdresse <> CHAINE_VIDE) Then
                            
                                'si existant
                                If (lIDFichier > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                                            & COL_ID_FICHIERS & "= " & lIDFichier
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS) = sDevioFichierIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS) = sDevioFichierIhm.szDescription
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS) = sDevioFichierIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS) = sDevioFichierIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_FICHIERS) = sDevioAdvanceIhm.usDem
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_FICHIERS) = sDevioAdvanceIhm.usDemValInit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS) = sDevioFichierIhm.usIDBloc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS) = sDevioFichierIhm.szDirSource
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS) = sDevioFichierIhm.szDirDesti
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS) = sDevioFichierIhm.usIOType
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS) = sDevioFichierIhm.usPriorite
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        lIdBlocOld = InfoDico.lNumBloc
                                        usIDBloc = sDevioFichierIhm.usIDBloc
                                        
                                        'maj dico
                                        InfoDico.szDescription = sDevioFichierIhm.szDescription
                                        InfoDico.szMnemo = sDevioFichierIhm.szNom
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = sDevioFichierIhm.usIDBloc
                                        InfoDico.lNumTypeInterne = lIDFichier
                                        Retour = MajInfoDico(InfoDico, False)
                                        
                                        'quitte en modification
                                        bFin = True
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_FICHIERS)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS) = sDevioFichierIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS) = sDevioFichierIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS) = sDevioFichierIhm.szAdresse
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS) = sDevioFichierIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_FICHIERS) = sDevioAdvanceIhm.usDem
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_FICHIERS) = sDevioAdvanceIhm.usDemValInit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS) = sDevioFichierIhm.usIDBloc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS) = sDevioFichierIhm.szDirSource
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS) = sDevioFichierIhm.szDirDesti
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS) = sDevioFichierIhm.usIOType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS) = sDevioFichierIhm.usPriorite
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS) = G_TabProjets(G_IndProjetSelect).lIDEq
                                    
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                    '=========================================
                                    'Maj DICO
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS & " WHERE " _
                                            & COL_MNEMO_FICHIERS & "='" & sDevioFichierIhm.szNom & "'" _
                                            & " AND " & COL_IDEQ_FICHIERS & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    lIdBlocOld = 0
                                    usIDBloc = sDevioFichierIhm.usIDBloc
                                    
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = sDevioFichierIhm.usIDBloc
                                    InfoDico.lNumTypeInterne = lNumType
                                    
                                    InfoDico.szMnemo = sDevioFichierIhm.szNom
                                    InfoDico.szDescription = sDevioFichierIhm.szDescription
                                    InfoDico.usType = DEVIO_DATA_FILE
                                    InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                    If (RechercheIndiceDico(InfoDico)) Then
                                        Retour = MajInfoDico(InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                End If
            
                                'traitement pour blocs
                                If usIDBloc <> lIdBlocOld Then
                                    'nouveau bloc
                                    If usIDBloc > 0 Then
                                        Retour = MajBDBinBlocSingle(usIDBloc)
                                    End If
                                    'ancien bloc
                                    If lIdBlocOld > 0 Then
                                        Retour = MajBDBinBlocSingle(lIdBlocOld)
                                    End If
                                End If
                                
                                'maj bd bin
                                Retour = MajBDBinFichier(InfoDico)
            
                                'mise a jour de la liste view
                                G_TabProjets(G_IndProjetSelect).frmD.MajListeFichier
                                
                                'Unload Me
                                'si type snmp
                                If (sDevioAdvanceIhm.bSnmp = True) Then
                                    If (lIDFichier > 0) Then
                                        lNumType = lIDFichier
                                    Else
                                        'recupere le nouveau id
                                        Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS & " WHERE " _
                                                & COL_MNEMO_FICHIERS & "='" & sDevioFichierIhm.szNom & "'" _
                                                & " AND " & COL_IDEQ_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If (cpt > 0) Then
                                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                                            If IsNull(VntTempo) Then
                                                lNumType = 0
                                            Else
                                                lNumType = CLng(VntTempo)
                                            End If
                                        End If
                                    End If
                                    'si chgt de type ou nouveau SNMP
                                    If (bSnmpOri = False) Then
                                        ''''''''''''''''''''''''''''''''''''
                                        'creation d'un nouvelle adresse SNMP
                                        ''''''''''''''''''''''''''''''''''''
                                        'recup l ID Snmp
                                        lIDSnmp = RecupIDSnmp()
                                        
                                        'affectation de l'adr snmp
                                        szAdrSnmp = CStr(lIDSnmp)
                                        Call MajTableSnmp(lNumType, DEVIO_DATA_FILE, szAdrSnmp)
                                    End If
                                Else
                                    If (lIDFichier > 0) Then
                                        Call SupprimeAdrSnmp(lIDFichier, DEVIO_DATA_FILE)
                                        bSnmpOri = False
                                    End If
                                    
                                End If
                                
                                Call IncrementeVersion
                                
                                'G_TabProjets(G_IndProjetSelect).lIDFichiers = 0
                                    
                            Else
                                'message d'erreur le champ adresse doit etre renseigne
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
        End If
    
    Loop Until (bFin = True)
    
fin:
    
    
TraiteIhmFichierPerso = bRetour
End Function


Public Function TraiteIhmDatationPerso(lIDDatation As Long, szFichierClasse As String)
Dim bRetour As Boolean
'Dim sDevioCommonIhm As DEVIO_COMMON_IHM
'Dim sDevioAdvanceIhm As DEVIO_ADVANCE_IHM
'Dim sDevioDatationIhm As DEVIO_DATE_IHM
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioDatationIhm As S_IHM_DATE
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim usFormatDonnees  As Integer
Dim usIDTypeDonneesOri As Integer
Dim bSnmpOri As Boolean
Dim iReturn As Integer
Dim InfoDico As INFO_DICO
Dim usIDBloc As Long
Dim lIdBlocOld As Long

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    
    szArgInterfEq = CHAINE_VIDE
    'rechercher la chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    'rechercher la chaine adr et param utilise par eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szAddressEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szAddressEqpt = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szParametersEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szParametersEqpt = CStr(VntTempo)
        End If
    End If
    
    bSnmpOri = False
    usFormatDonnees = 0
    
    sDevioDatationIhm.usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'si existant
    If (lIDDatation > 0) Then
        'recuperer les param de la donnnee
        Texte = "SELECT * " & " FROM " & TABLE_DATATION _
                & " WHERE " & COL_ID_DATATION & " = " & lIDDatation
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szNom = CHAINE_VIDE
            Else
                sDevioDatationIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szDescription = CHAINE_VIDE
            Else
                sDevioDatationIhm.szDescription = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDem = 0
            Else
                sDevioAdvanceIhm.usDem = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDemValInit = 0
            Else
                sDevioAdvanceIhm.usDemValInit = CDbl(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseJour = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseJour = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseMois = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseMois = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseAnnee = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseAnnee = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseHeure = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseHeure = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseMinute = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseMinute = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseSeconde = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseSeconde = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseNumJour = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseNumJour = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szAdresseNumSemaine = CHAINE_VIDE
            Else
                sDevioDatationIhm.szAdresseNumSemaine = CStr(VntTempo)
            End If
            
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.szParameter = CHAINE_VIDE
            Else
                sDevioDatationIhm.szParameter = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.ulPeriode = 0
            Else
                sDevioDatationIhm.ulPeriode = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.usIDBloc = 0
            Else
                sDevioDatationIhm.usIDBloc = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION)
            If IsNull(VntTempo) Then
                sDevioDatationIhm.usIOType = 0
            Else
                sDevioDatationIhm.usIOType = CInt(VntTempo)
            End If
            
            InfoDico.szMnemo = sDevioDatationIhm.szNom
            InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
            Retour = RechercheInfoDico(InfoDico)
            
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_DATA_DAY_TIME
    End If
    
    sDevioDatationIhm.usIDDatation = lIDDatation
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        sDevioDatationIhm.usIDEq = G_TabProjets(G_IndProjetSelect).lIDEq
        
        'ecriture base
        IHMWriteDate sDevioCommonIhm, sDevioDatationIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioDateIhm(sDevioCommonIhm, sDevioDatationIhm, sDevioAdvanceIhm)
        Call c.DevioDateIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadDate sDevioCommonIhm, sDevioDatationIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioDatationIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioDatationIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioDatationIhm.szNom, lIDDatation, ID_ENTITE_DATATION)) Then
                           
                            'si existant
                            If (lIDDatation > 0) Then
                                'maj de la table
                                Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                                        & COL_ID_DATATION & "= " & lIDDatation
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If cpt > 0 Then
                                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                    
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION) = sDevioDatationIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION) = sDevioDatationIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION) = sDevioDatationIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION) = sDevioAdvanceIhm.usDem
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION) = sDevioAdvanceIhm.usDemValInit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = sDevioDatationIhm.usIDBloc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION) = sDevioDatationIhm.usIOType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION) = sDevioDatationIhm.ulPeriode
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION) = sDevioDatationIhm.szAdresseJour
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION) = sDevioDatationIhm.szAdresseMois
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION) = sDevioDatationIhm.szAdresseAnnee
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION) = sDevioDatationIhm.szAdresseHeure
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION) = sDevioDatationIhm.szAdresseMinute
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION) = sDevioDatationIhm.szAdresseSeconde
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION) = sDevioDatationIhm.szAdresseNumJour
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION) = sDevioDatationIhm.szAdresseNumSemaine
                                    
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    lIdBlocOld = InfoDico.lNumBloc
                                    usIDBloc = sDevioDatationIhm.usIDBloc
                                    
                                    'maj dico
                                    InfoDico.szDescription = sDevioDatationIhm.szDescription
                                    InfoDico.szMnemo = sDevioDatationIhm.szNom
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = sDevioDatationIhm.usIDBloc
                                    InfoDico.lNumTypeInterne = lIDDatation
                                    Retour = MajInfoDico(InfoDico, False)
                                    
                                    'quitte en modification
                                    bFin = True
                                End If
                                
                            Else
                                'On enregistre le nouveau
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DATATION)
                                G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION) = sDevioDatationIhm.szNom
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION) = sDevioDatationIhm.szDescription
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION) = sDevioDatationIhm.szParameter
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION) = sDevioAdvanceIhm.bOpc
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION) = sDevioAdvanceIhm.bDDE
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION) = sDevioAdvanceIhm.bArchive
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION) = sDevioAdvanceIhm.bSnmp
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = sDevioAdvanceIhm.usEvt
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DATATION) = sDevioAdvanceIhm.usDem
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DATATION) = sDevioAdvanceIhm.usDemValInit
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = sDevioDatationIhm.usIDBloc
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION) = sDevioDatationIhm.usIOType
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION) = sDevioDatationIhm.ulPeriode
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION) = sDevioDatationIhm.szAdresseJour
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION) = sDevioDatationIhm.szAdresseMois
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION) = sDevioDatationIhm.szAdresseAnnee
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION) = sDevioDatationIhm.szAdresseHeure
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION) = sDevioDatationIhm.szAdresseMinute
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION) = sDevioDatationIhm.szAdresseSeconde
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION) = sDevioDatationIhm.szAdresseNumJour
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION) = sDevioDatationIhm.szAdresseNumSemaine
                                G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DATATION) = G_TabProjets(G_IndProjetSelect).lIDEq
                                
                                'Maj dans la table
                                G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                
                                '=========================================
                                'Maj DICO
                                'recupere le nouveau id
                                Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION & " WHERE " _
                                        & COL_MNEMO_DATATION & "='" & sDevioDatationIhm.szNom & "'" _
                                        & " AND " & COL_IDEQ_DATATION & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                If (cpt > 0) Then
                                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                                    If IsNull(VntTempo) Then
                                        lNumType = 0
                                    Else
                                        lNumType = CLng(VntTempo)
                                    End If
                                End If
                                
                                lIdBlocOld = 0
                                usIDBloc = sDevioDatationIhm.usIDBloc
                                
                                InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                InfoDico.lNumBloc = sDevioDatationIhm.usIDBloc
                                InfoDico.lNumTypeInterne = lNumType
                                
                                InfoDico.szMnemo = sDevioDatationIhm.szNom
                                InfoDico.szDescription = sDevioDatationIhm.szDescription
                                InfoDico.usType = DEVIO_DATA_DAY_TIME
                                InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                If (RechercheIndiceDico(InfoDico)) Then
                                    Retour = MajInfoDico(InfoDico, True)
                                Else
                                    Retour = MajInfoDico(InfoDico, False)
                                End If
                            End If
                            
                            'traitement pour blocs
                            If usIDBloc <> lIdBlocOld Then
                                'nouveau bloc
                                If usIDBloc > 0 Then
                                    Retour = MajBDBinBlocSingle(usIDBloc)
                                End If
                                'ancien bloc
                                If lIdBlocOld > 0 Then
                                    Retour = MajBDBinBlocSingle(lIdBlocOld)
                                End If
                            End If
                            
                            'maj bd bin
                            Retour = MajBDBinDatation(InfoDico)
        
                            'mise a jour de la liste view
                            G_TabProjets(G_IndProjetSelect).frmD.MajListeDatation
                            
                            'Unload Me
                            'si type snmp
                            If (sDevioAdvanceIhm.bSnmp = True) Then
                                If (lIDDatation > 0) Then
                                    lNumType = lIDDatation
                                Else
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION & " WHERE " _
                                            & COL_MNEMO_DATATION & "='" & sDevioDatationIhm.szNom & "'" _
                                            & " AND " & COL_IDEQ_DATATION & " =" & G_TabProjets(G_IndProjetSelect).lIDEq
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                End If
                                'si chgt de type ou nouveau SNMP
                                If (bSnmpOri = False) Then
                                    ''''''''''''''''''''''''''''''''''''
                                    'creation d'un nouvelle adresse SNMP
                                    ''''''''''''''''''''''''''''''''''''
                                    'recup l ID Snmp
                                    lIDSnmp = RecupIDSnmp()
                                    
                                    'affectation de l'adr snmp
                                    szAdrSnmp = CStr(lIDSnmp)
                                    Call MajTableSnmp(lNumType, DEVIO_DATA_DAY_TIME, szAdrSnmp)
                                End If
                            Else
                                If (lIDDatation > 0) Then
                                    Call SupprimeAdrSnmp(lIDDatation, DEVIO_DATA_DAY_TIME)
                                    bSnmpOri = False
                                End If
                                
                            End If
                            
                            Call IncrementeVersion
                            
                                    
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
        End If
    
    Loop Until (bFin = True)
    
fin:
    
    
TraiteIhmDatationPerso = bRetour
End Function

Public Function TraiteIhmHistoPerso(lIDHisto As Long, szFichierClasse As String)
Dim bRetour As Boolean
'Dim sDevioCommonIhm As DEVIO_COMMON_IHM
'Dim sDevioAdvanceIhm As DEVIO_ADVANCE_IHM
'Dim sDevioHistoIhm As DEVIO_HISTORY_IHM
Dim sDevioCommonIhm As S_IHM_COMMON
Dim sDevioAdvanceIhm As S_IHM_ADVANCE
Dim sDevioHistoIhm As S_IHM_HISTORY
Dim c As Object
Dim Texte As String
Dim VntTempo As Variant
Dim bFin As Boolean
Dim lNumType As Long
Dim szAdrSnmp As String
Dim usFormatDonnees  As Integer
Dim usIDTypeDonneesOri As Integer
Dim bSnmpOri As Boolean
Dim lIndex As Long
Dim rstTmp As Recordset
Dim iReturn As Integer
Dim InfoDico As INFO_DICO

    bRetour = True
    bFin = False
    
    'init
    sDevioCommonIhm.bCancel = False
    'doc et interv possible
    sDevioCommonIhm.bDocumentation = True
    sDevioCommonIhm.bIntervention = True
    
    szArgInterfEq = CHAINE_VIDE
    'rechercher la chaine arg utilise pour cette interf eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & G_TabProjets(G_IndProjetSelect).lIDInterfEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_INTERFEQ)
        If IsNull(VntTempo) Then
            szArgInterfEq = CHAINE_VIDE
        Else
            szArgInterfEq = CStr(VntTempo)
        End If
    End If
    sDevioCommonIhm.szArgumentsIE = szArgInterfEq
    
    'rechercher la chaine adr et param utilise par eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & G_TabProjets(G_IndProjetSelect).lIDEq
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szAddressEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szAddressEqpt = CStr(VntTempo)
        End If
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_EQ)
        If IsNull(VntTempo) Then
            sDevioCommonIhm.szParametersEqpt = CHAINE_VIDE
        Else
            sDevioCommonIhm.szParametersEqpt = CStr(VntTempo)
        End If
    End If
    
    bSnmpOri = False
    usFormatDonnees = 0
    
    sDevioHistoIhm.usIOType = G_TabProjets(G_IndProjetSelect).usTypeIO
    
    'si eq existant
    If (lIDHisto > 0) Then
        'recuperer les param de la donnnee
        Texte = "SELECT * " & " FROM " & TABLE_HISTO _
                & " WHERE " & COL_ID_HISTO & " = " & lIDHisto
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.szNom = CHAINE_VIDE
            Else
                sDevioHistoIhm.szNom = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.szDescription = CHAINE_VIDE
            Else
                sDevioHistoIhm.szDescription = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.szDirFichier = CHAINE_VIDE
            Else
                sDevioHistoIhm.szDirFichier = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bOpc = False
            Else
                sDevioAdvanceIhm.bOpc = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bDDE = False
            Else
                sDevioAdvanceIhm.bDDE = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bArchive = False
            Else
                sDevioAdvanceIhm.bArchive = CBool(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.bSnmp = False
                bSnmpOri = False
            Else
                sDevioAdvanceIhm.bSnmp = CBool(VntTempo)
                bSnmpOri = sDevioAdvanceIhm.bSnmp
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usEvt = 0
            Else
                sDevioAdvanceIhm.usEvt = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDem = 0
            Else
                sDevioAdvanceIhm.usDem = CInt(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO)
            If IsNull(VntTempo) Then
                sDevioAdvanceIhm.usDemValInit = 0
            Else
                sDevioAdvanceIhm.usDemValInit = CDbl(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.szAdresse = CHAINE_VIDE
            Else
                sDevioHistoIhm.szAdresse = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.szParameter = CHAINE_VIDE
            Else
                sDevioHistoIhm.szParameter = CStr(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.ulPeriode = 0
            Else
                sDevioHistoIhm.ulPeriode = CLng(VntTempo)
            End If
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_HISTO)
            If IsNull(VntTempo) Then
                sDevioHistoIhm.usIOType = 0
            Else
                sDevioHistoIhm.usIOType = CInt(VntTempo)
            End If
            
            InfoDico.szMnemo = sDevioHistoIhm.szNom
            InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
            Retour = RechercheInfoDico(InfoDico)
        End If
        
        sDevioCommonIhm.bNew = False
        
        'si exploitation ou modification non autorisee
        If G_usFctDevioStudio = FCT_EXPLOITATION Then
            sDevioCommonIhm.bCancel = True
        End If
        
    Else
        'nouveau eq
        sDevioCommonIhm.bNew = True
        sDevioAdvanceIhm.usEvt = DEVIO_DATA_HISTORICAL
    End If
    
    sDevioHistoIhm.usIDHisto = lIDHisto
    
    'recherche l'objet cree
    iReturn = GetObjectIndex(szFichierClasse)
    szFichierClasse = szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
    'si pas trouve
    If iReturn = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter Then
        On Error GoTo fin
        Set c = CreateObject(szFichierClasse)
        On Error GoTo 0
    Else
        Set c = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iReturn).oActiveX
    End If
    
    
    Do
        'execution de l'IHM eq Perso
        
        sDevioHistoIhm.usIDEq = G_TabProjets(G_IndProjetSelect).lIDEq
        sDevioHistoIhm.usIDHisto = lIDHisto
        
        'ecriture base
        IHMWriteHistory sDevioCommonIhm, sDevioHistoIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet
        
        On Error GoTo fin
        'Call c.DevioHistoryIhm(sDevioCommonIhm, sDevioHistoIhm, sDevioAdvanceIhm)
        Call c.DevioHistoryIhm(G_TabProjets(G_IndProjetSelect).DbProjet, sDevioCommonIhm.bCancel)
        On Error GoTo 0
        
        'si l'utilisateur a valider
        If (sDevioCommonIhm.bCancel = False) Then
            'lecture base
            IHMReadHistory sDevioCommonIhm, sDevioHistoIhm, sDevioAdvanceIhm, G_TabProjets(G_IndProjetSelect).DbProjet, False
            
            'verifier si le champ mnemo est renseigné
            If (sDevioHistoIhm.szNom <> CHAINE_VIDE) Then
                chTmp = sDevioHistoIhm.szNom
                lng = Len(chTmp)
                'verifier lng du mnemo
                If (lng <= MAX_CAR_MNEMO) Then
                    'verifier si le champ mnemo ne comporte pas de carac interdit
                    If (VerifCaracMnemo(chTmp, lng)) Then
                        ' verifier que le mnemo est unique
                        If (VerifMnemoUniqueBD(sDevioHistoIhm.szNom, lIDHisto, ID_ENTITE_HISTO)) Then
                           
                            'verifie que l'adresse est renseignee
                            If (sDevioHistoIhm.szAdresse <> CHAINE_VIDE) Then
                                'sauvegarde du nom
                                G_TabProjets(G_IndProjetSelect).szNomHisto = sDevioHistoIhm.szNom
                            
                                'si existant
                                If (lIDHisto > 0) Then
                                    'maj de la table
                                    Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                                            & COL_ID_HISTO & "= " & lIDHisto
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If cpt > 0 Then
                                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO) = sDevioHistoIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO) = sDevioHistoIhm.szDescription
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO) = sDevioHistoIhm.szAdresse
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO) = sDevioHistoIhm.szParameter
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO) = sDevioAdvanceIhm.bOpc
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO) = sDevioAdvanceIhm.bDDE
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO) = sDevioAdvanceIhm.bArchive
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO) = sDevioAdvanceIhm.bSnmp
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = sDevioAdvanceIhm.usEvt
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO) = sDevioAdvanceIhm.usDem
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO) = sDevioAdvanceIhm.usDemValInit
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO) = sDevioHistoIhm.szDirFichier
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_HISTO) = sDevioHistoIhm.usIOType
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO) = sDevioHistoIhm.ulPeriode
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                                    
                                        'maj dico
                                        InfoDico.szDescription = sDevioHistoIhm.szDescription
                                        InfoDico.szMnemo = sDevioHistoIhm.szNom
                                        InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                        InfoDico.lNumBloc = 0
                                        InfoDico.lNumTypeInterne = lIDHisto
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                    
                                Else
                                    'On enregistre le nouveau
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_HISTO)
                                    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO) = sDevioHistoIhm.szNom
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO) = sDevioHistoIhm.szDescription
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO) = sDevioHistoIhm.szAdresse
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO) = sDevioHistoIhm.szParameter
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO) = sDevioAdvanceIhm.bOpc
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO) = sDevioAdvanceIhm.bDDE
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO) = sDevioAdvanceIhm.bArchive
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO) = sDevioAdvanceIhm.bSnmp
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = sDevioAdvanceIhm.usEvt
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_HISTO) = sDevioAdvanceIhm.usDem
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_HISTO) = sDevioAdvanceIhm.usDemValInit
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO) = sDevioHistoIhm.szDirFichier
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_HISTO) = sDevioHistoIhm.usIOType
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO) = sDevioHistoIhm.ulPeriode
                                    G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO) = G_TabProjets(G_IndProjetSelect).lIDEq
                                    
                                    'recup de l'ID cree
                                    lIDHisto = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                                    
                                    'Maj dans la table
                                    G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                    
                                    '=========================================
                                    'Maj DICO
                                    'recupere le nouveau id
                                    Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                                            & COL_MNEMO_HISTO & "='" & sDevioHistoIhm.szNom & "'" _
                                            & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                    If (cpt > 0) Then
                                        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                                        If IsNull(VntTempo) Then
                                            lNumType = 0
                                        Else
                                            lNumType = CLng(VntTempo)
                                        End If
                                    End If
                                    
                                    InfoDico.bSnmp = sDevioAdvanceIhm.bSnmp
                                    InfoDico.lNumBloc = 0
                                    InfoDico.lNumTypeInterne = lNumType
                                    
                                    InfoDico.szMnemo = sDevioHistoIhm.szNom
                                    InfoDico.szDescription = sDevioHistoIhm.szDescription
                                    InfoDico.usType = DEVIO_DATA_HISTORICAL
                                    InfoDico.lNumEq = G_TabProjets(G_IndProjetSelect).lIDEq
                                    If (RechercheIndiceDico(InfoDico)) Then
                                        Retour = MajInfoDico(InfoDico, True)
                                    Else
                                        Retour = MajInfoDico(InfoDico, False)
                                    End If
                                    '=========================================
                                    
                                End If
                                
                                'maj bd bin
                                Retour = MajBDBinHisto(InfoDico)
                                
                                'donnees de l'historique:
                                'detruit celles existantes
                                Texte = "DELETE * FROM " & TABLE_LNKHISTO & " WHERE " _
                                        & COL_IDHISTO_LNKHISTO & " = " & lIDHisto
                                G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
                                
                                'ajoute les donnees
                                Texte = "SELECT * FROM " & TDB_IHM_DATA_HISTORY
                                Set rstTmp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = rstTmp.RecordCount
                                
                                If cpt > 0 Then
                                    rstTmp.MoveLast
                                    cpt = rstTmp.RecordCount
                                    rstTmp.MoveFirst
                                    
                                    Texte = "SELECT * FROM " & TABLE_LNKHISTO
                                    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    
                                    For lIndex = 1 To cpt
                                        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDHISTO_LNKHISTO) = lIDHisto
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO) = rstTmp(COL_IHM_IDDONNEE_LNKHISTO)
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDONNEE_LNKHISTO) = rstTmp(COL_IHM_TYPEDONNEE_LNKHISTO)
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO) = rstTmp(COL_IHM_ADRBLOC_LNKHISTO)
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO) = rstTmp(COL_IHM_ADRDONNEE_LNKHISTO)
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO) = rstTmp(COL_IHM_MNEMODONNEE_LNKHISTO)
                                        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOHISTO_LNKHISTO) = sDevioHistoIhm.szNom
                                        G_TabProjets(G_IndProjetSelect).RstProjet.Update
                                        
                                        'efface l'enregistrement
                                        rstTmp.Delete
                                        
                                        rstTmp.MoveNext
                                    Next lIndex
                                End If
                                
                                'mise a jour de la liste view
                                G_TabProjets(G_IndProjetSelect).frmD.MajListeHisto
                                
                                'Unload Me
                                'si type snmp
                                If (sDevioAdvanceIhm.bSnmp = True) Then
                                    If (lIDHisto > 0) Then
                                        lNumType = lIDHisto
                                    Else
                                        'recupere le nouveau id
                                        Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                                                & COL_MNEMO_HISTO & "='" & sDevioHistoIhm.szNom & "'" _
                                                & " AND " & COL_IDEQ_HISTO & "=" & G_TabProjets(G_IndProjetSelect).lIDEq
                                        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                                        If (cpt > 0) Then
                                            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                                            If IsNull(VntTempo) Then
                                                lNumType = 0
                                            Else
                                                lNumType = CLng(VntTempo)
                                            End If
                                        End If
                                    End If
                                    'si chgt de type ou nouveau SNMP
                                    If (bSnmpOri = False) Then
                                        ''''''''''''''''''''''''''''''''''''
                                        'creation d'un nouvelle adresse SNMP
                                        ''''''''''''''''''''''''''''''''''''
                                        'recup l ID Snmp
                                        lIDSnmp = RecupIDSnmp()
                                        
                                        'affectation de l'adr snmp
                                        szAdrSnmp = CStr(lIDSnmp)
                                        Call MajTableSnmp(lNumType, DEVIO_DATA_HISTORICAL, szAdrSnmp)
                                    End If
                                Else
                                    If (lIDHisto > 0) Then
                                        Call SupprimeAdrSnmp(lIDHisto, DEVIO_DATA_HISTORICAL)
                                        bSnmpOri = False
                                    End If
                                End If
                                
                                Call IncrementeVersion
                                bFin = True
                            Else
                                'message d'erreur le champ adresse doit etre renseigne
                                msg = DllLoadResString(CLng(5090))
                                titre = DllLoadResString(CLng(5001))
                                style = vbOKOnly + vbCritical
                                reponse = MsgBox(msg, style, titre)
                            End If
                            
                        Else
                            'message d'erreur mnemo non unique
                            msg = DllLoadResString(CLng(5035))
                            titre = DllLoadResString(CLng(5001))
                            style = vbOKOnly + vbCritical
                            reponse = MsgBox(msg, style, titre)
                        End If
                    Else
                        'message d'erreur caract autorisés
                        msg = DllLoadResString(CLng(5033))
                        titre = DllLoadResString(CLng(5001))
                        style = vbOKOnly + vbCritical
                        reponse = MsgBox(msg, style, titre)
                    End If
                Else
                    'message d'erreur nb caract mnemo depasse
                    msg = DllLoadResString(CLng(5458)) & MAX_CAR_MNEMO
                    titre = DllLoadResString(CLng(5001))
                    style = vbOKOnly + vbCritical
                    reponse = MsgBox(msg, style, titre)
                End If
            Else
                'message d'erreur champ doit etre renseigné
                msg = DllLoadResString(CLng(5032))
                titre = DllLoadResString(CLng(5001))
                style = vbOKOnly + vbCritical
                reponse = MsgBox(msg, style, titre)
            End If
        Else
            bFin = True
            G_TabProjets(G_IndProjetSelect).szNomHisto = CHAINE_VIDE
        End If
    
    Loop Until (bFin = True)
    
fin:
    
    
TraiteIhmHistoPerso = bRetour
End Function

Sub AjoutActiveXExecuter(szFichierClasse As String, oActiveX As Object)
Dim bExiste As Boolean

    bExiste = False
    'il faut verifier qui n'existe pas
    For i = 0 To G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter - 1
        If (szFichierClasse = G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(i).szFichierClasse) Then
            bExiste = True
            Exit For
        End If
    Next i
    
    'si pas existant
    If (bExiste = False) Then
        'il faut l'ajouter
        G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter = G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter + 1
        ReDim Preserve G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter)
        G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter - 1).szFichierClasse = szFichierClasse
        Set G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter - 1).oActiveX = oActiveX
    End If
    
End Sub

Sub TraiterFichierIni()
Dim i As Integer
Dim szFichier  As String
Dim LigneFic As String
Dim c  As String
Dim TabChampsInit() As TableChampsInit
Dim bEgal  As Boolean
Dim bSeparateur As Boolean
Dim chTmpCle  As String
Dim nbChamp As Integer
Dim chTmpValeur As String
Dim IDEntite As Integer

    'init de la struct tabinit à vrai par defaut
    For i = 0 To MAX_ENTITE
        'on masque 'contextes', algo, interpolation, abaque
        'car non utilises
        If i = ID_ENTITE_CONTEXTE Or i = ID_ENTITE_LNK_CONTEXTE _
        Or i = ID_ENTITE_ALGORITHME Or i = ID_ENTITE_INTERPOLATION _
        Or i = ID_ENTITE_ABAQUE Or i = ID_ENTITE_LNK_ABAQUE _
        Or i = ID_ENTITE_SCRIPT _
        Then
            G_TabInit(i).bModif = False
            G_TabInit(i).bSupp = False
            G_TabInit(i).bCreation = False
            G_TabInit(i).bVisible = False
        Else
            G_TabInit(i).bCreation = True
            G_TabInit(i).bModif = True
            G_TabInit(i).bSupp = True
            G_TabInit(i).bVisible = True
        End If
    Next i
    
    'ouverture du fichier ini
    szFichier = App.Path & CH_BACKSLASH & CH_FICINI
    
    On Error GoTo FinTraiterFichierIni
    Open (szFichier) For Input As #1
    On Error GoTo 0
    While (1)
        On Error GoTo FinTraiterFichierIni
        Input #1, LigneFic
        c = Mid(LigneFic, 1, 1)
        'si pas ligne commentaire
        If (c <> CH_POINTVIRGULE) Then
            bEgal = True
            bSeparateur = False
            nbChamp = 1
            ReDim TabChampsInit(nbChamp)
            chTmpCle = CHAINE_VIDE
            chTmpValeur = CHAINE_VIDE
        
            'extraire les champs
            For i = 1 To Len(LigneFic)
                c = Mid(LigneFic, i, 1)
                If (bEgal) Then
                    If (c = CH_EGAL) Then
                        TabChampsInit(nbChamp - 1).szCle = chTmpCle
                        bEgal = False
                        bSeparateur = True
                        chTmpCle = CHAINE_VIDE
                    Else
                        chTmpCle = chTmpCle & c
                    End If
                ElseIf (bSeparateur) Then
                    If (c = CH_SEPARATEUR) Then
                        TabChampsInit(nbChamp - 1).szValeur = chTmpValeur
                        bEgal = True
                        bSeparateur = False
                        nbChamp = nbChamp + 1
                        ReDim Preserve TabChampsInit(nbChamp)
                        chTmpValeur = CHAINE_VIDE
                    Else
                        chTmpValeur = chTmpValeur & c
                    End If
                End If
            Next i
            'dans le premier champ on recupere l'ID de l'entite
            If (IsNumeric(TabChampsInit(0).szValeur)) Then
                IDEntite = CInt(TabChampsInit(0).szValeur)
                
                'securite
                'If (IDEntite < MAX_ENTITE) Then
                'le noeud applications/extensions a pour ID: MAX_ENTITE
                If (IDEntite <= MAX_ENTITE) Then
                    'pour tous les autres champs
                    For i = 1 To nbChamp
                        Select Case (TabChampsInit(i).szCle)
                        Case CH_MODIFICATION
                            If (TabChampsInit(i).szValeur = CH_ZERO) Then
                                G_TabInit(IDEntite).bModif = False
                            End If
                        Case CH_SUPPRESSION
                            If (TabChampsInit(i).szValeur = CH_ZERO) Then
                                G_TabInit(IDEntite).bSupp = False
                            End If
                        Case CH_CREATION
                            If (TabChampsInit(i).szValeur = CH_ZERO) Then
                                G_TabInit(IDEntite).bCreation = False
                            End If
                        Case CH_VISIBLE
                            If (TabChampsInit(i).szValeur = CH_ZERO) Then
                                G_TabInit(IDEntite).bVisible = False
                            End If
                        Case Else
                        End Select
                    Next i
                
                End If
            End If
        End If
        On Error GoTo 0
    Wend
    
FinTraiterFichierIni:
Close #1
End Sub

Function RecupNomFichier(szCheminComplet As String)
Dim szNomExe As String
Dim ChaineTmp As String
Dim bTrouve As Boolean
Dim usLng, usInd As Integer

    szNomExe = CHAINE_VIDE
    ''''''''''''''''''''''''''''''
    'on extrait le nom du fichier
    ''''''''''''''''''''''''''''''
    ChaineTmp = szCheminComplet
    
    bTrouve = False
    usLng = Len(ChaineTmp)
    usInd = usLng
    While (usInd > 0) And (bTrouve = False)
        c = Mid(ChaineTmp, usInd, 1)
        If (c = CH_BACKSLASH) Then
            bTrouve = True
        End If
        usInd = usInd - 1
    Wend
    
    If (bTrouve) Then
        szNomExe = Mid(szCheminComplet, usInd + 2, usLng)
    Else
        szNomExe = szCheminComplet
    End If

    RecupNomFichier = szNomExe
End Function

Function VerifNombreEq(IDInterfEq As Long)
Dim bRetour As Boolean
Dim Texte  As String
Dim cpt, lngAretirer As Integer
Dim VntTempo As Variant
Dim szCheminFichier As String
Dim szFichierRef As String
Dim IDIETmp As Long
Dim rstTmp As Recordset
Dim CptEqTmp, CptEq As Long
Dim CptEqLimite As Long
Dim szFichierSansExt As String
Dim szCheminFichierIE As String
Dim szFichierIE As String

    bRetour = True
    
    'le nombre d'eq est illimite pour l'interface eq Null
    If IDInterfEq > 1 Then
        szCheminFichier = CHAINE_VIDE
        CptEq = 0
        'Recuperer suivant l'ID le nom de l'exe de l'IE
        Texte = "SELECT * FROM " & TABLE_INTERFEQ _
                & " WHERE " & COL_ID_INTERFEQ & " = " & IDInterfEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
            If IsNull(VntTempo) Then
               szCheminFichier = CHAINE_VIDE
            Else
                szCheminFichier = CStr(VntTempo)
            End If
        End If
        If (szCheminFichier <> CHAINE_VIDE) Then
       
            'recupere que le nom du fichier de reference
            szFichierRef = RecupNomFichier(szCheminFichier)
            
            'retirer l'extention du nom de fichier (exe)
            lngAretirer = CalculLngExtention(szFichierRef)
            szFichierSansExt = Mid(szFichierRef, 1, (Len(szFichierRef) - lngAretirer))
            
            'pour chaque IE dont le chemin fichier contient le fichier reference
    '        Texte = "SELECT * FROM " & TABLE_INTERFEQ _
    '                & " WHERE " & COL_FICHIER_INTERFEQ & " LIKE '" & "*" & szFichierSansExt & "*'"
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERFEQ)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                    If IsNull(VntTempo) Then
                       IDIETmp = 0
                    Else
                       IDIETmp = CLng(VntTempo)
                    End If
                    'recup le nom du fichier exe de l'IE
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_FICHIER_INTERFEQ)
                    If IsNull(VntTempo) Then
                       szCheminFichierIE = CHAINE_VIDE
                    Else
                       szCheminFichierIE = CStr(VntTempo)
                    End If
                    szFichierIE = CHAINE_VIDE
                    If (szCheminFichierIE <> CHAINE_VIDE) Then
                        'recupere que le nom du fichier de reference
                        szFichierIE = RecupNomFichier(szCheminFichierIE)
                        
                        'retirer l'extention du nom de fichier (exe)
                        lngAretirer = CalculLngExtention(szFichierIE)
                        szFichierIE = Mid(szFichierIE, 1, (Len(szFichierIE) - lngAretirer))
                        
                    End If
                    If (UCase(szFichierIE) = UCase(szFichierSansExt)) Then
                        Texte = "SELECT * FROM " & TABLE_EQ _
                                & " WHERE " & COL_IDINTERFEQ_EQ & " = " & IDIETmp
                        Set rstTmp = _
                        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                        CptEqTmp = rstTmp.RecordCount
                        If (CptEqTmp > 0) Then
                            rstTmp.MoveLast
                            CptEqTmp = rstTmp.RecordCount
                            CptEq = CptEq + CptEqTmp
                        End If
                    End If
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                Next i
            End If
        End If
        
        'appel de la fct dans NSecure
        usRetour = SecureVerifyOptionVB(REG_OPTIONS_NAME, szFichierSansExt, CptEqLimite)
        'ne pas regarder le retour: renvoi CptEqLimite = 0 si pb
        'If (usRetour = 0) Then
            'si le nb eq n'est pas atteind
            If (CptEq < CptEqLimite) Then
                bRetour = True
            Else
                'nb d'eq atteind
                bRetour = False
            End If
        'Else
            'bRetour = True
        'End If
        
    End If
    
    VerifNombreEq = bRetour
End Function

Public Function UnloadActiveX(iProject As Integer, bAllProject As Boolean)
Dim iActiveX As Integer
Dim iOtherProject As Integer
Dim iOtherActiveX As Integer
Dim bUsed As Boolean
Dim szClassFile As String
Dim objetActiveX As Object

    
    'pour tous les active X du projet
    For iActiveX = 0 To G_TabProjets(iProject).lCptActiveXExecuter - 1
        'init
        bUsed = False
        
        'verif que l'active X n'est pas utilise dans un autre projet
        For iOtherProject = 0 To G_MaxProjetOuvert - 1
            'si projet different de celui en cours
            If iOtherProject <> iProject Then
                'si projet contient des active X
                If G_TabProjets(iOtherProject).lCptActiveXExecuter > 0 Then
                    'pour tous les active X de l'autre projet
                    For iOtherActiveX = 0 To G_TabProjets(iOtherProject).lCptActiveXExecuter - 1
                        'si l'autre projet utilise cet active X
                        If LCase(G_TabProjets(iOtherProject).TabActiveXExecuter(iOtherActiveX).szFichierClasse) = LCase(G_TabProjets(iProject).TabActiveXExecuter(iActiveX).szFichierClasse) Then
                            'active X utilise
                            bUsed = True
                            
                            'suppression de sa reference
                            G_TabProjets(iProject).TabActiveXExecuter(iActiveX).szFichierClasse = CHAINE_VIDE
                            
                            Exit For
                        End If
                    Next iOtherActiveX
                End If
            End If
            
            'si encore utilise
            If bUsed = True Then
                'sortie aussi de ce For
                Exit For
            End If
        Next iOtherProject
        
        'si finalement plus utilise
        If bUsed = False Then
            On Error GoTo NextActiveX
            szClassFile = G_TabProjets(iProject).TabActiveXExecuter(iActiveX).szFichierClasse & CLASS_NAME_DEVIO_ACTIVEX_EXE
            'Set objetActiveX = CreateObject(szClassFile)
            Set objetActiveX = G_TabProjets(iProject).TabActiveXExecuter(iActiveX).oActiveX
            On Error GoTo 0
        
            On Error GoTo NothingActiveX
            Call objetActiveX.DevioEndActiveX
            On Error GoTo 0
        Else
        End If
        
NothingActiveX:
        Set objetActiveX = Nothing
NextActiveX:
    Next iActiveX
    
    'plus d'active X pour ce projet
    G_TabProjets(iProject).lCptActiveXExecuter = 0
    
End Function

Public Function ApplExtExit(iProject As Integer)
Dim iIndex As Integer
Dim oObject As Object

    If G_TabProjets(iProject).iCountApplExt > 0 Then
        For iIndex = 0 To G_TabProjets(iProject).iCountApplExt - 1
            If G_TabProjets(iProject).sListApplExt(iIndex).szFichierClasse <> "" Then
                G_TabProjets(iProject).sListApplExt(iIndex).szFichierClasse = ""
                Set oObject = G_TabProjets(iProject).sListApplExt(iIndex).oActiveX
                
                On Error GoTo ErrorObject
                Call oObject.DevioApplExtExit
                On Error GoTo 0
                
                
                GoTo NoErrorObject
                
ErrorObject:

NoErrorObject:

                
            End If
        Next iIndex
        
        G_TabProjets(iProject).iCountApplExt = 0
        ReDim Preserve G_TabProjets(iProject).sListApplExt(G_TabProjets(iProject).iCountApplExt)
    End If


End Function

Function RenseigneNomParamCanal(ByVal lIDParamCanal As Long)
Dim szNomParamCanal As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptParamCanal As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_PARAMCANAL _
            & " WHERE " & COL_ID_PARAMCANAL & " = " & lIDParamCanal
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptParamCanal = rstTmp2.RecordCount
    If (CptParamCanal > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_CANAL)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomParamCanal = CHAINE_VIDE
        Else
            szNomParamCanal = CStr(VntTempo)
        End If
    Else
        szNomParamCanal = CHAINE_VIDE
    End If

RenseigneNomParamCanal = szNomParamCanal
End Function

Function RenseigneNomCanal(ByVal lIDCanal As Long)
Dim szNomCanal As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptCanal As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_CANAL _
            & " WHERE " & COL_ID_CANAL & " = " & lIDCanal
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptCanal = rstTmp2.RecordCount
    If (CptCanal > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_CANAL)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomCanal = CHAINE_VIDE
        Else
            szNomCanal = CStr(VntTempo)
        End If
    Else
        szNomCanal = CHAINE_VIDE
    End If

RenseigneNomCanal = szNomCanal
End Function

Function RenseigneNomCarte(ByVal lIDCarte As Long)
Dim szNomCarte As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptCarte As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_CARTES _
            & " WHERE " & COL_ID_CARTES & " = " & lIDCarte
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptCarte = rstTmp2.RecordCount
    If (CptCarte > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_CARTES)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomCarte = CHAINE_VIDE
        Else
            szNomCarte = CStr(VntTempo)
        End If
    Else
        szNomCarte = CHAINE_VIDE
    End If

RenseigneNomCarte = szNomCarte
End Function

Function RenseigneNomInterfCanal(ByVal lIDInterfCanal As Long)
Dim szNomInterfCanal As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptInterfCanal As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_INTERFCANAL _
            & " WHERE " & COL_ID_INTERFCANAL & " = " & lIDInterfCanal
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInterfCanal = rstTmp2.RecordCount
    If (CptInterfCanal > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_INTERFCANAL)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomInterfCanal = CHAINE_VIDE
        Else
            szNomInterfCanal = CStr(VntTempo)
        End If
    Else
        szNomInterfCanal = CHAINE_VIDE
    End If

RenseigneNomInterfCanal = szNomInterfCanal
End Function

Function RenseigneNomInterfEq(ByVal lIDInterfEq As Long)
Dim szNomInterfEq As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptInterfEq As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_INTERFEQ _
            & " WHERE " & COL_ID_INTERFEQ & " = " & lIDInterfEq
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInterfEq = rstTmp2.RecordCount
    If (CptInterfEq > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_INTERFEQ)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomInterfEq = CHAINE_VIDE
        Else
            szNomInterfEq = CStr(VntTempo)
        End If
    Else
        szNomInterfEq = CHAINE_VIDE
    End If

RenseigneNomInterfEq = szNomInterfEq
End Function

Function RenseigneNomEq(ByVal lIDEq As Long)
Dim szNomEq As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptEq As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_ID_EQ & " = " & lIDEq
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptEq = rstTmp2.RecordCount
    If (CptEq > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_EQ)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomEq = CHAINE_VIDE
        Else
            szNomEq = CStr(VntTempo)
        End If
    Else
        szNomEq = CHAINE_VIDE
    End If

RenseigneNomEq = szNomEq
End Function

Function RenseigneIDEq(ByVal NomEq As String)
Dim lIDEq As Long
Dim Texte As String
Dim rstTmp2 As Recordset
Dim CptEq As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_EQ _
            & " WHERE " & COL_MNEMO_EQ & " ='" & NomEq & "'"
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptEq = rstTmp2.RecordCount
    If (CptEq > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_EQ)
        'id eq
        If IsNull(VntTempo) Then
            lIDEq = 0
        Else
            lIDEq = CLng(VntTempo)
        End If
    Else
        lIDEq = 0
    End If

RenseigneIDEq = lIDEq
End Function

Function RenseigneNomBloc(ByVal lIDBloc As Long)
Dim szNomBloc As String
Dim Texte As String
Dim rstTmp2 As Recordset
Dim Cptbloc As Long
Dim VntTempo As Variant

    'recupere le nom de l'eq
    Texte = "SELECT * FROM " & TABLE_BLOCS _
            & " WHERE " & COL_ID_BLOCS & " = " & lIDBloc
    Set rstTmp2 = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    Cptbloc = rstTmp2.RecordCount
    If (Cptbloc > 0) Then
        rstTmp2.MoveLast
        VntTempo = rstTmp2(COL_MNEMO_EQ)
        'Nom eq
        If IsNull(VntTempo) Then
            szNomBloc = CHAINE_VIDE
        Else
            szNomBloc = CStr(VntTempo)
        End If
    Else
        szNomBloc = CHAINE_VIDE
    End If

RenseigneNomBloc = szNomBloc
End Function

Function RemplaceChaine1ParChaine2(szChaineOri As String, szChaine1 As String, szChaine2 As String)
Dim szChaineModifiee As String
Dim szTmp As String
Dim iPosStart, iPosStart2, iPosTrouve As Integer
Dim bFin As Boolean
    bFin = False
    iPosStart = 1
    iPosStart2 = 1
    iPosTrouve = 0
    szChaineModifiee = CHAINE_VIDE
    szTmp = szChaineOri
    While (bFin = False)
        iPosTrouve = InStr(1, szTmp, szChaine1, vbTextCompare)
        If (iPosTrouve <> 0) Then
            szChaineModifiee = szChaineModifiee & Mid(szChaineOri, iPosStart2, iPosTrouve - 1)
            szChaineModifiee = szChaineModifiee & szChaine2
            iPosStart2 = (iPosStart2 - 1) + Len(szChaine1) + iPosTrouve
            iPosStart = Len(szChaine1) + iPosTrouve
            szTmp = Mid(szTmp, iPosStart, Len(szTmp))
        Else
            szChaineModifiee = szChaineModifiee & szTmp
            bFin = True
        End If
    Wend
    If (szChaineModifiee = CHAINE_VIDE) Then
        szChaineModifiee = szChaineOri
    End If
RemplaceChaine1ParChaine2 = szChaineModifiee
End Function



Public Function GetObjectIndex(szText As String)
Dim iIndex As Integer
    
    For iIndex = 0 To G_TabProjets(G_IndProjetSelect).lCptActiveXExecuter - 1
        If G_TabProjets(G_IndProjetSelect).TabActiveXExecuter(iIndex).szFichierClasse = szText Then
            Exit For
        End If
    Next iIndex

    GetObjectIndex = iIndex

End Function

Public Function CheckUnicApplExt(szApplExt As String, iIdApplExt As Integer) As Boolean
Dim rs As Recordset
Dim szReq As String

    szReq = "SELECT * FROM " & TDB_APPLEXT & " WHERE " & _
            COL_APPL_MNEMO & " = '" & szApplExt & "'" & " AND " & _
            COL_APPL_AUTO & " <> " & iIdApplExt
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)

    If rs.RecordCount = 0 Then
        CheckUnicApplExt = True
    Else
        CheckUnicApplExt = False
    End If
    
    rs.Close
    
End Function

Public Function ApplExtCreateObject(szActiveX As String, bErrorMessage As Boolean) As Integer
Dim szClass As String
Dim iIndex As Integer
Dim bFound As Boolean
Dim oObject As Object
Dim bReturn As Boolean

    If szActiveX <> CHAINE_VIDE Then
        'ActiveX sans extension
        szClass = Mid(szActiveX, 1, Len(szActiveX) - LEN_EXT_ACTIVEX)
        
        'classe de l'objet (lie au nom de la DLL)
        szClass = szClass & CLASS_NAME_AX_APPLEXT & szClass
        
        'verif si l'appli a deja ete ouverte
        If G_TabProjets(G_IndProjetSelect).iCountApplExt > 0 Then
            For iIndex = 0 To G_TabProjets(G_IndProjetSelect).iCountApplExt - 1
                If G_TabProjets(G_IndProjetSelect).sListApplExt(iIndex).szFichierClasse = szClass Then
                    bFound = True
                    'retourne l'indice de l'objet existant
                    ApplExtCreateObject = iIndex
                    'Set oObject = G_TabProjets(G_IndProjetSelect).sListApplExt(iIndex).oActiveX
                    Exit For
                End If
            Next iIndex
        Else
            bFound = False
        End If
        
        If bFound = False Then
            'creation de l'objet
            szMessage = DllLoadResString(5628)
            szTitle = DllLoadResString(5631)
            On Error GoTo ErrorObject
            Set oObject = CreateObject(szClass)
            On Error GoTo 0
            
            'initialisation de l'active X
            szMessage = DllLoadResString(5629)
            szTitle = DllLoadResString(5615)
            On Error GoTo ErrorObject
            bReturn = oObject.DevioApplExtInit(G_szCurrentLanguage, G_TabProjets(G_IndProjetSelect).DbProjet, G_TabProjets(G_IndProjetSelect).CheminComplet, App.Path)
            On Error GoTo 0
            
            If bReturn = True Then
                'creation et initialisation OK
                ReDim Preserve G_TabProjets(G_IndProjetSelect).sListApplExt(G_TabProjets(G_IndProjetSelect).iCountApplExt + 1)
                Set G_TabProjets(G_IndProjetSelect).sListApplExt(G_TabProjets(G_IndProjetSelect).iCountApplExt).oActiveX = oObject
                G_TabProjets(G_IndProjetSelect).sListApplExt(G_TabProjets(G_IndProjetSelect).iCountApplExt).szFichierClasse = szClass
                
                'retourne l'indice de l'objet cree
                ApplExtCreateObject = G_TabProjets(G_IndProjetSelect).iCountApplExt
                
                '1 objet de plus
                G_TabProjets(G_IndProjetSelect).iCountApplExt = G_TabProjets(G_IndProjetSelect).iCountApplExt + 1
            Else
                'le message d'erreur vient de l'active X
                bErrorMessage = False
                Set oObject = Nothing
                GoTo ErrorObject
            End If
        End If
    Else
        szMessage = DllLoadResString(5630) & DllLoadResString(5632)
        szTitle = DllLoadResString(5615)
        GoTo ErrorObject
    End If
    
    GoTo NoErrorObject
    
    
ErrorObject:
    'retourne le nombre d'objet existant
    ApplExtCreateObject = G_TabProjets(G_IndProjetSelect).iCountApplExt
    
    If bErrorMessage = True Then
        MsgBox szMessage, vbCritical, szTitle
    End If
    
NoErrorObject:
    
End Function

Public Function ApplExtLoad(szApplExt As String)
Dim szReq As String
Dim rs As Recordset
Dim szActiveX As String
Dim oObject As Object
Dim szMessage As String
Dim szTitle As String
Dim iObject As Integer

    'init
    'bFound = False
    
    szReq = "SELECT * FROM " & TDB_APPLEXT & " WHERE " & COL_APPL_MNEMO & " = '" & szApplExt & "'"
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = rs.RecordCount
    
    If iCount = 1 Then
        szActiveX = rs(COL_APPL_ACTIVEX)
        
        iObject = ApplExtCreateObject(szActiveX, True)
        
        If iObject < G_TabProjets(G_IndProjetSelect).iCountApplExt Then
            Set oObject = G_TabProjets(G_IndProjetSelect).sListApplExt(iObject).oActiveX
        
            'utilisation de l'objet
            szMessage = DllLoadResString(5630)
            szTitle = "DevioApplExtLoad"
            On Error GoTo ErrorObject
            Call oObject.DevioApplExtLoad(szApplExt, rs(COL_APPL_AUTO))
            On Error GoTo 0
            
        End If
            
    Else
        szMessage = DllLoadResString(5630) & DllLoadResString(5633)
        szTitle = DllLoadResString(5615)
        GoTo ErrorObject
    End If
    
    
    GoTo NoErrorObject
    
    
ErrorObject:
    MsgBox szMessage, vbCritical, szTitle

NoErrorObject:


End Function

Public Function VerifTexteExisteCombo(ComboATester As ComboBox, szTexte As String)
Dim i As Long
Dim bExiste As Boolean
    bExiste = False
    For i = 0 To ComboATester.ListCount - 1
        If (szTexte = ComboATester.List(i)) Then
            bExiste = True
            Exit For
        End If
    Next i
    VerifTexteExisteCombo = bExiste
End Function

Public Sub CreateEqptEntityAutoCNXCMD(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_CNXCMD & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_CNXCMD
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_CNXCMD)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_CNXCMD
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_CNXCMD
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_CNXCMD
        rs(COL_DEM_DONNEES) = AUTO_START_CNXCMD
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_CNXCMD
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_CNXCMD
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_CNXCMD
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoCNXIN(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_CNXIN & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_CNXIN
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_CNXIN)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_CNXIN
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_CNXIN
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_CNXIN
        rs(COL_DEM_DONNEES) = AUTO_START_CNXIN
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_CNXIN
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_CNXIN
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_CNXIN
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoCNXOUT(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_CNXOUT & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_CNXOUT
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_CNXOUT)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_CNXOUT
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_CNXOUT
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_CNXOUT
        rs(COL_DEM_DONNEES) = AUTO_START_CNXOUT
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_CNXOUT
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_CNXOUT
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_CNXOUT
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoCNXSTATE(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_CNXSTATE & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_CNXSTATE
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_CNXSTATE)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_CNXSTATE
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_CNXSTATE
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_CNXSTATE
        rs(COL_DEM_DONNEES) = AUTO_START_CNXSTATE
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_CNXSTATE
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_CNXSTATE
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_CNXSTATE
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoCNXChannel(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_CNX_CHANNEL & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_CNX_CHANNEL
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_CNX_CHANNEL)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_CNX_CHANNEL
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_CNX_CHANNEL
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_CNX_CHANNEL
        rs(COL_DEM_DONNEES) = AUTO_START_CNX_CHANNEL
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_CNX_CHANNEL
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_CNX_CHANNEL
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_CNX_CHANNEL
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoPolling(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_POLLING & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_POLLING
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_POLLING)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_POLLING
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_POLLING
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_POLLING
        rs(COL_DEM_DONNEES) = AUTO_START_POLLING
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_POLLING
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_POLLING
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_POLLING
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoIOCTRLCommand(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_IOCTRL_COMMAND & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_IOCTRL_COMMAND
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_IOCTRL_COMMAND)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_IOCTRL_COMMAND
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_IOCTRL_COMMAND
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_IOCTRL_COMMAND
        rs(COL_DEM_DONNEES) = AUTO_START_IOCTRL_COMMAND
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_IOCTRL_COMMAND
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_IOCTRL_COMMAND
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_IOCTRL_COMMAND
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoIOCTRLState(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_IOCTRL_STATE & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_IOCTRL_STATE
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_IOCTRL_STATE)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_IOCTRL_STATE
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_IOCTRL_STATE
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_IOCTRL_STATE
        rs(COL_DEM_DONNEES) = AUTO_START_IOCTRL_STATE
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_IOCTRL_STATE
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_IOCTRL_STATE
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_IOCTRL_STATE
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoEqptBeginDate(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_EQPT_BEGIN_DATE & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_EQPT_BEGIN_DATE
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_EQPT_BEGIN_DATE)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_EQPT_BEGIN_DATE
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_EQPT_BEGIN_DATE
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_EQPT_BEGIN_DATE
        rs(COL_DEM_DONNEES) = AUTO_START_EQPT_BEGIN_DATE
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_EQPT_BEGIN_DATE
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_EQPT_BEGIN_DATE
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_EQPT_BEGIN_DATE
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Sub CreateEqptEntityAutoEqptEndDate(lEqptID As Long)
Dim szReq As String
Dim rs As Recordset
Dim sInfoDico As INFO_DICO
Dim bReturn As Boolean

    'On enregistre le nouveau
    'CT 19/01/07
    'si et seulement si ca n'existe pas deja d'apres l'adresse
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
            COL_IDEQ_DONNEES & " = " & lEqptID & ET & _
            COL_ADRESSE_DONNEES & " = " & CH_2COTES & AUTO_ADR_EQPT_END_DATE & CH_2COTES
    Set rs = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 0 Then
        rs.AddNew
        rs(COL_MNEMO_DONNEES) = AUTO_MNEMO_EQPT_END_DATE
        rs(COL_DESCRIPTION_DONNEES) = DllLoadResString(AUTO_DESC_EQPT_END_DATE)
        rs(COL_ADRESSE_DONNEES) = AUTO_ADR_EQPT_END_DATE
        rs(COL_PARAMETER_DONNEES) = ""
        rs(COL_OPC_DONNEES) = AUTO_OPC_EQPT_END_DATE
        rs(COL_DDE_DONNEES) = False
        rs(COL_ARCHIVE_DONNEES) = False
        rs(COL_SNMP_DONNEES) = False
        rs(COL_EVT_DONNEES) = AUTO_EVT_EQPT_END_DATE
        rs(COL_DEM_DONNEES) = AUTO_START_EQPT_END_DATE
        rs(COL_DEMVALINIT_DONNEES) = AUTO_INIT_EQPT_END_DATE
        rs(COL_IDBLOC_DONNEES) = 0
        rs(COL_TYPE_DONNEES) = AUTO_TYPE_EQPT_END_DATE
        rs(COL_NBELT_DONNEES) = 1
        rs(COL_DELTA_DONNEES) = 0
        rs(COL_PRIORITE_DONNEES) = 0
        rs(COL_PERIODE_DONNEES) = 0
        rs(COL_IOTYPE_DONNEES) = AUTO_IO_EQPT_END_DATE
        rs(COL_IDEQ_DONNEES) = lEqptID
        rs(COL_EQ_INPUT_DONNEES) = ""
        rs(COL_EQ_OUTPUT_DONNEES) = ""
        rs(COL_INTERV_DONNEES) = 0
        rs(COL_DOC_DONNEES) = 0
        
        'temps reel
        sInfoDico.bSnmp = rs(COL_SNMP_DONNEES)
        sInfoDico.lNumBloc = rs(COL_IDBLOC_DONNEES)
        sInfoDico.lNumTypeInterne = rs(COL_ID_DONNEES)
        sInfoDico.szMnemo = rs(COL_MNEMO_DONNEES)
        sInfoDico.szDescription = rs(COL_DESCRIPTION_DONNEES)
        sInfoDico.usType = rs(COL_TYPE_DONNEES)
        sInfoDico.lNumEq = lEqptID
        
        'enregistrement ici pour la suite
        rs.Update
        
        If (RechercheIndiceDico(sInfoDico)) = True Then
            bReturn = MajInfoDico(sInfoDico, True)
        Else
            bReturn = MajInfoDico(sInfoDico, False)
        End If
        bReturn = MajBDBinDonnees(sInfoDico)
    End If
    
End Sub

Public Function RechercheNbEltBloc(usIDBloc As Long)
Dim lNbEltBloc As Long
Dim Texte As String
Dim rstTmp As Recordset
Dim cpt As Long

    lNbEltBloc = 0
    
    'dans la table donnee
    Texte = "SELECT * FROM " & TABLE_DONNEES _
            & " WHERE " & COL_IDBLOC_DONNEES & " = " & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
    End If
    lNbEltBloc = cpt
    'dans la table fichier
    Texte = "SELECT * FROM " & TABLE_FICHIERS _
            & " WHERE " & COL_IDBLOC_FICHIERS & " = " & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
    End If
    lNbEltBloc = lNbEltBloc + cpt
    'dans la table datation
    Texte = "SELECT * FROM " & TABLE_DATATION _
            & " WHERE " & COL_IDBLOC_DATATION & " = " & usIDBloc
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
    End If
    lNbEltBloc = lNbEltBloc + cpt
    
RechercheNbEltBloc = lNbEltBloc
End Function

Public Function ReadExpArgInit(iInit As Integer) As String
    
    Select Case iInit
        Case DEVIO_START_HOT
            ReadExploitationArgInit = ARG_START_HOT
        Case DEVIO_START_COLD
            ReadExploitationArgInit = ARG_START_COLD
        Case DEVIO_START_DEFAULT
            ReadExploitationArgInit = ARG_START_DEFAULT
        Case DEVIO_START_CONFIGURATION
            ReadExploitationArgInit = ARG_START_CONFIGURATION
        Case Else
            ReadExploitationArgInit = ARG_START_COLD
    End Select

End Function

Public Function ReadExpArgOption() As String
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    ReadExpArgOption = ""
    
    szReq = SELECTFROM & TDB_EXP_OPTION & WHERE & _
            "(" & COL_EXP_LOGIC & ISTRUE & ET & COL_EXP_CHECK & ISTRUE & ")" & OU & _
            "(" & COL_EXP_LOGIC & ISFALSE & ET & COL_EXP_CHECK & ISFALSE & ")"
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            If ReadExpArgOption = "" Then
                ReadExpArgOption = rs(COL_EXP_KEY)
            Else
                ReadExpArgOption = ReadExpArgOption & CH_SPACE & rs(COL_EXP_KEY)
            End If
            
            If rs(COL_EXP_PARAM) > 0 Then
                ReadExpArgOption = ReadExpArgOption & CH_SPACE & rs(COL_EXP_VALUE)
            End If
            
            rs.MoveNext
        Next iIndex
    End If
    
End Function

Public Function GetLongMnemo(iEquipmentID As Integer, szMnemo As String) As String
Dim szReq As String
Dim rs As Recordset

    GetLongMnemo = szMnemo
    
    If iEquipmentID <> 0 Then
        szReq = SELECTFROM & TABLE_DICO & WHERE & _
                COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT & ET & _
                COL_NUMEQ_DICO & " = " & iEquipmentID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            GetLongMnemo = rs(COL_MNEMO_DICO) & SEP_LONG_MNEMO & szMnemo
        End If
    End If
    
End Function

Public Sub ParamEditMenu(iItems As Integer)

    'menus par defaut
    fMainForm.mnucexploiter.Enabled = False
    fMainForm.mnucnouveau.Enabled = True
    fMainForm.mnucalarm.Enabled = False
    If iItems > 0 Then
        fMainForm.mnucmodifier.Enabled = True
        fMainForm.mnucsupprimer.Enabled = True
    Else
        fMainForm.mnucmodifier.Enabled = False
        fMainForm.mnucsupprimer.Enabled = False
    End If
    fMainForm.mnuccopier.Enabled = False
    fMainForm.mnuccoller.Enabled = False
    
    'cas particulier
    If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_APPLEXT Then
        fMainForm.mnucmodifier.Enabled = False
    End If
        
    If G_usFctDevioStudio = FCT_EXPLOITATION Then
        'fMainForm.mnucmodifier.Caption = DllLoadResString(1062)
        If G_bDebug = False Then
            fMainForm.mnucnouveau.Enabled = False
            'fMainForm.mnucmodifier.Enabled = False
            fMainForm.mnucsupprimer.Enabled = False
            fMainForm.mnucalarm.Enabled = False
        End If
        
        If iItems > 0 Then
            If (((G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_ES) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_E) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_S) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_EQ) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_BLOC) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_BLOC) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_FICHIERS) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_HISTO) Or _
                (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DATATION)) _
            And (G_TabProjets(G_IndProjetSelect).bStart = True)) _
            Then
                fMainForm.mnucexploiter.Enabled = True
            End If
        End If
    Else
        'cas particuliers
        If ((G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_ES) _
        Or (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_E) _
        Or (G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_DONNEES_S)) Then
            If iItems > 0 Then
                fMainForm.mnuccopier.Enabled = True
                fMainForm.mnuccoller.Enabled = True
            End If
        Else
            'change le nom du menu
            If G_TabProjets(G_IndProjetSelect).TypeNoeud = ID_ENTITE_LNK_APPLEXT Then
                fMainForm.mnucexploiter.Enabled = True
                fMainForm.mnucnouveau.Enabled = False
                fMainForm.mnucsupprimer.Enabled = False
            End If
        End If
        
        If iItems > 0 Then
            Select Case G_TabProjets(G_IndProjetSelect).TypeNoeud
            Case ID_ENTITE_CARTES
            Case ID_ENTITE_INTERFCANAL
            Case ID_ENTITE_CANAL
            Case ID_ENTITE_PARAMCANAL
            Case ID_ENTITE_INTERFEQ
            Case ID_ENTITE_EQ
                fMainForm.mnucalarm.Enabled = True
            Case ID_ENTITE_BLOC
            Case ID_ENTITE_DONNEES_E, ID_ENTITE_DONNEES_S, ID_ENTITE_DONNEES_ES
                fMainForm.mnucalarm.Enabled = True
            Case ID_ENTITE_HISTO
            Case ID_ENTITE_FICHIERS
            Case ID_ENTITE_VAR_LOG, ID_ENTITE_VAR_PHYS
                fMainForm.mnucalarm.Enabled = True
            Case ID_ENTITE_VAR_CHRONO, ID_ENTITE_VAR_COMPT
                'alarme sur CHR,CPT: vérouillé pour l'instant
                fMainForm.mnucalarm.Enabled = True
            Case ID_ENTITE_DATATION
            Case ID_ENTITE_SCRIPT
            Case ID_ENTITE_TACHE
            Case ID_ENTITE_UF
            Case ID_ENTITE_LNK_UF
            Case ID_ENTITE_CONTEXTE
            Case ID_ENTITE_LNK_CONTEXTE
            Case ID_ENTITE_INTERPOLATION
            Case ID_ENTITE_ABAQUE
            Case ID_ENTITE_LNK_ABAQUE
            Case ID_ENTITE_LNK_BLOC
            Case ID_ENTITE_ALGORITHME
            Case ID_ENTITE_LNK_HISTO
            Case ID_ENTITE_UF_eq
            Case ID_ENTITE_VAR_ALARM
                'possibilité alarme sur alarme, mais bon...
                'fMainForm.mnucalarm.Enabled = True
            Case ID_ENTITE_APPLEXT
            Case ID_ENTITE_LNK_APPLEXT
            Case Else
                fMainForm.mnucalarm.Enabled = False
            End Select
        End If

    End If

    fMainForm.MenuExploit.Enabled = fMainForm.mnucexploiter.Enabled
    fMainForm.MenuEdit.Enabled = fMainForm.mnucmodifier.Enabled
    fMainForm.MenuAdd.Enabled = fMainForm.mnucnouveau.Enabled
    fMainForm.menuAlarm.Enabled = fMainForm.mnucalarm.Enabled
    fMainForm.MenuDel.Enabled = fMainForm.mnucsupprimer.Enabled
    fMainForm.MenuCopy.Enabled = fMainForm.mnuccopier.Enabled
    fMainForm.MenuPaste.Enabled = fMainForm.mnuccoller.Enabled

End Sub

Public Function WriteVarFicPseudo(szEquipment As String, szFileName As String, szEquation As String, szFolder As String, szSuffix As String) As Integer
Dim szFile As String

    WriteVarFicPseudo = DEVIO_RETOUR_OK
    
    If szEquipment = "" Then
        szFile = szFolder & CH_BACKSLASH & szFileName & szSuffix & EXT_PSD
    Else
        szFile = szFolder & CH_BACKSLASH & szEquipment & "!" & Mid(szFileName, Len(szEquipment) + 2) & szSuffix & EXT_PSD
    End If
    
    'ouverture du fichier en ecriture pour sauvegarder
    On Error GoTo ErrorOpenFile
    Open szFile For Output Shared As #1
    On Error GoTo 0

    'ecriture fichier
    Print #1, Mid(szEquation, Len(EXT_PSD) + 2)

    'fermeture fichier
    Close #1

    GoTo EndWriteVarFicPseudo

ErrorOpenFile:
    WriteVarFicPseudo = DEVIO_RETOUR_ERROPENFLE

EndWriteVarFicPseudo:


End Function

