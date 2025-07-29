Attribute VB_Name = "ModuleAuto"
Option Explicit


Public Const DEF_LANGUAGE = FR_LANGUAGE


Public Const XML_FIRST_LINE = "<?xml version=" & """" & "1.0" & """" & " encoding=" & """" & "UTF-8" & """" & " standalone=" & """" & "yes" & """" & "?>"

Public Const DIS_XML_L01_1 = XML_FIRST_LINE
Public Const DIS_XML_L02_1 = "<DiscoveryRequest>"
Public Const DIS_XML_L03_1 = "    <Device Name=" & """"
Public Const DIS_XML_L03_2 = """" & " Pin=" & """"
Public Const DIS_XML_L03_3 = """" & " Model=" & """"
Public Const DIS_XML_L03_4 = """" & ">"
Public Const DIS_XML_L04_1 = "        <DeviceParameters Address=" & """"
Public Const DIS_XML_L04_2 = """" & " Parameters=" & """" & """" & ">"
Public Const DIS_XML_L05_1 = "        </DeviceParameters>"
Public Const DIS_XML_L06_1 = "        <DeviceCall>"
Public Const DIS_XML_L07_1 = "            <Call Address=" & """"
Public Const DIS_XML_L07_2 = """" & " Kind=" & """"
Public Const DIS_XML_L07_3 = """" & " Parameters=" & """" & """" & ">"
Public Const DIS_XML_L08_1 = "            </Call>"
Public Const DIS_XML_L09_1 = "        </DeviceCall>"
Public Const DIS_XML_L10_1 = "        <Import Tool=" & """" & """" & " PathFile=" & """" & """" & ">"
Public Const DIS_XML_L11_1 = "        </Import>"
Public Const DIS_XML_L12_1 = "    </Device>"
Public Const DIS_XML_L13_1 = "</DiscoveryRequest>"

Public Const DEL_XML_L01_1 = XML_FIRST_LINE
Public Const DEL_XML_L02_1 = "<DeleteRequest>"
Public Const DEL_XML_L03_1 = "    <Device Name=" & """"
Public Const DEL_XML_L03_2 = """" & ">"
Public Const DEL_XML_L04_1 = "    </Device>"
Public Const DEL_XML_L05_1 = "</DeleteRequest>"

Public Const IMP_XML_L01_1 = XML_FIRST_LINE
Public Const IMP_XML_L02_1 = "<ImportRequest>"
Public Const IMP_XML_L03_1 = "    <Device Name=" & """"
Public Const IMP_XML_L03_2 = """" & " Pin=" & """"
Public Const IMP_XML_L03_3 = """" & " Model=" & """"
Public Const IMP_XML_L03_4 = """" & ">"
Public Const IMP_XML_L04_1 = "        <DeviceParameters Address=" & """"
Public Const IMP_XML_L04_2 = """" & " Parameters=" & """" & """" & ">"
Public Const IMP_XML_L05_1 = "        </DeviceParameters>"
Public Const IMP_XML_L06_1 = "        <DeviceCall>"
Public Const IMP_XML_L07_1 = "            <Call Address=" & """"
Public Const IMP_XML_L07_2 = """" & " Kind=" & """"
Public Const IMP_XML_L07_3 = """" & " Parameters=" & """" & """" & ">"
Public Const IMP_XML_L08_1 = "            </Call>"
Public Const IMP_XML_L09_1 = "        </DeviceCall>"
Public Const IMP_XML_L10_1 = "        <Import Tool=" & """"
Public Const IMP_XML_L10_2 = """" & " PathFile=" & """"
Public Const IMP_XML_L10_3 = """" & ">"
Public Const IMP_XML_L11_1 = "        </Import>"
Public Const IMP_XML_L12_1 = "    </Device>"
Public Const IMP_XML_L13_1 = "</ImportRequest>"

Public Const READ_XML_L01_1 = XML_FIRST_LINE
Public Const READ_XML_L02_1 = "<DevIOFileOrder>"
Public Const READ_XML_L03_1 = "<File Name=" & """" & "Planning" & """" & " Equipment=" & """"
Public Const READ_XML_L03_2 = """" & " IOControl=" & """" & "3" & """" & " Status=" & """" & "0" & """" & "/>"
Public Const READ_XML_L04_1 = "</DevIOFileOrder>"

Public Const PIN1 = "-p1"
Public Const PIN2 = " -p2"
Public Const RESULT_DISCOVERY = "ResultatDecouverte="
Public Const RESULT_FILESTATUS = "Status="
Public Const RESULT_FILEIO = "IOControl="

Public Const EXT_XML = ".xml"
Public Const EXT_END = ".ended"
Public Const EXT_TMP = ".tmp"
Public Const EXT_XSL = ".xsl"
Public Const FOLDER_REQUEST = "\Request"
Public Const FOLDER_RESPONSE = "\Response"
Public Const FOLDER_DISCOVERY = "\Discovery"
Public Const FOLDER_UPDATE = "\UpDate"
Public Const FOLDER_DELETE = "\Delete"
Public Const FOLDER_IMPORT = "\Import"
Public Const FOLDER_TIMEZONE = "\TimeZone"
Public Const FOLDER_PCVUE = "\Interface_PcVue"
Public Const FOLDER_XSLT = "\Transforms"

Public Const CMD_MSXML = "\msxsl.exe"
Public Const CMD_PCVUE = "\devio_2_pcvue.xsl"
Public Const CMD_OUTFILE = " -o "

Public Const KEY_UPDATE = "DevioDbUpdate"
Public Const KEY_DELETE = "DeleteRequest"
Public Const KEY_FILEORDER = "DevIOFileOrder"
Public Const KEY_DATETIME = "DateTime"

Public Const TOOL_SOFTOOLS = "SOFTOOLS"
Public Const TOOL_PCTEXT = "PCTEXT"
Public Const TOOL_PERAXML = "PERAX"
Public Const TOOL_VT = "VT"
Public Const TOOL_SMS_SOFREL = "SMS_SOFREL"
Public Const TOOL_TBOX = "TBOX"

Public Enum TOOL_ID
    toolid_discovery
    toolid_softools
    toolid_pctext
    toolid_peraxml
    toolid_vt
    toolid_sms_sofrel
    toolid_tbox
End Enum


Public Const KIND_PSTN = "PSTN"
Public Const KIND_TCPIP = "TCPIP"
Public Const KIND_NULL = "NULL"

Public Enum KIND_ID
    kindid_pstn
    kindid_tcpip
    kindid_null
End Enum

Public Const CONVERT_NO = ""
Public Const CONVERT_PCVUE = "PcVue"

Public Enum Convert
    convertid_no
    convertid_pcvue
End Enum


Public Function IncrementTabulation(iTab As Integer)
    IncrementTabulation = iTab
    iTab = iTab + 1
End Function

Public Function CheckMnemo(szMnemo As String) As Boolean
Dim iIndex As Integer
Dim szC As String

    CheckMnemo = True
    
    For iIndex = 1 To Len(szMnemo)
        szC = Mid(szMnemo, iIndex, 1)
        If Not (((szC >= "A") And (szC <= "Z")) Or ((szC >= "a") And (szC <= "z")) Or ((szC >= "0") And (szC <= "9")) Or (szC = "_")) Then
            CheckMnemo = False
            Exit For
        End If
    Next iIndex

End Function

Public Function ResizeDateField(vField As Variant, Optional iSize As Integer = 2) As String
Dim szField As String
Dim iLength As String
Dim iIndex As Integer

    szField = CStr(vField)
    iLength = Len(szField)
    
    If iLength < iSize Then
        For iIndex = 1 To iSize - iLength
            szField = "0" & szField
        Next iIndex
    End If
    
    ResizeDateField = szField
    
End Function

Public Function fsoDeleteFile(szFile As String) As Boolean
Dim fso As Object

    fsoDeleteFile = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoDeleteFile
    fso.DeleteFile (szFile)
    On Error GoTo 0

    fsoDeleteFile = True


EndfsoDeleteFile:


End Function

Public Function fsoFileExists(szFile As String) As Boolean
Dim fso As Object

    Set fso = CreateObject("Scripting.FileSystemObject")
    
    fsoFileExists = fso.FileExists(szFile)

End Function

Public Function fsoCopyFile(szFile As String, szNewFile As String) As Boolean
Dim fso As Object
   
    'init
    fsoCopyFile = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoCopyFile
    fso.CopyFile szFile, szNewFile
    On Error GoTo 0
    
    fsoCopyFile = True
   
EndfsoCopyFile:


End Function

Public Function fsoCreateFolder(szFolder As String) As Boolean
Dim fso As Object
   
    fsoCreateFolder = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoCreateFolder
    fso.CreateFolder (szFolder)
    On Error GoTo 0
    
    fsoCreateFolder = True


EndfsoCreateFolder:


End Function

Public Function fsoMoveFile(szFile As String, szNewFile As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object
   
    'init
    fsoMoveFile = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoMoveFile
    fso.MoveFile szFile, szNewFile
    On Error GoTo 0
    
    fsoMoveFile = True
   
EndfsoMoveFile:
    If fsoMoveFile = False And bError = True Then
        MsgBox "MoveFile error " & Chr(13) & "source : " & szFile & Chr(13) & "destination : " & szNewFile, vbCritical, "FileSystemObject"
    End If

End Function

