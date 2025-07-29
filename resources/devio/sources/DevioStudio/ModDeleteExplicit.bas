Attribute VB_Name = "DeleteExplicit"
Option Explicit


Public Function DeleteIC(lID As Long) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim rsPC As Recordset
Dim lCount As Long
Dim lPC As Long
Dim lIndex As Long
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBINTERFCANAL
    
    'retourne vrai si la suppression a eu lieue
    DeleteIC = True
    
    If lID > ID_NULL_ENTITY Then
        'canaux
        szReq = SELECTFROM & TABLE_CANAL & WHERE & COL_IDINTERFCANAL_CANAL & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                If (DeleteChannel(rs(COL_ID_CANAL), False, rs(COL_MNEMO_CANAL)) = False) Then
                    DeleteIC = False
                    Exit For
                End If
                rs.MoveNext
            Next lIndex
        End If
        
        If DeleteIC = True Then
            'parametres
            szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_IDIC_PARAMCANAL & EQUAL & lID
            Set rsPC = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            lPC = rsCount(rsPC)
            If lPC > 0 Then
                For lIndex = 0 To lPC - 1
                    If (DeletePC(rsPC(COL_ID_PARAMCANAL), False, rsPC(COL_MNEMO_PARAMCANAL)) = False) Then
                        DeleteIC = False
                        Exit For
                    End If
                    rsPC.MoveNext
                Next lIndex
            End If
        End If
        
        'suppression possible
        If DeleteIC = True Then
            'canaux
            If lCount > 0 Then
                rs.MoveFirst
                For lIndex = 0 To lCount - 1
                    Call DeleteChannel(rs(COL_ID_CANAL), True, rs(COL_MNEMO_CANAL))
                    rs.MoveNext
                Next lIndex
            End If
            
            'parametres
            If lPC > 0 Then
                rsPC.MoveFirst
                For lIndex = 0 To lPC - 1
                    Call DeletePC(rsPC(COL_ID_PARAMCANAL), True, rsPC(COL_MNEMO_PARAMCANAL))
                    rsPC.MoveNext
                Next lIndex
            End If
            
            'IC
            szReq = SELECTFROM & TABLE_INTERFCANAL & WHERE & COL_ID_INTERFCANAL & EQUAL & lID
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                Call SupprimeAdrSnmp(lID, DEVIO_CHANNEL_INTERFACE)
                Call MajTableLink(lID, DEVIO_CHANNEL_INTERFACE, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                Call MajTableLink(lID, DEVIO_CHANNEL_INTERFACE, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                Call MajTableLink(lID, DEVIO_CHANNEL_INTERFACE, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                lNumType = SupprimeInfoDico(rs(COL_MNEMO_INTERFCANAL), 0)
                iReturn = DevIODBVBTRCreateInterfCanal(lNumType, -1, sEntity(0), False)
                rs.Delete
            End If
        End If
    Else
       Call MsgBox(DllLoadResString(CLng(5038)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If
    
End Function

Public Function DeleteChannel(lID As Long, bDelete As Boolean, szMnemo As String) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBCANAL
    
    'retourne vrai si pas utilises
    DeleteChannel = False
    
    If lID > ID_NULL_ENTITY Then
        'si non utilise
        szReq = SELECTFROM & TABLE_EQ & WHERE & _
                COL_IDCANAL1_EQ & EQUAL & lID & OU & COL_IDCANAL2_EQ & EQUAL & lID & OU & _
                COL_IDCANAL3_EQ & EQUAL & lID & OU & COL_IDCANAL4_EQ & EQUAL & lID & OU & _
                COL_IDCANAL5_EQ & EQUAL & lID & OU & COL_IDCANAL6_EQ & EQUAL & lID & OU & _
                COL_IDCANAL7_EQ & EQUAL & lID & OU & COL_IDCANAL8_EQ & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 0 Then
            DeleteChannel = True
            If bDelete = True Then
                szReq = SELECTFROM & TABLE_CANAL & WHERE & COL_ID_CANAL & EQUAL & lID
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    Call SupprimeAdrSnmp(lID, DEVIO_CHANNEL)
                    Call MajTableLink(lID, DEVIO_CHANNEL, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
                    Call MajTableLink(lID, DEVIO_CHANNEL, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
                    Call MajTableLink(lID, DEVIO_CHANNEL, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
                    lNumType = SupprimeInfoDico(rs(COL_MNEMO_CANAL), 0)
                    iReturn = DevIODBVBTRCreateCanal(lNumType, -1, sEntity(0), False)
                    rs.Delete
                End If
            End If
        Else
            Call MsgBox(szMnemo & DllLoadResString(CLng(5109)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
        End If
    Else
        Call MsgBox(DllLoadResString(CLng(5038)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If

End Function

Public Function DeletePC(lID As Long, bDelete As Boolean, szMnemo As String) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBPARAMCANAL

    'retourne vrai si pas utilises
    DeletePC = False
    
    If lID > ID_NULL_ENTITY Then
        'si non utilise
        szReq = SELECTFROM & TABLE_CANAL & WHERE & COL_IDPARAMCANAL_CANAL & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rs) = 0 Then
            szReq = SELECTFROM & TABLE_EQ & WHERE & _
                    COL_IDPARAMCANAL1_EQ & EQUAL & lID & OU & COL_IDPARAMCANAL2_EQ & EQUAL & lID & OU & _
                    COL_IDPARAMCANAL3_EQ & EQUAL & lID & OU & COL_IDPARAMCANAL4_EQ & EQUAL & lID & OU & _
                    COL_IDPARAMCANAL5_EQ & EQUAL & lID & OU & COL_IDPARAMCANAL6_EQ & EQUAL & lID & OU & _
                    COL_IDPARAMCANAL7_EQ & EQUAL & lID & OU & COL_IDPARAMCANAL8_EQ & EQUAL & lID
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 0 Then
                DeletePC = True
                If bDelete = True Then
                    szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_ID_PARAMCANAL & EQUAL & lID
                    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                    If rsCount(rs) = 1 Then
                        lNumType = SupprimeInfoDico(rs(COL_MNEMO_PARAMCANAL), 0)
                        iReturn = DevIODBVBTRCreateParamCanal(lNumType, -1, sEntity(0), False)
                        rs.Delete
                    End If
                End If
            Else
                Call MsgBox(szMnemo & DllLoadResString(CLng(5111)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
            End If
        Else
            Call MsgBox(szMnemo & DllLoadResString(CLng(5111)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
        End If
    Else
        Call MsgBox(DllLoadResString(CLng(5038)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If
    
End Function

Public Sub DeleteIE(lID As Long)
Dim szReq As String
Dim rsTable As Recordset
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBINTERFEQ

    If lID > ID_NULL_ENTITY Then
        szReq = SELECTFROM & TABLE_INTERFEQ & WHERE & COL_ID_INTERFEQ & EQUAL & lID
        Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        If rsCount(rsTable) = 1 Then
            'Equipements
            szReq = SELECTFROM & TABLE_EQ & WHERE & COL_IDINTERFEQ_EQ & EQUAL & lID
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            lCount = rsCount(rs)
            If lCount > 0 Then
                For lIndex = 0 To lCount - 1
                    Call DeleteEquipment(rs(COL_ID_EQ))
                    rs.MoveNext
                Next lIndex
            End If
            
            Call SupprimeAdrSnmp(lID, DEVIO_EQUIPMENT_INTERFACE)
            Call MajTableLink(lID, DEVIO_EQUIPMENT_INTERFACE, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
            Call MajTableLink(lID, DEVIO_EQUIPMENT_INTERFACE, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
            Call MajTableLink(lID, DEVIO_EQUIPMENT_INTERFACE, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
            lNumType = SupprimeInfoDico(rsTable(COL_MNEMO_INTERFEQ), 0)
            iReturn = DevIODBVBTRCreateInterfEq(lNumType, -1, sEntity(0), False)
            rsTable.Delete
        End If
    Else
        Call MsgBox(DllLoadResString(CLng(5038)), vbOKOnly + vbCritical, DllLoadResString(CLng(5001)))
    End If
    
End Sub

Public Sub DeleteEquipment(lID As Long)
Dim szReq As String
Dim rsTable As Recordset
Dim rs As Recordset
Dim iAnswer As Integer
Dim lIndex As Integer
Dim lCount As Long
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBEQ

    szReq = SELECTFROM & TABLE_EQ & WHERE & COL_ID_EQ & EQUAL & lID
    Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rsTable) = 1 Then
        'Blocs
        szReq = SELECTFROM & TABLE_BLOCS & WHERE & COL_IDEQ_BLOCS & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteBloc(rs(COL_ID_BLOCS), False)
                rs.MoveNext
            Next lIndex
        End If
        
        'Donnees
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_IDEQ_DONNEES & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteData(rs(COL_ID_DONNEES), True)
                rs.MoveNext
            Next lIndex
        End If
        
        'Histo
        szReq = SELECTFROM & TABLE_HISTO & WHERE & COL_IDEQ_HISTO & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteHistorical(rs(COL_ID_HISTO))
                rs.MoveNext
            Next lIndex
        End If
        
        'Fichiers
        szReq = SELECTFROM & TABLE_FICHIERS & WHERE & COL_IDEQ_FICHIERS & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteFile(rs(COL_ID_FICHIERS), True)
                rs.MoveNext
            Next lIndex
        End If
        
        'Datation
        szReq = SELECTFROM & TABLE_DATATION & WHERE & COL_IDEQ_DATATION & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteDateTime(rs(COL_ID_DATATION), True)
                rs.MoveNext
            Next lIndex
        End If
        
        'Var Log
        szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_IDEQ_VARLOG & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteVarLog(rs(COL_ID_VARLOG))
                rs.MoveNext
            Next lIndex
        End If
        
        'Var alarm
        szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_IDEQ_VARALARM & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteVarAlarm(rs(COL_ID_VARALARM))
                rs.MoveNext
            Next lIndex
        End If
        
        'Var Ana
        szReq = SELECTFROM & TABLE_VARPHYSI & WHERE & COL_IDEQ_VARPHYSI & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteVarAna(rs(COL_ID_VARPHYSI))
                rs.MoveNext
            Next lIndex
        End If
        
        'Var CPT
        szReq = SELECTFROM & TABLE_VARCOMPTEUR & WHERE & COL_IDEQ_VARCOMPTEUR & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteVarCpt(rs(COL_ID_VARCOMPTEUR))
                rs.MoveNext
            Next lIndex
        End If
        
        'Var CHR
        szReq = SELECTFROM & TABLE_VARCHRONO & WHERE & COL_IDEQ_VARCHRONO & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteVarChr(rs(COL_ID_VARCHRONO))
                rs.MoveNext
            Next lIndex
        End If
        
        'UF
        szReq = SELECTFROM & TABLE_UF & WHERE & COL_IDEQ_UF & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                Call DeleteUF(rs(COL_ID_UF))
                rs.MoveNext
            Next lIndex
        End If
        
        Call SupprimeAdrSnmp(lID, DEVIO_EQUIPMENT)
        Call MajTableLink(lID, DEVIO_EQUIPMENT, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_EQUIPMENT, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_EQUIPMENT, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_EQUIPMENT, COL_TYPEDESTI_CONNECTION, COL_IDDESTI_CONNECTION, TABLE_CONNECTION, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_EQUIPMENT, DEVIO_UNSIGNIFIANT_VBINT)
        lNumType = SupprimeInfoDico(rsTable(COL_MNEMO_EQ), lID)
        iReturn = DevIODBVBTRCreateEq(lNumType, -1, sEntity(0), False)
        rsTable.Delete
    End If


End Sub

Private Sub DeleteElementBloc(rs As Recordset, szColumn As String, szMnemo As String, lEquipment As Long, bDelElementBlocBin As Boolean)
Dim lBloc As Long
Dim iReturn As Integer

    If rs(szColumn) > 0 Then
        lBloc = rs(szColumn)
        rs.Edit
        rs(szColumn) = 0
        rs.Update
        If bDelElementBlocBin = True Then
            iReturn = MajBDBinBlocSingle(lBloc)
        End If
    End If
    
End Sub

Public Sub DeleteBloc(lID As Long, bConfirm As Boolean)
Dim szReq As String
Dim rsTable As Recordset
Dim rs As Recordset
Dim iAnswer As Integer
Dim lIndex As Integer
Dim lCount As Long
Dim iReturn As Integer
Dim lNumType As Long
Dim sBloc As DEVIODBBLOC
Dim sElement(0) As DEVIODBBLOCELEMENT

    szReq = SELECTFROM & TABLE_BLOCS & WHERE & COL_ID_BLOCS & EQUAL & lID
    Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rsTable) = 1 Then
        'message si on supprime les entites du bloc
        If bConfirm = True Then
            iAnswer = MsgBox(DllLoadResString(CLng(5187)) & rsTable(COL_MNEMO_BLOCS), vbYesNo + vbQuestion, DllLoadResString(CLng(5037)))
        Else
            iAnswer = vbYes
        End If
        
        'Donnees du bloc
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_IDBLOC_DONNEES & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                If iAnswer = vbNo Then
                    Call DeleteElementBloc(rs, COL_IDBLOC_DONNEES, rs(COL_MNEMO_DONNEES), rs(COL_IDEQ_DONNEES), False)
                Else
                    Call DeleteData(rs(COL_ID_DONNEES), False)
                End If
                rs.MoveNext
            Next lIndex
        End If
        
        'Fichiers du bloc
        szReq = SELECTFROM & TABLE_FICHIERS & WHERE & COL_IDBLOC_FICHIERS & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If (lCount > 0) Then
            For lIndex = 0 To lCount - 1
                If iAnswer = vbNo Then
                    Call DeleteElementBloc(rs, COL_IDBLOC_FICHIERS, rs(COL_MNEMO_FICHIERS), rs(COL_IDEQ_FICHIERS), False)
                Else
                    Call DeleteFile(rs(COL_ID_FICHIERS), False)
                End If
                rs.MoveNext
            Next lIndex
        End If
        
        'Datations du bloc
        szReq = SELECTFROM & TABLE_DATATION & WHERE & COL_IDBLOC_DATATION & EQUAL & lID
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        lCount = rsCount(rs)
        If lCount > 0 Then
            For lIndex = 0 To lCount - 1
                If iAnswer = vbNo Then
                    Call DeleteElementBloc(rs, COL_IDBLOC_DATATION, rs(COL_MNEMO_DATATION), rs(COL_IDEQ_DATATION), False)
                Else
                    Call DeleteDateTime(rs(COL_ID_DATATION), False)
                End If
                rs.MoveNext
            Next lIndex
        End If
        
        Call SupprimeAdrSnmp(lID, DEVIO_BLOC)
        Call MajTableLink(lID, DEVIO_BLOC, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_BLOC, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_BLOC, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_BLOC, COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rsTable(COL_MNEMO_BLOCS), rsTable(COL_IDEQ_BLOCS))
        Call DevIODBVBTRCreateBlocSingle(lNumType, sBloc, -1, sElement(0))
        rsTable.Delete
    End If

End Sub

Public Sub DeleteData(lID As Long, bDelElementBlocBin As Boolean)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBDONNEES

    'recupere l'ID de la donnees
    szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_ID_DONNEES & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call UpdateTableRoute(TABLE_ROUTDONNEES, COL_IDSOURCE_ROUTDONNEES, lID)
        Call UpdateTableRoute(TABLE_ROUTDONNEES, COL_IDDESTI_ROUTDONNEES, lID)
        Call SupprimeAdrSnmp(lID, rs(COL_TYPE_DONNEES))
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPESOURCE_TRIGGER, COL_IDSOURCE_TRIGGER, TABLE_TRIGGER, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPEDONNEE_LNKHISTO, COL_IDDONNEE_LNKHISTO, TABLE_LNKHISTO, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, rs(COL_TYPE_DONNEES), COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, rs(COL_TYPE_DONNEES), DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmMask(lID, rs(COL_TYPE_DONNEES), DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_DONNEES), rs(COL_IDEQ_DONNEES))
        
        If bDelElementBlocBin = True Then
            Call DeleteElementBloc(rs, COL_IDBLOC_DONNEES, rs(COL_MNEMO_DONNEES), rs(COL_IDEQ_DONNEES), bDelElementBlocBin)
        End If
        
        sEntity(0).usType = rs(COL_TYPE_DONNEES)
        sEntity(0).usNbElt = rs(COL_NBELT_DONNEES)
        iReturn = DevIODBVBTRCreateDonnees(lNumType, -1, sEntity(0), False)
        rs.Delete
    End If

End Sub

Public Sub DeleteFile(lID As Long, bDelElementBlocBin As Boolean)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBFICHIER

    szReq = SELECTFROM & TABLE_FICHIERS & WHERE & COL_ID_FICHIERS & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call UpdateTableRoute(TABLE_ROUTFICHIERS, COL_IDSOURCE_ROUTFICHIERS, lID)
        Call UpdateTableRoute(TABLE_ROUTFICHIERS, COL_IDDESTI_ROUTFICHIERS, lID)
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_FILE)
        Call MajTableLink(lID, DEVIO_DATA_FILE, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_FILE, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_FILE, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_FILE, COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_FICHIERS), rs(COL_IDEQ_FICHIERS))
        
        If bDelElementBlocBin = True Then
            Call DeleteElementBloc(rs, COL_IDBLOC_FICHIERS, rs(COL_MNEMO_FICHIERS), rs(COL_IDEQ_FICHIERS), bDelElementBlocBin)
        End If
        
        iReturn = DevIODBVBTRCreateFichier(lNumType, -1, sEntity(0), False)
        rs.Delete
    End If
    
End Sub

Public Sub DeleteDateTime(lID As Long, bDelElementBlocBin As Boolean)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBDATATION

    szReq = SELECTFROM & TABLE_DATATION & WHERE & COL_ID_DATATION & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_DAY_TIME)
        Call MajTableLink(lID, DEVIO_DATA_DAY_TIME, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_DAY_TIME, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_DAY_TIME, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_DAY_TIME, COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_DATATION), rs(COL_IDEQ_DATATION))
        
        If bDelElementBlocBin = True Then
            Call DeleteElementBloc(rs, COL_IDBLOC_DATATION, rs(COL_MNEMO_DATATION), rs(COL_IDEQ_DATATION), bDelElementBlocBin)
        End If
        
        iReturn = DevIODBVBTRCreateDatation(lNumType, -1, sEntity(0), False)
        rs.Delete
    End If

End Sub

Public Sub DeleteHistorical(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBHISTO

    szReq = SELECTFROM & TABLE_HISTO & WHERE & COL_ID_HISTO & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call MajTableLink(lID, DEVIO_DATA_HISTORICAL, "", COL_IDHISTO_LNKHISTO, TABLE_LNKHISTO, DEVIO_UNSIGNIFIANT_VBINT)
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_HISTORICAL)
        Call MajTableLink(lID, DEVIO_DATA_HISTORICAL, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_HISTORICAL, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_HISTORICAL, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_HISTORICAL, COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_HISTO), rs(COL_IDEQ_HISTO))
        iReturn = DevIODBVBTRCreateHisto(lNumType, -1, sEntity(0), False)
        rs.Delete
    End If
    
End Sub

Public Sub DeleteVarLog(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBVARLOG

    szReq = SELECTFROM & TABLE_VARLOG & WHERE & COL_ID_VARLOG & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) Then
        Call UpdateTableRoute(TABLE_ROUTVARLOG, COL_IDSOURCE_ROUTVARLOG, lID)
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_LOGICAL)
        Call MajTableLink(lID, DEVIO_DATA_LOGICAL, COL_TYPESOURCE_TRIGGER, COL_IDSOURCE_TRIGGER, TABLE_TRIGGER, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_LOGICAL, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_LOGICAL, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_LOGICAL, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_LOGICAL, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_DATA_LOGICAL, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmMask(lID, DEVIO_DATA_LOGICAL, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_VARLOG), rs(COL_IDEQ_VARLOG))
        iReturn = DevIODBVBTRCreateVarLog(lNumType, -1, sEntity(0))
        rs.Delete
    End If

End Sub

Public Sub DeleteVarAlarm(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBVARALARM

    szReq = SELECTFROM & TABLE_VARALARM & WHERE & COL_ID_VARALARM & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) Then
        Call UpdateTableRoute(TABLE_ROUTVARALARM, COL_IDSOURCE_ROUTVARALARM, lID)
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_ALARM)
        Call MajTableLink(lID, DEVIO_DATA_ALARM, COL_TYPESOURCE_TRIGGER, COL_IDSOURCE_TRIGGER, TABLE_TRIGGER, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_ALARM, COL_TYPESOURCE_INHIBE, COL_IDSOURCE_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_ALARM, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_ALARM, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_ALARM, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_DATA_ALARM, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmMask(lID, DEVIO_DATA_ALARM, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_VARALARM), rs(COL_IDEQ_VARALARM))
        iReturn = DevIODBVBTRCreateVarAlarm(lNumType, -1, sEntity(0))
        rs.Delete
    End If

End Sub

Public Sub DeleteVarAna(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBVARPHY

    szReq = SELECTFROM & TABLE_VARPHYSI & WHERE & COL_ID_VARPHYSI & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call UpdateTableRoute(TABLE_ROUTVARPHY, COL_IDSOURCE_ROUTVARPHY, lID)
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_PHYSICAL)
        Call MajTableLink(lID, DEVIO_DATA_PHYSICAL, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_PHYSICAL, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_PHYSICAL, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_DATA_PHYSICAL, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_VARPHYSI), rs(COL_IDEQ_VARPHYSI))
        iReturn = DevIODBVBTRCreateVarPhy(lNumType, -1, sEntity(0))
        rs.Delete
    End If
            
End Sub

Public Sub DeleteVarCpt(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBVARCPT

    szReq = SELECTFROM & TABLE_VARCOMPTEUR & WHERE & COL_ID_VARCOMPTEUR & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_COUNTER)
        Call MajTableLink(lID, DEVIO_DATA_COUNTER, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_COUNTER, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_COUNTER, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_DATA_COUNTER, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_VARCOMPTEUR), rs(COL_IDEQ_VARCOMPTEUR))
        iReturn = DevIODBVBTRCreateVarCpt(lNumType, -1, sEntity(0))
        rs.Delete
    End If
            
End Sub

Public Sub DeleteVarChr(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBVARCHRONO

    szReq = SELECTFROM & TABLE_VARCHRONO & WHERE & COL_ID_VARCHRONO & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) Then
        Call SupprimeAdrSnmp(lID, DEVIO_DATA_CHRONOMETER)
        Call MajTableLink(lID, DEVIO_DATA_CHRONOMETER, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_CHRONOMETER, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_DATA_CHRONOMETER, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLinkAlarmSource(lID, DEVIO_DATA_CHRONOMETER, DEVIO_UNSIGNIFIANT_VBINT)
        
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_VARCHRONO), rs(COL_IDEQ_VARCHRONO))
        iReturn = DevIODBVBTRCreateVarChrono(lNumType, -1, sEntity(0))
        rs.Delete
    End If
  
End Sub

Public Sub DeleteUF(lID As Long)
Dim szReq As String
Dim rs As Recordset
Dim iReturn As Integer
Dim lNumType As Long
Dim sEntity(0) As DEVIODBUF

    szReq = SELECTFROM & TABLE_UF & WHERE & COL_ID_UF & EQUAL & lID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    If rsCount(rs) = 1 Then
        Call MajTableLink(lID, DEVIO_GROUP, "", COL_IDSOURCE_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call SupprimeAdrSnmp(lID, DEVIO_GROUP)
        Call MajTableLink(lID, DEVIO_GROUP, COL_TYPEDESTI_INHIBE, COL_IDDESTI_INHIBE, TABLE_INHIBE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_GROUP, COL_TYPEDESTI_LNKUF, COL_IDDESTI_LNKUF, TABLE_LNKUF, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_GROUP, COL_TYPEDESTI_LNKCONTEXTE, COL_IDDESTI_LNKCONTEXTE, TABLE_LNKCONTEXTE, DEVIO_UNSIGNIFIANT_VBINT)
        Call MajTableLink(lID, DEVIO_GROUP, COL_TYPEDESTI_ACQUISITION, COL_IDDESTI_ACQUISITION, TABLE_ACQUISITION, DEVIO_UNSIGNIFIANT_VBINT)
        lNumType = SupprimeInfoDico(rs(COL_MNEMO_UF), rs(COL_IDEQ_UF))
        iReturn = DevIODBVBTRCreateUF(lNumType, -1, sEntity(0))
        rs.Delete
    End If

End Sub


