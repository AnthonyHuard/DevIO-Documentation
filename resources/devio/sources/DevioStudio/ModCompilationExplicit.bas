Attribute VB_Name = "CompilationExplicit"
Option Explicit


Public Function CreationStartMessageList(lMessage As Long)

    FrmCompile.ListMessage.AddItem ("")
    FrmCompile.ListMessage.AddItem ("=======================================")
    FrmCompile.ListMessage.AddItem (DllLoadResString(lMessage))

End Function

Private Function CreationStoptMessageList(lCount As Long)

    FrmCompile.ListMessage.AddItem (lCount & DllLoadResString(5476))
    FrmCompile.ListMessage.AddItem ("=======================================")
    FrmCompile.ListMessage.AddItem ("")

End Function

Public Function CreationLnkHistoTR() As Integer
Dim TabLink() As DEVIODBLINKHISTO
Dim rsTable As Recordset
Dim rs As Recordset
Dim szReq As String
Dim lCount As Long
Dim lIndex As Long

    CreationLnkHistoTR = 0
    Call CreationStartMessageList(5474)
    
    szReq = SELECTFROM & TABLE_LNKHISTO & JOINT & TABLE_DONNEES & WHERE & _
            COL_IDDONNEE_LNKHISTO & EQUAL & COL_ID_DONNEES & _
            ORDERBY & COL_IDHISTO_LNKHISTO & ORDERNEXT & COL_NBELT_DONNEES & ORDERNEXT & COL_TYPEDONNEE_LNKHISTO & ORDERNEXT & COL_IDDONNEE_LNKHISTO
    Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rsTable)
    If lCount > 0 Then
        ReDim TabLink(lCount)
        
        For lIndex = 0 To lCount - 1
            'type de donnee (attention au type tableau)
            If rsTable(COL_NBELT_DONNEES) > 1 And rsTable(COL_TYPE_DONNEES) <> DEVIO_DATA_STRING Then
                TabLink(lIndex).usTypeDonnee = DEVIO_DATA_ARRAY
            Else
                TabLink(lIndex).usTypeDonnee = rsTable(COL_TYPE_DONNEES)
            End If
            
            'ID histo
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & DEVIO_DATA_HISTORICAL & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDHISTO_LNKHISTO)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lHisto = rs(COL_NUMTYPE_DICO)
            Else
                'provoque le saut de l'enregistrement dans la DLL C
                TabLink(lIndex).lHisto = DEVIO_UNSIGNIFIANT
            End If
            
            'ID donnee
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & TabLink(lIndex).usTypeDonnee & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDDONNEE_LNKHISTO)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lDonnee = rs(COL_NUMTYPE_DICO)
            Else
                'provoque le saut de l'enregistrement dans la DLL C
                TabLink(lIndex).lHisto = DEVIO_UNSIGNIFIANT
            End If
            
            If TabLink(lIndex).lHisto = DEVIO_UNSIGNIFIANT Then
                'l'entite n'existe plus: nettoyage de la base
                rsTable.Delete
            Else
                TabLink(lIndex).pszAdrBloc = DbNull(rsTable(COL_ADRBLOC_LNKHISTO))
                TabLink(lIndex).pszAdrDonnee = DbNull(rsTable(COL_ADRDONNEE_LNKHISTO))
            End If
            
            DoEvents
            rsTable.MoveNext
        Next lIndex
        
        CreationLnkHistoTR = DevIODBVBTRCreateLnkHisto(lCount, TabLink(0))
    End If
    
    Call CreationStoptMessageList(lCount)

End Function

Public Function CreationConnectionTR() As Integer
Dim TabLink() As DEVIODBCONNECTION
Dim rsTable As Recordset
Dim rs As Recordset
Dim szReq As String
Dim lCount As Long
Dim lIndex As Long

    CreationConnectionTR = 0
    Call CreationStartMessageList(5730)
    
    'ouverture de la table des connections
    szReq = SELECTFROM & TABLE_CONNECTION & WHERE & COL_IDDESTI_CONNECTION & " > 0" & ORDERBY & COL_ID_CONNECTION
    Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rsTable)
    If lCount > 0 Then
        ReDim TabLink(lCount)
        
        For lIndex = 0 To lCount - 1
            'type source
            TabLink(lIndex).usTypeSource = rsTable(COL_TYPESOURCE_CONNECTION)
            
            'ID source
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & TabLink(lIndex).usTypeSource & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDSOURCE_CONNECTION)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lSource = rs(COL_NUMTYPE_DICO)
            Else
                TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT
            End If
            
            'type desti
            TabLink(lIndex).usTypeDesti = rsTable(COL_TYPEDESTI_CONNECTION)
            
            'ID desti
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & TabLink(lIndex).usTypeDesti & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDDESTI_CONNECTION)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lDesti = rs(COL_NUMTYPE_DICO)
            Else
                'provoque le saut de l'enregistrement dans la DLL C
                TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT
            End If
            
            If TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT Then
                'l'entite n'existe plus: nettoyage de la base
                rsTable.Delete
            Else
                TabLink(lIndex).usMaxRetry = rsTable(COL_TRY_CONNECTION)
                TabLink(lIndex).lInterval = rsTable(COL_INTERVAL_CONNECTION)
            End If
            
            DoEvents
            rsTable.MoveNext
        Next lIndex
                
        CreationConnectionTR = DevIODBVBTRCreateConnection(lCount, TabLink(0))
    End If
    
    Call CreationStoptMessageList(lCount)

End Function

Public Function CreationAcquisitionTR() As Integer
Dim TabLink() As DEVIODBLINK
Dim rsTable As Recordset
Dim rs As Recordset
Dim szReq As String
Dim lCount As Long
Dim lIndex As Long

    CreationAcquisitionTR = 0
    Call CreationStartMessageList(5700)
    
    'ouverture de la table des acquisitions
    szReq = SELECTFROM & TABLE_ACQUISITION & WHERE & COL_IDDESTI_ACQUISITION & " > 0" & ORDERBY & COL_ID_ACQUISITION
    Set rsTable = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rsTable)
    If lCount > 0 Then
        ReDim TabLink(lCount)
        
        For lIndex = 0 To lCount - 1
            'type source
            TabLink(lIndex).usTypeSource = rsTable(COL_TYPESOURCE_ACQUISITION)
            
            'ID source
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & TabLink(lIndex).usTypeSource & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDSOURCE_ACQUISITION)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lSource = rs(COL_NUMTYPE_DICO)
            Else
                TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT
            End If
            
            'type desti
            TabLink(lIndex).usTypeDesti = rsTable(COL_TYPEDESTI_ACQUISITION)

            'verif si c'est pas un tableau
            If (TabLink(lIndex).usTypeDesti >= DEVIO_DATA_BOOL And TabLink(lIndex).usTypeDesti < DEVIO_DATA_ARRAY) Then
                szReq = SELECTFROM & TABLE_DONNEES & WHERE & COL_ID_DONNEES & EQUAL & rsTable(COL_IDDESTI_ACQUISITION)
                Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                If rsCount(rs) = 1 Then
                    If rs(COL_NBELT_DONNEES) > 1 Then
                        TabLink(lIndex).usTypeDesti = DEVIO_DATA_ARRAY
                    End If
                End If
            End If
            
            'ID desti
            szReq = SELECTFROM & TABLE_DICO & WHERE & _
                    COL_TYPE_DICO & EQUAL & TabLink(lIndex).usTypeDesti & ET & _
                    COL_NUMTYPEINTERNE_DICO & EQUAL & rsTable(COL_IDDESTI_ACQUISITION)
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            If rsCount(rs) = 1 Then
                TabLink(lIndex).lDesti = rs(COL_NUMTYPE_DICO)
            Else
                'provoque le saut de l'enregistrement dans la DLL C
                TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT
            End If
                
            If TabLink(lIndex).lSource = DEVIO_UNSIGNIFIANT Then
                'l'entite n'existe plus: nettoyage de la base
                rsTable.Delete
            End If
            
            DoEvents
            rsTable.MoveNext
        Next lIndex
        
        CreationAcquisitionTR = DevIODBVBTRCreateAcquisition(lCount, TabLink(0))
    End If
    
    Call CreationStoptMessageList(lCount)

End Function
