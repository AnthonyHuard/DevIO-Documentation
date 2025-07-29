Attribute VB_Name = "ModDevioFSO"
Option Explicit

'toutes les fonctions fso ne sont pas codees

Public Function fsoCopyFile(szFile As String, szNewFile As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object
   
    'init
    fsoCopyFile = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoCopyFile
    fso.CopyFile szFile, szNewFile
    On Error GoTo 0
    
    fsoCopyFile = True
   
EndfsoCopyFile:
    If fsoCopyFile = False And bError = True Then
        MsgBox "CopyFile error " & Chr(13) & "source : " & szFile & Chr(13) & "destination : " & szNewFile, vbCritical, "FileSystemObject"
    End If

End Function

Public Function fsoCreateFolder(szFolder As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object
   
    'init
    fsoCreateFolder = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoCreateFolder
    fso.CreateFolder (szFolder)
    On Error GoTo 0
    
    fsoCreateFolder = True


EndfsoCreateFolder:
    If fsoCreateFolder = False And bError = True Then
        MsgBox "CreateFolder error " & Chr(13) & szFolder, vbCritical, "FileSystemObject"
    End If

End Function

Public Function fsoCopyFolder(szFolder As String, szNewFolder As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object
   
    'init
    fsoCopyFolder = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoCopyFolder
    fso.CopyFolder szFolder, szNewFolder
    On Error GoTo 0
    
    fsoCopyFolder = True


EndfsoCopyFolder:
    If fsoCopyFolder = False And bError = True Then
        MsgBox "CopyFolder error " & Chr(13) & "source : " & szFolder & Chr(13) & "destination : " & szNewFolder, vbCritical, "FileSystemObject"
    End If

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

Public Function fsoFileExists(szFile As String) As Boolean
Dim fso As Object

    Set fso = CreateObject("Scripting.FileSystemObject")
    
    fsoFileExists = fso.FileExists(szFile)

End Function

Public Function fsoExistsFolder(szFolder As String) As Boolean
Dim fso As Object

    Set fso = CreateObject("Scripting.FileSystemObject")
    
    fsoExistsFolder = fso.FolderExists(szFolder)

End Function

Public Function fsoMoveFolder(szFolder As String, szNewFolder As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object
   
    'init
    fsoMoveFolder = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoMoveFolder
    fso.MoveFolder szFolder, szNewFolder
    'fso.Execute
    On Error GoTo 0

    fsoMoveFolder = True
    
    
EndfsoMoveFolder:
    If fsoMoveFolder = False And bError = True Then
        MsgBox "MoveFolder error " & Chr(13) & "source : " & szFolder & Chr(13) & "destination : " & szNewFolder, vbCritical, "FileSystemObject"
    End If

End Function

Public Function fsoDeleteFolder(szFolder As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object

    'init
    fsoDeleteFolder = False

    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoDeleteFolder
    fso.DeleteFolder (szFolder)
    'fso.Execute
    On Error GoTo 0

    fsoDeleteFolder = True


EndfsoDeleteFolder:
    If fsoDeleteFolder = False And bError = True Then
        MsgBox "DeleteFolder error " & Chr(13) & szFolder, vbCritical, "FileSystemObject"
    End If
   
End Function

Public Function fsoDeleteFile(szFile As String, Optional bError As Boolean = False) As Boolean
Dim fso As Object

    'init
    fsoDeleteFile = False
    
    Set fso = CreateObject("Scripting.FileSystemObject")
    
    On Error GoTo EndfsoDeleteFile
    fso.DeleteFile (szFile)
    'fso.Execute
    On Error GoTo 0

    fsoDeleteFile = True


EndfsoDeleteFile:
    If fsoDeleteFile = False And bError = True Then
        MsgBox "DeleteFile error " & Chr(13) & szFile, vbCritical, "FileSystemObject"
    End If

End Function

