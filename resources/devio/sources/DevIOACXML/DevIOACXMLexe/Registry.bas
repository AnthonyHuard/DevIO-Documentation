Attribute VB_Name = "Registry"
Option Explicit


Public Enum HKEYs
    HKEY_CLASSES_ROOT = 0
    HKEY_CURRENT_USER = 1
    HKEY_LOCAL_MACHINE = 2
    HKEY_USERS = 3
    HKEY_CURRENT_CONFIG = 4
End Enum

Public Enum REG_TYPE
    REG_String = 0
    REG_Number = 1
    REG_Binary = 2
    REG_Expand_String = 3
End Enum

Private Function HK(HKEY As HKEYs) As String

    Select Case HKEY
        Case 0: HK = "HKCR\"
        Case 1: HK = "HKCU\"
        Case 2: HK = "HKLM\"
        Case 3: HK = "HKEY_USERS\"
        Case 4: HK = "HKEY_CURRENT_CONFIG\"
    End Select
    
End Function

Public Sub RegistryWrite(HKEY As HKEYs, szPath As String, szValue As String, Optional Type_Of_Reg As REG_TYPE = REG_String)
Dim WSHShell

    Set WSHShell = CreateObject("WScript.Shell")
    
    Select Case Type_Of_Reg
        Case 0: WSHShell.RegWrite HK(HKEY) & szPath, szValue, "REG_SZ"
        Case 1: WSHShell.RegWrite HK(HKEY) & szPath, szValue, "REG_DWORD"
        Case 2: WSHShell.RegWrite HK(HKEY) & szPath, szValue, "REG_BINARY"
        Case 3: WSHShell.RegWrite HK(HKEY) & szPath, szValue, "REG_EXPAND_SZ"
    End Select
    
End Sub

Public Function RegistryRead(HKEY As HKEYs, szPath As String, szValue As String) As Boolean
Dim WSHShell

    On Error Resume Next
    Set WSHShell = CreateObject("WScript.Shell")
    
    szValue = WSHShell.RegRead(HK(HKEY) & szPath)
    
    If Err <> 0 Then RegistryRead = False
    
End Function

Public Sub RegistryDelete(HKEY As HKEYs, szPath As String)
Dim WSHShell

    On Error Resume Next
    Set WSHShell = CreateObject("WScript.Shell")
    WSHShell.RegDelete HK(HKEY) & szPath
    
End Sub

