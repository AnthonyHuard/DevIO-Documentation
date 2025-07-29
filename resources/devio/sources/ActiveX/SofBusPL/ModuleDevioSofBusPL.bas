Attribute VB_Name = "ModuleDevioSofBusPL"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE


Public Const DEF_SOFBUS_RETRIES = 3
Public Const DEF_SOFBUS_INACTIVITY = 30
Public Const DEF_SOFBUS_RESPONSE = 5000
Public Const DEF_SOFBUS_SESSION = 3600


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
Public Const SOFBUS_ADR_DATE_DAY = "1"
Public Const SOFBUS_ADR_DATE_MONTH = "2"
Public Const SOFBUS_ADR_DATE_YEAR = "3"
Public Const SOFBUS_ADR_DATE_HOUR = "4"
Public Const SOFBUS_ADR_DATE_MINUTE = "5"
Public Const SOFBUS_ADR_DATE_SECOND = "6"
Public Const SOFBUS_ADR_DATE_WEEKDAY = "7"
Public Const SOFBUS_ADR_DATE_WEEK = ""


'tailles maxi
Public Const LEN_CODE = 4
Public Const LEN_PASSWORD = 12
Public Const LEN_BLOC_ADDRESS = 5
Public Const LEN_DATA_MODBUS = 7 'xxx/x/x

'mots cles
Public Const ARG_ADDRESS = "-MOD"
Public Const ARG_CODE1 = "-ID1"
Public Const ARG_CODE2 = "-ID2"
Public Const ARG_EQPT = "-EQPT"
Public Const ARG_HISTO = "-FULLHISTO"
Public Const ARG_ALRM = "-ACQALARM"
Public Const ARG_TIME = "-UPDTIME"
Public Const ARG_PC = "-PC"
Public Const ARG_SOFBUS = "-SOFBUS"
Public Const ARG_LACBUS = "-LACBUS"

Public Const ARG_EMIN = "-EMIN"
Public Const ARG_EMAX = "-E"
Public Const ARG_PMIN = "-N"
Public Const ARG_PMAX = "-X"

Public Const MIN_MODBUS_EQPT = 1
Public Const MAX_MODBUS_EQPT = 65535
Public Const MIN_CODE_EQPT = 0
Public Const MAX_CODE_EQPT = 9999
Public Const MIN_SOFBUS_ADDRESS = 1
Public Const MAX_SOFBUS_ADDRESS = 65535

Public Const DEF_MODEL_NAME = "_DefModel_"

Public Const CH_BLOCK_ADDRESS_WORD = "W"
Public Const CH_BLOCK_ADDRESS_BIT = "B"


'BD Wit Net
Public Const TDB_EQPT_S = "EquipmentSofBus"
Public Const TDB_EQPT_L = "EquipmentLacbus"
Public Const COL_EQPT_ID = "usID"
Public Const COL_EQPT_NAME = "szName"
Public Const COL_EQPT_HISTORY = "bHistory"
Public Const COL_EQPT_PWD = "bPwd"
Public Const COL_EQPT_CHANNEL = "bChannels"

Public Const TDB_BLOC_S = "BlockSofBus"
Public Const TDB_BLOC_L = "BlockLacbus"
Public Const COL_BLOC_ID = "usID"
Public Const COL_BLOC_ADDRESS = "szAddress"
Public Const COL_BLOC_DESC = "usDescription"
Public Const COL_BLOC_IO = "usIO"
Public Const COL_BLOC_TYPE = "usType"
Public Const COL_BLOC_MNEMO = "szMnemo"
Public Const COL_BLOC_UNIC = "bUnicity"
Public Const COL_BLOC_PERIOD = "bPeriod"

Public Const TDB_DATA_S = "DataSofBus"
Public Const TDB_DATA_L = "DataLacbus"
Public Const COL_DATA_ID = "usID"
Public Const COL_DATA_BLOCK = "usBlockID"
Public Const COL_DATA_ADDRESS = "szAddress"
Public Const COL_DATA_DESC = "usDescription"
Public Const COL_DATA_IO = "usIO"
Public Const COL_DATA_TYPE = "usType"
Public Const COL_DATA_ELEMENT = "usNbElt"
Public Const COL_DATA_MAX = "usMax"
Public Const COL_DATA_MNEMO = "szMnemo"
Public Const COL_DATA_SIGN = "bSign"

Public Enum e_IDX_PC
    IDX_PC_1
    IDX_PC_2
    IDX_PC_3
    IDX_PC_4
End Enum

'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public G_bUnicBlock As Boolean

Public G_szPathEXEName As String


Public Type S_SOFBUS
    bVisible As Boolean
    bEnabled As Boolean
    iValue As Integer
    lTagEqpt As Long
    lTagBloc As Long
    lTagHisto As Long
    lTagTime As Long
    szTableEqpt As String
    szTableBloc As String
    bSofBusArgIE As Boolean
    szCaption As String
    szArgSofBus As String
    bSofBus As Boolean
End Type
Public sSofbus As S_SOFBUS


'STRUCTURES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Function LoadComboEquipment(ComboEquipment As ComboBox, szTable As String, Optional szEquipment As String = "") As Integer
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    LoadComboEquipment = COMBO_NO_SELECTION

    ComboEquipment.Clear

    'connection a la base
    sDBActiveX.bConnect = DBConnectActiveX(G_szPathEXEName & EXT_MDB)
        
    If sDBActiveX.bConnect = True Then
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szTable)
        iCount = rsCount(rs)
        
        If iCount > 0 Then
            For iIndex = 0 To iCount - 1
                ComboEquipment.AddItem rs(COL_EQPT_NAME), rs(COL_EQPT_ID)
                
                If szEquipment = rs(COL_EQPT_NAME) Then
                    LoadComboEquipment = rs(COL_EQPT_ID)
                End If
                
                rs.MoveNext
            Next iIndex
        End If
    End If
    
    ComboEquipment.ListIndex = COMBO_NO_SELECTION
    ComboEquipment.Visible = True
    
End Function

Public Function GetAllHistoryDataEquipment(dbProject As Database, lEquipmentId As Long, lHistoryId As Long, bNewHistory As Boolean, szAddressType As String) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim rsHist As Recordset
Dim bIhmTable As Boolean

    'init
    GetAllHistoryDataEquipment = True
    
    G_lDataEquipment = 0
    ReDim G_sDataHistory(G_lDataEquipment)
    
    szReq = SELECTFROM & TABLE_BLOCS & WHERE & _
            COL_ADRESSE_BLOCS & " = " & CH_2COTES & szAddressType & CH_2COTES & ET & COL_IDEQ_BLOCS & " = " & lEquipmentId
    Set rs = dbProject.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        szReq = SELECTFROM & TABLE_DONNEES & WHERE & _
                COL_IDEQ_DONNEES & " = " & lEquipmentId & _
                ET & COL_IDBLOC_DONNEES & " = " & rs(COL_ID_BLOCS) & _
                ORDERBY & COL_MNEMO_DONNEES
        Set rs = dbProject.OpenRecordset(szReq)
        
        lCount = rsCount(rs)
        If lCount > 0 Then
            ReDim Preserve G_sDataHistory(G_lDataEquipment + lCount)
            
            'recup des donnees de l'histo dans la table source ou dans la table d'echanges (IHM)
            szReq = SELECTFROM & TDB_IHM_DATA_HISTORY
            Set rsHist = dbProject.OpenRecordset(szReq)
            If rsHist.RecordCount > 0 Then
                bIhmTable = True
            Else
                bIhmTable = False
            End If
            
            For lIndex = 1 To lCount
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
            
            G_lDataEquipment = G_lDataEquipment + lCount

        End If
        
    Else
        GetAllHistoryDataEquipment = False
        'MsgBox DllLoadResString(1170), vbExclamation, App.EXEName
    End If

End Function

Public Function CheckBlockAddressUnicity(iCount As Integer, dbDevio As Database, szAddress As String, iEquipment As Integer) As Boolean
Dim szReq As String
Dim rs As Recordset

    'si adresse modbus
    If IsNumeric(szAddress) = True Then
        CheckBlockAddressUnicity = True
    Else
        'init
        CheckBlockAddressUnicity = False
        
        'le bloc doit il etre unique ?
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & COL_BLOC_ADDRESS & ISLIKE & szAddress & CH_2COTES
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            If rs(COL_BLOC_UNIC) = True Then
                szReq = SELECTFROM & TABLE_BLOCS & WHERE & _
                        COL_ADRESSE_BLOCS & " = " & CH_2COTES & szAddress & CH_2COTES & ET & _
                        COL_IDEQ_BLOCS & " = " & iEquipment
                Set rs = dbDevio.OpenRecordset(szReq)
        
                If rsCount(rs) <= iCount Then
                    CheckBlockAddressUnicity = True
                End If
            Else
                CheckBlockAddressUnicity = True
            End If
        Else
            CheckBlockAddressUnicity = True
        End If
    End If
    
End Function

Public Function GetFamilyEquipment(szParam As String) As String
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    'init
    GetFamilyEquipment = ""
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg - 1
        If szWord(iIndex) = ARG_EQPT Then
            GetFamilyEquipment = GetArgNextKeyword(szWord(), iIndex, iArg)
            Exit For
        End If
    Next iIndex
    
End Function

Public Function GetNpcArgumentIE(szArg As String) As String
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    GetNpcArgumentIE = ""
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szArg
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg - 1
        If szWord(iIndex) = ARG_PC Then
            If iIndex < iArg Then
                GetNpcArgumentIE = GetArgNextKeyword(szWord(), iIndex, iArg)
            End If
        End If
    Next iIndex

End Function
