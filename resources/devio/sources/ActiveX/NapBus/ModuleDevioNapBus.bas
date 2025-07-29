Attribute VB_Name = "ModuleDevioNapBus"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE

Public Type S_NAPBUS_PARAM_EQPT_FILE
    szTi As String
    szCi As String
    szLi As String
    szFTI As String
    szRMI As String
    szRMT As String
    szRNI As String
    szRNT As String
    szRPI As String
    szRPT As String
    szCT As String
    bNoCript As Boolean
End Type
Public Const MAX_ARG_NAPBUS_PARAM_EQPT_FILE = 23

Public Const NAPBUS_EQPT_PARAM_FILE = "DevIOIENapbusEquipment"

Public Const MIN_NAPBUS_EQPT_ADDRESS = 1
Public Const MAX_NAPBUS_EQPT_ADDRESS = 253

Public Const DEF_NAPBUS_RETRIES = 3
Public Const DEF_NAPBUS_INACTIVITY = 30
Public Const DEF_NAPBUS_RESPONSE = 5000
Public Const DEF_NAPBUS_SESSION = 3600

Public Const DEF_NAPBUS_FRAME_SIZE = MODBUS_MAX_BYTES_EXTENDED_PDU
Public Const MAX_NAPBUS_FRAME_SIZE = DEF_NAPBUS_FRAME_SIZE
Public Const MIN_NAPBUS_FRAME_SIZE = 256
Public Const DEF_NAPBUS_FRAME_TIME = 50
Public Const MIN_NAPBUS_FRAME_TIME = DEF_NAPBUS_FRAME_TIME

'tailles maxi
Public Const LEN_NAPBUS_FRAMETIME = 4
Public Const LEN_NAPBUS_USER = 16
Public Const LEN_NAPBUS_PWD = 16
Public Const LEN_NAPBUS_PARAM_NUMBER = 3
Public Const LEN_NAPBUS_EQPT_NAME = 20


'mots cles
Public Const ARG_FILE_CONF = "-CF"
Public Const ARG_FRAME_SIZE = "-FS"
Public Const ARG_FRAME_TIME = "-TFLOW"
Public Const ARG_MODBUS = "-MOD"
Public Const ARG_NOCRIPT = "-NC"
Public Const ARG_TI = "-TI"
Public Const ARG_CI = "-CI"
Public Const ARG_LI = "-LI"
Public Const ARG_TYPE_COL = "-CT"
Public Const ARG_FTI = "-FTI"
Public Const ARG_RMI = "-RMI"
Public Const ARG_RMT = "-RMT"
Public Const ARG_RNI = "-RNI"
Public Const ARG_RNT = "-RNT"
Public Const ARG_RPI = "-RPI"
Public Const ARG_RPT = "-RPT"
Public Const ARG_DUMP_STRUCT = "-HDS"
Public Const ARG_TIME_HI = "-HTI"
Public Const ARG_NAME_HI = "-HNI"
Public Const ARG_VALUE_HI = "-HVI"
Public Const ARG_OFFSET_HISTO = "-HOB"
Public Const ARG_ALARM_ACQ = "-HAA"
Public Const ARG_ALARM_CLASS = "-HIA"
Public Const ARG_UNSOLICITED_ALARM = "UnsolicitedAlarm"
Public Const ARG_BLOC_NO_ADDRESS = "NO_ADDRESS_NEEDED"

Public Const ARG_PARAM_DATA_ALARM = "-NTA "
Public Const ARG_DATA_HISTO = "-HVN"

Public Const ARG_UA_TYPE = "-UAT"
Public Const ARG_UA_NUMBER = "-UAN"

Public Const ARG_BOOL_INVERT = "-BI"
Public Const ARG_CONVERT_ALARM = "-CA"

Public Const IDX_NAPBUS_NOTABLE = 0

'type napbus
Public Const IDX_NAPBUS_NOTYPE = 0
Public Const IDX_NAPBUS_BOOL = 1
Public Const IDX_NAPBUS_BYTE = 2
Public Const IDX_NAPBUS_CHAR = 3
Public Const IDX_NAPBUS_INT16 = 4
Public Const IDX_NAPBUS_LONG = 5
Public Const IDX_NAPBUS_WORD = 6
Public Const IDX_NAPBUS_DWORD = 7
Public Const IDX_NAPBUS_IEEE = 8
Public Const IDX_NAPBUS_DOUBLE = 9
Public Const IDX_NAPBUS_TIMET = 10
Public Const IDX_NAPBUS_STRING = 11
Public Const IDX_NAPBUS_POINTER = 12
Public Const IDX_NAPBUS_VARIANT = 13
Public Const IDX_NAPBUS_FIELD = 14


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


'BD NapBus
Public Const TDB_EQPT = "Equipment"
Public Const COL_EQPT_INDEX = "usIndex"
Public Const COL_EQPT_NAME = "szName"
Public Const COL_EQPT_FILE = "szFile"
Public Const COL_EQPT_LOGIN = "bLogin"
Public Const COL_EQPT_ALARM = "bAlarm"
Public Const COL_EQPT_UNSOLLICITED = "bUnsollicited"

Public Const TDB_TYPE_NAPBUS = "Type_NapBus"
Public Const COL_TYPE_INDEX = "usIndex"
Public Const COL_TYPE_MNEMO = "usMnemo"
Public Const COL_TYPE_NAPBUS = "usNapBus"
Public Const COL_TYPE_DEVIO = "usDevioType"

Public Const TDB_TYPE_ALARM = "Type_Alarm"
Public Const TDB_TYPE_UNSOLLICITED = "Type_Unsollicited"
Public Const COL_ALARM_INDEX = "usIndex"
Public Const COL_ALARM_PARAM = "szParam"
Public Const COL_ALARM_MNEMO = "usMnemo"
Public Const COL_ALARM_DEVIO = "usDevioType"

Public Const TDB_TABLE_ALARM = "Table_Alarm"
Public Const COL_ALARM_ID = "usID"
Public Const COL_ALARM_NAME = "szName"
Public Const COL_ALARM_ADDRESS = "szAddress"

Public Const TDB_TABLE_DATA = "Table_Data"
Public Const COL_DATA_MNEMO = "usMnemo"
Public Const COL_DATA_INPUT = "bInput"
Public Const COL_DATA_OUTPUT = "bOutput"
Public Const COL_DATA_TABLE = "usTable"
Public Const COL_DATA_COLUMN = "usColumn"
Public Const COL_DATA_TYPE = "usType"
Public Const COL_DATA_ORDER = "usOrder"

Public Const TDB_TABLE_HISTORY = "Table_History"
Public Const COL_HISTORY_MNEMO = "usMnemo"
Public Const COL_HISTORY_TIME = "usTime"
Public Const COL_HISTORY_NAME = "usName"
Public Const COL_HISTORY_VALUE = "usValue"
Public Const COL_HISTORY_NUMBER = "bNumber"
Public Const COL_HISTORY_ALARM = "bAlarm"
Public Const COL_HISTORY_OFFSET = "usOffset"
Public Const COL_HISTORY_ORDER = "usOrder"


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Function LoadComboEquipment(ComboEquipment As ComboBox, Optional szEquipment As String = "") As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    LoadComboEquipment = COMBO_NO_SELECTION

    ComboEquipment.Clear

    'connection a la base
    sDBActiveX.bConnect = DBConnectActiveX(App.Path & CH_BACKSLASH & App.EXEName & EXT_MDB)
        
    If sDBActiveX.bConnect = True Then
        szReq = SELECTFROM & TDB_EQPT & ORDERBY & COL_EQPT_INDEX
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        iCount = rsCount(rs)
        
        If iCount > 0 Then
            For iIndex = 0 To iCount - 1
                ComboEquipment.AddItem rs(COL_EQPT_NAME), rs(COL_EQPT_INDEX)
                
                If szEquipment = rs(COL_EQPT_NAME) Then
                    LoadComboEquipment = rs(COL_EQPT_INDEX)
                End If
                
                rs.MoveNext
            Next iIndex
        End If
    End If
    
End Function

Public Function LoadComboTypeNapBus(ComboType As ComboBox, iNapBusType As Integer) As Integer
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    LoadComboTypeNapBus = IDX_NAPBUS_NOTYPE
    
    ComboType.Clear
    ComboType.AddItem CH_SPACE, IDX_NAPBUS_NOTYPE
    
    szReq = SELECTFROM & TDB_TYPE_NAPBUS & ORDERBY & COL_TYPE_INDEX
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            ComboType.AddItem LoadResString(rs(COL_TYPE_MNEMO)), rs(COL_TYPE_INDEX)
            
            If iNapBusType = rs(COL_TYPE_NAPBUS) Then
                LoadComboTypeNapBus = rs(COL_TYPE_INDEX)
            End If
            
            rs.MoveNext
        Next iIndex
    End If
    
End Function

Public Function ReadParamEquipmentFile(iId As Integer, sFile As S_NAPBUS_PARAM_EQPT_FILE)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer
Dim szReq As String
Dim rs As Recordset
Dim szFile As String
Dim szLine As String

    szReq = SELECTFROM & TDB_EQPT & WHERE & COL_EQPT_INDEX & " = " & iId
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    Call rsCount(rs)
    
    szFile = App.Path & CH_BACKSLASH & NAPBUS_EQPT_PARAM_FILE & rs(COL_EQPT_FILE) & EXT_INI
    
    'ouverture fichier en lecture
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    'lecture de la langue
    On Error GoTo CloseFile
    Line Input #1, szLine
    On Error GoTo 0
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szLine
    iArg = GetArgLineKeyword(szWord())
    
    'init
    sFile.szTi = ""
    sFile.szCi = ""
    sFile.szLi = ""
    sFile.bNoCript = False
    sFile.szCT = ""
    
    For iIndex = 1 To iArg
        If UCase(szWord(iIndex)) = ARG_NOCRIPT Then
            sFile.bNoCript = True
        ElseIf UCase(szWord(iIndex)) = ARG_TI Then
            sFile.szTi = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_CI Then
            sFile.szCi = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_LI Then
            sFile.szLi = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_TYPE_COL Then
            sFile.szCT = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_FTI Then
            sFile.szFTI = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RMI Then
            sFile.szRMI = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RMT Then
            sFile.szRMT = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RNI Then
            sFile.szRNI = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RNT Then
            sFile.szRNT = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RPI Then
            sFile.szRPI = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_RPT Then
            sFile.szRPT = GetArgNextKeyword(szWord(), iIndex, iArg)
        End If
    Next iIndex
    
    
CloseFile:
    'fermeture fichier
    Close #1
    
ErrorOpenFile:


End Function

Public Function LoadParamEquipment(szParam As String, szFamily As String, Optional szUser As String, Optional szPwd As String, Optional szFS As String, Optional szFT As String, Optional szModbus As String)
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If UCase(szWord(iIndex)) = ARG_FILE_CONF Then
            szFamily = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_FRAME_SIZE Then
            szFS = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_FRAME_TIME Then
            szFT = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_USER Then
            szUser = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_PWD Then
            szPwd = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_MODBUS Then
            szModbus = GetArgNextKeyword(szWord(), iIndex, iArg)
        End If
    Next iIndex
    
End Function

Public Function LoadAddressBlockAndData(szAddress As String, szTi As String, szCi As String, szLi As String, iEquipmentIndex As Integer, iCT As Integer) As Integer
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer
Dim szReq As String
Dim rs As Recordset

    LoadAddressBlockAndData = COMBO_NO_SELECTION
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szAddress
    iArg = GetArgLineKeyword(szWord())
    
    If szAddress <> DEVIO_NO_ADDRESS Then
        For iIndex = 1 To iArg
            If UCase(szWord(iIndex)) = ARG_TI Then
                szTi = GetArgNextKeyword(szWord(), iIndex, iArg)
            ElseIf UCase(szWord(iIndex)) = ARG_CI Then
                szCi = GetArgNextKeyword(szWord(), iIndex, iArg)
            ElseIf UCase(szWord(iIndex)) = ARG_LI Then
                szLi = GetArgNextKeyword(szWord(), iIndex, iArg)
            End If
        Next iIndex
    End If
    
    If szTi <> "" Then
        LoadAddressBlockAndData = IDX_NAPBUS_NOTABLE
        
        If IsNumeric(szTi) = True And IsNumeric(szCi) = True Then
            LoadAddressBlockAndData = IDX_NAPBUS_NOTABLE
            
            szReq = SELECTFROM & TDB_TABLE_DATA & WHERE & _
                    COL_DATA_TABLE & " = " & szTi & ET & _
                    COL_DATA_COLUMN & " = " & szCi & ET & _
                    COL_DATA_TYPE & " = " & iCT
            Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                LoadAddressBlockAndData = rs(COL_DATA_ORDER & CStr(iEquipmentIndex))
            End If
        End If
    End If
    
End Function

Public Function LoadParamBlockAndData(szParam As String, szCT As String, iBI As Integer, iCA As Integer) As Integer
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iBI = Unchecked
    iCA = Unchecked
    
    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParam
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If UCase(szWord(iIndex)) = ARG_TYPE_COL Then
            LoadParamBlockAndData = GetArgNextKeyword(szWord(), iIndex, iArg)
        ElseIf UCase(szWord(iIndex)) = ARG_BOOL_INVERT Then
            iBI = Checked
        ElseIf UCase(szWord(iIndex)) = ARG_CONVERT_ALARM Then
            iCA = Checked
        End If
    Next iIndex
    
End Function

Public Function SaveAddressBlockAndData(sFileEquipment As S_NAPBUS_PARAM_EQPT_FILE, TextTi As TextBox, TextCi As TextBox, TextLi As TextBox, bTableEnabled As Boolean) As String

    If bTableEnabled = True And TextTi.Text <> "" And TextTi.Text <> sFileEquipment.szTi Then
        If SaveAddressBlockAndData <> "" Then
            SaveAddressBlockAndData = SaveAddressBlockAndData & CH_SPACE
        End If
        SaveAddressBlockAndData = SaveAddressBlockAndData & ARG_TI & CH_SPACE & TextTi.Text
    End If
    
    If bTableEnabled = True And TextCi.Text <> "" And TextCi.Text <> sFileEquipment.szCi Then
        If SaveAddressBlockAndData <> "" Then
            SaveAddressBlockAndData = SaveAddressBlockAndData & CH_SPACE
        End If
        SaveAddressBlockAndData = SaveAddressBlockAndData & ARG_CI & CH_SPACE & TextCi.Text
    End If
    
    If TextLi.Enabled = True And TextLi.Text <> "" And TextLi.Text <> sFileEquipment.szLi Then
        If SaveAddressBlockAndData <> "" Then
            SaveAddressBlockAndData = SaveAddressBlockAndData & CH_SPACE
        End If
        SaveAddressBlockAndData = SaveAddressBlockAndData & ARG_LI & CH_SPACE & TextLi.Text
    End If
    
    If SaveAddressBlockAndData = "" Then
        SaveAddressBlockAndData = DEVIO_NO_ADDRESS
    End If

End Function

Public Function SaveParamBlockAndData(sFileEquipment As S_NAPBUS_PARAM_EQPT_FILE, cbType As ComboBox, bTableEnabled As Boolean, CheckBI As CheckBox, CheckCA As CheckBox) As String
Dim szReq As String
Dim rs As Recordset

    'init
    SaveParamBlockAndData = ""
    
    ' BI ou CA, jamais ensemble
    If CheckBI.Enabled = True And CheckCA.Enabled = True Then
        If CheckBI = Checked Then
            SaveParamBlockAndData = ARG_BOOL_INVERT
        End If
        If CheckCA = Checked Then
            SaveParamBlockAndData = ARG_CONVERT_ALARM
        End If
    End If
    
    szReq = SELECTFROM & TDB_TYPE_NAPBUS & WHERE & COL_TYPE_INDEX & " = " & cbType.ListIndex
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        'If cbType.Enabled = True And CStr(rs(COL_TYPE_NAPBUS)) <> sFileEquipment.szCT Then
        If bTableEnabled = True And CStr(rs(COL_TYPE_NAPBUS)) <> sFileEquipment.szCT Then
            SaveParamBlockAndData = ARG_TYPE_COL & CH_SPACE & rs(COL_TYPE_NAPBUS) & CH_SPACE & SaveParamBlockAndData
        End If
    End If
    
    SaveParamBlockAndData = Trim(SaveParamBlockAndData)
    
End Function

Public Function CheckTypeIO(iTypeIO As Integer, iEquipmentIndex As Integer, iTableIndex As Integer) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim szInput As String
Dim szOutput As String
    
    CheckTypeIO = True
    
    If iTableIndex <> COMBO_NO_SELECTION And iTableIndex <> IDX_NAPBUS_NOTABLE Then
        Select Case iTypeIO
            Case COMBO_NO_SELECTION
                szInput = ISFALSE
                szOutput = ISFALSE
                
            Case DEVIO_INPUT
                szInput = ISTRUE
                szOutput = ISFALSE
                
            Case DEVIO_OUTPUT
                szInput = ISFALSE
                szOutput = ISTRUE
                
            Case DEVIO_INPUT_OUTPUT
                szInput = ISTRUE
                szOutput = ISTRUE
                
            Case Else
                szInput = ISFALSE
                szOutput = ISFALSE
                
        End Select

        szReq = SELECTFROM & TDB_TABLE_DATA & WHERE & _
                COL_DATA_ORDER & CStr(iEquipmentIndex) & " = " & iTableIndex & ET & _
                CH_OPEN & COL_DATA_INPUT & szInput & OU & _
                COL_DATA_OUTPUT & szOutput & CH_CLOSE
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) <> 1 Then
            CheckTypeIO = False
        End If
        
    End If
    
End Function

Public Sub LoadComboTable(ComboTable As ComboBox, iIndexEqpt As Integer, iTypeIO As Integer)
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim szInput As String
Dim szOutput As String

    ComboTable.Clear
    ComboTable.AddItem DllLoadResString(1260), IDX_NAPBUS_NOTABLE
    
    Select Case iTypeIO
        Case COMBO_NO_SELECTION
            szInput = ISTRUE
            szOutput = ISTRUE
            
        Case DEVIO_INPUT
            szInput = ISTRUE
            szOutput = ISFALSE
            
        Case DEVIO_OUTPUT
            szInput = ISFALSE
            szOutput = ISTRUE
            
        Case DEVIO_INPUT_OUTPUT
            szInput = ISTRUE
            szOutput = ISTRUE
            
        Case Else
            szInput = ISTRUE
            szOutput = ISTRUE
            
    End Select
    
    szReq = SELECTFROM & TDB_TABLE_DATA & WHERE & _
            COL_DATA_ORDER & CStr(iIndexEqpt) & " <> 0 " & _
            ORDERBY & COL_DATA_ORDER & CStr(iIndexEqpt)
    Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            ComboTable.AddItem DllLoadResString(rs(COL_DATA_MNEMO)), rs(COL_DATA_ORDER & CStr(iIndexEqpt))
            rs.MoveNext
        Next iIndex
    End If
    
End Sub

Public Function CheckTableNumber(iEquipmentIndex As Integer, ComboTable As ComboBox, szTi As String, szCi As String, szCT As String) As Boolean
Dim szReq As String
Dim rs As Recordset
    
    CheckTableNumber = True
    
    If ComboTable.ListIndex <> IDX_NAPBUS_NOTABLE Then
        szReq = SELECTFROM & TDB_TABLE_DATA & WHERE & _
                COL_DATA_ORDER & CStr(iEquipmentIndex) & " = " & ComboTable.ListIndex
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            szTi = DbNull(rs(COL_DATA_TABLE))
            szCi = DbNull(rs(COL_DATA_COLUMN))
            szCT = DbNull(rs(COL_DATA_TYPE))
            CheckTableNumber = False
        End If
    End If
    
End Function

