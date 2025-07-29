Attribute VB_Name = "GestionBdBin"
Option Explicit

'structure compil dynamique
Public Type INFO_DICO
    lHandle As Long
    szMnemo As String
    lNumType As Long
    usType As Integer
    lNumEq As Long
    lNumBloc As Long
    lNumTypeInterne As Long
    szDescription As String
    bSnmp As Boolean
End Type



Function RechercheInfoDico(stDico As INFO_DICO)
Dim Texte As String
Dim cpt As Integer
Dim VntTempo As Variant
Dim bRetour As Boolean
Dim RstProjet  As Recordset

    bRetour = True
    'recherche dans la table les infos de l'enreg concerne
    If (stDico.szMnemo <> CHAINE_VIDE) Then
        Texte = "SELECT * FROM " & TABLE_DICO _
                & " WHERE " & COL_NUMEQ_DICO & " = " & stDico.lNumEq _
                & " AND " & COL_MNEMO_DICO & " ='" & stDico.szMnemo & "'"
        Set RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = RstProjet.RecordCount
        If (cpt > 0) Then
            VntTempo = RstProjet(COL_HANDLE_DICO)
            If IsNull(VntTempo) Then
                stDico.lHandle = DEVIO_UNSIGNIFIANT_L
            Else
                stDico.lHandle = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_TYPE_DICO)
            If IsNull(VntTempo) Then
                stDico.usType = DEVIO_MAX_OBJECTS
            Else
                stDico.usType = CInt(VntTempo)
            End If
            VntTempo = RstProjet(COL_NUMTYPE_DICO)
            If IsNull(VntTempo) Then
                stDico.lNumType = DEVIO_UNSIGNIFIANT_L
            Else
                stDico.lNumType = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_NUMBLOC_DICO)
            If IsNull(VntTempo) Then
                stDico.lNumBloc = DEVIO_UNSIGNIFIANT_L
            Else
                stDico.lNumBloc = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_NUMTYPEINTERNE_DICO)
            If IsNull(VntTempo) Then
                stDico.lNumTypeInterne = DEVIO_UNSIGNIFIANT_L
            Else
                stDico.lNumTypeInterne = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_SNMP_DICO)
            If IsNull(VntTempo) Then
                stDico.bSnmp = False
            Else
                stDico.bSnmp = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_DESCRIPTION_DICO)
            If IsNull(VntTempo) Then
                stDico.szDescription = CHAINE_VIDE
            Else
                stDico.szDescription = CStr(VntTempo)
            End If
            
            'securite
            If (stDico.lHandle = DEVIO_UNSIGNIFIANT_L) Or _
                (stDico.usType = DEVIO_MAX_OBJECTS) Or _
                (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                stDico.lHandle = DEVIO_UNSIGNIFIANT_L
                stDico.usType = DEVIO_MAX_OBJECTS
                stDico.lNumType = DEVIO_UNSIGNIFIANT_L
                stDico.lNumBloc = DEVIO_UNSIGNIFIANT_L
                bRetour = False
            End If
        Else
            stDico.lHandle = DEVIO_UNSIGNIFIANT_L
            stDico.usType = DEVIO_MAX_OBJECTS
            stDico.lNumType = DEVIO_UNSIGNIFIANT_L
            stDico.lNumBloc = DEVIO_UNSIGNIFIANT_L
            bRetour = False
        End If
    Else
        stDico.lHandle = DEVIO_UNSIGNIFIANT_L
        stDico.usType = DEVIO_MAX_OBJECTS
        stDico.lNumType = DEVIO_UNSIGNIFIANT_L
        stDico.lNumBloc = DEVIO_UNSIGNIFIANT_L
        bRetour = False
    End If
    RechercheInfoDico = bRetour
End Function

Function MajInfoDico(stDico As INFO_DICO, bNouveau As Boolean) As Boolean
Dim Texte As String
Dim cpt As Integer
Dim RstProjet As Recordset
Dim bRetour As Boolean
Dim lIndice As Long
Dim lNbEnreg As Long
Dim TabDico(1) As DEVIODBDICO
Dim lRetour As Long
Dim TabDesc(1) As DEVIODBDESCRIPTION

    'si nouvel enreg
    If (bNouveau) Then
        Set RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
        RstProjet.AddNew
        RstProjet(COL_MNEMO_DICO) = stDico.szMnemo
        RstProjet(COL_TYPE_DICO) = stDico.usType
        RstProjet(COL_NUMTYPE_DICO) = stDico.lNumType
        
        'EQPT: stocke le n° d'eqpt
        RstProjet(COL_NUMEQ_DICO) = stDico.lNumEq
        
        RstProjet(COL_NUMBLOC_DICO) = stDico.lNumBloc
        RstProjet(COL_NUMTYPEINTERNE_DICO) = stDico.lNumTypeInterne
        RstProjet(COL_HANDLE_DICO) = stDico.lHandle
        RstProjet(COL_DESCRIPTION_DICO) = stDico.szDescription
        RstProjet(COL_SNMP_DICO) = stDico.bSnmp
        RstProjet.Update
        bRetour = True
    Else
        'maj de la table
        Texte = "SELECT * FROM " & TABLE_DICO & " WHERE " _
            & COL_HANDLE_DICO & "= " & stDico.lHandle
        Set RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = RstProjet.RecordCount
        If cpt > 0 Then
            RstProjet.MoveLast
            RstProjet.Edit
            RstProjet(COL_MNEMO_DICO) = stDico.szMnemo
            RstProjet(COL_TYPE_DICO) = stDico.usType
            RstProjet(COL_NUMTYPE_DICO) = stDico.lNumType
            
            'EQPT: stocke le n° d'eqpt
            RstProjet(COL_NUMEQ_DICO) = stDico.lNumEq
            'RstProjet(COL_NUMEQ_DICO) = stDico.lNumType
        
            RstProjet(COL_HANDLE_DICO) = stDico.lHandle
            RstProjet(COL_NUMBLOC_DICO) = stDico.lNumBloc
            RstProjet(COL_NUMTYPEINTERNE_DICO) = stDico.lNumTypeInterne
            RstProjet(COL_DESCRIPTION_DICO) = stDico.szDescription
            RstProjet(COL_SNMP_DICO) = stDico.bSnmp
            RstProjet.Update
            bRetour = True
        Else
            bRetour = False
        End If
    End If
    If (bRetour) Then
        lRetour = DevIODBVBTRInitConfiguration(G_TabProjets(G_IndProjetSelect).szRepCompile)
        lIndice = stDico.lHandle
        lNbEnreg = 1
        TabDico(0).lHandle = stDico.lHandle
        TabDico(0).lNumType = stDico.lNumType
        TabDico(0).pszBlock = CHAINE_VIDE
        TabDico(0).pszEquipment = RenseigneNomEq(stDico.lNumEq)
        TabDico(0).usType = stDico.usType
        TabDesc(0).pszDescription = stDico.szDescription
        If (stDico.szMnemo = MNEMO_DICO_SUPPRIME) Then
            TabDico(0).pszNom = CHAINE_VIDE
        Else
            TabDico(0).pszNom = stDico.szMnemo
        End If
        'maj du fic dico bin
        lRetour = DevIODBVBTRCreateDico(lIndice, lNbEnreg, TabDico(0))
        If (lRetour <> 0) Then
            bRetour = False
        End If
        'maj du fic description bin
        lRetour = DevIODBVBTRCreateDescription(lIndice, lNbEnreg, TabDesc(0))
        If (lRetour <> 0) Then
            bRetour = False
        End If
    End If
    MajInfoDico = bRetour
End Function
Function RechercheIndiceDico(stDico As INFO_DICO) As Boolean
Dim Texte As String
Dim cpt As Long
Dim RstProjet As Recordset
Dim bNouveau As Boolean
Dim VntTempo As Variant
Dim lMax As Long

    'rechercher si emplacement de libre dans le type
    Texte = "SELECT * FROM " & TABLE_DICO & " WHERE " _
        & COL_MNEMO_DICO & "='" & MNEMO_DICO_SUPPRIME & "'" & _
        " AND " & COL_TYPE_DICO & " = " & stDico.usType _
        & " ORDER BY " & COL_NUMTYPE_DICO
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = RstProjet.RecordCount
    If cpt > 0 Then
        VntTempo = RstProjet(COL_HANDLE_DICO)
        If IsNull(VntTempo) Then
            stDico.lHandle = DEVIO_UNSIGNIFIANT_L
        Else
            stDico.lHandle = CLng(VntTempo)
        End If
        VntTempo = RstProjet(COL_NUMTYPE_DICO)
        If IsNull(VntTempo) Then
            stDico.lNumType = DEVIO_UNSIGNIFIANT_L
        Else
            stDico.lNumType = CLng(VntTempo)
        End If
        bNouveau = False
    Else
        'lhandle = nb total d'enreg
        'Set RstProjet = _
        'G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
        'cpt = RstProjet.RecordCount
        'If cpt > 0 Then
        '    RstProjet.MoveLast
        '    cpt = RstProjet.RecordCount
        '    stDico.lHandle = cpt
        'Else
        '    stDico.lHandle = 0
        'End If
        
        Texte = SELECTMAX & COL_HANDLE_DICO & ASMAXFROM & TABLE_DICO
        Set RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        
        If rsCount(RstProjet) > 0 Then
            If IsNull(RstProjet!lMax) = True Then
                lMax = 0
            Else
                lMax = RstProjet!lMax
            End If
        Else
            lMax = 0
        End If
        
        stDico.lHandle = lMax + 1
        
        'lNumtype = nb total d'enreg dans ce type
        Texte = "SELECT * FROM " & TABLE_DICO & " WHERE " _
            & COL_TYPE_DICO & " =" & stDico.usType
        Set RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cpt = RstProjet.RecordCount
        If cpt > 0 Then
            RstProjet.MoveLast
            cpt = RstProjet.RecordCount
            stDico.lNumType = cpt
        Else
            stDico.lNumType = 0
        End If
        bNouveau = True
    End If
RechercheIndiceDico = bNouveau
End Function

Function SupprimeInfoDico(szMnemo, lIDEq)
Dim stDico As INFO_DICO
Dim bRetour As Boolean

    stDico.szMnemo = szMnemo
    stDico.lNumEq = lIDEq
    bRetour = RechercheInfoDico(stDico)
    stDico.szMnemo = MNEMO_DICO_SUPPRIME
    bRetour = MajInfoDico(stDico, False)
    
    SupprimeInfoDico = stDico.lNumType
End Function

Public Sub MajTabSnmp(ByVal lNumEq As Long, ByVal lNumBloc As Long, ByVal lNumType As Long, ByVal usType As Integer, ByVal bExiste As Boolean, _
                        szAdr As String, szMnemo As String, szDesc As String)
    
    'affectation au tableau
    G_TabSnmp(G_CptSnmp).bExiste = bExiste
    G_TabSnmp(G_CptSnmp).usIdType = lNumType
    G_TabSnmp(G_CptSnmp).usType = usType
    G_TabSnmp(G_CptSnmp).szAdr = szAdr
    G_TabSnmp(G_CptSnmp).szMnemo = szMnemo
    G_TabSnmp(G_CptSnmp).szDesc = szDesc
    G_TabSnmp(G_CptSnmp).usIDBloc = lNumBloc
    G_TabSnmp(G_CptSnmp).usIDEq = lNumEq
    
    'incrementer le compteur snmp
    G_CptSnmp = G_CptSnmp + 1
    
End Sub

Public Function MajBDBinDonnees(stDico As INFO_DICO)
Dim szReq As String
Dim rs As Recordset
Dim rsDico As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iReturn As Integer
Dim TabDonnees() As DEVIODBDONNEES
Dim IDDonnees As Long
Dim VntTempo As Variant
Dim IDEq As Long
Dim NomEq As String
Dim IDBloc As Long
Dim NomBloc As String
Dim TypeDonnees As Integer
Dim Demarrage As Integer

    iReturn = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'l'orderby permet de traiter les donnees unitaires et par type, avant les tableaux (et les strings indirectement)
        szReq = SELECTFROM & TABLE_DONNEES & ORDERBY & COL_NBELT_DONNEES & ORDERNEXT & COL_TYPE_DONNEES & ORDERNEXT & COL_ID_DONNEES
    Else
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                COL_MNEMO_DONNEES & "='" & stDico.szMnemo & "'" & ET & _
                COL_IDEQ_DONNEES & EQUAL & stDico.lNumEq
    End If
    
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    If lCount > 0 Then
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            ReDim Preserve G_TabSnmp(G_CptSnmp + lCount)
        End If
        ReDim TabDonnees(lCount)
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            FrmCompile.ListMessage.AddItem ("=======================================")
            FrmCompile.ListMessage.AddItem ("")
        End If
        For lIndex = 0 To lCount - 1
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                FrmCompile.ListMessage.RemoveItem (FrmCompile.ListMessage.ListCount - 1)
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5602)) & CH_SPACE & CStr(lIndex + 1) & " / " & CStr(lCount))
                FrmCompile.ListMessage.ListIndex = FrmCompile.ListMessage.ListCount - 1
            End If
            'ID
            VntTempo = rs(COL_ID_DONNEES)
            If IsNull(VntTempo) Then
                IDDonnees = 0
            Else
                IDDonnees = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = rs(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).pszNom = CHAINE_VIDE
            Else
                TabDonnees(lIndex).pszNom = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = rs(COL_ADRESSE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).pszAdresse = CHAINE_VIDE
            Else
                TabDonnees(lIndex).pszAdresse = CStr(VntTempo)
            End If
            
            'param
            VntTempo = rs(COL_PARAMETER_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).pszParam = CHAINE_VIDE
            Else
                TabDonnees(lIndex).pszParam = CStr(VntTempo)
            End If
            
            'description
            VntTempo = rs(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).pszDescription = CHAINE_VIDE
            Else
                TabDonnees(lIndex).pszDescription = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = rs(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).bOpc = 0
            Else
                TabDonnees(lIndex).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = rs(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).bDDE = 0
            Else
                TabDonnees(lIndex).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = rs(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).bArchive = 0
            Else
                TabDonnees(lIndex).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = rs(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).bSnmp = 0
            Else
                TabDonnees(lIndex).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = rs(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).usEvt = 0
            Else
                TabDonnees(lIndex).usEvt = CInt(VntTempo)
            End If
            
            'demarrage
            VntTempo = rs(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabDonnees(lIndex).shDemFroid = Demarrage
            Case Else
                TabDonnees(lIndex).shDemFroid = 0
            End Select
            
            'Valeur de demarrage
            VntTempo = rs(COL_DEMVALINIT_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).dValDem = 0
            Else
                TabDonnees(lIndex).dValDem = CDbl(VntTempo)
            End If
            
            'Delta
            VntTempo = rs(COL_DELTA_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).dDelta = 0
            Else
                TabDonnees(lIndex).dDelta = CDbl(VntTempo)
            End If
            
            'periode
            VntTempo = rs(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).lPeriode = 0
            Else
                TabDonnees(lIndex).lPeriode = CLng(VntTempo)
            End If
            
            'type
            VntTempo = rs(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).usType = 0
            Else
                TabDonnees(lIndex).usType = CInt(VntTempo)
            End If
            'nb elt
            VntTempo = rs(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).usNbElt = 0
            Else
                TabDonnees(lIndex).usNbElt = CInt(VntTempo)
            End If
            
            'type IO E,S,ES
            VntTempo = rs(COL_IOTYPE_DONNEES)
            If IsNull(VntTempo) Then
                TabDonnees(lIndex).usIOType = 0
            Else
                TabDonnees(lIndex).usIOType = CInt(VntTempo)
            End If
            
            'Num eq (Dico)
            VntTempo = rs(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            'recupere le nom de l'eq
            NomEq = RenseigneNomEq(IDEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
            Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rsDico) > 0 Then
                VntTempo = rsDico(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabDonnees(lIndex).lNumEq = DEVIO_UNSIGNIFIANT_L
                Else
                    TabDonnees(lIndex).lNumEq = CLng(VntTempo)
                End If
            End If
            
            'rechercher dans la table DICO L'indice du bloc select.
            VntTempo = rs(COL_IDBLOC_DONNEES)
            If IsNull(VntTempo) Then
                IDBloc = 0
            Else
                IDBloc = CLng(VntTempo)
            End If
            
            'si donnees appartenant a un bloc
            If (IDBloc > 0) Then
                'renseigne le nom du bloc
                NomBloc = RenseigneNomBloc(IDBloc)
                
                'rechercher dans la table DICO L'id du bloc select.
                szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomBloc & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_BLOC _
                        & " AND " & COL_NUMEQ_DICO & " = " & IDEq
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) > 0 Then
                    VntTempo = rsDico(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabDonnees(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
                    Else
                        TabDonnees(lIndex).lNumBloc = CLng(VntTempo)
                    End If
                End If
            Else
                TabDonnees(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
            End If
            
            'handle
            If stDico.lNumType = DEVIO_UNSIGNIFIANT_L Then
                'Attention si type tableau
                If (TabDonnees(lIndex).usNbElt > 1) And (TabDonnees(lIndex).usType <> DEVIO_DATA_STRING) Then
                    TypeDonnees = DEVIO_DATA_ARRAY
                Else
                    TypeDonnees = TabDonnees(lIndex).usType
                End If
                
                szReq = SELECTFROM & TABLE_DICO & WHERE & _
                        COL_TYPE_DICO & EQUAL & TypeDonnees & ET & _
                        COL_NUMTYPEINTERNE_DICO & EQUAL & IDDonnees
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) = 1 Then
                    TabDonnees(lIndex).lHandle = rsDico(COL_HANDLE_DICO)
                End If
            Else
                TabDonnees(lIndex).lHandle = stDico.lHandle
            End If
            
            'voir si donnees utilisee en routage
            'rechercher dans la table ROUTDONNEES si l'id existe.
            szReq = "SELECT * FROM " & TABLE_ROUTDONNEES _
                    & " WHERE " & COL_IDSOURCE_ROUTDONNEES & " = " & IDDonnees _
                    & " OR " & COL_IDDESTI_ROUTDONNEES & " = " & IDDonnees
            Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rsDico) > 0 Then
                TabDonnees(lIndex).bRoutage = True
            Else
                TabDonnees(lIndex).bRoutage = False
            End If
            
            DoEvents
            rs.MoveNext
        Next lIndex
        
        'creation du fichier
        iReturn = DevIODBVBTRCreateDonnees(stDico.lNumType, lCount, TabDonnees(0), G_TabProjets(G_IndProjetSelect).bStart)
    
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (iReturn = DEVIO_RETOUR_OK) Then
                'message
                FrmCompile.ListMessage.AddItem ("=======================================")
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5094)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (lCount))
                FrmCompile.ListMessage.AddItem ("=======================================")
            End If
        End If
    End If
    
MajBDBinDonnees = iReturn
End Function

Public Function MajBDBinVarLog(stDico As INFO_DICO)
Dim usRetour As Integer
Dim TabVar() As DEVIODBVARLOG
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptVar  As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String
Dim cpt As Long
Dim rstTmp As Recordset
Dim i As Long
Dim VntTempo As Variant

    usRetour = 0
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_VARLOG & ORDERBY & COL_ID_VARLOG
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                & COL_MNEMO_VARLOG & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_VARLOG & "=" & stDico.lNumEq
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_VARLOG)
            If IsNull(VntTempo) Then
                lIDVar = 0
                TabDico(i).lNumTypeInterne = 0
            Else
                lIDVar = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = lIDVar
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'equation
            VntTempo = RstProjet(COL_EQUATION_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationBin = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = ""
                TabDico(i).szDescription = ""
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).dValDem = 0
            Else
                TabVar(i).dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_VARLOG)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_VARLOG)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_LOGICAL
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            
            DoEvents
            RstProjet.MoveNext
            
        Next i
    End If
    
    'si au moins une entite
    If (CptVar > 0) Then
        'creation du fichier
        usRetour = DevIODBVBTRCreateVarLog(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_LOGICAL
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5100)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinVarLog = usRetour

End Function

Public Function MajBDBinVarAlarm(stDico As INFO_DICO)
Dim usRetour As Integer
Dim TabVar() As DEVIODBVARALARM
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptVar  As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String
Dim cpt As Long
Dim rstTmp As Recordset
Dim i As Long
Dim VntTempo As Variant

    usRetour = 0
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_VARALARM & ORDERBY & COL_ID_VARALARM
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                & COL_MNEMO_VARALARM & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_VARALARM & "=" & stDico.lNumEq
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_VARALARM)
            If IsNull(VntTempo) Then
                lIDVar = 0
                TabDico(i).lNumTypeInterne = 0
            Else
                lIDVar = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = lIDVar
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'equation
            VntTempo = RstProjet(COL_EQUATION_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationBin = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = ""
                TabDico(i).szDescription = ""
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).dValDem = 0
            Else
                TabVar(i).dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_VARALARM)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_VARALARM)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            TabVar(i).usSourceID = GetIdTypeDico(RstProjet(COL_SOURCETYPE_VARALARM), RstProjet(COL_SOURCEID_VARALARM), COL_NUMTYPEINTERNE_DICO)
            TabVar(i).usSourceType = RstProjet(COL_SOURCETYPE_VARALARM)
            TabVar(i).ulSourceHandle = GetHandleDico(RstProjet(COL_SOURCETYPE_VARALARM), RstProjet(COL_SOURCEID_VARALARM), COL_NUMTYPEINTERNE_DICO)
            
            TabVar(i).shOnStateAlarm = RstProjet(COL_ONSTATE_VARALARM)
            TabVar(i).bPulseFront = CBool(RstProjet(COL_PULSEFRONT_VARALARM))
            TabVar(i).bPulseBack = CBool(RstProjet(COL_PULSEBACK_VARALARM))
            TabVar(i).shAcknowledgement = RstProjet(COL_ACK_VARALARM)
            TabVar(i).shEndIntervention = RstProjet(COL_END_VARALARM)
            
            TabVar(i).shSignInferior = RstProjet(COL_SIGNINF_VARALARM)
            If RstProjet(COL_TYPEINF_VARALARM) = DEVIO_UNSIGNIFIANT_VBINT Then
                TabVar(i).dValueInferior = RstProjet(COL_VALUEINF_VARALARM)
                TabVar(i).ulHandleInferior = DEVIO_UNSIGNIFIANT_L
            Else
                TabVar(i).dValueInferior = 0
                TabVar(i).ulHandleInferior = GetHandleDico(RstProjet(COL_TYPEINF_VARALARM), RstProjet(COL_VALUEINF_VARALARM), COL_NUMTYPEINTERNE_DICO)
            End If
            
            TabVar(i).shSignSuperior = RstProjet(COL_SIGNSUP_VARALARM)
            If RstProjet(COL_TYPESUP_VARALARM) = DEVIO_UNSIGNIFIANT_VBINT Then
                TabVar(i).dValueSuperior = RstProjet(COL_VALUESUP_VARALARM)
                TabVar(i).ulHandleSuperior = DEVIO_UNSIGNIFIANT_L
            Else
                TabVar(i).dValueSuperior = 0
                TabVar(i).ulHandleSuperior = GetHandleDico(RstProjet(COL_TYPESUP_VARALARM), RstProjet(COL_VALUESUP_VARALARM), COL_NUMTYPEINTERNE_DICO)
            End If
            
            TabVar(i).usLogicalOperator = RstProjet(COL_OPERATOR_VARALARM)
            TabVar(i).ulDelayAlarmActivation = RstProjet(COL_DELAYON_VARALARM)
            TabVar(i).ulDelayAlarmDeactivation = RstProjet(COL_DELAYOFF_VARALARM)
            TabVar(i).achAlarmMessageActive = RstProjet(COL_MESSAGEON_VARALARM)
            TabVar(i).achAlarmMessageUnactive = RstProjet(COL_MESSAGEOFF_VARALARM)
            
            TabVar(i).usMaskID = GetIdTypeDico(RstProjet(COL_MASKTYPE_VARALARM), RstProjet(COL_MASKID_VARALARM), COL_NUMTYPEINTERNE_DICO)
            If TabVar(i).usMaskID = DEVIO_UNSIGNIFIANT Then
                TabVar(i).usMaskType = DEVIO_UNSIGNIFIANT
                TabVar(i).ulMaskHandle = DEVIO_UNSIGNIFIANT_L
            Else
                TabVar(i).usMaskType = RstProjet(COL_MASKTYPE_VARALARM)
                TabVar(i).ulMaskHandle = GetHandleDico(RstProjet(COL_MASKTYPE_VARALARM), RstProjet(COL_MASKID_VARALARM), COL_NUMTYPEINTERNE_DICO)
            End If
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_VARALARM)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_ALARM
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            
            DoEvents
            RstProjet.MoveNext
            
        Next i
    End If
    
    'si au moins une entite
    If (CptVar > 0) Then
        'creation du fichier
        usRetour = DevIODBVBTRCreateVarAlarm(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_ALARM
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5112)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinVarAlarm = usRetour

End Function

Public Function MajBDBinVarPhy(stDico As INFO_DICO)
Dim usRetour As Integer
Dim TabVar() As DEVIODBVARPHY
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptVar  As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String
Dim cpt As Long
Dim rstTmp As Recordset
Dim i As Long
Dim VntTempo As Variant

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_VARPHYSI & ORDERBY & COL_ID_VARPHYSI
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                & COL_MNEMO_VARPHYSI & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_VARPHYSI & "=" & stDico.lNumEq
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_VARPHYSI)
            If IsNull(VntTempo) Then
                lIDVar = 0
                TabDico(i).lNumTypeInterne = 0
            Else
                lIDVar = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = lIDVar
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'equation
            VntTempo = RstProjet(COL_EQUATION_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationBin = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = TabVar(i).pszDescription
            End If
            
            'delta
            VntTempo = RstProjet(COL_DELTA_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).dDelta = 0
            Else
                TabVar(i).dDelta = CDbl(VntTempo)
            End If
            
            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).dValDem = 0
            Else
                TabVar(i).dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_VARPHYSI)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_VARPHYSI)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_VARPHYSI)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_PHYSICAL
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
    End If
    
    'si au moins une entite
    If (CptVar > 0) Then
        'creation du fichier
        usRetour = DevIODBVBTRCreateVarPhy(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_PHYSICAL
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5101)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    

MajBDBinVarPhy = usRetour
End Function

Public Function MajBDBinVarCpt(stDico As INFO_DICO)
Dim usRetour As Integer
Dim TabVar() As DEVIODBVARCPT
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptVar  As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String
Dim cpt As Long
Dim rstTmp As Recordset
Dim i As Long
Dim VntTempo As Variant
Dim dDelta As Double
Dim dValDem As Double
Dim Y As Integer

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_VARCOMPTEUR & ORDERBY & COL_ID_VARCOMPTEUR
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & " WHERE " _
                & COL_MNEMO_VARCOMPTEUR & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_VARCOMPTEUR & "=" & stDico.lNumEq
    End If

    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                lIDVar = 0
                TabDico(i).lNumTypeInterne = lIDVar
            Else
                lIDVar = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = lIDVar
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'equation
            VntTempo = RstProjet(COL_EQUATION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationBin = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = TabVar(i).pszDescription
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = TabVar(i).pszDescription
            End If
            
            'delta
            VntTempo = RstProjet(COL_DELTA_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                dDelta = 0
            Else
                dDelta = CDbl(VntTempo)
            End If
            '@@@@@ un seul delta au niv de deviostudio
            For Y = 0 To 8
                TabVar(i).adDelta(Y) = dDelta
            Next Y

            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                dValDem = 0
            Else
                dValDem = CDbl(VntTempo)
            End If
            '@@@@@ une seule val def au niv de deviostudio
            For Y = 0 To 8
                TabVar(i).adValDem(Y) = dValDem
            Next Y
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_COUNTER
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
    End If
    
    'si au moins une entite
    If (CptVar > 0) Then
        'creation du fichier
        usRetour = DevIODBVBTRCreateVarCpt(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_COUNTER
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5102)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If

MajBDBinVarCpt = usRetour
End Function

Public Function MajBDBinVarChrono(stDico As INFO_DICO)
Dim usRetour As Integer
Dim TabVar() As DEVIODBVARCHRONO
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptVar  As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String
Dim cpt As Long
Dim rstTmp As Recordset
Dim i As Long
Dim VntTempo As Variant
Dim dDelta As Double
Dim dValDem As Double
Dim Y As Integer

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_VARCHRONO & ORDERBY & COL_ID_VARCHRONO
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_VARCHRONO & " WHERE " _
                & COL_MNEMO_VARCHRONO & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_VARCHRONO & "=" & stDico.lNumEq
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_VARCHRONO)
            If IsNull(VntTempo) Then
                lIDVar = 0
                TabDico(i).lNumTypeInterne = lIDVar
            Else
                lIDVar = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = lIDVar
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'equation debut
            VntTempo = RstProjet(COL_STARTEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationStartBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationStartBin = CStr(VntTempo)
            End If
            
            'equation de fin
            VntTempo = RstProjet(COL_STOPEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).pszEquationStopBin = CHAINE_VIDE
            Else
                TabVar(i).pszEquationStopBin = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = TabVar(i).pszDescription
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = TabVar(i).pszDescription
            End If
            
            'delta
            VntTempo = RstProjet(COL_DELTA_VARCHRONO)
            If IsNull(VntTempo) Then
                dDelta = 0
            Else
                dDelta = CDbl(VntTempo)
            End If
            '@@@@@ un seul delta au niv de deviostudio
            For Y = 0 To 8
                TabVar(i).adDelta(Y) = dDelta
            Next Y

            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_VARCHRONO)
            If IsNull(VntTempo) Then
                dValDem = 0
            Else
                dValDem = CDbl(VntTempo)
            End If
            '@@@@@ une seule val def au niv de deviostudio
            For Y = 0 To 8
                TabVar(i).adValDem(Y) = dValDem
            Next Y
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_VARCHRONO)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_VARCHRONO)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_VARCHRONO)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_CHRONOMETER
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
    End If
    
    'si au moins une entite
    If (CptVar > 0) Then
        'creation du fichier
        usRetour = DevIODBVBTRCreateVarChrono(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_CHRONOMETER
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5103)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If

MajBDBinVarChrono = usRetour
End Function

Public Function MajBDBinFichier(stDico As INFO_DICO)
Dim szReq As String
Dim rs As Recordset
Dim rsDico As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iReturn As Integer
Dim TabFichier() As DEVIODBFICHIER
Dim IDFichier As Long
Dim VntTempo As Variant
Dim IDBloc As Long
Dim NomBloc As String
Dim IDEq As Long
Dim NomEq As String

    iReturn = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        szReq = SELECTFROM & TABLE_FICHIERS & ORDERBY & COL_ID_FICHIERS
    Else
        szReq = SELECTFROM & TABLE_FICHIERS & WHERE & _
                COL_MNEMO_FICHIERS & "='" & stDico.szMnemo & "'" & ET & _
                COL_IDEQ_FICHIERS & EQUAL & stDico.lNumEq
    End If
    
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    If lCount > 0 Then
        ReDim TabFichier(lCount)
        For lIndex = 0 To lCount - 1
            'ID
            VntTempo = rs(COL_ID_FICHIERS)
            If IsNull(VntTempo) Then
                IDFichier = 0
            Else
                IDFichier = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = rs(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszNom = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszNom = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = rs(COL_ADRESSE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszAdresse = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszAdresse = CStr(VntTempo)
            End If
            
            'parameter
            VntTempo = rs(COL_PARAMETER_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszParam = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszParam = CStr(VntTempo)
            End If
            
            'description
            VntTempo = rs(COL_DESCRIPTION_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszDescription = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszDescription = CStr(VntTempo)
            End If
            
            'fichier source
            VntTempo = rs(COL_DIRSOURCE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszFichierSource = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszFichierSource = CStr(VntTempo)
            End If
            
            'fichier desti
            VntTempo = rs(COL_DIRDESTI_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).pszFichierEq = CHAINE_VIDE
            Else
                TabFichier(lIndex).pszFichierEq = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = rs(COL_OPC_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).bOpc = 0
            Else
                TabFichier(lIndex).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = rs(COL_DDE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).bDDE = 0
            Else
                TabFichier(lIndex).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = rs(COL_ARCHIVE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).bArchive = 0
            Else
                TabFichier(lIndex).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = rs(COL_SNMP_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).bSnmp = 0
            Else
                TabFichier(lIndex).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = rs(COL_EVT_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).usEvt = 0
            Else
                TabFichier(lIndex).usEvt = CInt(VntTempo)
            End If
            
            'periode
            VntTempo = rs(COL_PERIODE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).lPeriode = 0
            Else
                TabFichier(lIndex).lPeriode = CLng(VntTempo)
            End If
            
            'type de fichier IO
            VntTempo = rs(COL_IOTYPE_FICHIERS)
            If IsNull(VntTempo) Then
                TabFichier(lIndex).usIOType = 0
            Else
                TabFichier(lIndex).usIOType = CInt(VntTempo)
            End If
            
            'Num eq (Dico)
            VntTempo = rs(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) > 0 Then
                    VntTempo = rsDico(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabFichier(lIndex).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabFichier(lIndex).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabFichier(lIndex).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'voir si donnees utilisee en routage
            'rechercher dans la table ROUTFICHIERS si l'id existe.
            szReq = "SELECT * FROM " & TABLE_ROUTFICHIERS _
                    & " WHERE " & COL_IDSOURCE_ROUTFICHIERS & " = " & IDFichier _
                    & " OR " & COL_IDDESTI_ROUTFICHIERS & " = " & IDFichier
            Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rsDico) > 0 Then
                TabFichier(lIndex).bRoutage = True
            Else
                TabFichier(lIndex).bRoutage = False
            End If
            
            'Num bloc (Dico)
            VntTempo = rs(COL_IDBLOC_FICHIERS)
            If IsNull(VntTempo) Then
                IDBloc = 0
            Else
                IDBloc = CLng(VntTempo)
            End If
            
            'si donnees appartenant a un bloc
            If (IDBloc > 0) Then
                'renseigne le nom du bloc
                NomBloc = RenseigneNomBloc(IDBloc)
                
                'rechercher dans la table DICO L'id du bloc select.
                szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomBloc & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_BLOC _
                        & " AND " & COL_NUMEQ_DICO & " = " & IDEq
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) > 0 Then
                    VntTempo = rsDico(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabFichier(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
                    Else
                        TabFichier(lIndex).lNumBloc = CLng(VntTempo)
                    End If
                End If
            Else
                TabFichier(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
            End If
            
            'si compile complete
            If stDico.lNumType = DEVIO_UNSIGNIFIANT_L Then
                'recup du handle dans la table dico
                szReq = SELECTFROM & TABLE_DICO & WHERE & _
                        COL_TYPE_DICO & EQUAL & DEVIO_DATA_FILE & ET & _
                        COL_NUMTYPEINTERNE_DICO & EQUAL & IDFichier
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) = 1 Then
                    TabFichier(lIndex).lHandle = rsDico(COL_HANDLE_DICO)
                End If
            Else
                TabFichier(lIndex).lHandle = stDico.lHandle
            End If
            
            DoEvents
            rs.MoveNext
        Next lIndex
        
        'creation du fichier
        iReturn = DevIODBVBTRCreateFichier(stDico.lNumType, lCount, TabFichier(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (iReturn = DEVIO_RETOUR_OK) Then
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5097)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (lCount))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
        
MajBDBinFichier = iReturn

End Function

Public Function MajBDBinHisto(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabHisto() As DEVIODBHISTO
Dim TabDico() As TableDico
Dim rstTmp As Recordset
Dim IDHisto As Long
Dim Texte As String
Dim RstProjet As Recordset
Dim CptHisto As Long
Dim VntTempo As Variant
Dim IDEq As Long
Dim NomEq As String
Dim i As Long
Dim cpt As Long

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = SELECTFROM & TABLE_HISTO & ORDERBY & COL_ID_HISTO
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_HISTO & " WHERE " _
                & COL_MNEMO_HISTO & "='" & stDico.szMnemo & "'" _
               & " AND " & COL_IDEQ_HISTO & "=" & stDico.lNumEq
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptHisto = RstProjet.RecordCount
    If (CptHisto > 0) Then
        RstProjet.MoveLast
        CptHisto = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptHisto)
        ReDim TabHisto(CptHisto)
        For i = 0 To CptHisto - 1
            'ID
            VntTempo = RstProjet(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                IDHisto = 0
                TabDico(i).lNumTypeInterne = IDHisto
            Else
                IDHisto = CLng(VntTempo)
                TabDico(i).lNumTypeInterne = IDHisto
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabHisto(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = RstProjet(COL_ADRESSE_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).pszAdresse = CHAINE_VIDE
            Else
                TabHisto(i).pszAdresse = CStr(VntTempo)
            End If
            
            'parameter
            VntTempo = RstProjet(COL_PARAMETER_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).pszParam = CHAINE_VIDE
            Else
                TabHisto(i).pszParam = CStr(VntTempo)
            End If
            
            'rep
            VntTempo = RstProjet(COL_DIRFICHIER_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).pszDossier = CHAINE_VIDE
            Else
                TabHisto(i).pszDossier = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = TabHisto(i).pszDescription
            Else
                TabHisto(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = TabHisto(i).pszDescription
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).bOpc = 0
            Else
                TabHisto(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).bDDE = 0
            Else
                TabHisto(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).bArchive = 0
            Else
                TabHisto(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabHisto(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).usEvt = 0
            Else
                TabHisto(i).usEvt = CInt(VntTempo)
            End If
            
            'periode
            VntTempo = RstProjet(COL_PERIODE_HISTO)
            If IsNull(VntTempo) Then
                TabHisto(i).lPeriode = 0
            Else
                TabHisto(i).lPeriode = CLng(VntTempo)
            End If
            
            'type de fichier IO
            ' @@@@@@@ toujours en Entree
            TabHisto(i).usIOType = 0
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_HISTO)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabHisto(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabHisto(i).lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabHisto(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'num bloc = 0
            TabHisto(i).lNumBloc = 0
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabHisto(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_DATA_HISTORICAL
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabHisto(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
            
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateHisto(stDico.lNumType, CptHisto, TabHisto(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptHisto - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_DATA_HISTORICAL
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                                    DllLoadResString(CLng(5096)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptHisto))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    

MajBDBinHisto = usRetour
End Function

Public Function MajBDBinDatation(stDico As INFO_DICO)
Dim szReq As String
Dim rs As Recordset
Dim rsDico As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iReturn As Integer
Dim TabDatation() As DEVIODBDATATION
Dim IDDatation As Long
Dim VntTempo As Variant
Dim IDBloc As Long
Dim NomBloc As String
Dim IDEq As Long
Dim NomEq As String

    iReturn = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        szReq = SELECTFROM & TABLE_DATATION & ORDERBY & COL_ID_DATATION
    Else
        szReq = SELECTFROM & TABLE_DATATION & WHERE & _
                COL_MNEMO_DATATION & "='" & stDico.szMnemo & "'" & ET & _
                COL_IDEQ_DATATION & EQUAL & stDico.lNumEq
    End If
    
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    If lCount > 0 Then
        ReDim TabDatation(lCount)
        For lIndex = 0 To lCount - 1
            'ID
            VntTempo = rs(COL_ID_DATATION)
            If IsNull(VntTempo) Then
                IDDatation = 0
            Else
                IDDatation = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = rs(COL_MNEMO_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszNom = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszNom = CStr(VntTempo)
            End If
            
            'adresse jour
            VntTempo = rs(COL_ADRJOUR_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrJour = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrJour = CStr(VntTempo)
            End If
            
            'adresse mois
            VntTempo = rs(COL_ADRMOIS_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrMois = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrMois = CStr(VntTempo)
            End If
            
            'adresse annee
            VntTempo = rs(COL_ADRANNEE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrAnnee = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrAnnee = CStr(VntTempo)
            End If
            
            'adresse heure
            VntTempo = rs(COL_ADRHEURE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrHeure = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrHeure = CStr(VntTempo)
            End If
            
            'adresse minute
            VntTempo = rs(COL_ADRMINUTE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrMinute = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrMinute = CStr(VntTempo)
            End If
            
            'adresse seconde
            VntTempo = rs(COL_ADRSECONDE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrSeconde = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrSeconde = CStr(VntTempo)
            End If
            
            'adresse num jour
            VntTempo = rs(COL_ADRNUMJOUR_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrNumJour = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrNumJour = CStr(VntTempo)
            End If
            
            'adresse num semaine
            VntTempo = rs(COL_ADRNUMSEMAINE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszAdrNumSemaine = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszAdrNumSemaine = CStr(VntTempo)
            End If
            
            'parameter
            VntTempo = rs(COL_PARAMETER_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszParam = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszParam = CStr(VntTempo)
            End If
            
            'description
            VntTempo = rs(COL_DESCRIPTION_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).pszDescription = CHAINE_VIDE
            Else
                TabDatation(lIndex).pszDescription = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = rs(COL_OPC_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).bOpc = 0
            Else
                TabDatation(lIndex).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = rs(COL_DDE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).bDDE = 0
            Else
                TabDatation(lIndex).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = rs(COL_ARCHIVE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).bArchive = 0
            Else
                TabDatation(lIndex).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = rs(COL_SNMP_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).bSnmp = 0
            Else
                TabDatation(lIndex).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = rs(COL_EVT_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).usEvt = 0
            Else
                TabDatation(lIndex).usEvt = CInt(VntTempo)
            End If
            
            'periode
            VntTempo = rs(COL_PERIODE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).lPeriode = 0
            Else
                TabDatation(lIndex).lPeriode = CLng(VntTempo)
            End If
            
            'type de datation IO
            VntTempo = rs(COL_IOTYPE_DATATION)
            If IsNull(VntTempo) Then
                TabDatation(lIndex).usIOType = 0
            Else
                TabDatation(lIndex).usIOType = CInt(VntTempo)
            End If
            
            'Num eq (Dico)
            VntTempo = rs(COL_IDEQ_DATATION)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            'recupere le nom de l'eq
            NomEq = RenseigneNomEq(IDEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
            Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rsDico) > 0 Then
                VntTempo = rsDico(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabDatation(lIndex).lNumEq = DEVIO_UNSIGNIFIANT_L
                Else
                    TabDatation(lIndex).lNumEq = CLng(VntTempo)
                End If
            End If
            
            'Num bloc (Dico)
            VntTempo = rs(COL_IDBLOC_DATATION)
            If IsNull(VntTempo) Then
                IDBloc = 0
            Else
                IDBloc = CLng(VntTempo)
            End If
            
            'si donnees appartenant a un bloc
            If (IDBloc > 0) Then
                'renseigne le nom du bloc
                NomBloc = RenseigneNomBloc(IDBloc)
                
                'rechercher dans la table DICO L'id du bloc select.
                szReq = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomBloc & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_BLOC _
                        & " AND " & COL_NUMEQ_DICO & " = " & IDEq
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) > 0 Then
                    VntTempo = rsDico(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabDatation(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
                    Else
                        TabDatation(lIndex).lNumBloc = CLng(VntTempo)
                    End If
                End If
            Else
                TabDatation(lIndex).lNumBloc = DEVIO_UNSIGNIFIANT
            End If
            
            'si compile complete
            If stDico.lNumType = DEVIO_UNSIGNIFIANT_L Then
                'recup du handle dans la table dico
                szReq = SELECTFROM & TABLE_DICO & WHERE & _
                        COL_TYPE_DICO & EQUAL & DEVIO_DATA_DAY_TIME & ET & _
                        COL_NUMTYPEINTERNE_DICO & EQUAL & IDDatation
                Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rsDico) = 1 Then
                    TabDatation(lIndex).lHandle = rsDico(COL_HANDLE_DICO)
                End If
            Else
                TabDatation(lIndex).lHandle = stDico.lHandle
            End If
            
            DoEvents
            rs.MoveNext
        Next lIndex
        
        'creation du fichier
        iReturn = DevIODBVBTRCreateDatation(stDico.lNumType, lCount, TabDatation(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (iReturn = DEVIO_RETOUR_OK) Then
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5244)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (lCount))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinDatation = iReturn

End Function

Public Function MajBDBinBlocElement(stBloc As DEVIODBBLOC, stDico As INFO_DICO, bDelete As Boolean) As Long
Dim szReq As String
Dim rs As Recordset
Dim lIndex As Integer
Dim sElement() As DEVIODBBLOCELEMENT

    If bDelete = True Then
        ReDim sElement(stBloc.lNbElts)
        stBloc.lNbElts = -1
    Else
        szReq = SELECTFROM & TABLE_DICO & WHERE & _
                COL_NUMBLOC_DICO & EQUAL & stDico.lNumTypeInterne & ET & _
                COL_NUMEQ_DICO & EQUAL & stDico.lNumEq & ET & _
                COL_TYPE_DICO & NOTEQUAL & DEVIO_BLOC & ET & _
                COL_MNEMO_DICO & NOTEQUAL & CH_2COTES & MNEMO_DICO_SUPPRIME & CH_2COTES & _
                ORDERBY & COL_TYPE_DICO & ORDERNEXT & COL_NUMTYPE_DICO
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        stBloc.lNbElts = rsCount(rs)
        ReDim sElement(stBloc.lNbElts)
        If stBloc.lNbElts > 0 Then
            For lIndex = 0 To stBloc.lNbElts - 1
                sElement(lIndex).lObjectType = rs(COL_TYPE_DICO)
                sElement(lIndex).lObjectNumber = rs(COL_NUMTYPE_DICO)
                rs.MoveNext
            Next lIndex
        Else
            'il y a toujours au moins 1 element, meme insignifiant
            sElement(0).lObjectType = DEVIO_UNSIGNIFIANT_L
            sElement(0).lObjectNumber = DEVIO_UNSIGNIFIANT_L
            ' nombre d'element a 0 traite par la DLL C
        End If
    End If
    
    MajBDBinBlocElement = DevIODBVBTRCreateBlocSingle(stDico.lNumType, stBloc, stBloc.lNbElts, sElement(0))
    
End Function

Public Function MajBDBinBlocSingle(lIDBloc As Long, Optional bDelete As Boolean = False)
Dim szReq As String
Dim rs As Recordset
Dim rsDico As Recordset
Dim stBloc As DEVIODBBLOC
Dim stDico As INFO_DICO
Dim VntTempo As Variant
Dim lIDEq As Long
Dim iReturn As Integer

    szReq = SELECTFROM & TABLE_BLOCS & WHERE & COL_ID_BLOCS & EQUAL & lIDBloc
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        VntTempo = rs(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.pszNom = CHAINE_VIDE
        Else
            stBloc.pszNom = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRESSE_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.pszAdresse = CHAINE_VIDE
        Else
            stBloc.pszAdresse = CStr(VntTempo)
        End If
        VntTempo = rs(COL_PARAMETER_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.pszParam = CHAINE_VIDE
        Else
            stBloc.pszParam = CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.pszDescription = CHAINE_VIDE
        Else
            stBloc.pszDescription = CStr(VntTempo)
        End If
        VntTempo = rs(COL_IOTYPE_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.usIOType = 0
        Else
            stBloc.usIOType = CLng(VntTempo)
        End If
        VntTempo = rs(COL_OPC_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.bOpc = False
        Else
            stBloc.bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.bDDE = False
        Else
            stBloc.bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.bArchive = False
        Else
            stBloc.bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.bSnmp = False
        Else
            stBloc.bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.usEvt = 0
        Else
            stBloc.usEvt = CLng(VntTempo)
        End If
        VntTempo = rs(COL_PERIODE_BLOCS)
        If IsNull(VntTempo) Then
            stBloc.lPeriode = 0
        Else
            stBloc.lPeriode = CLng(VntTempo)
        End If
        VntTempo = rs(COL_IDEQ_BLOCS)
        If IsNull(VntTempo) Then
            lIDEq = 0
        Else
            lIDEq = CLng(VntTempo)
        End If
        
        szReq = SELECTFROM & TABLE_DICO & WHERE & _
                COL_NUMTYPEINTERNE_DICO & EQUAL & lIDEq & ET & _
                COL_TYPE_DICO & EQUAL & DEVIO_EQUIPMENT
        Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rsDico) = 1 Then
            stBloc.lNumEq = rsDico(COL_NUMTYPE_DICO)
        End If
        
        stDico.szMnemo = stBloc.pszNom
        stDico.lNumEq = lIDEq
        
        stDico.bSnmp = stBloc.bSnmp
        stDico.lNumBloc = lIDBloc
        stDico.lNumTypeInterne = lIDBloc
        stDico.szDescription = stBloc.pszDescription
        stDico.usType = DEVIO_BLOC
        
        Call RechercheInfoDico(stDico)
        
        stBloc.lHandle = stDico.lHandle
        
        Call DevIODBVBTRInitConfiguration(G_TabProjets(G_IndProjetSelect).szRepCompile)
        MajBDBinBlocSingle = MajBDBinBlocElement(stBloc, stDico, bDelete)
    End If
    
End Function

Public Function MajBDBinEq(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabEq() As DEVIODBEQ
Dim TabDico() As TableDico
Dim IDCanal    As Long
Dim rstTmp As Recordset
Dim i As Long
Dim szAdrSnmp As String
Dim szConnection As String
Dim Texte  As String
Dim RstProjet As Recordset
Dim CptEq As Long
Dim IDEqInterfEq As Long
Dim NomInterfEq As String
Dim NomCanal  As String
Dim IDParamCanal As Long
Dim NomParamCanal As String
Dim VntTempo As Variant
Dim cpt, z As Long

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_EQ & " ORDER BY " & COL_ID_EQ
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_EQ & " WHERE " _
                & COL_MNEMO_EQ & "='" & stDico.szMnemo & "'"
    End If
    
    'ouverture de la table
    'ouvrir la table des eq
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptEq = RstProjet.RecordCount
    If (CptEq > 0) Then
        RstProjet.MoveLast
        CptEq = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptEq)
        ReDim TabEq(CptEq)
        For i = 0 To CptEq - 1
            'ID
            VntTempo = RstProjet(COL_ID_EQ)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_EQ)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabEq(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabEq(i).pszNom = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = RstProjet(COL_ADRESSE_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).pszAdresse = CHAINE_VIDE
            Else
                TabEq(i).pszAdresse = CStr(VntTempo)
            End If
            
            'Parameter
            VntTempo = RstProjet(COL_PARAMETER_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).pszParameter = CHAINE_VIDE
            Else
                TabEq(i).pszParameter = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabEq(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'connexion physique
            VntTempo = RstProjet(COL_CONNECTPHYSI_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).bConnectPhysique = 0
            Else
                TabEq(i).bConnectPhysique = CBool(VntTempo)
            End If
            
            'time out
            VntTempo = RstProjet(COL_TIMEOUT_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).lTimeOut = 0
            Else
                TabEq(i).lTimeOut = CLng(VntTempo)
            End If
            
            'max tentatives
            VntTempo = RstProjet(COL_MAXTENTATIVE_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).usNbMaxTentative = 0
            Else
                TabEq(i).usNbMaxTentative = CLng(VntTempo)
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).bOpc = 0
            Else
                TabEq(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).bDDE = 0
            Else
                TabEq(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).bArchive = 0
            Else
                TabEq(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).bSnmp = 0
            Else
                TabEq(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_EQ)
            If IsNull(VntTempo) Then
                TabEq(i).usEvt = 0
            Else
                TabEq(i).usEvt = CLng(VntTempo)
            End If
            
            'Debut ===================================
            'Num interf eq (Dico)
            VntTempo = RstProjet(COL_IDINTERFEQ_EQ)
            If IsNull(VntTempo) Then
                IDEqInterfEq = 0
            Else
                IDEqInterfEq = CLng(VntTempo)
            End If
            
            If (IDEqInterfEq > 0) Then
                'recupere le nom de l'eq
                NomInterfEq = RenseigneNomInterfEq(IDEqInterfEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabEq(i).lNumInterfEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabEq(i).lNumInterfEq = CLng(VntTempo)
                    End If
                Else
                    TabEq(i).lNumInterfEq = DEVIO_UNSIGNIFIANT_L
                End If
            Else
                TabEq(i).lNumInterfEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            ' recherche des 8 canaux
            For z = 0 To MAX_EQ_CANAUX - 1
                'Debut ===================================
                'Num canal (Dico)
                VntTempo = RstProjet(COL_IDCANAL_EQ & CStr(z + 1))
                If IsNull(VntTempo) Then
                    IDCanal = 0
                Else
                    IDCanal = CLng(VntTempo)
                End If
                
                ' si idcanal = 0 alors pas utilise -> DEVIO_UNSIGNIFIANT
                If IDCanal > 0 Then
                
                    NomCanal = RenseigneNomCanal(IDCanal)
                    
                    'rechercher dans la table DICO L'id du canal select.
                    Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                            & " WHERE " & COL_MNEMO_DICO & " = '" & NomCanal & "'" _
                            & " AND " & COL_TYPE_DICO & " = " & DEVIO_CHANNEL
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_NUMTYPE_DICO)
                        If IsNull(VntTempo) Then
                            TabEq(i).lNumCanal(z) = DEVIO_UNSIGNIFIANT_L
                        Else
                            TabEq(i).lNumCanal(z) = CLng(VntTempo)
                        End If
                    Else
                        TabEq(i).lNumCanal(z) = DEVIO_UNSIGNIFIANT_L
                    End If
                Else
                    TabEq(i).lNumCanal(z) = DEVIO_UNSIGNIFIANT
                End If
                'Fin ===================================
            Next z
            
            'recherche des 8 param canal
            For z = 0 To MAX_EQ_CANAUX - 1
                'Debut ===================================
                'Num param canal (Dico)
                VntTempo = RstProjet(COL_IDPARAMCANAL_EQ & CStr(z + 1))
                If IsNull(VntTempo) Then
                    IDParamCanal = 0
                Else
                    IDParamCanal = CLng(VntTempo)
                End If
                
                ' si idIDParamCanal = 0 alors pas utilise -> DEVIO_UNSIGNIFIANT
                If IDParamCanal > 0 Then
                    NomParamCanal = RenseigneNomParamCanal(IDParamCanal)
                    
                    'rechercher dans la table DICO L'id du canal select.
                    Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                            & " WHERE " & COL_MNEMO_DICO & " = '" & NomParamCanal & "'" _
                            & " AND " & COL_TYPE_DICO & " = " & DEVIO_CHANNEL_PARAMETERS
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        VntTempo = rstTmp(COL_NUMTYPE_DICO)
                        If IsNull(VntTempo) Then
                            TabEq(i).lNumParamCanal(z) = DEVIO_UNSIGNIFIANT_L
                        Else
                            TabEq(i).lNumParamCanal(z) = CLng(VntTempo)
                        End If
                    Else
                        TabEq(i).lNumParamCanal(z) = DEVIO_UNSIGNIFIANT_L
                    End If
                Else
                    TabEq(i).lNumParamCanal(z) = DEVIO_UNSIGNIFIANT
                End If
                'Fin ===================================
            Next z
            
            'recherche des 8 adresses de connexion
            For z = 0 To MAX_EQ_CANAUX - 1
                VntTempo = RstProjet(COL_CONNECTION_EQ & CStr(z + 1))
                If IsNull(VntTempo) Then
                    TabEq(i).pszAdresseTel(z) = CHAINE_VIDE
                Else
                    TabEq(i).pszAdresseTel(z) = CStr(VntTempo)
                End If
            Next z
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabEq(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_EQUIPMENT
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
                TabDico(i).bSnmp = TabEq(i).bSnmp
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabEq(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
            
        Next i
        
        'creation du fichier
        usRetour = DevIODBVBTRCreateEq(stDico.lNumType, CptEq, TabEq(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptEq - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_EQUIPMENT
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'EQPT: stocke le n° d'eqpt
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).lNumTypeInterne
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                                    DllLoadResString(CLng(5072)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptEq))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinEq = usRetour
End Function
Public Function MajBDBinInterfEq(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabInterfEq() As DEVIODBINTERFEQ
Dim TabDico() As TableDico
Dim IDCarteInterfEq  As Long
Dim rstTmp As Recordset
Dim szAdrSnmp As String
Dim Texte As String
Dim RstProjet As Recordset
Dim CptInterfEq As Long
Dim VntTempo As Variant
Dim NomCarteInterfEq As String
Dim i As Long
Dim cpt As Long

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_INTERFEQ & " ORDER BY " & COL_ID_INTERFEQ
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_INTERFEQ & " WHERE " _
                & COL_MNEMO_INTERFEQ & "='" & stDico.szMnemo & "'"
    End If
    
    'ouverture de la table
    'ouvrir la table des interf canal
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInterfEq = RstProjet.RecordCount
    If (CptInterfEq > 0) Then
        RstProjet.MoveLast
        CptInterfEq = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptInterfEq)
        ReDim TabInterfEq(CptInterfEq)
        For i = 0 To CptInterfEq - 1
            'ID
            VntTempo = RstProjet(COL_ID_INTERFEQ)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_INTERFEQ)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabInterfEq(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabInterfEq(i).pszNom = CStr(VntTempo)
            End If
            
            'arg
            VntTempo = RstProjet(COL_ARG_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).pszArguments = CHAINE_VIDE
            Else
                TabInterfEq(i).pszArguments = CStr(VntTempo)
            End If
            
            'fichier
            VntTempo = RstProjet(COL_FICHIER_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).pszFichier = CHAINE_VIDE
            Else
                TabInterfEq(i).pszFichier = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = RstProjet(COL_ADRESSE_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).pszAdresse = CHAINE_VIDE
            Else
                TabInterfEq(i).pszAdresse = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabInterfEq(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'ecran
            VntTempo = RstProjet(COL_ECRAN_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).bEcran = 0
            Else
                TabInterfEq(i).bEcran = CBool(VntTempo)
            End If
            
            'nb max services
            VntTempo = RstProjet(COL_NBMAXSERVICE_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).usNbMaxService = 0
            Else
                TabInterfEq(i).usNbMaxService = CInt(VntTempo)
            End If
            
            'time out
            VntTempo = RstProjet(COL_TIMEOUT_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).lTimeOut = 0
            Else
                TabInterfEq(i).lTimeOut = CLng(VntTempo)
            End If
            
            'max tentatives
            VntTempo = RstProjet(COL_NBMAXTENTATIVE_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).usNbMaxTentative = 0
            Else
                TabInterfEq(i).usNbMaxTentative = CInt(VntTempo)
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).bOpc = 0
            Else
                TabInterfEq(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).bDDE = 0
            Else
                TabInterfEq(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).bArchive = 0
            Else
                TabInterfEq(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabInterfEq(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_INTERFEQ)
            If IsNull(VntTempo) Then
                TabInterfEq(i).usEvt = 0
            Else
                TabInterfEq(i).usEvt = CInt(VntTempo)
            End If
            
            'Debut ===================================
            'Num Carte (Dico)
            VntTempo = RstProjet(COL_IDCARTES_INTERFEQ)
            If IsNull(VntTempo) Then
                IDCarteInterfEq = 0
            Else
                IDCarteInterfEq = CLng(VntTempo)
            End If
            
            If (IDCarteInterfEq > 0) Then
                'recupere le nom de l'eq
                NomCarteInterfEq = RenseigneNomCarte(IDCarteInterfEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomCarteInterfEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_BOARD
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabInterfEq(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabInterfEq(i).lNumCarte = CLng(VntTempo)
                    End If
                Else
                    TabInterfEq(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
                End If
            Else
                TabInterfEq(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'imposition des handles des entites Null
                If i = 0 Then
                    TabInterfEq(i).lHandle = FORCED_HANDLE_NULL_IE
                Else
                    TabInterfEq(i).lHandle = G_lHandleDico
                    ' incremente le handle
                    G_lHandleDico = G_lHandleDico + 1
                End If
                
                TabDico(i).lHandle = TabInterfEq(i).lHandle
                TabDico(i).usType = DEVIO_EQUIPMENT_INTERFACE
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
            Else
                TabInterfEq(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateInterfEq(stDico.lNumType, CptInterfEq, TabInterfEq(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptInterfEq - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_EQUIPMENT_INTERFACE
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                                    DllLoadResString(CLng(5071)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptInterfEq))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinInterfEq = usRetour
End Function

Public Function MajBDBinCanal(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabCanal() As DEVIODBCANAL
Dim TabDico() As TableDico
Dim IDCarteCanal As Long
Dim IDParamCanalCanal  As Long
Dim NomParamCanalCanal  As String
Dim rstTmp As Recordset
Dim szAdrSnmp As String
Dim Texte As String
Dim CptCanal  As Long
Dim RstProjet As Recordset
Dim VntTempo As Variant
Dim NomCarteCanal As String
Dim IDInterfCanalCanal As Long
Dim NomInterfCanalCanal As String
Dim IDInterfEq As Long
Dim NomInterfEq As String
Dim i As Long
Dim cpt As Long
    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_CANAL & " ORDER BY " & COL_ID_CANAL
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_CANAL & " WHERE " _
                & COL_MNEMO_CANAL & "='" & stDico.szMnemo & "'"
    End If
    
    'ouvrir la table des canaux
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptCanal = RstProjet.RecordCount
    If (CptCanal > 0) Then
        RstProjet.MoveLast
        CptCanal = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptCanal)
        ReDim TabCanal(CptCanal)
        For i = 0 To CptCanal - 1
            'id
            VntTempo = RstProjet(COL_ID_CANAL)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_CANAL)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabCanal(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabCanal(i).pszNom = CStr(VntTempo)
            End If
        
            'parameter
            VntTempo = RstProjet(COL_PARAMETER_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParameter = CHAINE_VIDE
            Else
                TabCanal(i).pszParameter = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = RstProjet(COL_ADRESSE_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszAdresse = CHAINE_VIDE
            Else
                TabCanal(i).pszAdresse = CStr(VntTempo)
            End If
            
            'arg
            VntTempo = RstProjet(COL_ARG_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszArg = CHAINE_VIDE
            Else
                TabCanal(i).pszArg = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabCanal(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'Debut ===================================
            'Num Carte (Dico)
            VntTempo = RstProjet(COL_IDCARTE_CANAL)
            If IsNull(VntTempo) Then
                IDCarteCanal = 0
            Else
                IDCarteCanal = CLng(VntTempo)
            End If
            
            If (IDCarteCanal > 0) Then
                'recupere le nom de l'eq
                NomCarteCanal = RenseigneNomCarte(IDCarteCanal)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomCarteCanal & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_BOARD
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabCanal(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabCanal(i).lNumCarte = CLng(VntTempo)
                    End If
                Else
                    TabCanal(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
                End If
            Else
                TabCanal(i).lNumCarte = DEVIO_UNSIGNIFIANT_L
            End If
            
            
            'Debut ===================================
            'Num Interf canal (Dico)
            VntTempo = RstProjet(COL_IDINTERFCANAL_CANAL)
            If IsNull(VntTempo) Then
                IDInterfCanalCanal = 0
            Else
                IDInterfCanalCanal = CLng(VntTempo)
            End If
            
            If (IDInterfCanalCanal > 0) Then
                'recupere le nom de l'eq
                NomInterfCanalCanal = RenseigneNomInterfCanal(IDInterfCanalCanal)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfCanalCanal & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_CHANNEL_INTERFACE
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabCanal(i).lNumInterfCanal = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabCanal(i).lNumInterfCanal = CLng(VntTempo)
                    End If
                Else
                    TabCanal(i).lNumInterfCanal = DEVIO_UNSIGNIFIANT_L
                End If
            Else
                TabCanal(i).lNumInterfCanal = DEVIO_UNSIGNIFIANT_L
            End If
            
            'Debut ===================================
            'Num param canal (Dico)
            VntTempo = RstProjet(COL_IDPARAMCANAL_CANAL)
            If IsNull(VntTempo) Then
                IDParamCanalCanal = 0
            Else
                IDParamCanalCanal = CLng(VntTempo)
            End If
            
            If (IDParamCanalCanal > 0) Then
                'recupere le nom de l'eq
                NomParamCanalCanal = RenseigneNomParamCanal(IDParamCanalCanal)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomParamCanalCanal & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_CHANNEL_PARAMETERS
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabCanal(i).lNumParamCanal = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabCanal(i).lNumParamCanal = CLng(VntTempo)
                    End If
                Else
                    TabCanal(i).lNumParamCanal = DEVIO_UNSIGNIFIANT_L
                End If
            Else
                TabCanal(i).lNumParamCanal = DEVIO_UNSIGNIFIANT_L
            End If
            
            'Debut ===================================
            'Num Interf Eq 1 (Dico)
            VntTempo = RstProjet(COL_IDIE1_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(0) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(0) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(0) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 1
            VntTempo = RstProjet(COL_PARAMIE1_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam1 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam1 = CStr(VntTempo)
                If (TabCanal(i).pszParam1 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam1 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 2 (Dico)
            VntTempo = RstProjet(COL_IDIE2_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(1) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(1) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(1) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 2
            VntTempo = RstProjet(COL_PARAMIE2_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam2 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam2 = CStr(VntTempo)
                If (TabCanal(i).pszParam2 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam2 = CHAINE_VIDE
                End If
            End If

            'Debut ===================================
            'Num Interf Eq 3 (Dico)
            VntTempo = RstProjet(COL_IDIE3_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(2) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(2) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(2) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 3
            VntTempo = RstProjet(COL_PARAMIE3_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam3 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam3 = CStr(VntTempo)
                If (TabCanal(i).pszParam3 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam3 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 4 (Dico)
            VntTempo = RstProjet(COL_IDIE4_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(3) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(3) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(3) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 4
            VntTempo = RstProjet(COL_PARAMIE4_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam4 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam4 = CStr(VntTempo)
                If (TabCanal(i).pszParam4 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam4 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 5 (Dico)
            VntTempo = RstProjet(COL_IDIE5_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(4) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(4) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(4) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 5
            VntTempo = RstProjet(COL_PARAMIE5_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam5 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam5 = CStr(VntTempo)
                If (TabCanal(i).pszParam5 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam5 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 6 (Dico)
            VntTempo = RstProjet(COL_IDIE6_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(5) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(5) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(5) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 6
            VntTempo = RstProjet(COL_PARAMIE6_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam6 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam6 = CStr(VntTempo)
                If (TabCanal(i).pszParam6 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam6 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 7 (Dico)
            VntTempo = RstProjet(COL_IDIE7_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(6) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(6) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(6) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 7
            VntTempo = RstProjet(COL_PARAMIE7_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam7 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam7 = CStr(VntTempo)
                If (TabCanal(i).pszParam7 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam7 = CHAINE_VIDE
                End If
            End If
            
            'Debut ===================================
            'Num Interf Eq 8 (Dico)
            VntTempo = RstProjet(COL_IDIE8_CANAL)
            If IsNull(VntTempo) Then
                IDInterfEq = 0
            Else
                IDInterfEq = CLng(VntTempo)
            End If
            
            'pour initier les IE non utilisees a interf eq null
            If (IDInterfEq = 0) Then
                IDInterfEq = 1
            End If
            'recupere le nom de l'eq
            NomInterfEq = RenseigneNomInterfEq(IDInterfEq)
            
            'rechercher dans la table DICO L'indice de l'eq select.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & NomInterfEq & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT_INTERFACE
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabCanal(i).TabIDEI(7) = DEVIO_UNSIGNIFIANT_L
                Else
                    TabCanal(i).TabIDEI(7) = CLng(VntTempo)
                End If
            Else
                TabCanal(i).TabIDEI(7) = DEVIO_UNSIGNIFIANT_L
            End If
            
            'param IE 8
            VntTempo = RstProjet(COL_PARAMIE8_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).pszParam8 = CHAINE_VIDE
            Else
                TabCanal(i).pszParam8 = CStr(VntTempo)
                If (TabCanal(i).pszParam8 = CHAINE_ESPACE) Then
                    TabCanal(i).pszParam8 = CHAINE_VIDE
                End If
            End If
            
            'Ecran
            VntTempo = RstProjet(COL_ECRAN_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).bEcran = 0
            Else
                TabCanal(i).bEcran = CBool(VntTempo)
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).bOpc = 0
            Else
                TabCanal(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).bDDE = 0
            Else
                TabCanal(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).bArchive = 0
            Else
                TabCanal(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabCanal(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_CANAL)
            If IsNull(VntTempo) Then
                TabCanal(i).usEvt = 0
            Else
                TabCanal(i).usEvt = CInt(VntTempo)
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'imposition des handles des entites Null
                If i = 0 Then
                    TabCanal(i).lHandle = FORCED_HANDLE_NULL_CHANNEL
                Else
                    TabCanal(i).lHandle = G_lHandleDico
                    ' incremente le handle
                    G_lHandleDico = G_lHandleDico + 1
                End If
                
                TabDico(i).lHandle = TabCanal(i).lHandle
                TabDico(i).usType = DEVIO_CHANNEL
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
            Else
                TabCanal(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateCanal(stDico.lNumType, CptCanal, TabCanal(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptCanal - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_CHANNEL
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5062)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptCanal))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
MajBDBinCanal = usRetour
End Function

Public Function MajBDBinParamCanal(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabParamCanal() As DEVIODBPARAMCANAL
Dim TabDico() As TableDico
Dim Texte As String
Dim CptParamCanal As Long
Dim RstProjet As Recordset
Dim VntTempo As Variant
Dim i As Long

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " ORDER BY " & COL_ID_PARAMCANAL
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_PARAMCANAL & " WHERE " _
                & COL_MNEMO_PARAMCANAL & "='" & stDico.szMnemo & "'"
    End If
    
    'ouvrir la table des param canal
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptParamCanal = RstProjet.RecordCount
    If (CptParamCanal > 0) Then
        RstProjet.MoveLast
        CptParamCanal = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptParamCanal)
        ReDim TabParamCanal(CptParamCanal)
        For i = 0 To CptParamCanal - 1
            'id
            VntTempo = RstProjet(COL_ID_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabParamCanal(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabParamCanal(i).pszNom = CStr(VntTempo)
            End If
        
            'parameter
            VntTempo = RstProjet(COL_PARAM_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).pszParameter = CHAINE_VIDE
            Else
                TabParamCanal(i).pszParameter = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabParamCanal(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'Vitesse
            VntTempo = RstProjet(COL_VITESSE_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).lSpeed = 0
            Else
                TabParamCanal(i).lSpeed = CLng(VntTempo)
            End If
            
            'Parite
            VntTempo = RstProjet(COL_PARITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).usParity = 0
            Else
                TabParamCanal(i).usParity = CInt(VntTempo)
            End If
            
            'stop bits
            VntTempo = RstProjet(COL_STOPBIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).usStopBit = 0
            Else
                TabParamCanal(i).usStopBit = CInt(VntTempo)
            End If
            
            'bit de données
            VntTempo = RstProjet(COL_DATA_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).usData = 0
            Else
                TabParamCanal(i).usData = CInt(VntTempo)
            End If
            
            'delais d'inactivite
            VntTempo = RstProjet(COL_INACTIVITE_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).lInactivite = 0
            Else
                TabParamCanal(i).lInactivite = CLng(VntTempo)
            End If
            
            'time out session
            VntTempo = RstProjet(COL_TIMEOUT_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).lTimeOut = 0
            Else
                TabParamCanal(i).lTimeOut = CLng(VntTempo)
            End If
            
            '''''''''''''''''''
            'param avances
            '''''''''''''''''''
            VntTempo = RstProjet(COL_RTSCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byRtsControl = 0
            Else
                TabParamCanal(i).byRtsControl = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_CTSFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bCtsFlowControl = False
            Else
                TabParamCanal(i).bCtsFlowControl = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_DSRFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bDsrFlowControl = False
            Else
                TabParamCanal(i).bDsrFlowControl = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_DTRFLOWCONTROL_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byDtrFlowControl = 0
            Else
                TabParamCanal(i).byDtrFlowControl = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_DSRSENSITIVITY_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bDsrSensitivity = False
            Else
                TabParamCanal(i).bDsrSensitivity = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_TXCONTINUEONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).TXContinueOnXoff = False
            Else
                TabParamCanal(i).TXContinueOnXoff = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_OUTXONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bOutXonXoff = False
            Else
                TabParamCanal(i).bOutXonXoff = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_INXONXOFF_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bInXonXoff = False
            Else
                TabParamCanal(i).bInXonXoff = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_ERRORCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bErrorChar = False
            Else
                TabParamCanal(i).bErrorChar = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_NULL_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).bNull = False
            Else
                TabParamCanal(i).bNull = CBool(VntTempo)
            End If
            VntTempo = RstProjet(COL_XONLIMIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).usXonLimit = 0
            Else
                TabParamCanal(i).usXonLimit = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_XOFFLIMIT_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).usXoffLimit = 0
            Else
                TabParamCanal(i).usXoffLimit = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_XONCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byXonChar = 0
            Else
                TabParamCanal(i).byXonChar = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_XOFFCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byXoffChar = 0
            Else
                TabParamCanal(i).byXoffChar = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_VALERRORCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byErrorChar = 0
            Else
                TabParamCanal(i).byErrorChar = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_EOFCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byEofChar = 0
            Else
                TabParamCanal(i).byEofChar = CByte(VntTempo)
            End If
            VntTempo = RstProjet(COL_EVTCHAR_PARAMCANAL)
            If IsNull(VntTempo) Then
                TabParamCanal(i).byEvtChar = 0
            Else
                TabParamCanal(i).byEvtChar = CByte(VntTempo)
            End If
            
            'init des non utilisees
            TabParamCanal(i).bArchive = False
            TabParamCanal(i).bDDE = False
            TabParamCanal(i).bOpc = False
            TabParamCanal(i).usEvt = 0
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'imposition des handles des entites Null
                If i = 0 Then
                    TabParamCanal(i).lHandle = FORCED_HANDLE_NULL_PC
                Else
                    TabParamCanal(i).lHandle = G_lHandleDico
                    ' incremente le handle
                    G_lHandleDico = G_lHandleDico + 1
                End If
                
                TabDico(i).lHandle = TabParamCanal(i).lHandle
                TabDico(i).usType = DEVIO_CHANNEL_PARAMETERS
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
            Else
                TabParamCanal(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
            
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateParamCanal(stDico.lNumType, CptParamCanal, TabParamCanal(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptParamCanal - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = DEVIO_CHANNEL_PARAMETERS
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5053)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptParamCanal))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinParamCanal = usRetour
End Function

Public Function MajBDBinInterfCanal(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabInterfCanal() As DEVIODBINTERFCANAL
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim i As Long
Dim Texte As String
Dim RstProjet  As Recordset
Dim CptInterfCanal As Long
Dim VntTempo As Variant

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " ORDER BY " & COL_ID_INTERFCANAL
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_INTERFCANAL & " WHERE " _
                & COL_MNEMO_INTERFCANAL & "='" & stDico.szMnemo & "'"
    End If
    
    'ouvrir la table des interf canal
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInterfCanal = RstProjet.RecordCount
    If (CptInterfCanal > 0) Then
        RstProjet.MoveLast
        CptInterfCanal = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptInterfCanal)
        ReDim TabInterfCanal(CptInterfCanal)
        For i = 0 To CptInterfCanal - 1
            'ID
            VntTempo = RstProjet(COL_ID_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabInterfCanal(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabInterfCanal(i).pszNom = CStr(VntTempo)
            End If
            
            'Type
            VntTempo = RstProjet(COL_TYPE_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).lType = 0
            Else
                TabInterfCanal(i).lType = CLng(VntTempo) - 1
            End If
            
            'Ecran
            VntTempo = RstProjet(COL_ECRAN_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).bEcran = 0
            Else
                TabInterfCanal(i).bEcran = CBool(VntTempo)
            End If
            
            'Executable
            VntTempo = RstProjet(COL_FICHIER_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).pszFichier = CHAINE_VIDE
            Else
                TabInterfCanal(i).pszFichier = CStr(VntTempo)
            End If
            
            'arguments
            VntTempo = RstProjet(COL_ARG_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).pszArguments = CHAINE_VIDE
            Else
                TabInterfCanal(i).pszArguments = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabInterfCanal(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).bOpc = 0
            Else
                TabInterfCanal(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).bDDE = 0
            Else
                TabInterfCanal(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).bArchive = 0
            Else
                TabInterfCanal(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabInterfCanal(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_INTERFCANAL)
            If IsNull(VntTempo) Then
                TabInterfCanal(i).usEvt = 0
            Else
                TabInterfCanal(i).usEvt = CInt(VntTempo)
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'imposition des handles des entites Null
                If i = 0 Then
                    TabInterfCanal(i).lHandle = FORCED_HANDLE_NULL_IC
                Else
                    TabInterfCanal(i).lHandle = G_lHandleDico
                    ' incremente le handle
                    G_lHandleDico = G_lHandleDico + 1
                End If
                
                TabDico(i).lHandle = TabInterfCanal(i).lHandle
                TabDico(i).usType = DEVIO_CHANNEL_INTERFACE
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
            Else
                TabInterfCanal(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
            
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateInterfCanal(stDico.lNumType, CptInterfCanal, TabInterfCanal(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptInterfCanal - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = TabDico(i).usType
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                                    DllLoadResString(CLng(5043)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptInterfCanal))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If

MajBDBinInterfCanal = usRetour
End Function
Public Function MajBDBinCarte(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabCarte() As DEVIODBCARTE
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim Texte As String
Dim RstProjet As Recordset
Dim CptCarte As Long
Dim i As Long
Dim VntTempo As Variant

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_CARTES & " ORDER BY " & COL_ID_CARTES
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_CARTES & " WHERE " _
                & COL_MNEMO_CARTES & "='" & stDico.szMnemo & "'"
    End If
    
    'ouvrir la table des cartes
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptCarte = RstProjet.RecordCount
    If (CptCarte > 0) Then
        RstProjet.MoveLast
        CptCarte = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptCarte)
        ReDim TabCarte(CptCarte)
        For i = 0 To CptCarte - 1
            'ID
            VntTempo = RstProjet(COL_ID_CARTES)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
        
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_CARTES)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabCarte(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabCarte(i).pszNom = CStr(VntTempo)
            End If
        
            'Adresse
            VntTempo = RstProjet(COL_ADRESSE_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).pszAdresse = CHAINE_VIDE
            Else
                TabCarte(i).pszAdresse = CStr(VntTempo)
            End If
            
            'Parameter
            VntTempo = RstProjet(COL_PARAMETER_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).pszParameter = CHAINE_VIDE
            Else
                TabCarte(i).pszParameter = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabCarte(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'Type
            VntTempo = RstProjet(COL_TYPE_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).usType = 0
            Else
                TabCarte(i).usType = CLng(VntTempo)
            End If
            
            'OPC
            VntTempo = RstProjet(COL_OPC_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).bOpc = 0
            Else
                TabCarte(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).bDDE = 0
            Else
                TabCarte(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).bArchive = 0
            Else
                TabCarte(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabCarte(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_CARTES)
            If IsNull(VntTempo) Then
                TabCarte(i).usEvt = 0
            Else
                TabCarte(i).usEvt = CInt(VntTempo)
            End If
           
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'imposition des handles des entites Null
                If i = 0 Then
                    TabCarte(i).lHandle = FORCED_HANDLE_NULL_BOARD
                Else
                    TabCarte(i).lHandle = G_lHandleDico
                    ' incremente le handle
                    G_lHandleDico = G_lHandleDico + 1
                End If
                
                TabDico(i).lHandle = TabCarte(i).lHandle
                TabDico(i).usType = DEVIO_BOARD
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
            Else
                TabCarte(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
           
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateCarte(stDico.lNumType, CptCarte, TabCarte(0), G_TabProjets(G_IndProjetSelect).bStart)
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptCarte - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = TabDico(i).usType
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5019)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptCarte))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    

MajBDBinCarte = usRetour
End Function

Public Function MajBDBinContexte(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabVar() As DEVIODBCONTEXT
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar  As Long
Dim Texte As String
Dim RstProjet As Recordset
Dim CptVar As Long
Dim VntTempo As Variant
Dim i As Long
Dim IDTrigger As Long
Dim rstTmp As Recordset
Dim cpt As Long
Dim Demarrage  As Integer

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_CONTEXTE & " ORDER BY " & COL_ID_CONTEXTE
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                & COL_MNEMO_CONTEXTE & "='" & stDico.szMnemo & "'"
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_CONTEXTE)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'tps amont
            VntTempo = RstProjet(COL_TPSAMONT_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).lTpsAmont = 0
            Else
                TabVar(i).lTpsAmont = CLng(VntTempo)
            End If
            
            'tps aval
            VntTempo = RstProjet(COL_TPSAVAL_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).lTpsAval = 0
            Else
                TabVar(i).lTpsAval = CLng(VntTempo)
            End If
            
            'type id trigger
            VntTempo = RstProjet(COL_TYPETRIGGER_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).usTypeTrigger = 0
            Else
                TabVar(i).usTypeTrigger = CInt(VntTempo)
            End If
            
            'id trigger
            VntTempo = RstProjet(COL_IDTRIGGER_CONTEXTE)
            If IsNull(VntTempo) Then
                IDTrigger = 0
            Else
                IDTrigger = CLng(VntTempo)
            End If
            
            'si trigger renseigne
            If (TabVar(i).usTypeTrigger > 0) Then
                'recuperer dans le dico le num dans le type du trigger
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_NUMTYPEINTERNE_DICO & " =" & IDTrigger _
                        & " AND " & COL_TYPE_DICO & " = " & TabVar(i).usTypeTrigger

                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lIdTrigger = DEVIO_UNSIGNIFIANT
                    Else
                        TabVar(i).lIdTrigger = CLng(VntTempo)
                    End If
                Else
                    TabVar(i).lIdTrigger = DEVIO_UNSIGNIFIANT
                End If
            Else
                TabVar(i).lIdTrigger = DEVIO_UNSIGNIFIANT
            End If
            
            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).dValDem = 0
            Else
                TabVar(i).dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_CONTEXTE)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabVar(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_CONTEXTE)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_CONTEXT
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateContext(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = TabDico(i).usType
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5294)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinContexte = usRetour
End Function

Public Function MajBDBinUF(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabVar() As DEVIODBUF
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar  As Long
Dim Texte As String
Dim RstProjet As Recordset
Dim CptVar As Long
Dim VntTempo As Variant
Dim i As Long
Dim IDTrigger As Long
Dim rstTmp As Recordset
Dim cpt As Long
Dim Demarrage As Integer
Dim IDEq As Long
Dim NomEq As String

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_UF & " ORDER BY " & COL_ID_UF
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                & COL_MNEMO_UF & "='" & stDico.szMnemo & "'"
    End If
    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = RstProjet.RecordCount
    If (CptVar > 0) Then
        RstProjet.MoveLast
        CptVar = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        ReDim TabVar(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = RstProjet(COL_ID_UF)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_UF)
            If IsNull(VntTempo) Then
                TabVar(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_UF)
            If IsNull(VntTempo) Then
                TabVar(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabVar(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'val def
            VntTempo = RstProjet(COL_DEMVALINIT_UF)
            If IsNull(VntTempo) Then
                TabVar(i).dValDem = 0
            Else
                TabVar(i).dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = RstProjet(COL_DEM_UF)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar(i).shDemFroid = Demarrage
            Case Else
                TabVar(i).shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = RstProjet(COL_OPC_UF)
            If IsNull(VntTempo) Then
                TabVar(i).bOpc = 0
            Else
                TabVar(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_UF)
            If IsNull(VntTempo) Then
                TabVar(i).bDDE = 0
            Else
                TabVar(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_UF)
            If IsNull(VntTempo) Then
                TabVar(i).bArchive = 0
            Else
                TabVar(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_UF)
            If IsNull(VntTempo) Then
                TabVar(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabDico(i).bSnmp = CBool(VntTempo)
                TabVar(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_UF)
            If IsNull(VntTempo) Then
                TabVar(i).usEvt = 0
            Else
                TabVar(i).usEvt = CInt(VntTempo)
            End If
            
            'Num eq (Dico)
            VntTempo = RstProjet(COL_IDEQ_UF)
            If IsNull(VntTempo) Then
                IDEq = 0
            Else
                IDEq = CLng(VntTempo)
            End If
            
            If (IDEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabVar(i).lNumEq = CLng(VntTempo)
                    End If
                Else
                    TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
                    'autocorrection
                    'RstProjet.Edit
                    'IDEq = 0
                    'RstProjet(COL_IDEQ_UF) = IDEq
                    'RstProjet.Update
                End If
            Else
                TabVar(i).lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabVar(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_GROUP
                TabDico(i).lNumType = i
                TabDico(i).IDEq = IDEq
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabVar(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateUF(stDico.lNumType, CptVar, TabVar(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptVar - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = TabDico(i).usType
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                                    DllLoadResString(CLng(5273)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptVar))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinUF = usRetour
End Function

Public Function MajBDBinTache(stDico As INFO_DICO)
Dim usRetour As Long
Dim TabTaches() As DEVIODBTACHE
Dim TabDico() As TableDico
Dim rstTmp As Recordset
Dim szAdrSnmp As String
Dim IDTache As Long
Dim IDEqEntite As Long
Dim IDEntite As Long
Dim TypeEntite As Integer
Dim szMnemo As String
Dim Texte As String
Dim RstProjet As Recordset
Dim CptTaches As Long
Dim VntTempo As Variant
Dim i As Long
Dim IDTrigger As Long
Dim cpt As Long
Dim Demarrage  As Integer

    usRetour = 0
    
    'si compil complete alors -> indice de l'entite = DEVIO_UNSIGIFIANT_L
    If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
        'selection de toutes les varlog
        Texte = "SELECT * FROM " & TABLE_TACHES & " ORDER BY " & COL_ID_TACHES
    Else
        'selection uniquement de la donnee a modifier ou a creer
        Texte = "SELECT * FROM " & TABLE_TACHES & " WHERE " _
                & COL_MNEMO_TACHES & "='" & stDico.szMnemo & "'"
    End If

    
    'ouverture de la table
    Set RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptTaches = RstProjet.RecordCount
    If (CptTaches > 0) Then
        RstProjet.MoveLast
        CptTaches = RstProjet.RecordCount
        RstProjet.MoveFirst
        ReDim TabDico(CptTaches)
        ReDim TabTaches(CptTaches)
        For i = 0 To CptTaches - 1
            'ID
            VntTempo = RstProjet(COL_ID_TACHES)
            If IsNull(VntTempo) Then
                TabDico(i).lNumTypeInterne = 0
            Else
                TabDico(i).lNumTypeInterne = CLng(VntTempo)
            End If
            'Mnemo
            VntTempo = RstProjet(COL_MNEMO_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabTaches(i).pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
            
            'fichier
            VntTempo = RstProjet(COL_FICHIER_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).pszFichier = CHAINE_VIDE
            Else
                TabTaches(i).pszFichier = CStr(VntTempo)
            End If
            
            'arg
            VntTempo = RstProjet(COL_ARG_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).pszArg = CHAINE_VIDE
            Else
                TabTaches(i).pszArg = CStr(VntTempo)
            End If
            
            'chemin d'execution
            VntTempo = RstProjet(COL_CHEXE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).pszChExe = CHAINE_VIDE
            Else
                TabTaches(i).pszChExe = CStr(VntTempo)
            End If
            
            'description
            VntTempo = RstProjet(COL_DESCRIPTION_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).pszDescription = CHAINE_VIDE
                TabDico(i).szDescription = CHAINE_VIDE
            Else
                TabTaches(i).pszDescription = CStr(VntTempo)
                TabDico(i).szDescription = CStr(VntTempo)
            End If
            
            'type
            VntTempo = RstProjet(COL_TYPE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).usType = 0
            Else
                TabTaches(i).usType = CInt(VntTempo)
            End If

            'synchro
            VntTempo = RstProjet(COL_SYNCHRONE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bSynchrone = 0
            Else
                TabTaches(i).bSynchrone = CBool(VntTempo)
            End If
            
            'fuseau horaire
            VntTempo = RstProjet(COL_GMT_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).ucTimeZone = TZ_GMT
            Else
                TabTaches(i).ucTimeZone = VntTempo
            End If
            
            'periodique
            VntTempo = RstProjet(COL_PERIODE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bPeriode = 0
            Else
                TabTaches(i).bPeriode = CBool(VntTempo)
            End If
            '
            VntTempo = RstProjet(COL_ANNEEDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lAnneeDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lAnneeDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_ANNEEFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lAnneeFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lAnneeFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_MOISDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lMoisDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lMoisDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_MOISFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lMoisFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lMoisFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_JOURDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lJourDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lJourDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_JOURFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lJourFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lJourFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_HEUREDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lHeureDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lHeureDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_HEUREFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lHeureFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lHeureFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_MINUTEDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lMinuteDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lMinuteDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_MINUTEFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lMinuteFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lMinuteFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_SECONDEDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lSecondeDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lSecondeDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_SECONDEFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lSecondeFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lSecondeFin = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_JOURSEMDEB_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lJourSemDeb = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lJourSemDeb = CLng(VntTempo)
            End If
            VntTempo = RstProjet(COL_JOURSEMFIN_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).lJourSemFin = DEVIO_UNSIGNIFIANT
            Else
                TabTaches(i).lJourSemFin = CLng(VntTempo)
            End If

            'OPC
            VntTempo = RstProjet(COL_OPC_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bOpc = 0
            Else
                TabTaches(i).bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = RstProjet(COL_DDE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bDDE = 0
            Else
                TabTaches(i).bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = RstProjet(COL_ARCHIVE_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bArchive = 0
            Else
                TabTaches(i).bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = RstProjet(COL_SNMP_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).bSnmp = 0
                TabDico(i).bSnmp = False
            Else
                TabTaches(i).bSnmp = CBool(VntTempo)
                TabDico(i).bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = RstProjet(COL_EVT_TACHES)
            If IsNull(VntTempo) Then
                TabTaches(i).usEvt = 0
            Else
                TabTaches(i).usEvt = CInt(VntTempo)
            End If
            'si type tache acquisition
            If (TabTaches(i).usType = TACHE_ACQUISITION) Then
                'id entite pour type acq
                VntTempo = RstProjet(COL_IDENTITE_TACHES)
                If IsNull(VntTempo) Then
                    IDEntite = 0
                Else
                    IDEntite = CLng(VntTempo)
                End If
                'type entite pour type acq
                VntTempo = RstProjet(COL_TYPEENTITE_TACHES)
                If IsNull(VntTempo) Then
                    TabTaches(i).usTypeEntiteAcq = 0
                Else
                    TabTaches(i).usTypeEntiteAcq = CLng(VntTempo)
                End If
                
                'rechercher dans la table DICO L'id de la donnees.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_NUMTYPEINTERNE_DICO & " =" & IDEntite _
                        & " AND " & COL_TYPE_DICO & " = " & TabTaches(i).usTypeEntiteAcq
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabTaches(i).lIDEntiteAcq = DEVIO_UNSIGNIFIANT
                    Else
                        TabTaches(i).lIDEntiteAcq = CLng(VntTempo)
                    End If
                Else
                    TabTaches(i).lIDEntiteAcq = DEVIO_UNSIGNIFIANT
                End If
            Else
                TabTaches(i).lIDEntiteAcq = DEVIO_UNSIGNIFIANT
                TabTaches(i).usTypeEntiteAcq = 0
            End If
            
            'si compile complete
            If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
                'handle
                TabTaches(i).lHandle = G_lHandleDico
                
                TabDico(i).lHandle = G_lHandleDico
                TabDico(i).usType = DEVIO_TASK
                TabDico(i).lNumType = i
                TabDico(i).IDEq = 0
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                TabTaches(i).lHandle = stDico.lHandle
            End If
            DoEvents
            RstProjet.MoveNext
            
        Next i
        'creation du fichier
        usRetour = DevIODBVBTRCreateTaches(stDico.lNumType, CptTaches, TabTaches(0))
        
        'si compile complete
        If (stDico.lNumType = DEVIO_UNSIGNIFIANT_L) Then
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'renseigner la table dico
                For i = 0 To CptTaches - 1
                    'On enregistre le nouveau
                    Set RstProjet = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
                    RstProjet.AddNew
                    RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
                    RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
                    RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
                    RstProjet(COL_TYPE_DICO) = TabDico(i).usType
                    RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
                    RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
                    RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
                    RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
                    
                    'Maj dans la table dico
                    RstProjet.Update
                Next i
            
                'message
                FrmCompile.ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                                    DllLoadResString(CLng(5259)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & (CptTaches))
                FrmCompile.ListMessage.AddItem ("=======================================")
            
            End If
        End If
    End If
    
MajBDBinTache = usRetour
End Function

Public Function MajBDBinScript(stDico As INFO_DICO)
Dim usRetour As Long

    '@@ BG a faire
MajBDBinScript = usRetour
End Function

Public Function MajBDBinAbaque(stDico As INFO_DICO)
Dim usRetour As Long

    '@@ BG a faire
MajBDBinAbaque = usRetour
End Function

Public Function MajBDBinInterpolation(stDico As INFO_DICO)
Dim usRetour As Long

    '@@ BG a faire
MajBDBinInterpolation = usRetour
End Function

Public Sub ImportModelTR(DbMod As Database, lIDEq As Long, chNomEqOri As String, ChNomEq As String, chDesc As String, ChImport As String)
Dim ChMnemoTmp As String
Dim chDescriptionTmp As String
Dim ChMnemoHistoTmp, ChMnemoHistoDonneeTmp As String
Dim chRepSource, ChRepDesti, chRepStock As String
Dim chAdrBloc, chAdrDonnee As String
Dim Cptbloc, CptData As Long
Dim ChAdresse, ChParam As String
Dim ChAdrJour, ChAdrMois, ChAdrAnnee, ChAdrHeure, ChAdrMinute, ChAdrSeconde, ChAdrNumJour, ChAdrNumSemaine
Dim szEquation, szEquation1, szEquation2, szEquationModifiee, szEquationModifiee1, szEquationModifiee2 As String
Dim bOpc, bDDE, bArchive, bSnmp As Boolean
Dim usEvt, usIOType, usDem, usElement As Integer
Dim lIDHisto, lIDHistoDonnee As Long
Dim lPeriode As Long
Dim dValInit, dDelta As Double
Dim lCount As Long
Dim lCountLink As Long
Dim rs As Recordset
Dim rsSnmp As Recordset
Dim rsLink As Recordset
Dim rsTemp As Recordset
Dim szReq As String
Dim lIndex, lIndexData As Long
Dim VntTempo  As Variant
Dim TabIDBloc() As TableImportIDBloc
Dim InfoDico As INFO_DICO
'Dim tabInfoDico() As INFO_DICO
Dim Retour As Long
Dim Y As Long

Dim IDBloc As Long
Dim IDBlocOldTmp As Long
Dim cpt As Long
Dim lIDNewBloc As Long
Dim lIDSnmp  As Long
Dim szAdrSnmp  As String
Dim usIdType As Integer
Dim lNumType As Long
Dim usType As Integer
Dim szMnemoEntity As String
Dim lIdEntity As Long

Dim iTypeSource As Integer, iTypeMask As Integer
Dim lIdSource As Long, lIdMask As Long
Dim field As String, Mnemo As String

    'recupere les infos des blocs a importer
    Set rs = DbMod.OpenRecordset(TABLE_BLOCS)
    Cptbloc = rsCount(rs)
    
    If (Cptbloc > 0) Then
        ReDim tabInfoDico(Cptbloc + 1)
        ReDim TabIDBloc(Cptbloc + 1)
    End If
    
    For lIndex = 1 To Cptbloc
        VntTempo = rs(COL_ID_BLOCS)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
        TabIDBloc(lIndex).lIdBlocOld = IDBloc
        
        VntTempo = rs(COL_MNEMO_BLOCS)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        TabIDBloc(lIndex).ChMnemo = ChMnemoTmp
        'tabInfoDico(lIndex).szMnemo = ChMnemoTmp
        
        VntTempo = rs(COL_DESCRIPTION_BLOCS)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        'tabInfoDico(lIndex).szDescription = chDescriptionTmp
        
        VntTempo = rs(COL_ADRESSE_BLOCS)
        If IsNull(VntTempo) Then
            ChAdresse = CHAINE_VIDE
        Else
            ChAdresse = CStr(VntTempo)
        End If
        VntTempo = rs(COL_PARAMETER_BLOCS)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_PERIODE_BLOCS)
        If IsNull(VntTempo) Then
            lPeriode = 0
        Else
            lPeriode = CLng(VntTempo)
        End If

        VntTempo = rs(COL_OPC_BLOCS)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_BLOCS)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_BLOCS)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_BLOCS)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        'tabInfoDico(lIndex).bSnmp = bSnmp
        
        VntTempo = rs(COL_EVT_BLOCS)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_IOTYPE_BLOCS)
        If IsNull(VntTempo) Then
            usIOType = 0
        Else
            usIOType = CInt(VntTempo)
        End If

        'mise a jour de la BD courante avec les blocs importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_BLOCS)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS) = ChAdresse
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS) = ChParam
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS) = lPeriode
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS) = usIOType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS) = lIDEq
        'Maj dans la table cartes
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_BLOC
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        
        Retour = MajBDBinBlocSingle(lNumType)
        
        rs.MoveNext
    Next lIndex
    
    'recuperer les nouveau ID de bloc
    For lIndex = 1 To Cptbloc
        szReq = "SELECT " & COL_ID_BLOCS & " FROM " & TABLE_BLOCS _
                & " WHERE " & COL_MNEMO_BLOCS & " ='" _
                & TabIDBloc(lIndex).ChMnemo & "'" _
                & " AND " & COL_IDEQ_BLOCS & " = " & lIDEq
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        cpt = rsCount(G_TabProjets(G_IndProjetSelect).RstProjet)
        If (cpt > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                lIDNewBloc = 0
            Else
                lIDNewBloc = CLng(VntTempo)
            End If
            TabIDBloc(lIndex).lIdBlocNew = lIDNewBloc
            'tabInfoDico(lIndex).lNumTypeInterne = lIDNewBloc
            
            '''''''''''''''''''''''''''''''''''''''
            ' Ajout d'une adresse SNMP pour le bloc
            '''''''''''''''''''''''''''''''''''''''
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            
            Call MajTableSnmp(lIDNewBloc, DEVIO_BLOC, szAdrSnmp)
            
        End If
    Next lIndex
    
    'recupere les infos des donnees a importer
    'Modif CF 08/02/07 Optimisation Import modèle
    
    For lIndex = 0 To Cptbloc
        ' pour chaque bloc
        If (lIndex = 0) Then
            IDBlocOldTmp = 0
            IDBloc = 0
        Else
            IDBlocOldTmp = TabIDBloc(lIndex).lIdBlocOld
            IDBloc = TabIDBloc(lIndex).lIdBlocNew
        End If
        ' recupere les données du bloc
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_IDBLOC_DONNEES & " = " & IDBlocOldTmp
        
        Set rs = DbMod.OpenRecordset(szReq)
        CptData = rsCount(rs)
        
        'pour chaque donnée
        For lIndexData = 1 To CptData
            VntTempo = rs(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                ChMnemoTmp = CHAINE_VIDE
            Else
                ChMnemoTmp = ChImport + CStr(VntTempo)
            End If
     
            VntTempo = rs(COL_DESCRIPTION_DONNEES)
            If IsNull(VntTempo) Then
                chDescriptionTmp = CHAINE_VIDE
            Else
                chDescriptionTmp = CStr(VntTempo)
            End If
            VntTempo = rs(COL_EQ_INPUT_DONNEES)
            If IsNull(VntTempo) Then
                szEquation1 = CHAINE_VIDE
            Else
                szEquation1 = CStr(VntTempo)
            End If
            VntTempo = rs(COL_EQ_OUTPUT_DONNEES)
            If IsNull(VntTempo) Then
                szEquation2 = CHAINE_VIDE
            Else
                szEquation2 = CStr(VntTempo)
            End If
            VntTempo = rs(COL_ADRESSE_DONNEES)
            If IsNull(VntTempo) Then
                ChAdresse = CHAINE_VIDE
            Else
                ChAdresse = CStr(VntTempo)
            End If
            VntTempo = rs(COL_PARAMETER_DONNEES)
            If IsNull(VntTempo) Then
                ChParam = CHAINE_VIDE
            Else
                ChParam = CStr(VntTempo)
            End If
            
            VntTempo = rs(COL_OPC_DONNEES)
            If IsNull(VntTempo) Then
                bOpc = False
            Else
                bOpc = CBool(VntTempo)
            End If
            VntTempo = rs(COL_DDE_DONNEES)
            If IsNull(VntTempo) Then
                bDDE = False
            Else
                bDDE = CBool(VntTempo)
            End If
            VntTempo = rs(COL_ARCHIVE_DONNEES)
            If IsNull(VntTempo) Then
                bArchive = False
            Else
                bArchive = CBool(VntTempo)
            End If
            VntTempo = rs(COL_SNMP_DONNEES)
            If IsNull(VntTempo) Then
                bSnmp = False
            Else
                bSnmp = CBool(VntTempo)
            End If
            VntTempo = rs(COL_EVT_DONNEES)
            If IsNull(VntTempo) Then
                usEvt = 0
            Else
                usEvt = CInt(VntTempo)
            End If
            VntTempo = rs(COL_DEM_DONNEES)
            If IsNull(VntTempo) Then
                usDem = 0
            Else
                usDem = CInt(VntTempo)
            End If
            VntTempo = rs(COL_DEMVALINIT_DONNEES)
            If IsNull(VntTempo) Then
                dValInit = 0
            Else
                dValInit = CDbl(VntTempo)
            End If
            
            VntTempo = rs(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                usElement = 0
            Else
                usElement = CInt(VntTempo)
            End If
            
            VntTempo = rs(COL_IOTYPE_DONNEES)
            If IsNull(VntTempo) Then
                usIOType = 0
            Else
                usIOType = CInt(VntTempo)
            End If
            
            
            VntTempo = rs(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                usIdType = 0
            Else
                usIdType = CLng(VntTempo)
            End If
            
            VntTempo = rs(COL_DELTA_DONNEES)
            If IsNull(VntTempo) Then
                dDelta = 0
            Else
                dDelta = CDbl(VntTempo)
            End If
            
            VntTempo = rs(COL_PERIODE_DONNEES)
            If IsNull(VntTempo) Then
                lPeriode = 0
            Else
                lPeriode = CLng(VntTempo)
            End If
            
            'pas nécessaire
            'VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES)
            'If IsNull(VntTempo) Then
                'IDBloc = 0
            'Else
                'IDBloc = CLng(VntTempo)
            'End If
     
            'mise a jour de la BD courante avec les donnees importés
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DONNEES)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES) = ChMnemoTmp
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DONNEES) = chDescriptionTmp
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES) = szEquation1
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES) = szEquation2
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_DONNEES) = ChAdresse
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DONNEES) = ChParam
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DONNEES) = bOpc
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DONNEES) = bDDE
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DONNEES) = bArchive
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DONNEES) = bSnmp
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DONNEES) = usEvt
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_DONNEES) = usDem
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_DONNEES) = dValInit
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DONNEES) = IDBloc
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES) = usIdType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES) = usElement
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_DONNEES) = dDelta
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DONNEES) = lPeriode
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES) = usIOType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES) = lIDEq
            'Maj dans la table
            lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DONNEES)
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
            
            '================================
            'maj Dico
            InfoDico.bSnmp = bSnmp
            InfoDico.lNumBloc = IDBloc
            InfoDico.lNumTypeInterne = lNumType
            
            InfoDico.szMnemo = ChMnemoTmp
            InfoDico.szDescription = chDescriptionTmp
            
            'InfoDico.usType = usIdType
            If usIdType <> DEVIO_DATA_STRING Then
                If usElement > 1 Then
                    InfoDico.usType = DEVIO_DATA_ARRAY
                Else
                    InfoDico.usType = usIdType
                End If
            Else
                InfoDico.usType = usIdType
            End If
            
            InfoDico.lNumEq = lIDEq
            If (RechercheIndiceDico(InfoDico)) Then
                Retour = MajInfoDico(InfoDico, True)
            Else
                Retour = MajInfoDico(InfoDico, False)
            End If
            '=========================================
            Retour = MajBDBinDonnees(InfoDico)
        
            If (bSnmp) Then
                ''''''''''''''''''''''''''''''''''''
                'creation d'un nouvelle adresse SNMP
                ''''''''''''''''''''''''''''''''''''
                
                'recup l ID Snmp
                lIDSnmp = RecupIDSnmp()
                
                'affectation de l'adr snmp
                szAdrSnmp = CStr(lIDSnmp)
                Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
            End If

            rs.MoveNext
            
        Next lIndexData
        
        'CT 2504207: reecriture du fichier avec les donnees qui lui appartiennent
        'si les données appartiennent a un bloc (lIndex = 0)
        If (IDBloc > 0) Then
            'ajouter au nouveau bloc
            Retour = MajBDBinBlocSingle(IDBloc)
        End If
  
    Next lIndex
    
    
    'Fin Modif Optimisation Import modèle
    
    'recupere les infos des histo a importer
    Set rs = DbMod.OpenRecordset(TABLE_HISTO)
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_HISTO)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_HISTO)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRESSE_HISTO)
        If IsNull(VntTempo) Then
            ChAdresse = CHAINE_VIDE
        Else
            ChAdresse = CStr(VntTempo)
        End If
        VntTempo = rs(COL_PARAMETER_HISTO)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        VntTempo = rs(COL_OPC_HISTO)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_HISTO)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_HISTO)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_HISTO)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_HISTO)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DIRFICHIER_HISTO)
        If IsNull(VntTempo) Then
            chRepStock = CHAINE_VIDE
        Else
            chRepStock = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_PERIODE_HISTO)
        If IsNull(VntTempo) Then
            lPeriode = 0
        Else
            lPeriode = CLng(VntTempo)
        End If
        
        'mise a jour de la BD courante avec les histos importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_HISTO)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_HISTO) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_HISTO) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_HISTO) = ChAdresse
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_HISTO) = ChParam
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_HISTO) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_HISTO) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_HISTO) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_HISTO) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_HISTO) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRFICHIER_HISTO) = chRepStock
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_HISTO) = lPeriode
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_HISTO) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_HISTO)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_HISTORICAL
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinHisto(InfoDico)
        
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, DEVIO_DATA_HISTORICAL, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex
    
    'recupere les infos des lnk histo a importer
    Set rs = DbMod.OpenRecordset(TABLE_LNKHISTO)
    lCountLink = rsCount(rs)
    
    For lIndex = 1 To lCountLink
        VntTempo = rs(COL_MNEMOHISTO_LNKHISTO)
        If IsNull(VntTempo) Then
            ChMnemoHistoTmp = CHAINE_VIDE
        Else
            ChMnemoHistoTmp = ChImport & CStr(VntTempo)
        End If
        VntTempo = rs(COL_MNEMODONNEE_LNKHISTO)
        If IsNull(VntTempo) Then
            ChMnemoHistoDonneeTmp = CHAINE_VIDE
        Else
            ChMnemoHistoDonneeTmp = ChImport & CStr(VntTempo)
        End If
        VntTempo = rs(COL_TYPEDONNEE_LNKHISTO)
        If IsNull(VntTempo) Then
            usType = 0
        Else
            usType = CInt(VntTempo)
        End If
        VntTempo = rs(COL_ADRBLOC_LNKHISTO)
        If IsNull(VntTempo) Then
            chAdrBloc = CHAINE_VIDE
        Else
            chAdrBloc = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRDONNEE_LNKHISTO)
        If IsNull(VntTempo) Then
            chAdrDonnee = CHAINE_VIDE
        Else
            chAdrDonnee = CStr(VntTempo)
        End If
        
        'il faut retrouver l'id histo
        szReq = "SELECT " & COL_ID_HISTO & " FROM " & TABLE_HISTO & " WHERE " _
                & COL_MNEMO_HISTO & "='" & ChMnemoHistoTmp & "'" _
                & " AND " & COL_IDEQ_HISTO & "=" & lIDEq
        Set rsTemp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        cpt = rsTemp.RecordCount
        If (cpt > 0) Then
            VntTempo = rsTemp(COL_ID_HISTO)
            If IsNull(VntTempo) Then
                lIDHisto = 0
            Else
                lIDHisto = CLng(VntTempo)
            End If
        End If
        
        'il faut retrouver l'id donnee
        szReq = "SELECT " & COL_ID_DONNEES & " FROM " & TABLE_DONNEES & " WHERE " _
                & COL_MNEMO_DONNEES & "='" & ChMnemoHistoDonneeTmp & "'" _
                & " AND " & COL_IDEQ_DONNEES & "=" & lIDEq
        Set rsTemp = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        cpt = rsTemp.RecordCount
        If (cpt > 0) Then
            VntTempo = rsTemp(COL_ID_DONNEES)
            If IsNull(VntTempo) Then
                lIDHistoDonnee = 0
            Else
                lIDHistoDonnee = CLng(VntTempo)
            End If
        End If

        
        'mise a jour de la BD courante avec les histos importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKHISTO)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMOHISTO_LNKHISTO) = ChMnemoHistoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO) = ChMnemoHistoDonneeTmp
        If (chAdrBloc <> CHAINE_VIDE) Then
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBLOC_LNKHISTO) = chAdrBloc
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRDONNEE_LNKHISTO) = chAdrDonnee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDONNEE_LNKHISTO) = usType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDONNEE_LNKHISTO) = lIDHistoDonnee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDHISTO_LNKHISTO) = lIDHisto
        'Maj dans la table
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        rs.MoveNext
    Next lIndex
    
    'recupere les infos des fichiers a importer
    Set rs = DbMod.OpenRecordset(TABLE_FICHIERS)
    lCount = rsCount(rs)
    
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_FICHIERS)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_FICHIERS)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRESSE_FICHIERS)
        If IsNull(VntTempo) Then
            ChAdresse = CHAINE_VIDE
        Else
            ChAdresse = CStr(VntTempo)
        End If
        VntTempo = rs(COL_PARAMETER_FICHIERS)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        VntTempo = rs(COL_OPC_FICHIERS)
        If IsNull(VntTempo) Then
            bOpc = 0
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_FICHIERS)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_FICHIERS)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_FICHIERS)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_FICHIERS)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DIRSOURCE_FICHIERS)
        If IsNull(VntTempo) Then
            chRepSource = CHAINE_VIDE
        Else
            chRepSource = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_DIRDESTI_FICHIERS)
        If IsNull(VntTempo) Then
            ChRepDesti = CHAINE_VIDE
        Else
            ChRepDesti = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_PERIODE_FICHIERS)
        If IsNull(VntTempo) Then
            lPeriode = CHAINE_VIDE
        Else
            lPeriode = CLng(VntTempo)
        End If
        
        VntTempo = rs(COL_IOTYPE_FICHIERS)
        If IsNull(VntTempo) Then
            usIOType = TYPE_ES
        Else
            usIOType = CInt(VntTempo)
        End If
        
        VntTempo = rs(COL_IDBLOC_FICHIERS)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
        
        'mise a jour de la BD courante avec les fichiers importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_FICHIERS)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_FICHIERS) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_FICHIERS) = ChAdresse
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_FICHIERS) = ChParam
        If (IDBloc > 0) Then
            For Y = 1 To Cptbloc
                If (IDBloc = TabIDBloc(Y).lIdBlocOld) Then
                    IDBloc = TabIDBloc(Y).lIdBlocNew
                    Exit For
                End If
            Next Y
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_FICHIERS) = IDBloc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_FICHIERS) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_FICHIERS) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_FICHIERS) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_FICHIERS) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_FICHIERS) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRSOURCE_FICHIERS) = chRepSource
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DIRDESTI_FICHIERS) = ChRepDesti
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_FICHIERS) = lPeriode
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_FICHIERS) = usIOType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_FICHIERS)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
   
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = IDBloc
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_FILE
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinFichier(InfoDico)
        
        'si appartient a un bloc
        If (IDBloc > 0) Then
            'ajouter au nouveau bloc
            Retour = MajBDBinBlocSingle(IDBloc)
        End If
   
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, DEVIO_DATA_FILE, szAdrSnmp)
        End If

        rs.MoveNext
    Next lIndex
    
    'recupere les infos des datations a importer
    Set rs = DbMod.OpenRecordset(TABLE_DATATION)
    lCount = rsCount(rs)
    
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_DATATION)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_DATATION)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRJOUR_DATATION)
        If IsNull(VntTempo) Then
            ChAdrJour = CHAINE_VIDE
        Else
            ChAdrJour = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRMOIS_DATATION)
        If IsNull(VntTempo) Then
            ChAdrMois = CHAINE_VIDE
        Else
            ChAdrMois = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRANNEE_DATATION)
        If IsNull(VntTempo) Then
            ChAdrAnnee = CHAINE_VIDE
        Else
            ChAdrAnnee = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRHEURE_DATATION)
        If IsNull(VntTempo) Then
            ChAdrHeure = CHAINE_VIDE
        Else
            ChAdrHeure = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRMINUTE_DATATION)
        If IsNull(VntTempo) Then
            ChAdrMinute = CHAINE_VIDE
        Else
            ChAdrMinute = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRSECONDE_DATATION)
        If IsNull(VntTempo) Then
            ChAdrSeconde = CHAINE_VIDE
        Else
            ChAdrSeconde = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRNUMJOUR_DATATION)
        If IsNull(VntTempo) Then
            ChAdrNumJour = CHAINE_VIDE
        Else
            ChAdrNumJour = CStr(VntTempo)
        End If
        VntTempo = rs(COL_ADRNUMSEMAINE_DATATION)
        If IsNull(VntTempo) Then
            ChAdrNumSemaine = CHAINE_VIDE
        Else
            ChAdrNumSemaine = CStr(VntTempo)
        End If
        VntTempo = rs(COL_PARAMETER_DATATION)
        If IsNull(VntTempo) Then
            ChParam = CHAINE_VIDE
        Else
            ChParam = CStr(VntTempo)
        End If
        VntTempo = rs(COL_OPC_DATATION)
        If IsNull(VntTempo) Then
            bOpc = 0
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_DATATION)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_DATATION)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_DATATION)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_DATATION)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_PERIODE_DATATION)
        If IsNull(VntTempo) Then
            lPeriode = CHAINE_VIDE
        Else
            lPeriode = CLng(VntTempo)
        End If
        
        VntTempo = rs(COL_IOTYPE_DATATION)
        If IsNull(VntTempo) Then
            usIOType = TYPE_ES
        Else
            usIOType = CInt(VntTempo)
        End If
        
        VntTempo = rs(COL_IDBLOC_DATATION)
        If IsNull(VntTempo) Then
            IDBloc = 0
        Else
            IDBloc = CLng(VntTempo)
        End If
        
        'mise a jour de la BD courante avec les fichiers importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DATATION)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DATATION) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DATATION) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRJOUR_DATATION) = ChAdrJour
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMOIS_DATATION) = ChAdrMois
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRANNEE_DATATION) = ChAdrAnnee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRHEURE_DATATION) = ChAdrHeure
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRMINUTE_DATATION) = ChAdrMinute
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRSECONDE_DATATION) = ChAdrSeconde
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMJOUR_DATATION) = ChAdrNumJour
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRNUMSEMAINE_DATATION) = ChAdrNumSemaine
        
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_DATATION) = ChParam
        If (IDBloc > 0) Then
            For Y = 1 To Cptbloc
                If (IDBloc = TabIDBloc(Y).lIdBlocOld) Then
                    IDBloc = TabIDBloc(Y).lIdBlocNew
                    Exit For
                End If
            Next Y
        End If
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDBLOC_DATATION) = IDBloc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_DATATION) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_DATATION) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_DATATION) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DATATION) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_DATATION) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_DATATION) = lPeriode
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DATATION) = usIOType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DATATION) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_DATATION)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = IDBloc
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_DAY_TIME
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinDatation(InfoDico)
        
        'si appartient a un bloc
        If (IDBloc > 0) Then
            'ajouter au nouveau bloc
            Retour = MajBDBinBlocSingle(IDBloc)
        End If
        
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, DEVIO_DATA_DAY_TIME, szAdrSnmp)
        End If
   
        rs.MoveNext
    Next lIndex

    'recupere les infos des var log a importer
    'il y a peu etre des modeles qui n'ont pas de variables
    On Error GoTo NoVariables
    Set rs = DbMod.OpenRecordset(TABLE_VARLOG)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_VARLOG)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_VARLOG)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_EQUATION_VARLOG)
        If IsNull(VntTempo) Then
            szEquation = CHAINE_VIDE
        Else
            szEquation = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_VARLOG)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_VARLOG)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_VARLOG)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_VARLOG)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_VARLOG)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEM_VARLOG)
        If IsNull(VntTempo) Then
            usDem = 0
        Else
            usDem = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEMVALINIT_VARLOG)
        If IsNull(VntTempo) Then
            dValInit = 0
        Else
            dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = rs(COL_DELTA_VARLOG)
        If IsNull(VntTempo) Then
            dDelta = 0
        Else
            dDelta = CDbl(VntTempo)
        End If
        
        szEquationModifiee = RemplaceChaine1ParChaine2(CStr(szEquation), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARLOG)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARLOG) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG) = szEquationModifiee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARLOG) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARLOG) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARLOG) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARLOG) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARLOG) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARLOG) = usDem
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARLOG) = dValInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARLOG) = dDelta
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARLOG)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_LOGICAL
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinVarLog(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex

    'recupere les infos des var physique a importer
    'il y a peu etre des modeles qui n'ont pas de variables
    On Error GoTo NoVariables
    Set rs = DbMod.OpenRecordset(TABLE_VARPHYSI)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_VARPHYSI)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_VARPHYSI)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_EQUATION_VARPHYSI)
        If IsNull(VntTempo) Then
            szEquation = CHAINE_VIDE
        Else
            szEquation = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_VARPHYSI)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_VARPHYSI)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_VARPHYSI)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_VARPHYSI)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_VARPHYSI)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEM_VARPHYSI)
        If IsNull(VntTempo) Then
            usDem = 0
        Else
            usDem = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEMVALINIT_VARPHYSI)
        If IsNull(VntTempo) Then
            dValInit = 0
        Else
            dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = rs(COL_DELTA_VARPHYSI)
        If IsNull(VntTempo) Then
            dDelta = 0
        Else
            dDelta = CDbl(VntTempo)
        End If
        
        szEquationModifiee = RemplaceChaine1ParChaine2(CStr(szEquation), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARPHYSI)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARPHYSI) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARPHYSI) = szEquationModifiee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARPHYSI) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARPHYSI) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARPHYSI) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARPHYSI) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARPHYSI) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARPHYSI) = usDem
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARPHYSI) = dValInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARPHYSI) = dDelta
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARPHYSI) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARPHYSI)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_PHYSICAL
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinVarPhy(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex
    
    'recupere les infos des var compteur a importer
    'il y a peu etre des modeles qui n'ont pas de variables
    On Error GoTo NoVariables
    Set rs = DbMod.OpenRecordset(TABLE_VARCOMPTEUR)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_EQUATION_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            szEquation = CHAINE_VIDE
        Else
            szEquation = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEM_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            usDem = 0
        Else
            usDem = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEMVALINIT_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            dValInit = 0
        Else
            dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = rs(COL_DELTA_VARCOMPTEUR)
        If IsNull(VntTempo) Then
            dDelta = 0
        Else
            dDelta = CDbl(VntTempo)
        End If
        
        szEquationModifiee = RemplaceChaine1ParChaine2(CStr(szEquation), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARCOMPTEUR)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCOMPTEUR) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCOMPTEUR) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARCOMPTEUR) = szEquationModifiee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARCOMPTEUR) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARCOMPTEUR) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARCOMPTEUR) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARCOMPTEUR) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCOMPTEUR) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARCOMPTEUR) = usDem
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARCOMPTEUR) = dValInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARCOMPTEUR) = dDelta
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARCOMPTEUR) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCOMPTEUR)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_COUNTER
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinVarCpt(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex
    
    'recupere les infos des var chrono a importer
    'il y a peu etre des modeles qui n'ont pas de variables
    On Error GoTo NoVariables
    Set rs = DbMod.OpenRecordset(TABLE_VARCHRONO)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_VARCHRONO)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_VARCHRONO)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_STARTEQUATION_VARCHRONO)
        If IsNull(VntTempo) Then
            szEquation1 = CHAINE_VIDE
        Else
            szEquation1 = CStr(VntTempo)
        End If
        VntTempo = rs(COL_STOPEQUATION_VARCHRONO)
        If IsNull(VntTempo) Then
            szEquation2 = CHAINE_VIDE
        Else
            szEquation2 = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_VARCHRONO)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_VARCHRONO)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_VARCHRONO)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_VARCHRONO)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_VARCHRONO)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEM_VARCHRONO)
        If IsNull(VntTempo) Then
            usDem = 0
        Else
            usDem = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEMVALINIT_VARCHRONO)
        If IsNull(VntTempo) Then
            dValInit = 0
        Else
            dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = rs(COL_DELTA_VARCHRONO)
        If IsNull(VntTempo) Then
            dDelta = 0
        Else
            dDelta = CDbl(VntTempo)
        End If
        
        szEquationModifiee1 = RemplaceChaine1ParChaine2(CStr(szEquation1), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        szEquationModifiee2 = RemplaceChaine1ParChaine2(CStr(szEquation2), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARCHRONO)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCHRONO) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARCHRONO) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_STARTEQUATION_VARCHRONO) = szEquationModifiee1
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPEQUATION_VARCHRONO) = szEquationModifiee2
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARCHRONO) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARCHRONO) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARCHRONO) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARCHRONO) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARCHRONO) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARCHRONO) = usDem
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARCHRONO) = dValInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARCHRONO) = dDelta
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARCHRONO) = lIDEq
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARCHRONO)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_CHRONOMETER
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinVarChrono(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex

    'recupere les infos des var alarm a importer
    'il y a peu etre des modeles qui n'ont pas de variables
    On Error GoTo NoVariables
    Set rs = DbMod.OpenRecordset(TABLE_VARALARM)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
        VntTempo = rs(COL_MNEMO_VARALARM)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_VARALARM)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        VntTempo = rs(COL_EQUATION_VARALARM)
        If IsNull(VntTempo) Then
            szEquation = CHAINE_VIDE
        Else
            szEquation = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_VARALARM)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_VARALARM)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_VARALARM)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_VARALARM)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_VARALARM)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEM_VARALARM)
        If IsNull(VntTempo) Then
            usDem = 0
        Else
            usDem = CInt(VntTempo)
        End If
        VntTempo = rs(COL_DEMVALINIT_VARALARM)
        If IsNull(VntTempo) Then
            dValInit = 0
        Else
            dValInit = CDbl(VntTempo)
        End If
        
        VntTempo = rs(COL_DELTA_VARALARM)
        If IsNull(VntTempo) Then
            dDelta = 0
        Else
            dDelta = CDbl(VntTempo)
        End If
        
        
        iTypeSource = rs(COL_SOURCETYPE_VARALARM)
        iTypeMask = rs(COL_MASKTYPE_VARALARM)
        
        'recherche de l'Id du la source (interne à l'equipement en cours de creation)
        lIdSource = 0
        
        Select Case iTypeSource
        Case DEVIO_EQUIPMENT
            'si source equipement, c'est forcement lui meme
            szReq = ""
            field = ""
            lIdSource = lIDEq
            
        Case DEVIO_DATA_LOGICAL
            szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_ID_VARLOG & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_VARLOG
        Case DEVIO_DATA_ALARM
            szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_VARALARM
        Case DEVIO_DATA_PHYSICAL
            szReq = SELECTFROM & TABLE_VARPHYSI & WHERE & COL_ID_VARPHYSI & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_VARPHYSI
        Case DEVIO_DATA_COUNTER
            szReq = SELECTFROM & TABLE_VARCOMPTEUR & WHERE & COL_ID_VARCOMPTEUR & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_VARCOMPTEUR
        Case DEVIO_DATA_CHRONOMETER
            szReq = SELECTFROM & TABLE_VARCHRONO & WHERE & COL_ID_VARCHRONO & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_VARCHRONO
        Case Else
            'donnee
            szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_ID_DONNEES & " = " & rs(COL_SOURCEID_VARALARM)
            field = COL_MNEMO_DONNEES
        End Select
        
        If szReq <> "" Then
            Set rsTemp = DbMod.OpenRecordset(szReq)
            If rsCount(rsTemp) = 1 Then
                Mnemo = rs(field)
            End If
            
            Select Case iTypeSource
            Case DEVIO_DATA_LOGICAL
                szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_IDEQ_VARLOG & " = " & lIDEq & ET & _
                        COL_MNEMO_VARLOG & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_VARLOG
            Case DEVIO_DATA_ALARM
                szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_IDEQ_VARALARM & " = " & lIDEq & ET & _
                        COL_MNEMO_VARALARM & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_VARALARM
            Case DEVIO_DATA_PHYSICAL
                szReq = SELECTFROM & TABLE_VARPHYSI & WHERE & COL_IDEQ_VARPHYSI & " = " & lIDEq & ET & _
                        COL_MNEMO_VARPHYSI & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_VARPHYSI
            Case DEVIO_DATA_COUNTER
                szReq = SELECTFROM & TABLE_VARCOMPTEUR & WHERE & COL_IDEQ_VARCOMPTEUR & " = " & lIDEq & ET & _
                        COL_MNEMO_VARCOMPTEUR & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_VARCOMPTEUR
            Case DEVIO_DATA_CHRONOMETER
                szReq = SELECTFROM & TABLE_VARCHRONO & WHERE & COL_IDEQ_VARCHRONO & " = " & lIDEq & ET & _
                        COL_MNEMO_VARCHRONO & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_VARCHRONO
            Case Else
                'donnee
                szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_IDEQ_DONNEES & " = " & lIDEq & ET & _
                        COL_MNEMO_DONNEES & " = " & CH_2COTES & Mnemo & CH_2COTES
                field = COL_ID_DONNEES
            End Select
            
            Set rsTemp = DbMod.OpenRecordset(szReq)
            If rsCount(rsTemp) = 1 Then
                lIdSource = rs(field)
            End If
            
        End If
        
        'recherche de l'Id de l'info de masquage (interne à l'equipement en cours de creation)
        lIdMask = 0
        
        If rs(COL_MASKID_VARALARM) <> 0 Then
            Select Case iTypeMask
            Case DEVIO_DATA_LOGICAL
                szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_ID_VARLOG & " = " & rs(COL_MASKID_VARALARM)
                field = COL_MNEMO_VARLOG
            Case DEVIO_DATA_ALARM
                szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & " = " & rs(COL_MASKID_VARALARM)
                field = COL_MNEMO_VARALARM
            Case DEVIO_DATA_BOOL
                'donnee bool
                szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_ID_DONNEES & " = " & rs(COL_MASKID_VARALARM)
                field = COL_MNEMO_DONNEES
            Case Else
                szReq = ""
                field = ""
            End Select
            
            If szReq <> "" Then
                Set rsTemp = DbMod.OpenRecordset(szReq)
                If rsCount(rsTemp) = 1 Then
                    Mnemo = rs(field)
                End If
                
                Select Case iTypeMask
                Case DEVIO_DATA_LOGICAL
                    szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_IDEQ_VARLOG & " = " & lIDEq & ET & _
                            COL_MNEMO_VARLOG & " = " & CH_2COTES & Mnemo & CH_2COTES
                    field = COL_ID_VARLOG
                Case DEVIO_DATA_ALARM
                    szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_IDEQ_VARALARM & " = " & lIDEq & ET & _
                            COL_MNEMO_VARALARM & " = " & CH_2COTES & Mnemo & CH_2COTES
                    field = COL_ID_VARALARM
                Case DEVIO_DATA_BOOL
                    'donnee bool
                    szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_IDEQ_DONNEES & " = " & lIDEq & ET & _
                            COL_MNEMO_DONNEES & " = " & CH_2COTES & Mnemo & CH_2COTES
                    field = COL_ID_DONNEES
                End Select
                
                Set rsTemp = DbMod.OpenRecordset(szReq)
                If rsCount(rsTemp) = 1 Then
                    lIdMask = rs(field)
                End If
                
            End If
        End If
        
        szEquationModifiee = RemplaceChaine1ParChaine2(CStr(szEquation), chNomEqOri & SEPARATEUR_NOMLONG, ChNomEq & SEPARATEUR_NOMLONG & ChImport)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_VARALARM) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARALARM) = szEquationModifiee
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_VARALARM) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_VARALARM) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_VARALARM) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_VARALARM) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_VARALARM) = usEvt
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_VARALARM) = usDem
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_VARALARM) = dValInit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELTA_VARALARM) = dDelta
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARALARM) = lIDEq
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SOURCETYPE_VARALARM) = iTypeSource
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SOURCEID_VARALARM) = lIdSource
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ONSTATE_VARALARM) = rs(COL_ONSTATE_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEFRONT_VARALARM) = rs(COL_PULSEFRONT_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_PULSEBACK_VARALARM) = rs(COL_PULSEBACK_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ACK_VARALARM) = rs(COL_ACK_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_END_VARALARM) = rs(COL_END_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SIGNINF_VARALARM) = rs(COL_SIGNINF_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SIGNSUP_VARALARM) = rs(COL_SIGNSUP_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALUEINF_VARALARM) = rs(COL_VALUEINF_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VALUESUP_VARALARM) = rs(COL_VALUESUP_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEINF_VARALARM) = rs(COL_TYPEINF_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESUP_VARALARM) = rs(COL_TYPESUP_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPERATOR_VARALARM) = rs(COL_OPERATOR_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELAYON_VARALARM) = rs(COL_DELAYON_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DELAYOFF_VARALARM) = rs(COL_DELAYOFF_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MESSAGEON_VARALARM) = rs(COL_MESSAGEON_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MESSAGEOFF_VARALARM) = rs(COL_MESSAGEOFF_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MASKTYPE_VARALARM) = iTypeMask
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MASKID_VARALARM) = lIdMask
        
        
        'Maj dans la table
        lNumType = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_VARALARM)
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_DATA_ALARM
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinVarAlarm(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        rs.MoveNext
    Next lIndex

NoVariables:
    
    'recupere les infos des UF a importer
    'il y a peu etre des modeles qui n'ont pas de UF
    On Error GoTo NoUF
    Set rs = DbMod.OpenRecordset(TABLE_UF)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    For lIndex = 1 To lCount
    
        VntTempo = rs(COL_MNEMO_UF)
        If IsNull(VntTempo) Then
            ChMnemoTmp = CHAINE_VIDE
        Else
            ChMnemoTmp = ChImport + CStr(VntTempo)
        End If
        VntTempo = rs(COL_DESCRIPTION_UF)
        If IsNull(VntTempo) Then
            chDescriptionTmp = CHAINE_VIDE
        Else
            chDescriptionTmp = CStr(VntTempo)
        End If
        
        VntTempo = rs(COL_OPC_UF)
        If IsNull(VntTempo) Then
            bOpc = False
        Else
            bOpc = CBool(VntTempo)
        End If
        VntTempo = rs(COL_DDE_UF)
        If IsNull(VntTempo) Then
            bDDE = False
        Else
            bDDE = CBool(VntTempo)
        End If
        VntTempo = rs(COL_ARCHIVE_UF)
        If IsNull(VntTempo) Then
            bArchive = False
        Else
            bArchive = CBool(VntTempo)
        End If
        VntTempo = rs(COL_SNMP_UF)
        If IsNull(VntTempo) Then
            bSnmp = False
        Else
            bSnmp = CBool(VntTempo)
        End If
        VntTempo = rs(COL_EVT_UF)
        If IsNull(VntTempo) Then
            usEvt = 0
        Else
            usEvt = CInt(VntTempo)
        End If
        
        lNumType = SearchFirstFreeIndexTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_ID_UF, 1)
        
        'mise a jour de la BD courante avec les var importés
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_UF)
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_UF) = lNumType
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_UF) = ChMnemoTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_UF) = chDescriptionTmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_UF) = bOpc
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_UF) = bDDE
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_UF) = bArchive
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_UF) = bSnmp
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_UF) = usEvt
        
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_UF) = 0
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_UF) = 0
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_UF) = lIDEq
        'Maj dans la table
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
        '================================
        'maj Dico
        InfoDico.bSnmp = bSnmp
        InfoDico.lNumBloc = 0
        InfoDico.lNumTypeInterne = lNumType
        
        InfoDico.szMnemo = ChMnemoTmp
        InfoDico.szDescription = chDescriptionTmp
        InfoDico.usType = DEVIO_GROUP
        InfoDico.lNumEq = lIDEq
        If (RechercheIndiceDico(InfoDico)) Then
            Retour = MajInfoDico(InfoDico, True)
        Else
            Retour = MajInfoDico(InfoDico, False)
        End If
        '=========================================
        Retour = MajBDBinUF(InfoDico)
    
        If (bSnmp) Then
            ''''''''''''''''''''''''''''''''''''
            'creation d'un nouvelle adresse SNMP
            ''''''''''''''''''''''''''''''''''''
            
            'recup l ID Snmp
            lIDSnmp = RecupIDSnmp()
            
            'affectation de l'adr snmp
            szAdrSnmp = CStr(lIDSnmp)
            Call MajTableSnmp(lNumType, usIdType, szAdrSnmp)
        End If
        
        
        'recupere les infos des lnk UF a importer
        szReq = SELECTFROM & TABLE_LNKUF & WHERE & COL_IDSOURCE_LNKUF & " = " & rs(COL_ID_UF)
        Set rsLink = DbMod.OpenRecordset(szReq)
        lCountLink = rsCount(rsLink) 'Modif CF 07/02/07 rsLink remplace rs
        
        For Y = 1 To lCountLink
            VntTempo = rsLink(COL_MNEMODESTI_LNKUF)
            If IsNull(VntTempo) Then
                szMnemoEntity = CHAINE_VIDE
            Else
                szMnemoEntity = ChImport & CStr(VntTempo)
            End If
            VntTempo = rsLink(COL_TYPEDESTI_LNKUF)
            If IsNull(VntTempo) Then
                usType = 0
            Else
                usType = CInt(VntTempo)
            End If
            
            'il faut retrouver l'id entite
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_MNEMO_DICO & " = '" & szMnemoEntity & "'" & ET & _
                    COL_NUMEQ_DICO & " = " & lIDEq
            Set rsTemp = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            cpt = rsTemp.RecordCount
            If (cpt > 0) Then
                VntTempo = rsTemp(COL_NUMTYPEINTERNE_DICO)
                If IsNull(VntTempo) Then
                    lIdEntity = 0
                Else
                    lIdEntity = CLng(VntTempo)
                End If
            End If
            
            'mise a jour de la BD courante avec les histos importés
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKUF)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKUF) = lNumType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_LNKUF) = DEVIO_GROUP
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKUF) = lIdEntity
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKUF) = usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODESTI_LNKUF) = szMnemoEntity
    
            'Maj dans la table
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        
            rsLink.MoveNext
        Next Y
        
        rs.MoveNext
    Next lIndex
    
    
NoUF:
    
    
End Sub

Sub CreationDicoEntityTR(iType As Integer)
Dim szReq As String
Dim rs As Recordset
Dim rsDico As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim lNumType As Long
Dim szID As String
Dim szMnemo As String
Dim szEquipment As String
Dim szbloc As String
Dim szSnmp As String
Dim szDesc As String

    'init
    lNumType = 0
    
    'champs
    Select Case iType
    Case DEVIO_DATA_FILE
        szID = COL_ID_FICHIERS
        szMnemo = COL_MNEMO_FICHIERS
        szEquipment = COL_IDEQ_FICHIERS
        szbloc = COL_IDBLOC_FICHIERS
        szSnmp = COL_SNMP_FICHIERS
        szDesc = COL_DESCRIPTION_FICHIERS
    Case DEVIO_DATA_DAY_TIME
        szID = COL_ID_DATATION
        szMnemo = COL_MNEMO_DATATION
        szEquipment = COL_IDEQ_DATATION
        szbloc = COL_IDBLOC_DATATION
        szSnmp = COL_SNMP_DATATION
        szDesc = COL_DESCRIPTION_DATATION
    Case Else
        szID = COL_ID_DONNEES
        szMnemo = COL_MNEMO_DONNEES
        szEquipment = COL_IDEQ_DONNEES
        szbloc = COL_IDBLOC_DONNEES
        szSnmp = COL_SNMP_DONNEES
        szDesc = COL_DESCRIPTION_DONNEES
    End Select

    'requete
    Select Case iType
    Case DEVIO_DATA_BOOL To DEVIO_DATA_DOUBLE
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                COL_TYPE_DONNEES & EQUAL & iType & ET & _
                COL_NBELT_DONNEES & EQUAL & "1" & _
                ORDERBY & szID
    Case DEVIO_DATA_ARRAY
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                COL_TYPE_DONNEES & NOTEQUAL & DEVIO_DATA_STRING & ET & _
                COL_NBELT_DONNEES & NOTEQUAL & "1" & _
                ORDERBY & COL_NBELT_DONNEES & ORDERNEXT & szID
    Case DEVIO_DATA_STRING
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                COL_TYPE_DONNEES & EQUAL & iType & _
                ORDERBY & COL_NBELT_DONNEES & ORDERNEXT & szID
    Case DEVIO_DATA_FILE
        szReq = SELECTFROM & TABLE_FICHIERS & ORDERBY & szID
    Case DEVIO_DATA_DAY_TIME
        szReq = SELECTFROM & TABLE_DATATION & ORDERBY & szID
    End Select
    
    If szReq <> "" Then
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            Set rsDico = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
            
            For lIndex = 0 To lCount - 1
                rsDico.AddNew
                rsDico(COL_HANDLE_DICO) = G_lHandleDico
                rsDico(COL_TYPE_DICO) = iType
                rsDico(COL_NUMTYPE_DICO) = lNumType
                rsDico(COL_NUMTYPEINTERNE_DICO) = rs(szID)
                rsDico(COL_MNEMO_DICO) = rs(szMnemo)
                rsDico(COL_NUMEQ_DICO) = rs(szEquipment)
                rsDico(COL_NUMBLOC_DICO) = rs(szbloc)
                rsDico(COL_SNMP_DICO) = rs(szSnmp)
                rsDico(COL_DESCRIPTION_DICO) = rs(szDesc)
                rsDico.Update
                
                'increments
                G_lHandleDico = G_lHandleDico + 1
                lNumType = lNumType + 1
                
                DoEvents
                rs.MoveNext
            Next lIndex
        End If
    End If
    
End Sub


