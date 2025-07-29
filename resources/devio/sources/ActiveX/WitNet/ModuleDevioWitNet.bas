Attribute VB_Name = "ModuleDevioWitNet"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE

Public Const DEF_WITNET_RETRIES = 3
Public Const DEF_WITNET_INACTIVITY = 30
Public Const DEF_WITNET_RESPONSE = 5000
Public Const DEF_WITNET_SESSION = 3600


'formats
Public Const IDX_BOOL = 0
Public Const IDX_BYTE = 1
Public Const IDX_CHAR = 2
Public Const IDX_UCHAR = 3
Public Const IDX_SHORT = 4
Public Const IDX_USHORT = 5
Public Const IDX_INT = 6
Public Const IDX_UINT = 7
Public Const IDX_LONG = 8
Public Const IDX_ULONG = 9
Public Const IDX_FLOAT = 10
Public Const IDX_DOUBLE = 11
Public Const IDX_STRING = 12


'donnees particulieres
Public Const WIT_ADR_DATE = "D"
Public Const WIT_ADR_DATE_JOUR = "JOUR"
Public Const WIT_ADR_DATE_MOIS = "MOIS"
Public Const WIT_ADR_DATE_ANNEE = "ANNEE"
Public Const WIT_ADR_DATE_HEURE = "HEURE"
Public Const WIT_ADR_DATE_MINUTE = "MINUTE"
Public Const WIT_ADR_DATE_SECONDE = "SECONDE"

Public Const WIT_T_HISTORY_ADDRESS = "T/"
Public Const WIT_J_HISTORY_ADDRESS = "J"
Public Const WIT_DATA_UNUSED = "0"

Public Const NO_ADDRESSE_INTO_FRAME = "-NOADR"

Public Const ARG_ALRM = "-ACQALARM"
Public Const ARG_TIME = "-UPDTIME"

'tailles maxi
Public Const LEN_ACCESS_CODE = 8
Public Const LEN_BLOC_ADDRESS = 5
Public Const LEN_HISTORY_ADDRESS = LEN_BLOC_ADDRESS

'mots cles
Public Const CH_CODE = "-CODE"
Public Const CH_FAMILY = "-FAMILY"

Public Const CH_SEPARATOR = CH_SLASH
Public Const CH_ETOILE = "*"

'types IO
Public Const WIT_TYPE_E_OU_ES = TYPE_ALL + 1 + TYPE_E
Public Const WIT_TYPE_S_OU_ES = TYPE_ALL + 1 + TYPE_S


Public Const SIZE_MIN_REGEX = 1


'BD Wit Net
Public Const TDB_EQPT = "Equipment"
Public Const COL_EQPT_FAMILY = "usFamily"
Public Const COL_EQPT_NAME = "szName"
Public Const COL_EQPT_HISTORY = "bHistory"
Public Const COL_EQPT_DATE = "bDate"

Public Const TDB_BLOC = "Block"
Public Const COL_BLOC_ID = "usID"
Public Const COL_BLOC_ADDRESS = "szAddress"
Public Const COL_BLOC_FIELD = "szField"
Public Const COL_BLOC_DESCRIPTION = "szDescription"
Public Const COL_BLOC_IO = "usIO"
Public Const COL_BLOC_FAMILY = "b"
Public Const COL_BLOC_HELP = "usHelp"
Public Const COL_BLOC_REGEX = "szRegex"
Public Const COL_BLOC_HISTO = "bHisto"
Public Const COL_BLOC_SINGLEWRITE = "bSingleWrite"

Public Const TDB_DATA = "Data"
Public Const COL_DATA_ID = "usID"
Public Const COL_DATA_BLOCK = "usBlockID"
Public Const COL_DATA_ADDRESS = "szAddress"
Public Const COL_DATA_FIELD = "szField"
Public Const COL_DATA_DESCRIPTION = "szDescription"
Public Const COL_DATA_IO = "usIO"
Public Const COL_DATA_TYPE = "usType"
Public Const COL_DATA_ELEMENTS = "usElements"
Public Const COL_DATA_REGEX = "szRegex"


'STRUCTURES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Type S_BLOC_WITNET
    iID As Integer
    szDescription As String
    szAddress As String
    szField As String
    iIO As Integer
    szHelp As String
    szRegex As String
End Type

Public Type S_BLOC_DATA
    iDevioID As Integer
    iDevioIO As Integer
    iID As Integer
End Type

Public Type S_DATA_ADDRESS
    szAddress As String
    szField As String
    szDescription As String
    iIO As Integer
    iType As Integer
    iElements As Integer
    szRegex As String
End Type

Public Type S_DATA_BLOC_HISTORY
    lID As Long
    szMnemo As String
    szAddress As String
    lDataBloc As Long
    sDataHisto() As S_DATA_HISTORY
End Type


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public G_sDataBlocHisto() As S_DATA_BLOC_HISTORY
Public G_lDataBlocHisto As Long
Public G_sDataAllEquipment() As S_DATA_HISTORY
Public G_lDataAllEquipment As Long


Public G_sDataHistoryJ() As S_DATA_HISTORY
Public G_sDataHistoryT() As S_DATA_HISTORY
Public G_lDataEquipmentJ As Long
Public G_lDataEquipmentT As Long


'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Function LoadComboEquipment(ComboEquipment As ComboBox, Optional szEquipmentId As String) As Integer
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    ComboEquipment.Clear

    'connection a la base
    sDBActiveX.bConnect = DBConnectActiveX(App.Path & CH_BACKSLASH & App.EXEName & EXT_MDB)
        
    If sDBActiveX.bConnect = True Then
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(TDB_EQPT)
        iCount = rsCount(rs)
        If iCount > 0 Then
            For iIndex = 0 To iCount - 1
                ComboEquipment.AddItem rs(COL_EQPT_NAME), rs(COL_EQPT_FAMILY)
                rs.MoveNext
            Next iIndex
        End If
    Else
        szEquipmentId = ""
    End If
    
    If szEquipmentId = "" Then
        LoadComboEquipment = COMBO_NO_SELECTION
    Else
        LoadComboEquipment = CInt(szEquipmentId)
    End If

End Function

Public Function EquipmentParametersLoad(szParam As String) As String
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer
Dim szCode As String

    EquipmentParametersLoad = "0"
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = CH_FAMILY Then
            EquipmentParametersLoad = GetArgNextKeyword(szWord(), iIndex, iArg)
        End If
    Next iIndex

End Function

Public Function CheckSupportedEntity(szFamily As String, szColumn As String) As Boolean
Dim iFamily As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
    
    'init
    CheckSupportedEntity = False
    
    On Error GoTo FamilyError
    iFamily = CInt(szFamily)
    On Error GoTo 0
    
    'connection a la base
    sDBActiveX.bConnect = DBConnectActiveX(App.Path & CH_BACKSLASH & App.EXEName & EXT_MDB)
        
    If sDBActiveX.bConnect = True Then
        szReq = "SELECT * FROM " & TDB_EQPT & " WHERE " & COL_EQPT_FAMILY & " = " & iFamily
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        iCount = rsCount(rs)
        If iCount = 1 Then
            If rs(szColumn) = True Then
                CheckSupportedEntity = True
            Else
                MsgBox DllLoadResString(1171) & rs(COL_EQPT_NAME), vbInformation, DllLoadResString(1170)
            End If
        Else
            MsgBox DllLoadResString(1172) & DllLoadResString(1173) & Chr(13) & szFamily, vbError, DllLoadResString(1170)
        End If
    Else
        MsgBox DllLoadResString(1172), vbExclamation, DllLoadResString(1170)
    End If
    
    GoTo EndCheckSupportedEntity
    
FamilyError:
    MsgBox DllLoadResString(1172) & DllLoadResString(1174) & Chr(13) & szFamily, vbError, DllLoadResString(1170)

EndCheckSupportedEntity:


End Function

Public Sub GetAllWitHistoryDataEquipment(dbProject As Database, lEquipmentId As Long, lHistoryId As Long, bNewHistory As Boolean, szAddressType As String)
Dim rs As Recordset
Dim rsBloc As Recordset
Dim lBlocs As Integer
Dim lIndexBloc As Integer
Dim lData As Integer
Dim szReq As String
Dim lIndex As Long
Dim rs2 As Recordset
Dim bIhmTable As Boolean

    'init
    G_lDataEquipment = 0
    ReDim G_sDataHistory(G_lDataEquipment)
    
    szReq = "SELECT * FROM " & TABLE_BLOCS & " WHERE " & _
            COL_ADRESSE_BLOCS & " LIKE '" & szAddressType & "*" & "'"
    Set rsBloc = dbProject.OpenRecordset(szReq)
    lBlocs = rsCount(rsBloc)
    
    If lBlocs > 0 Then
        For lIndexBloc = 1 To lBlocs
            szReq = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                    COL_IDEQ_DONNEES & " = " & lEquipmentId & _
                    " AND " & COL_IDBLOC_DONNEES & " = " & rsBloc(COL_ID_BLOCS) & _
                    " ORDER BY " & COL_MNEMO_DONNEES
            Set rs = dbProject.OpenRecordset(szReq)
            
            lData = rsCount(rs)
            If lData > 0 Then
                ReDim Preserve G_sDataHistory(G_lDataEquipment + lData)
                
                'recup des donnees de l'histo dans la table source ou dans la table d'echanges (IHM)
                szReq = "SELECT * FROM " & TDB_IHM_DATA_HISTORY
                Set rs2 = dbProject.OpenRecordset(szReq)
                If rs2.RecordCount > 0 Then
                    bIhmTable = True
                Else
                    bIhmTable = False
                End If
                
                For lIndex = 1 To lData
                    G_sDataHistory(G_lDataEquipment + lIndex).lID = rs(COL_ID_DONNEES)
                    G_sDataHistory(G_lDataEquipment + lIndex).iType = rs(COL_TYPE_DONNEES)
                    G_sDataHistory(G_lDataEquipment + lIndex).szMnemo = rs(COL_MNEMO_DONNEES)
                    
                    'verif si la donnee est dans l'historique
                    If bNewHistory = True Then
                        G_sDataHistory(lIndex).bHistory = False
                    Else
                        CheckDataHistory dbProject, G_sDataHistory(G_lDataEquipment + lIndex).lID, G_sDataHistory(G_lDataEquipment + lIndex).iType, lHistoryId, G_sDataHistory(G_lDataEquipment + lIndex).szDataAddress, G_sDataHistory(G_lDataEquipment + lIndex).szBlocAddress, G_sDataHistory(G_lDataEquipment + lIndex).bHistory, bIhmTable
                    End If
                    
                    'si donne dans l'historique, les adresses (historiques) ont ete recuperees
                    If G_sDataHistory(G_lDataEquipment + lIndex).bHistory = False Then
                        G_sDataHistory(G_lDataEquipment + lIndex).szDataAddress = rs(COL_ADRESSE_DONNEES)
                        G_sDataHistory(G_lDataEquipment + lIndex).szBlocAddress = GetBlocAddress(dbProject, rs(COL_IDBLOC_DONNEES))
                    End If
                    
                    rs.MoveNext
                Next lIndex
                
                G_lDataEquipment = G_lDataEquipment + lData

            End If
            
            rsBloc.MoveNext
        Next lIndexBloc
    End If

End Sub

Public Sub GetAllWitHistoryDataBloc(dbProject As Database, lEquipmentId As Long, lHistoryId As Long, bNewHistory As Boolean)
Dim rs As Recordset
Dim rsBloc As Recordset
Dim iCount As Integer
Dim lIndexBloc As Integer
Dim szReq As String
Dim lIndex As Long
Dim rs2 As Recordset
Dim bIhmTable As Boolean

    'init
    G_lDataBlocHisto = 0
    ReDim G_sDataBlocHisto(G_lDataBlocHisto)
    
    If sDBActiveX.bConnect = True Then
        szReq = SELECTFROM & TDB_BLOC & WHERE & COL_BLOC_HISTO & " = True" & ORDERBY & COL_BLOC_ADDRESS & DESC
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        iCount = rsCount(rs)
        
        If iCount > 0 Then
            For lIndex = 1 To iCount
                If lIndex = 1 Then
                    szReq = SELECTFROM & TABLE_BLOCS & WHERE & _
                            COL_IDEQ_DONNEES & " = " & lEquipmentId & ET & "(" & _
                            COL_ADRESSE_BLOCS & " LIKE '" & rs(COL_BLOC_ADDRESS) & "*" & "'"
                Else
                    szReq = szReq & OU & _
                            COL_ADRESSE_BLOCS & " LIKE '" & rs(COL_BLOC_ADDRESS) & "*" & "'"
                End If
                
                rs.MoveNext
                
            Next lIndex
            
            szReq = szReq & ")" & ORDERBY & COL_MNEMO_BLOCS
        Else
            szReq = ""
        End If
    Else
        szReq = ""
    End If
    
    If szReq <> "" Then
        Set rsBloc = dbProject.OpenRecordset(szReq)
        G_lDataBlocHisto = rsCount(rsBloc)
        
        If G_lDataBlocHisto > 0 Then
            ReDim Preserve G_sDataBlocHisto(G_lDataBlocHisto)
            
            For lIndexBloc = 1 To G_lDataBlocHisto
                G_sDataBlocHisto(lIndexBloc).lID = rsBloc(COL_ID_BLOCS)
                G_sDataBlocHisto(lIndexBloc).szMnemo = rsBloc(COL_MNEMO_BLOCS)
                G_sDataBlocHisto(lIndexBloc).szAddress = rsBloc(COL_ADRESSE_BLOCS)
                
                szReq = "SELECT * FROM " & TABLE_DONNEES & " WHERE " & _
                        COL_IDEQ_DONNEES & " = " & lEquipmentId & _
                        " AND " & COL_IDBLOC_DONNEES & " = " & rsBloc(COL_ID_BLOCS) & _
                        " ORDER BY " & COL_MNEMO_DONNEES
                Set rs = dbProject.OpenRecordset(szReq)
                
                G_sDataBlocHisto(lIndexBloc).lDataBloc = rsCount(rs)
                ReDim Preserve G_sDataBlocHisto(lIndexBloc).sDataHisto(G_sDataBlocHisto(lIndexBloc).lDataBloc)
                
                If G_sDataBlocHisto(lIndexBloc).lDataBloc > 0 Then
                    'recup des donnees de l'histo dans la table source ou dans la table d'echanges (IHM)
                    szReq = "SELECT * FROM " & TDB_IHM_DATA_HISTORY
                    Set rs2 = dbProject.OpenRecordset(szReq)
                    If rs2.RecordCount > 0 Then
                        bIhmTable = True
                    Else
                        bIhmTable = False
                    End If
                    
                    For lIndex = 1 To G_sDataBlocHisto(lIndexBloc).lDataBloc
                        G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).lID = rs(COL_ID_DONNEES)
                        G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).iType = rs(COL_TYPE_DONNEES)
                        G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).szMnemo = rs(COL_MNEMO_DONNEES)
                        
                        'verif si la donnee est dans l'historique
                        If bNewHistory = True Then
                            'G_sDataBlocHisto(lIndex).bHistory = False
                            G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).bHistory = False
                        Else
                            'Call CheckDataHistory( _
                                                    dbProject, _
                                                    G_sDataBlocHisto(G_lDataBlocHisto + lIndex).lID, _
                                                    G_sDataBlocHisto(G_lDataBlocHisto + lIndex).iType, _
                                                    lHistoryId, _
                                                    G_sDataBlocHisto(G_lDataBlocHisto + lIndex).szDataAddress, _
                                                    G_sDataBlocHisto(G_lDataBlocHisto + lIndex).szBlocAddress, _
                                                    G_sDataBlocHisto(G_lDataBlocHisto + lIndex).bHistory, _
                                                    bIhmTable)
                            Call CheckDataHistory( _
                                                    dbProject, _
                                                    G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).lID, _
                                                    G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).iType, _
                                                    lHistoryId, _
                                                    G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).szDataAddress, _
                                                    G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).szBlocAddress, _
                                                    G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).bHistory, _
                                                    bIhmTable)
                                                    
                        End If
                        
                        'si donne dans l'historique, les adresses (historiques) ont ete recuperees
                        If G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).bHistory = False Then
                            G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).szDataAddress = rs(COL_ADRESSE_DONNEES)
                            G_sDataBlocHisto(lIndexBloc).sDataHisto(lIndex).szBlocAddress = GetBlocAddress(dbProject, rs(COL_IDBLOC_DONNEES))
                        End If
                        
                        rs.MoveNext
                    Next lIndex
                    
                End If
                
                rsBloc.MoveNext
            Next lIndexBloc
        End If
    End If
    
End Sub

Public Function CheckRegex(szRegex As String, szAddress As String, vMin As Variant, vMax As Variant) As Boolean

    'init
    CheckRegex = False
    
    'chaine de restriction ecrite de la maniere suivante: [x-y...z] ([A-H], [0-254], [1-255])
    If Len(szRegex) > (Len(CH_BRAQUET_ON) + SIZE_MIN_REGEX + Len(CH_MINUS) + Len(CH_BRAQUET_OFF)) Then
        vMin = Mid(szRegex, 1 + Len(CH_BRAQUET_ON), SIZE_MIN_REGEX)
        vMax = Mid(szRegex, 1 + Len(CH_BRAQUET_ON) + SIZE_MIN_REGEX + Len(CH_MINUS), Len(szRegex) - Len(CH_BRAQUET_ON) - SIZE_MIN_REGEX - Len(CH_MINUS) - Len(CH_BRAQUET_OFF))
        
        If szAddress <> "" Then
            'determination du type de donnee en fonction du 1er caractere
            If vMin = "0" Or vMin = "1" Or vMin = "2" Or vMin = "3" Or vMin = "4" _
            Or vMin = "5" Or vMin = "6" Or vMin = "7" Or vMin = "9" Or vMin = "9" _
            Then
                'chaine numérique
                If CLng(szAddress) > CLng(vMax) Or CLng(szAddress) < CLng(vMin) Then
                    CheckRegex = False
                Else
                    CheckRegex = True
                End If
            Else
                'si majuscules
                If UCase(szRegex) = szRegex Then
                    If szAddress > vMax Or szAddress < vMin Then
                        CheckRegex = False
                    Else
                        CheckRegex = True
                    End If
                Else
                    If szAddress > vMax Or szAddress < vMin Then
                        CheckRegex = False
                    Else
                        CheckRegex = True
                    End If
                End If
            End If
            
        Else
            'recup vMin & vMax
            CheckRegex = True
        End If
    End If
    
End Function

