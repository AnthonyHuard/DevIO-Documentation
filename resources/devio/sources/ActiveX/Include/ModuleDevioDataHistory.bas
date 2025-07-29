Attribute VB_Name = "ModuleDevioDataHistory"
Option Explicit



'indices des adresses des donnees de l'historique
Public Const IDX_ADH_BLOC = 1
Public Const IDX_ADH_DATA = 2


'donnees d'1 historique
Public G_lDataEquipment As Long
Public G_sDataHistory() As S_DATA_HISTORY
Public Type S_DATA_HISTORY
    bHistory As Boolean
    lID As Long
    iType As Integer
    szMnemo As String
    szDataAddress As String
    szBlocAddress As String
End Type



Public Sub GetAllDataEquipment(dbProject As Database, lEquipmentId As Long, lHistoryId As Long, bNewHistory As Boolean)
Dim rs As Recordset
Dim szReq As String
Dim lIndex As Long
Dim rs2 As Recordset
Dim bIhmTable As Boolean

    szReq = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
            COL_IDEQ_DONNEES & " = " & lEquipmentId & _
            " ORDER BY " & COL_IDBLOC_DONNEES & " , " & COL_MNEMO_DONNEES
    Set rs = dbProject.OpenRecordset(szReq)
    
    G_lDataEquipment = rsCount(rs)
    If G_lDataEquipment > 0 Then
        ReDim G_sDataHistory(G_lDataEquipment)
        
        'recup des donnees de l'histo dans la table source ou dans la table d'echanges (IHM)
        szReq = "SELECT * FROM " & TDB_IHM_DATA_HISTORY
        Set rs2 = dbProject.OpenRecordset(szReq)
        If rs2.RecordCount > 0 Then
            bIhmTable = True
        Else
            bIhmTable = False
        End If
        
        For lIndex = 1 To G_lDataEquipment
            G_sDataHistory(lIndex).lID = rs(COL_ID_DONNEES)
            G_sDataHistory(lIndex).iType = rs(COL_TYPE_DONNEES)
            G_sDataHistory(lIndex).szMnemo = rs(COL_MNEMO_DONNEES)
            
            'verif si la donnee est dans l'historique
            If bNewHistory = True Then
                G_sDataHistory(lIndex).bHistory = False
            Else
                CheckDataHistory dbProject, G_sDataHistory(lIndex).lID, G_sDataHistory(lIndex).iType, lHistoryId, G_sDataHistory(lIndex).szDataAddress, G_sDataHistory(lIndex).szBlocAddress, G_sDataHistory(lIndex).bHistory, bIhmTable
            End If
            
            'si donne dans l'historique, les adresses (historiques) ont ete recuperees
            If G_sDataHistory(lIndex).bHistory = False Then
                G_sDataHistory(lIndex).szDataAddress = rs(COL_ADRESSE_DONNEES)
                G_sDataHistory(lIndex).szBlocAddress = GetBlocAddress(dbProject, rs(COL_IDBLOC_DONNEES))
            End If
            
            rs.MoveNext
        Next lIndex
    End If

End Sub

Public Sub CheckDataHistory(dbProject As Database, lID As Long, iType As Integer, lHistoryId As Long, szDataAddress As String, szBlocAddress As String, bHistory As Boolean, bIhmTable As Boolean)
Dim rs As Recordset
Dim szReq As String

    If bIhmTable = False Then
        szReq = "SELECT * FROM " & TABLE_LNKHISTO & " WHERE " & _
                COL_IDDONNEE_LNKHISTO & " = " & lID & _
                " AND " & COL_TYPEDONNEE_LNKHISTO & " = " & iType & _
                " AND " & COL_IDHISTO_LNKHISTO & " = " & lHistoryId
    Else
        szReq = "SELECT * FROM " & TDB_IHM_DATA_HISTORY & " WHERE " & _
                COL_IHM_IDDONNEE_LNKHISTO & " = " & lID & _
                " AND " & COL_IHM_TYPEDONNEE_LNKHISTO & " = " & iType
    End If
    
    Set rs = dbProject.OpenRecordset(szReq)
    
    If rs.RecordCount > 0 Then
        rs.MoveFirst
        bHistory = True
        szDataAddress = DbNull(rs(COL_ADRDONNEE_LNKHISTO))
        szBlocAddress = DbNull(rs(COL_ADRBLOC_LNKHISTO))
    Else
        bHistory = False
    End If
    
End Sub

Public Function GetBlocAddress(dbProject As Database, lBlocId As Long) As String
Dim rs As Recordset
Dim szReq As String

    If lBlocId <> 0 Then
        szReq = "SELECT * FROM " & TABLE_BLOCS & " WHERE " & COL_ID_BLOCS & " = " & lBlocId
        Set rs = dbProject.OpenRecordset(szReq)
        
        If rs.RecordCount > 0 Then
            rs.MoveFirst
            GetBlocAddress = rs(COL_ADRESSE_BLOCS)
        Else
            GetBlocAddress = ""
        End If
    Else
        GetBlocAddress = ""
    End If

End Function

Public Function WriteDataHistory(dbProject As Database)
Dim rs As Recordset
Dim szReq As String
Dim lIndex As Long

    szReq = "DELETE * FROM " & TDB_IHM_DATA_HISTORY
    dbProject.Execute (szReq)
    
    szReq = "SELECT * FROM " & TDB_IHM_DATA_HISTORY
    Set rs = dbProject.OpenRecordset(szReq)
    
    For lIndex = 1 To G_lDataEquipment
        If FormDevioDataHistory.lvData.ListItems(lIndex).Checked = True Then
            rs.AddNew
            rs(COL_IHM_IDDONNEE_LNKHISTO) = G_sDataHistory(lIndex).lID
            rs(COL_IHM_TYPEDONNEE_LNKHISTO) = G_sDataHistory(lIndex).iType
            rs(COL_IHM_ADRBLOC_LNKHISTO) = DbNull((FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_BLOC).Text))
            rs(COL_IHM_ADRDONNEE_LNKHISTO) = FormDevioDataHistory.lvData.ListItems(lIndex).ListSubItems(IDX_ADH_DATA).Text
            rs(COL_IHM_MNEMODONNEE_LNKHISTO) = G_sDataHistory(lIndex).szMnemo
            rs.Update
        End If
    Next lIndex
    
End Function

