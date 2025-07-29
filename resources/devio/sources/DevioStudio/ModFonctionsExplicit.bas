Attribute VB_Name = "FonctionsExplicit"
Option Explicit

Public Sub UpdateTableRoute(szTable As String, szColumn As String, lID As Long)
Dim szReq As String

    szReq = DELETEFROM & szTable & WHERE & szColumn & EQUAL & lID
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (szReq)

End Sub

Public Function InternalVariableExclusion() As String

    InternalVariableExclusion = _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_CNXCMD & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_CNXIN & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_CNXOUT & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_CNXSTATE & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_CNX_CHANNEL & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_POLLING & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_IOCTRL_COMMAND & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_IOCTRL_STATE & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_EQPT_BEGIN_DATE & CH_2COTES & ET & _
        COL_MNEMO_DONNEES & " <> " & CH_2COTES & AUTO_MNEMO_EQPT_END_DATE & CH_2COTES
    
End Function

Public Function GetIdByName(szMnemo As String, iType As Integer)
Dim szReq As String
Dim rs As Recordset
Dim szTable As String
Dim szColumn As String
Dim szID As String

    GetIdByName = DEVIO_UNSIGNIFIANT
    
    Select Case iType
    Case DEVIO_CHANNEL_INTERFACE
        szTable = TABLE_INTERFCANAL
        szColumn = COL_MNEMO_INTERFCANAL
        szID = COL_ID_INTERFCANAL
    Case DEVIO_EQUIPMENT_INTERFACE
        szTable = TABLE_INTERFEQ
        szColumn = COL_MNEMO_INTERFEQ
        szID = COL_ID_INTERFEQ
    Case DEVIO_EQUIPMENT
        szTable = TABLE_EQ
        szColumn = COL_MNEMO_EQ
        szID = COL_ID_EQ
    End Select
    
    szReq = SELECTFROM & szTable & WHERE & szColumn & EQUAL & CH_2COTES & szMnemo & CH_2COTES
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        GetIdByName = rs(szID)
    End If

End Function

Public Function VerifEq(szFormula As String, iResult As Integer, Optional data As String = "") As Long
Dim szCmd As String
Dim iReturn As Integer
Dim bReturn As Boolean
Dim i As Integer
Dim szPseudo As String
Dim MaxI As Integer

    'init résultat en erreur
    iResult = 1
    
    'suppression éventuelle fichier existant
    bReturn = fsoFileExists(G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT)
    If bReturn = True Then
        bReturn = fsoDeleteFile(G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT)
        If bReturn = False Then
            Call MsgBox(DllLoadResString(5854) & vbCrLf & G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT, vbOKOnly + vbCritical, DllLoadResString(5001))
        End If
    Else
        bReturn = True
    End If
    
    If bReturn = True Then
        'ligne de commande
        szCmd = EXEVERIFEQ & CHAINE_ESPACE & _
                CH_GUILEMET & G_TabProjets(G_IndProjetSelect).szRepCompile & CH_GUILEMET & CHAINE_ESPACE & _
                CH_BACKSLASH & DEVIO_DB_FILE_DICTIONNARY_EQUATION & CHAINE_ESPACE & _
                CH_GUILEMET & szFormula & CH_GUILEMET & CHAINE_ESPACE & _
                CH_GUILEMET & G_TabProjets(G_IndProjetSelect).szNomEq & CH_GUILEMET
        
        If data <> "" Then
            szCmd = szCmd & " " & CH_GUILEMET & DONNEES & CH_GUILEMET
        End If
        
        'execution
        iReturn = Shell(szCmd, vbHide)
        
        'attente présence fichier résultat
        MaxI = WAIT_VERIFEQ_MAX_TIME_SEC * 1000 / WAIT_VERIFEQ_PERIOD_MS
        For i = 1 To MaxI
            Sleep (WAIT_VERIFEQ_PERIOD_MS)
            bReturn = fsoFileExists(G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT)
            If bReturn = True Then
                VerifEq = i * WAIT_VERIFEQ_PERIOD_MS
                Exit For
            End If
        Next i
        
        'si le fichier a été cree
        If i <= MaxI Then
            'lecture réponse (0->OK ou 1->non OK)
            iResult = LectureFicEtatEq()
            If iResult = 0 Then
                'suppression fichier
                bReturn = fsoDeleteFile(G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT)
                If bReturn = False Then
                    Call MsgBox(DllLoadResString(5854) & vbCrLf & G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT, vbOKOnly + vbCritical, DllLoadResString(5001))
                End If
            Else
                Call MsgBox(DllLoadResString(5195) & " (" & i * WAIT_VERIFEQ_PERIOD_MS & " ms)" & vbCrLf & szFormula, vbOKOnly + vbCritical, DllLoadResString(5001))
            End If
        Else
            Call MsgBox(DllLoadResString(5855) & WAIT_VERIFEQ_MAX_TIME_SEC & "s)" & vbCrLf & G_TabProjets(G_IndProjetSelect).szRepCompile & FICETAT, vbOKOnly + vbCritical, DllLoadResString(5001))
        End If
    End If
    
End Function


Public Function ConstruitTabVarDonneesFic(MnemoVar As String, TypeVar As Integer)
Dim VntTempo As Variant
Dim chMnemoDonnees As String
Dim bOK As Boolean
Dim cpt As Long
Dim sDico As DEVIODBDICO
Dim CptEltDico As Long
Dim Texte As String
Dim rstTmp2 As Recordset
Dim Retour As Integer
Dim bFin As Boolean
Dim i As Long
Dim FichierTmp As String
Dim lIDEq As Long

    If (MnemoVar = CHAINE_VIDE) Then
        Sleep (500)
    End If
    
    bOK = True
    Retour = DEVIO_RETOUR_OK
    bFin = False
    
    'on renseigne le chemin complet du fichier tmp pour la verif de la formule
    'FichierTmp = G_TabProjets(G_IndProjetSelect).CheminComplet & BD & FICVERIFTMP
    'FichierTmp = App.Path & FICVERIFTMP
    FichierTmp = App.Path & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & EXT_TMP
    
    'non utilise pour l'instant
    sDico.pszBlock = CHAINE_VIDE
    
    'si variable non existante
    If (MnemoVar <> CHAINE_VIDE) Then
        sDico.pszNom = MnemoVar
        sDico.usType = TypeVar
        sDico.lHandle = 0
        sDico.lNumType = 0
        
        sDico.pszEquipment = CHAINE_VIDE
        
        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
        Else
            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
        End If
    Else
        'si pas d'erreur
        If (Retour = DEVIO_RETOUR_OK) Then
            'ouvrir la table des donnees
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DONNEES)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    'recherche le type dans la table donnees
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                    If IsNull(VntTempo) Then
                        sDico.usType = 0
                        bOK = False
                    Else
                        sDico.usType = CInt(VntTempo)
                    End If
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                        
                    'si pas d'erreur
                    If (bOK = True) Then
                        'Nom Long = Eq.Nom Donnee
                        'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                        sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                        
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                    
                Next i
            End If
            
            'ouvrir la table des var log
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARLOG)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'Affecte le type logique
                    sDico.usType = DEVIO_DATA_LOGICAL
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                    
                    'si pas d'erreur
                    If (bOK = True) Then
                        'si var eq
                        'If (NomEq <> CHAINE_VIDE) Then
                        If (sDico.pszEquipment <> CHAINE_VIDE) Then
                            'Nom Long = Eq.Nom Donnee
                            'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                            sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        End If
                    
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                Next i
            End If
            
            'ouvrir la table des var alarm
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARALARM)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARALARM)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'Affecte le type alarme
                    sDico.usType = DEVIO_DATA_ALARM
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                    
                    'si pas d'erreur
                    If (bOK = True) Then
                        'si var eq
                        'If (NomEq <> CHAINE_VIDE) Then
                        If (sDico.pszEquipment <> CHAINE_VIDE) Then
                            'Nom Long = Eq.Nom Donnee
                            'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                            sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        End If
                    
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                Next i
            End If

            'ouvrir la table des var physiques
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARPHYSI)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt And bFin = False
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    'Affecte le type physique
                    sDico.usType = DEVIO_DATA_PHYSICAL
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARPHYSI)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                    
                    'si pas d'erreur
                    If (bOK = True) Then
                        'si var eq
                        'If (NomEq <> CHAINE_VIDE) Then
                        If (sDico.pszEquipment <> CHAINE_VIDE) Then
                            'Nom Long = Eq.Nom Donnee
                            'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                            sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        End If
                    
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                Next i
            End If
            
            'ouvrir la table des var chrono
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARCHRONO)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt And bFin = False
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCHRONO)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    'Affecte le type chrono
                    sDico.usType = DEVIO_DATA_CHRONOMETER
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARCHRONO)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                    
                    'si pas d'erreur
                    If (bOK = True) Then
                        'si var eq
                        'If (NomEq <> CHAINE_VIDE) Then
                        If (sDico.pszEquipment <> CHAINE_VIDE) Then
                            'Nom Long = Eq.Nom Donnee
                            'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                            sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        End If
                    
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                Next i
            End If
            
            'ouvrir la table des var compteur
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARCOMPTEUR)
            cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            If (cpt > 0) Then
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
                For i = 1 To cpt And bFin = False
                    'Mnemo
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        sDico.pszNom = CHAINE_VIDE
                        bOK = False
                    Else
                        sDico.pszNom = CStr(VntTempo)
                    End If
                    'Affecte le type chrono
                    sDico.usType = DEVIO_DATA_COUNTER
                    
                    'recherche l'id eq
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                        lIDEq = 0
                        bOK = False
                    Else
                        lIDEq = CLng(VntTempo)
                    End If
                    
                    'rechercher dans la table eq le nom de l'eq
                    'NomEq = RenseigneNomEq(lIDEq)
                    sDico.pszEquipment = RenseigneNomEq(lIDEq)
                    
                    'cas ou la compile n'a pas encore ete réalisé
                    sDico.lHandle = 0
                    sDico.lNumType = 0
                    
                    'si pas d'erreur
                    If (bOK = True) Then
                        'si var eq
                        'If (NomEq <> CHAINE_VIDE) Then
                        If (sDico.pszEquipment <> CHAINE_VIDE) Then
                            'Nom Long = Eq.Nom Donnee
                            'sDico.pszNom = NomEq & SEPARATEUR_NOMLONG & sDico.pszNom
                            sDico.pszNom = sDico.pszEquipment & SEPARATEUR_NOMLONG & sDico.pszNom
                        End If
                    
                        If (G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = True) Then
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, True, FichierTmp)
                            G_TabProjets(G_IndProjetSelect).bPremierCreateTabFicDonnees = False
                        Else
                            Retour = DevIODBVBTRCreateTabFicDonnees(sDico, False, FichierTmp)
                        End If
                        If (Retour = DEVIO_RETOUR_OK) Then
                            bOK = True
                        Else
                            bOK = False
                        End If
                    End If
                    DoEvents
                    If (G_TabProjets(G_IndProjetSelect).bAnnulerVariable = True) Then
                           G_TabProjets(G_IndProjetSelect).bAnnulerVariable = False
                           G_TabProjets(G_IndProjetSelect).RstProjet.Close
                           Exit Function
                    Else
                        G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
                    End If
                Next i
            End If
        Else
            bOK = False
        End If
    
    End If
    
ConstruitTabVarDonneesFic = bOK
End Function

Public Function SelectFenPropriete(szMnemoSelect As String, szNomEqSelect As String)

Dim RstTmpEq As Recordset
Dim RstTmpBloc As Recordset
Dim RstTmpDonnee As Recordset
Dim RstTmpFichier As Recordset
Dim RstTmpDatation As Recordset
Dim RstTmpHisto As Recordset
Dim szTmpEq As String
Dim VntTempo As Variant
Dim cpt As Integer
Dim szFichierClasse As String
Dim i As Integer
Dim Texte As String

    'recuperer l'ID, le Type IO et l'ID eq de la donnees select.
    For i = 0 To G_TabProjets(G_IndProjetSelect).usCptIDListe - 1
        If (szMnemoSelect = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo) And _
            (szNomEqSelect = G_TabProjets(G_IndProjetSelect).TabIDType(i).szNomEq) Then
            G_TabProjets(G_IndProjetSelect).szNomEq = CHAINE_VIDE
            G_TabProjets(G_IndProjetSelect).lIDEq = 0
            Exit For
        End If
    Next i
    
    'suivant le type devio
    Select Case G_TabProjets(G_IndProjetSelect).TabIDType(i).usType
        Case DEVIO_CHANNEL_INTERFACE
            G_TabProjets(G_IndProjetSelect).lIDInterfCanal = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomInterfCanalOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            frmInterfCanal.Show vbModal
            
        Case DEVIO_CHANNEL_PARAMETERS
            G_TabProjets(G_IndProjetSelect).lIDParamCanal = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmParamCanal.Show vbModal

        Case DEVIO_BOARD
            G_TabProjets(G_IndProjetSelect).lIDCartes = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmCartes.Show vbModal
            
        Case DEVIO_CHANNEL
            G_TabProjets(G_IndProjetSelect).lIDCanal = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmCanal.Show vbModal
            
        Case DEVIO_EQUIPMENT_INTERFACE
            G_TabProjets(G_IndProjetSelect).lIDInterfEq = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomInterfEqOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            frmInterfEq.Show vbModal
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudInterfEq(G_TabProjets(G_IndProjetSelect).szNomInterfEq, MODE_MODIF)
            
        Case DEVIO_EQUIPMENT
            G_TabProjets(G_IndProjetSelect).lIDEq = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomEqOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            'recuperer l'ID  eq select.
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
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_EQ)) Then
                Call TraiteIhmEqPerso(G_TabProjets(G_IndProjetSelect).lIDEq, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm eq standard
                frmEq.Show vbModal
            End If
            G_TabProjets(G_IndProjetSelect).lIDInterfEq = 0
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudEq(G_TabProjets(G_IndProjetSelect).szNomEq, MODE_MODIF)
            
        Case DEVIO_BLOC
        
            G_TabProjets(G_IndProjetSelect).lIDBloc = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomBlocOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            'recuperer l'id de l'eq
            Texte = "SELECT " & COL_IDEQ_BLOCS & " FROM " & TABLE_BLOCS _
                    & " WHERE " & COL_ID_BLOCS & " = " & G_TabProjets(G_IndProjetSelect).lIDBloc
            Set RstTmpBloc = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = RstTmpBloc.RecordCount
            If (cpt > 0) Then
                VntTempo = RstTmpBloc(COL_IDEQ_BLOCS)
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
            
            'il faut verifier si il existe une ihm eq personalise(sous forme d'ActiveX).
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_BLOC)) Then
                Call TraiteIhmBlocPerso(G_TabProjets(G_IndProjetSelect).lIDBloc, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm bloc standard
                frmBlocs.Show vbModal
            End If
            
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudBloc(G_TabProjets(G_IndProjetSelect).szNomBloc, MODE_MODIF)
            
        Case DEVIO_DATA_DAY_TIME
            G_TabProjets(G_IndProjetSelect).lIDDatation = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).usTypeIO = G_TabProjets(G_IndProjetSelect).TabIDType(i).usIOType
            'recuperer l'id de l'eq
            Texte = "SELECT " & COL_IDEQ_DATATION & " FROM " & TABLE_DATATION _
                    & " WHERE " & COL_ID_DATATION & " = " & G_TabProjets(G_IndProjetSelect).lIDDatation
            Set RstTmpDatation = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = RstTmpDatation.RecordCount
            If (cpt > 0) Then
                VntTempo = RstTmpDatation(COL_IDEQ_DATATION)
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
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_DATATION)) Then
                Call TraiteIhmDatationPerso(G_TabProjets(G_IndProjetSelect).lIDDatation, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm datation standard
                frmDatation.Show vbModal
            End If
            
            
        Case DEVIO_DATA_HISTORICAL
            G_TabProjets(G_IndProjetSelect).lIDHisto = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            'recuperer l'id de l'eq
            Texte = "SELECT " & COL_IDEQ_HISTO & " FROM " & TABLE_HISTO _
                    & " WHERE " & COL_ID_HISTO & " = " & G_TabProjets(G_IndProjetSelect).lIDHisto
            Set RstTmpHisto = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = RstTmpHisto.RecordCount
            If (cpt > 0) Then
                VntTempo = RstTmpHisto(COL_IDEQ_HISTO)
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
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_HISTO)) Then
                Call TraiteIhmHistoPerso(G_TabProjets(G_IndProjetSelect).lIDHisto, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm histo standard
                frmHisto.Show vbModal
            End If
            
        Case DEVIO_DATA_FILE
            G_TabProjets(G_IndProjetSelect).lIDFichier = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).usTypeIO = G_TabProjets(G_IndProjetSelect).TabIDType(i).usIOType
            'recuperer l'id de l'eq
            Texte = "SELECT " & COL_IDEQ_FICHIERS & " FROM " & TABLE_FICHIERS _
                    & " WHERE " & COL_ID_FICHIERS & " = " & G_TabProjets(G_IndProjetSelect).lIDFichier
            Set RstTmpFichier = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = RstTmpFichier.RecordCount
            If (cpt > 0) Then
                VntTempo = RstTmpFichier(COL_IDEQ_FICHIERS)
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
            If (VerifExisteIhm(G_TabProjets(G_IndProjetSelect).lIDInterfEq, szFichierClasse, ID_ENTITE_FICHIERS)) Then
                Call TraiteIhmFichierPerso(G_TabProjets(G_IndProjetSelect).lIDFichier, szFichierClasse)
            Else
                'Dans ce cas on utilise l'ihm fichier standard
                frmFichier.Show vbModal
            End If
            
        Case DEVIO_DATA_PHYSICAL
            G_TabProjets(G_IndProjetSelect).lIDVarPhy = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmVarPhy.Show vbModal
            
        Case DEVIO_DATA_LOGICAL
            G_TabProjets(G_IndProjetSelect).lIDVarLog = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmVarLog.Show vbModal
        
        Case DEVIO_DATA_ALARM
            G_TabProjets(G_IndProjetSelect).lIDVarAlarm = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmVarAlarm.Show vbModal

        Case DEVIO_DATA_COUNTER
            G_TabProjets(G_IndProjetSelect).lIDVarCompt = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmVarCompt.Show vbModal
            
        Case DEVIO_DATA_CHRONOMETER
            G_TabProjets(G_IndProjetSelect).lIDVarChrono = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmVarChrono.Show vbModal
            
        Case DEVIO_INTERPOLATION
            G_TabProjets(G_IndProjetSelect).lIDInterpolation = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmInterpolation.Show vbModal
            
        Case DEVIO_ABAQUE
            G_TabProjets(G_IndProjetSelect).lIDAbaque = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomAbaqueOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            frmAbaque.Show vbModal
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudAbaque(G_TabProjets(G_IndProjetSelect).szNomAbaque, MODE_MODIF)
            
        Case DEVIO_TASK
            G_TabProjets(G_IndProjetSelect).lIDTache = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmTask.Show vbModal
            
        Case DEVIO_GROUP
            G_TabProjets(G_IndProjetSelect).lIDUF = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomUFOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            frmUF.Show vbModal
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudUF(G_TabProjets(G_IndProjetSelect).szNomUF, MODE_MODIF)
            
        Case DEVIO_CONTEXT
            G_TabProjets(G_IndProjetSelect).lIDContexte = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).szNomContexteOld = G_TabProjets(G_IndProjetSelect).TabIDType(i).szMnemo
            frmContexte.Show vbModal
            Call G_TabProjets(G_IndProjetSelect).frmD.MajNoeudContexte(G_TabProjets(G_IndProjetSelect).szNomContexte, MODE_MODIF)
            
        Case DEVIO_SCRIPT
            G_TabProjets(G_IndProjetSelect).lIDScript = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            frmScript.Show vbModal
            
        Case Else
            G_TabProjets(G_IndProjetSelect).lIDDonnees = G_TabProjets(G_IndProjetSelect).TabIDType(i).lID
            G_TabProjets(G_IndProjetSelect).usTypeIO = G_TabProjets(G_IndProjetSelect).TabIDType(i).usIOType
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
                If szMnemoSelect = AUTO_MNEMO_CNXCMD Or szMnemoSelect = AUTO_MNEMO_CNXIN _
                Or szMnemoSelect = AUTO_MNEMO_CNXOUT Or szMnemoSelect = AUTO_MNEMO_CNXSTATE _
                Or szMnemoSelect = AUTO_MNEMO_CNX_CHANNEL Or szMnemoSelect = AUTO_MNEMO_POLLING _
                Or szMnemoSelect = AUTO_MNEMO_IOCTRL_COMMAND Or szMnemoSelect = AUTO_MNEMO_IOCTRL_STATE _
                Or szMnemoSelect = AUTO_MNEMO_EQPT_BEGIN_DATE Or szMnemoSelect = AUTO_MNEMO_EQPT_END_DATE _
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
       
    End Select

End Function

Public Function RechercheIDType(ByRef usID As Long, ByRef usType As Integer, ByVal szDonneesSel As String, ByVal lIDEq As Long) As Integer
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
    
    If (szDonneesSel <> CHAINE_VIDE) Then
        RechercheIDType = 1
        'maj de la table lnkuf
        usType = 0
        usID = 0
        'suivant le type d'entite
        Select Case G_szTypeEntite
            Case CARTES
                'recuperer l'id de la carte select
                Texte = "SELECT " & COL_ID_CARTES & " FROM " & TABLE_CARTES _
                        & " WHERE " & COL_MNEMO_CARTES & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CARTES)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_BOARD
                End If
            
            Case INTERFCANAL
                'recuperer l'id de l'interf canal select
                Texte = "SELECT " & COL_ID_INTERFCANAL & " FROM " & TABLE_INTERFCANAL _
                        & " WHERE " & COL_MNEMO_INTERFCANAL & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFCANAL)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_CHANNEL_INTERFACE
                End If
            Case CANAL
                'recuperer l'id de l'interf canal select
                Texte = "SELECT " & COL_ID_CANAL & " FROM " & TABLE_CANAL _
                        & " WHERE " & COL_MNEMO_CANAL & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CANAL)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_CHANNEL
                End If
            Case INTERFEQ
                'recuperer l'id de l'interf eq select
                Texte = "SELECT " & COL_ID_INTERFEQ & " FROM " & TABLE_INTERFEQ _
                        & " WHERE " & COL_MNEMO_INTERFEQ & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERFEQ)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_EQUIPMENT_INTERFACE
                End If
            Case EQ
                'recuperer l'id de l' eq select
                Texte = "SELECT " & COL_ID_EQ & " FROM " & TABLE_EQ _
                        & " WHERE " & COL_MNEMO_EQ & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EQ)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_EQUIPMENT
                End If
            Case BLOC
                'recuperer l'id du bloc select
                Texte = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                        & " WHERE " & COL_MNEMO_BLOCS & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_BLOCS & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_BLOC
                End If
            Case DONNEES
                'recuperer l'id de la donnees select
                Texte = "SELECT * FROM " & TABLE_DONNEES _
                        & " WHERE " & COL_MNEMO_DONNEES & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_DONNEES & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
                    If IsNull(VntTempo) Then
                       usType = 0
                    Else
                        usType = CLng(VntTempo)
                    End If
                    
                    'retourne le nombre reel d'elements
                    RechercheIDType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
                End If
            Case HISTO
                'recuperer l'id de l'histo select
                Texte = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO _
                        & " WHERE " & COL_MNEMO_HISTO & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_HISTO & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_HISTORICAL
                End If
            Case FICHIERS
                'recuperer l'id du fichier select
                Texte = "SELECT " & COL_ID_FICHIERS & " FROM " & TABLE_FICHIERS _
                        & " WHERE " & COL_MNEMO_FICHIERS & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_FICHIERS & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_FILE
                End If
            Case DATATION
                'recuperer l'id de la datation select
                Texte = "SELECT " & COL_ID_DATATION & " FROM " & TABLE_DATATION _
                        & " WHERE " & COL_MNEMO_DATATION & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_DATATION & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_DAY_TIME
                End If
                
            Case VAR_LOG
                'recuperer l'id de la var log select.
                Texte = "SELECT " & COL_ID_VARLOG & " FROM " & TABLE_VARLOG _
                        & " WHERE " & COL_MNEMO_VARLOG & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARLOG & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_LOGICAL
                End If
                
            Case VAR_ALARM
                'recuperer l'id de la var log select.
                Texte = "SELECT " & COL_ID_VARALARM & " FROM " & TABLE_VARALARM _
                        & " WHERE " & COL_MNEMO_VARALARM & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARALARM & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_ALARM
                End If
            
            Case VAR_CHRONO
                'recuperer l'id de la var chrono select.
                Texte = "SELECT " & COL_ID_VARCHRONO & " FROM " & TABLE_VARCHRONO _
                        & " WHERE " & COL_MNEMO_VARCHRONO & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARCHRONO & " = " & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_CHRONOMETER
                End If
            Case VAR_COMPT
                'recuperer l'id de la var compteur select.
                Texte = "SELECT " & COL_ID_VARCOMPTEUR & " FROM " & TABLE_VARCOMPTEUR _
                        & " WHERE " & COL_MNEMO_VARCOMPTEUR & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARCOMPTEUR & "=" & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_COUNTER
                End If
            Case VAR_PHYS
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_VARPHYSI & " FROM " & TABLE_VARPHYSI _
                        & " WHERE " & COL_MNEMO_VARPHYSI & " = '" & szDonneesSel & "'" _
                        & " AND " & COL_IDEQ_VARPHYSI & "=" & lIDEq
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_DATA_PHYSICAL
                End If
            Case INTERPOLATION
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_INTERPOLATION & " FROM " & TABLE_INTERPOLATION _
                        & " WHERE " & COL_MNEMO_INTERPOLATION & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_INTERPOLATION
                End If
                
            Case ABAQUE
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_ABAQUE & " FROM " & TABLE_ABAQUE _
                        & " WHERE " & COL_MNEMO_ABAQUE & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_ABAQUE
                End If
                
            Case VAR_SCRIPT
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_SCRIPT & " FROM " & TABLE_SCRIPT _
                        & " WHERE " & COL_MNEMO_SCRIPT & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_SCRIPT
                End If
                
            Case VAR_TACHE
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_TACHES & " FROM " & TABLE_TACHES _
                        & " WHERE " & COL_MNEMO_TACHES & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_TACHES)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_TASK
                End If
                
            Case UF
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_UF & " FROM " & TABLE_UF _
                        & " WHERE " & COL_MNEMO_UF & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_GROUP
                End If
                
            Case CONTEXTE
                'recuperer l'id de la var select.
                Texte = "SELECT " & COL_ID_CONTEXTE & " FROM " & TABLE_CONTEXTE _
                        & " WHERE " & COL_MNEMO_CONTEXTE & " = '" & szDonneesSel & "'"
                Set G_TabProjets(G_IndProjetSelect).RstProjet = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
                If (cpt > 0) Then
                    G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
                    VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_CONTEXTE)
                    If IsNull(VntTempo) Then
                       usID = 0
                    Else
                        usID = CLng(VntTempo)
                    End If
                    usType = DEVIO_CONTEXT
                End If
            Case Else
                RechercheIDType = 0
        End Select

    Else
         RechercheIDType = 0
    End If
    
End Function

Public Function GetIdTypeDico(iType As Integer, lID As Long, szID As String) As Long
Dim szReq As String
Dim rs As Recordset

    If szID = COL_NUMTYPE_DICO Then
        GetIdTypeDico = 0
    Else
        GetIdTypeDico = DEVIO_UNSIGNIFIANT
    End If
    
    If iType > DEVIO_SERVER Then
        szReq = SELECTFROM & TABLE_DICO & WHERE & COL_TYPE_DICO & " = " & iType & ET & _
                szID & " = " & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            If szID = COL_NUMTYPE_DICO Then
                GetIdTypeDico = rs(COL_NUMTYPEINTERNE_DICO)
            Else
                GetIdTypeDico = rs(COL_NUMTYPE_DICO)
            End If
        End If
    End If
    
End Function

Public Function GetHandleDico(iType As Integer, lID As Long, szID As String) As Long
Dim szReq As String
Dim rs As Recordset

    GetHandleDico = DEVIO_UNSIGNIFIANT_L
    
    If iType > DEVIO_SERVER Then
        szReq = SELECTFROM & TABLE_DICO & WHERE & COL_TYPE_DICO & " = " & iType & ET & _
                szID & " = " & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 1 Then
            GetHandleDico = rs(COL_HANDLE_DICO)
        End If
    End If
    
End Function

Public Function GetMnemoDico(handle As Long) As String
Dim szReq As String
Dim rs As Recordset

    GetMnemoDico = ""
    
    szReq = SELECTFROM & TABLE_DICO & WHERE & COL_HANDLE_DICO & " = " & handle
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        GetMnemoDico = rs(COL_MNEMO_DICO)
    End If
    
End Function

Public Sub RechercheMnemo(ByVal lNum As Long, ByVal usType As Integer, ByRef szMnemo As String, ByRef IDEq As Long)
Dim Texte As String
Dim rstTmp As Recordset
Dim cpt As Long
Dim VntTempo As Variant

    szMnemo = CHAINE_VIDE
    IDEq = 0
    'suivant le type de lnk
    Select Case usType
        Case DEVIO_CHANNEL_INTERFACE
            Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                    & COL_ID_INTERFCANAL & "=" & lNum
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
            End If
        Case DEVIO_CHANNEL_PARAMETERS
            Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                    & COL_ID_PARAMCANAL & "=" & lNum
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
            End If
        Case DEVIO_BOARD
            Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                    & COL_ID_CARTES & "=" & lNum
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
            End If
        Case DEVIO_CHANNEL
            Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                    & COL_ID_CANAL & "=" & lNum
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
            End If
        Case DEVIO_EQUIPMENT_INTERFACE
            Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                    & COL_ID_INTERFEQ & "=" & lNum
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
            End If
            
        Case DEVIO_EQUIPMENT
            Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                    & COL_ID_EQ & "=" & lNum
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
            End If
            
        Case DEVIO_BLOC
            Texte = "SELECT * FROM " & TABLE_BLOCS & " WHERE " _
                    & COL_ID_BLOCS & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_BLOCS)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_DAY_TIME
            Texte = "SELECT * FROM " & TABLE_DATATION & " WHERE " _
                    & COL_ID_DATATION & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_DATATION)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_HISTORICAL
            Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                    & COL_ID_HISTO & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_HISTO)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_FILE
            Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                    & COL_ID_FICHIERS & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_FICHIERS)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
        Case DEVIO_DATA_PHYSICAL
            Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                    & COL_ID_VARPHYSI & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_VARPHYSI)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_LOGICAL
            Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                    & COL_ID_VARLOG & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_VARLOG)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_ALARM
            Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                    & COL_ID_VARALARM & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_VARALARM)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
            
        Case DEVIO_DATA_COUNTER
            Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                    & COL_ID_VARCOMPTEUR & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_VARCOMPTEUR)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
        Case DEVIO_DATA_CHRONOMETER
            Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                    & COL_ID_VARCHRONO & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_VARCHRONO)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
        Case DEVIO_INTERPOLATION
            Texte = "SELECT * FROM " & TABLE_INTERPOLATION & " WHERE " _
                    & COL_ID_INTERPOLATION & "=" & lNum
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
            End If
            
        Case DEVIO_ABAQUE
            Texte = "SELECT * FROM " & TABLE_ABAQUE & " WHERE " _
                    & COL_ID_ABAQUE & "=" & lNum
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
            End If
            
        Case DEVIO_TASK
            Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                    & COL_ID_TACHES & "=" & lNum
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
            End If
        Case DEVIO_GROUP
            Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                    & COL_ID_UF & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_UF)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
        Case DEVIO_CONTEXT
            Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                    & COL_ID_CONTEXTE & "=" & lNum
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
            End If
            
        Case DEVIO_SCRIPT
            Texte = "SELECT * FROM " & TABLE_SCRIPT & " WHERE " _
                    & COL_ID_SCRIPT & "=" & lNum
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
            End If
            
        Case Else
            'type donnees
            Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                    & COL_ID_DONNEES & "=" & lNum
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
                'id eq
                VntTempo = rstTmp(COL_IDEQ_DONNEES)
                If IsNull(VntTempo) Then
                    IDEq = 0
                Else
                    IDEq = CLng(VntTempo)
                End If
            End If
    End Select
End Sub

Public Function MajBdBin(InfoDico As INFO_DICO)
Dim lRetour As Long

    'suivant le type d'entite
    Select Case InfoDico.usType
        Case DEVIO_CHANNEL_INTERFACE
            lRetour = MajBDBinInterfCanal(InfoDico)
            
        Case DEVIO_CHANNEL_PARAMETERS
            lRetour = MajBDBinParamCanal(InfoDico)
            
        Case DEVIO_BOARD
            lRetour = MajBDBinCarte(InfoDico)
            
        Case DEVIO_CHANNEL
            lRetour = MajBDBinCanal(InfoDico)
            
        Case DEVIO_EQUIPMENT_INTERFACE
            lRetour = MajBDBinInterfEq(InfoDico)
            
        Case DEVIO_EQUIPMENT
            lRetour = MajBDBinEq(InfoDico)
            
        Case DEVIO_BLOC
            lRetour = MajBDBinBlocSingle(InfoDico.lNumTypeInterne)
            
        Case DEVIO_DATA_DAY_TIME
            lRetour = MajBDBinDatation(InfoDico)
            
        Case DEVIO_DATA_HISTORICAL
            lRetour = MajBDBinHisto(InfoDico)
            
        Case DEVIO_DATA_FILE
            lRetour = MajBDBinFichier(InfoDico)
            
        Case DEVIO_DATA_PHYSICAL
            lRetour = MajBDBinVarPhy(InfoDico)
            
        Case DEVIO_DATA_LOGICAL
            lRetour = MajBDBinVarLog(InfoDico)
            
        Case DEVIO_DATA_ALARM
            lRetour = MajBDBinVarAlarm(InfoDico)
            
        Case DEVIO_DATA_COUNTER
            lRetour = MajBDBinVarCpt(InfoDico)
            
        Case DEVIO_DATA_CHRONOMETER
            lRetour = MajBDBinVarChrono(InfoDico)
            
        Case DEVIO_INTERPOLATION
            lRetour = MajBDBinInterpolation(InfoDico)
            
        Case DEVIO_ABAQUE
            lRetour = MajBDBinAbaque(InfoDico)
            
        Case DEVIO_TASK
            lRetour = MajBDBinTache(InfoDico)
            
        Case DEVIO_GROUP
            lRetour = MajBDBinUF(InfoDico)
            
        Case DEVIO_CONTEXT
            lRetour = MajBDBinContexte(InfoDico)
            
        Case DEVIO_SCRIPT
            lRetour = MajBDBinScript(InfoDico)
            
        Case Else
            lRetour = MajBDBinDonnees(InfoDico)
    End Select
MajBdBin = lRetour
End Function

Private Function FileSOClientServer(lNbItem As Long, sItem() As S_OPC_ITEM, lItem As Long) As Long

    lNbItem = OPC_SERVER_ITEM
    ReDim sItem(lNbItem)
    lItem = 10

    sItem(0).Name = OPC_SERVER & OPC_POINT & DEVIO_CLIENT_WATCHDOG
    sItem(1).Name = OPC_SERVER & OPC_POINT & DEVIO_CMD_LINE
    sItem(2).Name = OPC_SERVER & OPC_POINT & DEVIO_ERROR
    sItem(3).Name = OPC_SERVER & OPC_POINT & DEVIO_PATH_BASE
    sItem(4).Name = OPC_SERVER & OPC_POINT & DEVIO_REDUNDANCY_IOCTRL
    sItem(5).Name = OPC_SERVER & OPC_POINT & DEVIO_REDUNDANCY_STATE
    sItem(6).Name = OPC_SERVER & OPC_POINT & DEVIO_RESP_LINE
    sItem(7).Name = OPC_SERVER & OPC_POINT & DEVIO_SERVER_WATCHDOG
    sItem(8).Name = OPC_SERVER & OPC_POINT & DEVIO_UNKNOWN_CNX
    sItem(9).Name = OPC_SERVER & OPC_POINT & DEVIO_VERSION_DB
    
    FileSOClientServer = OPC_SERVER_ITEM
    
End Function

Private Function FileSOClientInterface(iType As Integer, lNbItem As Long, sItem() As S_OPC_ITEM, lItem As Long) As Long
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim szTable As String
Dim szOpc As String
Dim szMnemo As String
Dim szType As String

    If iType = DEVIO_EQUIPMENT_INTERFACE Then
        szTable = TABLE_INTERFEQ
        szOpc = COL_OPC_INTERFEQ
        szMnemo = COL_MNEMO_INTERFEQ
        szType = OPC_IE
    Else
        szTable = TABLE_CANAL
        szOpc = COL_OPC_CANAL
        szMnemo = COL_MNEMO_CANAL
        szType = OPC_CHANNEL
    End If
    
    szReq = SELECTFROM & szTable & WHERE & szOpc & ISTRUE
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        If lNbItem = 0 Then
            lNbItem = lCount
            ReDim sItem(lNbItem)
            lItem = 0
        Else
            lNbItem = lNbItem + lCount
            ReDim Preserve sItem(lNbItem)
        End If
        
        For lIndex = 1 To lCount
            sItem(lItem).Name = szType & OPC_POINT & rs(szMnemo) & OPC_POINT & OPC_STATE
            lItem = lItem + 1
            rs.MoveNext
        Next lIndex
        
    End If

    FileSOClientInterface = lCount

End Function

Private Function FileSOClientEquipment(iType As Integer, Equipment As String, iEquipment As Integer, lNbItem As Long, sItem() As S_OPC_ITEM, lItem As Long) As Long
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim szTable As String
Dim szOpc As String
Dim szMnemo As String
Dim szEquipment As String
Dim bState As Boolean

    bState = True
    
    Select Case iType
    Case DEVIO_EQUIPMENT
        szTable = TABLE_EQ
        szOpc = COL_OPC_EQ
        szEquipment = COL_ID_EQ
        szMnemo = COL_MNEMO_EQ
    
    Case DEVIO_BLOC
        szTable = TABLE_BLOCS
        szOpc = COL_OPC_BLOCS
        szEquipment = COL_IDEQ_BLOCS
        szMnemo = COL_MNEMO_BLOCS
        
    Case DEVIO_DATA_HISTORICAL
        szTable = TABLE_HISTO
        szOpc = COL_OPC_HISTO
        szEquipment = COL_IDEQ_HISTO
        szMnemo = COL_MNEMO_HISTO

    Case DEVIO_DATA_FILE
        szTable = TABLE_FICHIERS
        szOpc = COL_OPC_FICHIERS
        szEquipment = COL_IDEQ_FICHIERS
        szMnemo = COL_MNEMO_FICHIERS

    Case DEVIO_DATA_DAY_TIME
        szTable = TABLE_DATATION
        szOpc = COL_OPC_DATATION
        szEquipment = COL_IDEQ_DATATION
        szMnemo = COL_MNEMO_DATATION

    Case DEVIO_DATA_LOGICAL
        szTable = TABLE_VARLOG
        szOpc = COL_OPC_VARLOG
        szEquipment = COL_IDEQ_VARLOG
        szMnemo = COL_MNEMO_VARLOG
        bState = False
    
    Case DEVIO_DATA_ALARM
        szTable = TABLE_VARALARM
        szOpc = COL_OPC_VARALARM
        szEquipment = COL_IDEQ_VARALARM
        szMnemo = COL_MNEMO_VARALARM
        bState = False
    
    Case DEVIO_DATA_PHYSICAL
        szTable = TABLE_VARPHYSI
        szOpc = COL_OPC_VARPHYSI
        szEquipment = COL_IDEQ_VARPHYSI
        szMnemo = COL_MNEMO_VARPHYSI
        bState = False
    
    Case DEVIO_DATA_COUNTER
        szTable = TABLE_VARCOMPTEUR
        szOpc = COL_OPC_VARCOMPTEUR
        szEquipment = COL_IDEQ_VARCOMPTEUR
        szMnemo = COL_MNEMO_VARCOMPTEUR
        bState = False
        
    Case DEVIO_DATA_CHRONOMETER
        szTable = TABLE_VARCHRONO
        szOpc = COL_OPC_VARCHRONO
        szEquipment = COL_IDEQ_VARCHRONO
        szMnemo = COL_MNEMO_VARCHRONO
        bState = False
        
    Case Else
        szTable = TABLE_DONNEES
        szOpc = COL_OPC_DONNEES
        szEquipment = COL_IDEQ_DONNEES
        szMnemo = COL_MNEMO_DONNEES
        bState = False
        
    End Select
    
    szReq = SELECTFROM & szTable & WHERE & szOpc & ISTRUE & ET & szEquipment & " = " & iEquipment & ORDERBY & szMnemo
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        If lNbItem = 0 Then
            lNbItem = lCount
            ReDim sItem(lNbItem)
            lItem = 0
        Else
            lNbItem = lNbItem + lCount
            ReDim Preserve sItem(lNbItem)
        End If
        
        For lIndex = 1 To lCount
            'sItem(lItem).Name = equipment
            
            Select Case iType
            Case DEVIO_EQUIPMENT
                sItem(lItem).Name = Equipment & OPC_POINT & OPC_STATE
            Case DEVIO_BLOC
                sItem(lItem).Name = Equipment & OPC_POINT & OPC_BLOC & OPC_POINT & rs(szMnemo) & OPC_POINT & OPC_STATE
            Case DEVIO_DATA_HISTORICAL, DEVIO_DATA_FILE, DEVIO_DATA_DAY_TIME
                sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo) & "." & OPC_STATE
            Case DEVIO_DATA_LOGICAL
                If Equipment <> "" Then
                    sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
                Else
                    sItem(lItem).Name = OPC_VAR & OPC_POINT & OPC_LOG & OPC_POINT & rs(szMnemo)
                End If
            Case DEVIO_DATA_ALARM
                If Equipment <> "" Then
                    sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
                Else
                    sItem(lItem).Name = OPC_VAR & OPC_POINT & OPC_ALARM & OPC_POINT & rs(szMnemo)
                End If
            Case DEVIO_DATA_PHYSICAL
                If Equipment <> "" Then
                    sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
                Else
                    sItem(lItem).Name = OPC_VAR & OPC_POINT & OPC_ANA & OPC_POINT & rs(szMnemo)
                End If
            Case DEVIO_DATA_COUNTER
                If Equipment <> "" Then
                    sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
                Else
                    sItem(lItem).Name = OPC_VAR & OPC_POINT & OPC_COUNT & OPC_POINT & rs(szMnemo) & OPC_INFINITE
                End If
            Case DEVIO_DATA_CHRONOMETER
                If Equipment <> "" Then
                    sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
                Else
                    sItem(lItem).Name = OPC_VAR & OPC_POINT & OPC_CHRONO & OPC_POINT & rs(szMnemo) & OPC_INFINITE
                End If
            Case Else
                sItem(lItem).Name = Equipment & OPC_POINT & rs(szMnemo)
            End Select
            
            lItem = lItem + 1
            
            rs.MoveNext
        Next lIndex
        
    End If

    FileSOClientEquipment = lCount
    
End Function

Private Sub FileSOClientGroup(lNbGroup As Long, lNbItem As Long, sItem() As S_OPC_ITEM)
Dim sGroup As S_OPC_GROUP
Dim lReturn As Long

    sGroup.lUpdateRate = 500
    sGroup.Name = "Group" & CStr(lNbGroup)
    lNbGroup = lNbGroup + 1
    
    lReturn = DevioSOClientGroupVB(G_TabProjets(G_IndProjetSelect).szRepCompile, lNbItem, sGroup, sItem(0))
    lNbItem = 0

End Sub

Public Sub FileSOClient()
Dim iAnswer As Integer
Dim lNbGroup As Long
Dim lNbItem As Long
Dim lReturn As Long
Dim szReq As String
Dim rsEqpt As Recordset
Dim rs As Recordset
Dim iEquipment As Integer
Dim iIndex As Integer
Dim lIndex As Long
Dim lItem As Long
Dim lTotal As Long
Dim sGroup As S_OPC_GROUP
Dim sItem() As S_OPC_ITEM

    iAnswer = MsgBox(LoadResString(5770), vbQuestion + vbOKCancel, LoadResString(5773))
    If iAnswer = vbOK Then
        'debut fichier avec 0 groupes
        lReturn = DevioSOClientHeadVB(G_TabProjets(G_IndProjetSelect).szRepCompile)
        
        If lReturn > 0 Then
            lTotal = FileSOClientServer(lNbItem, sItem(), lItem)
            lTotal = FileSOClientInterface(DEVIO_EQUIPMENT_INTERFACE, lNbItem, sItem(), lItem)
            lTotal = FileSOClientInterface(DEVIO_CHANNEL, lNbItem, sItem(), lItem)
            Call FileSOClientGroup(lNbGroup, lNbItem, sItem())
            
            szReq = SELECTFROM & TABLE_EQ & ORDERBY & COL_MNEMO_EQ
            Set rsEqpt = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            iEquipment = rsCount(rsEqpt)
            
            For iIndex = 1 To iEquipment
                lTotal = lTotal + FileSOClientEquipment(DEVIO_EQUIPMENT, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_BOOL, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_HISTORICAL, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_FILE, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_DAY_TIME, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_BLOC, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_LOGICAL, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_ALARM, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_PHYSICAL, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_COUNTER, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_CHRONOMETER, rsEqpt(COL_MNEMO_EQ), rsEqpt(COL_ID_EQ), lNbItem, sItem(), lItem)
                
                'si 2500 item atteinds
                If lNbItem > 2500 Then
                    Call FileSOClientGroup(lNbGroup, lNbItem, sItem())
                End If
                
                rsEqpt.MoveNext
            Next iIndex
            
            lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_LOGICAL, "", 0, lNbItem, sItem(), lItem)
            lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_ALARM, "", 0, lNbItem, sItem(), lItem)
            lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_PHYSICAL, "", 0, lNbItem, sItem(), lItem)
            lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_COUNTER, "", 0, lNbItem, sItem(), lItem)
            lTotal = lTotal + FileSOClientEquipment(DEVIO_DATA_CHRONOMETER, "", 0, lNbItem, sItem(), lItem)
            
            
            'fin du dernier groupe
            If lNbItem > 0 Then
                Call FileSOClientGroup(lNbGroup, lNbItem, sItem())
            End If
            
            'fin du fichier avec nombre reel de groupes
            lReturn = DevioSOClientEndVB(G_TabProjets(G_IndProjetSelect).szRepCompile, lNbGroup)
        End If
        
        If lReturn = 0 Then
            Call MsgBox(LoadResString(5770) & LoadResString(5771) _
                & Chr(13) & LoadResString(5774) & lNbGroup _
                & Chr(13) & LoadResString(5775) & lTotal, vbInformation, LoadResString(5773))
        Else
            Call MsgBox(LoadResString(5770) & LoadResString(5772), vbCritical, LoadResString(5773))
        End If
    End If

End Sub

Public Sub MajTableLink(lID As Long, iType As Integer, fieldType As String, fieldID As String, Table As String, oldType As Integer)
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long, i As Long

    ' si oldType non renseigne: suppression sinon modification de type
    If oldType <> DEVIO_UNSIGNIFIANT_VBINT Then
        szReq = SELECTFROM & Table & WHERE & fieldID & EQUAL & lID & _
                ET & fieldType & EQUAL & oldType
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For i = 1 To lCount
                rs.Edit
                rs(fieldType) = iType
                rs.Update
                rs.MoveNext
            Next i
        End If
    Else
        If fieldType = "" Then
            'table spécifique ! (ex: link histo)
            szReq = DELETEFROM & Table & WHERE & fieldID & EQUAL & lID
        Else
            szReq = DELETEFROM & Table & WHERE & fieldID & EQUAL & lID & _
                    ET & fieldType & EQUAL & iType
        End If
        
        'suppression
        G_TabProjets(G_IndProjetSelect).DbProjet.Execute (szReq)
    End If
    
End Sub

Public Sub MajTableLinkAlarmSource(lID As Long, iType As Integer, oldType As Integer)
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long, i As Long
Dim bDel As Boolean
Dim sDico As INFO_DICO

    bDel = False
    
    ' si oldType non renseigne: suppression sinon modification de type
    If oldType <> DEVIO_UNSIGNIFIANT_VBINT Then
        'si changement de type
        If oldType <> iType Then
            'si passage ana->log ou log->ana
            If oldType = DEVIO_DATA_BOOL Or iType = DEVIO_DATA_BOOL Then
                'suppression de la variable
                bDel = True
            Else
                'modification du type
                szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_SOURCEID_VARALARM & EQUAL & lID & _
                        ET & COL_SOURCETYPE_VARALARM & EQUAL & oldType
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                lCount = rsCount(rs)
                If lCount > 0 Then
                    For i = 1 To lCount
                        rs.Edit
                        rs(COL_SOURCETYPE_VARALARM) = iType
                        
                        sDico.szMnemo = rs(COL_MNEMO_VARALARM)
                        sDico.lNumEq = rs(COL_IDEQ_VARALARM)
                        Call RechercheInfoDico(sDico)
                        
                        rs.Update
                        
                        'modif enregistrement binaire !!!
                        Call MajBDBinVarAlarm(sDico)
                        
                        rs.MoveNext
                    Next i
                End If
            End If
        End If
        
    Else
        'suppression des alarmes ayant pour source l'entite en cours d'edition
        bDel = True
    End If
    
    If bDel = True Then
        szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_SOURCEID_VARALARM & EQUAL & lID & _
                ET & COL_SOURCETYPE_VARALARM & EQUAL & iType
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For i = 1 To lCount
                Call DeleteVarAlarm(rs(COL_ID_VARALARM))
                rs.MoveNext
            Next i
        End If
    End If
    
End Sub

Public Sub MajTableLinkAlarmMask(lID As Long, iType As Integer, oldType As Integer)
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long, i As Long
Dim bDel As Boolean
Dim sDico As INFO_DICO
Dim iTypeDel As Integer
Dim bSnmp As Boolean

    bDel = False
    
    ' si oldType non renseigne: suppression sinon modification de type
    If oldType <> DEVIO_UNSIGNIFIANT_VBINT Then
        'si changement de type, log->ana normalement
        If oldType <> iType Then
            'si passage log->ana
            If oldType = DEVIO_DATA_BOOL Then
                'suppression du masquage
                bDel = True
                iTypeDel = oldType
            End If
        End If
    Else
        'suppression des masquages des alarmes ayant pour source l'entite en cours d'edition
        bDel = True
        iTypeDel = iType
    End If
    
    If bDel = True Then
        szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_MASKID_VARALARM & EQUAL & lID & _
                ET & COL_MASKTYPE_VARALARM & EQUAL & iTypeDel
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For i = 1 To lCount
                rs.Edit
                rs(COL_MASKTYPE_VARALARM) = 0
                rs(COL_MASKID_VARALARM) = 0
                
                sDico.szMnemo = rs(COL_MNEMO_VARALARM)
                sDico.lNumEq = rs(COL_IDEQ_VARALARM)
                Call RechercheInfoDico(sDico)
                
                rs.Update
                
                'modif enregistrement binaire !!!
                Call MajBDBinVarAlarm(sDico)
                
                rs.MoveNext
            Next i
        End If
    End If
    
End Sub


Public Function UpdateEquationTable(szMnemoOld As String, szMnemoNew As String, szTable As String, szField As String)
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim i As Integer
Dim c As Integer
Dim szEquation As String
Dim iSize As Integer
Dim szStart As String
Dim szEnd As String

    If szMnemoOld <> szMnemoNew Then
        szReq = SELECTFROM & szTable & WHERE & szField & ISLIKE & "*" & szMnemoOld & "*" & """"
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        iCount = rsCount(rs)
        If iCount > 0 Then
            For i = 1 To iCount
                szEquation = rs(szField)
                iSize = Len(szEquation) - Len(szMnemoOld) + 1
                c = 1
                While (c <= iSize)
                        If Mid(szEquation, c, Len(szMnemoOld)) = szMnemoOld Then
                            Select Case c
                            Case 1
                                szStart = ""
                                szEnd = Mid(szEquation, Len(szMnemoOld) + 1)
                            Case iSize
                                szStart = Mid(szEquation, 1, Len(szEquation) - Len(szMnemoOld))
                                szEnd = ""
                            Case Else
                                szStart = Mid(szEquation, 1, c - 1)
                                szEnd = Mid(szEquation, c + Len(szMnemoOld))
                            End Select
                            'repart du debut (membres multiples ?)
                            c = 0
                            szEquation = szStart & szMnemoNew & szEnd
                            iSize = Len(szEquation) - Len(szMnemoOld) + 1
                        End If
                    c = c + 1
                Wend
                
                rs.Edit
                rs(szField) = szEquation
                rs.Update
                rs.MoveNext
            Next i
        End If
    End If
    
End Function

Public Function UpdateEquation(szMnemoOld As String, szMnemoNew As String, equipement As Boolean)
Dim szOld As String
Dim szNew As String

    If equipement = True Then
        szOld = " " & szMnemoOld & ":"
        szNew = " " & szMnemoNew & " :"
    Else
        szOld = ":" & szMnemoOld & " "
        szNew = ":" & szMnemoNew & " "
    End If
    
    Call UpdateEquationTable(szOld, szNew, TABLE_VARLOG, COL_EQUATION_VARLOG)
    Call UpdateEquationTable(szOld, szNew, TABLE_VARALARM, COL_EQUATION_VARALARM)
    Call UpdateEquationTable(szOld, szNew, TABLE_VARPHYSI, COL_EQUATION_VARPHYSI)
    Call UpdateEquationTable(szOld, szNew, TABLE_VARCOMPTEUR, COL_EQUATION_VARCOMPTEUR)
    Call UpdateEquationTable(szOld, szNew, TABLE_VARCHRONO, COL_STARTEQUATION_VARCHRONO)
    Call UpdateEquationTable(szOld, szNew, TABLE_VARCHRONO, COL_STOPEQUATION_VARCHRONO)
    
End Function
