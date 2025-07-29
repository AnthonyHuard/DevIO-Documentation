Attribute VB_Name = "ModDevioLanguage"
Option Explicit


'langues
Public Const FR_LANGUAGE = "Français"
Public Const UK_LANGUAGE = "English"

'fichiers
Public Const LANGUAGE_INI = "Langue.ini"
Public Const LANGUAGE_FILES = "_Language_"
Public Const LANGUAGE_EXT = ".dll"

'taille du buffer de chaines
Const BUFFER_RES_STRING_SIZE = 1024

'@@CT multilangue
Public G_szCurrentLanguage As String
'handle de la Dll chargee en memoire
Public G_hLoadedLanguage As Long


'API pour monter une dll en memoire vive
Public Declare Function LoadLibrary Lib "kernel32" Alias "LoadLibraryA" (ByVal lpLibFileName As String) As Long
'API pour liberer l'espace memoire alloue a une dll
Public Declare Function FreeLibrary Lib "kernel32" (ByVal hLibModule As Long) As Long

'Fonction de chargement d'un texte de la DLL
Public Declare Function LoadString Lib "user32" Alias "LoadStringA" (ByVal hInstance As Long, ByVal wID As Long, ByVal lpBuffer As String, ByVal nBufferMax As Long) As Long


Public Function LoadDllLanguage(szPath As String, szLanguage As String) As Long
    
    LoadDllLanguage = LoadLibrary(szPath & "\" & App.EXEName & LANGUAGE_FILES & szLanguage & LANGUAGE_EXT)
    
End Function

Public Function FreeDllLanguage(hLoadedLanguage As Long) As Boolean
Dim bReturn As Boolean

    'Décrémente le compteur de référence sur le fichier de langue
    'et libère la mémoire si il n'y a plus de référence pointant sur la dll.
    If hLoadedLanguage <> 0 Then
        'Call FreeLibrary(hLoadedLanguage)
        'hLoadedLanguage = 0
        bReturn = FreeLibrary(hLoadedLanguage)
        If bReturn = True Then
            hLoadedLanguage = 0
            FreeDllLanguage = True
        Else
            hLoadedLanguage = 0
            FreeDllLanguage = False
            'attention, pas de ressources: message generique
            MsgBox FreeDllLanguage & Chr(13), vbCritical, App.EXEName
        End If
        
    End If
    
End Function

Public Function DllLoadResString(ByRef lID As Long, Optional bNoErrorMessage As Boolean = False) As String
Dim lChar As Long
Dim szBuffer As String

    If G_szCurrentLanguage <> "" Then
        If G_hLoadedLanguage <> 0 Then
            On Error GoTo ErrorHandler
            
            szBuffer = String(BUFFER_RES_STRING_SIZE, Chr(0))
            lChar = LoadString(G_hLoadedLanguage, lID, szBuffer, BUFFER_RES_STRING_SIZE)
            DllLoadResString = Replace(Left(szBuffer, lChar), Chr(10), vbCrLf)
            
        Else
            On Error GoTo ErrorHandler
            DllLoadResString = LoadResString(lID)
        End If
    Else
        On Error GoTo ErrorHandler
        DllLoadResString = LoadResString(lID)
    End If
    
    GoTo EndDllLoadResString

ErrorHandler:
    If bNoErrorMessage = False Then
        MsgBox "DllLoadResString " & lID, vbCritical, App.EXEName
    End If
    
    DllLoadResString = ""


EndDllLoadResString:
    

End Function

Public Sub DllLoadResStrings(frm As Form)
On Error Resume Next

Dim Ctl As Control
Dim obj As Object
Dim fnt As Object
Dim sCtlType As String
Dim nVal As Long
Dim i As Integer

    'Définit la légende de la feuille
    frm.Caption = DllLoadResString(CLng(frm.Tag))
    
    'Définit la police
    Set fnt = frm.Font
    
    For Each Ctl In frm.Controls
        'Set Ctl.Font = fnt
        sCtlType = TypeName(Ctl)
        'Ctl.Font.Bold = False
        
        Select Case sCtlType
            Case "Menu"
                'Tag d'un menu non accessible en programmation
                'si vide, le Tag est dans le caption
                If Ctl.Tag = "" Then
                    'memo du Tag
                    Ctl.Tag = Ctl.Caption
                End If
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                
            Case "PictureBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "Label"
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                'Ctl.ToolTipText = DllLoadResString(Ctl.ToolTipText)
                Ctl.ToolTipText = ""
                
            Case "TextBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "Frame"
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                'Ctl.ToolTipText = DllLoadResString(Ctl.ToolTipText)
                Ctl.ToolTipText = ""
                
            Case "CommandButton"
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                'Ctl.ToolTipText = DllLoadResString(Ctl.ToolTipText)
                Ctl.ToolTipText = ""
                
            Case "CheckBox"
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                'Ctl.ToolTipText = DllLoadResString(Ctl.ToolTipText)
                Ctl.ToolTipText = ""
                
            Case "OptionButton"
                Ctl.Caption = DllLoadResString(Ctl.Tag)
                'Ctl.ToolTipText = DllLoadResString(Ctl.ToolTipText)
                Ctl.ToolTipText = ""
                
            Case "ComboBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
                'For Each obj In Ctl.Row
                '    obj.Caption = DllLoadResString(obj.Tag)
                '    obj.ToolTipText = DllLoadResString(obj.ToolTipText)
                'Next
                
            Case "ListBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
                'For Each obj In Ctl.Row
                '    obj.Caption = DllLoadResString(obj.Tag)
                '    obj.ToolTipText = DllLoadResString(obj.ToolTipText)
                'Next
                
            Case "DriveListBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "DirListBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
            Case "FileListBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "Image"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "TabStrip"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                
                For Each obj In Ctl.Tabs
                    obj.Caption = DllLoadResString(obj.Tag)
                    'obj.ToolTipText = DllLoadResString(obj.ToolTipText)
                    obj.ToolTipText = ""
                Next
                
            Case "Toolbar"
                'pas de Tag: memo du ToolTipText
                'If Ctl.Tag = "" Then
                '    Ctl.Tag = Ctl.ToolTipText
                'End If
                'Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                Ctl.ToolTipText = ""
                
                For Each obj In Ctl.Buttons
                    'obj.Caption = DllLoadResString(obj.Text)
                    'Tag non utilise pour les icones: memo du ToolTipText dedans
                    If obj.Tag = "" Then
                        obj.Tag = obj.ToolTipText
                    End If
                    obj.ToolTipText = DllLoadResString(obj.Tag)
                Next
                
            Case "StatusBar"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
                For Each obj In Ctl.Panels
                    obj.Text = DllLoadResString(obj.Tag)
                    'obj.ToolTipText = DllLoadResString(obj.ToolTipText)
                    obj.ToolTipText = ""
                Next
                
            Case "ProgressBar"
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "TreeView"
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "Slider"
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "ListView"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
                'For Each obj In Ctl.ColumnHeaders
                '    obj.Text = DllLoadResString(obj.Tag)
                'Next
                
            Case "ImageCombo"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "RichTextBox"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "MSHFlexGrid"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "MSFlexGrid"
                'pas de Tag: memo du ToolTipText
                If Ctl.Tag = "" Then
                    Ctl.Tag = Ctl.ToolTipText
                End If
                Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
            Case "SSTab"
                'pas de Tag: memo du ToolTipText
                'If Ctl.Tag = "" Then
                '    Ctl.Tag = Ctl.ToolTipText
                'End If
                'Ctl.ToolTipText = DllLoadResString(Ctl.Tag)
                
                'pas de Tag pour les SSTab !!!!!!!
                'For i = 0 To Ctl.Tabs - 1
                '    Ctl.TabCaption(i) = DllLoadResString(Ctl.TabCaption(i))
                'Next i
                
                'S'ARRANGER POUR CODER LES TAG DE LA MANIERE SUIVANTE
                'Le Tag du SSTab doit contenir les Tag de chaque onglet sur 1 à 4 chiffres
                'exemple: 121314 pour 3 onglets ce qui donne 12, 13 et 14
                If (Len(Ctl.Tag) / Ctl.Tabs) = 1 _
                Or (Len(Ctl.Tag) / Ctl.Tabs) = 2 _
                Or (Len(Ctl.Tag) / Ctl.Tabs) = 3 _
                Or (Len(Ctl.Tag) / Ctl.Tabs) = 4 _
                Then
                    For i = 0 To Ctl.Tabs - 1
                        Ctl.TabCaption(i) = DllLoadResString(Mid(Ctl.Tag, (Len(Ctl.Tag) / Ctl.Tabs) * i + 1, Len(Ctl.Tag) / Ctl.Tabs))
                    Next i
                Else
                    For i = 0 To Ctl.Tabs - 1
                        Ctl.TabCaption(i) = ""
                    Next i
                End If
               
            Case Else
                nVal = 0
                nVal = Val(Ctl.Tag)
                
                If nVal > 0 Then
                    Ctl.Caption = DllLoadResString(nVal)
                End If
                
                'nVal = 0
                'nVal = Val(Ctl.ToolTipText)
                'If nVal > 0 Then
                '    Ctl.ToolTipText = DllLoadResString(nVal)
                'End If
                
        End Select
        
    Next

End Sub

Public Function ReadLanguage(szFile As String) As String
Dim szLine As String

    'init: langue par defaut
    ReadLanguage = ""
    
    'ouverture fichier en lecture
    On Error GoTo ErrorOpenFile
    Open szFile For Input Shared As #1
    On Error GoTo 0
    
    'lecture de la langue
    On Error GoTo CloseFile
    Line Input #1, szLine
    On Error GoTo 0
    
    ReadLanguage = szLine
    
    
CloseFile:
    'fermeture fichier
    Close #1
    GoTo EndReadLanguage
    
ErrorOpenFile:
    'attention, pas de ressources: message generique
    MsgBox ReadLanguage & Chr(13) & szFile, vbCritical, App.EXEName
    
EndReadLanguage:
    
    
End Function

Public Function WriteLanguage(szFile As String, szLanguage As String) As Boolean
    
    'init retour
    WriteLanguage = True
    
    'ouverture fichier en ecriture
    On Error GoTo ErrorOpenFile
    Open szFile For Output Shared As #1
    On Error GoTo 0
    
    'ecriture fichier
    Print #1, szLanguage
    
    
CloseFile:
    'fermeture fichier
    Close #1
    GoTo EndWriteLanguage
    
ErrorOpenFile:
    MsgBox "WriteLanguage" & Chr(13) & DllLoadResString(15) & Chr(13) & szFile & Chr(13) & DllLoadResString(16), vbCritical, App.EXEName
    WriteLanguage = False
    
EndWriteLanguage:
    
    
End Function

Public Function LoadLanguage(szDllPath As String, szLanguage As String) As Boolean
    
    'init retour
    LoadLanguage = True
    
    If szLanguage = "" Then
        'recup du language
        szLanguage = ReadLanguage(szDllPath & "\" & LANGUAGE_INI)
    End If
    
    If szLanguage <> "" Then
        'chargement de la langue
        G_hLoadedLanguage = LoadDllLanguage(szDllPath, szLanguage)
        
        'si language non charge
        If G_hLoadedLanguage = 0 Then
            'utilisation du .res
            G_szCurrentLanguage = ""
            LoadLanguage = False
        Else
            G_szCurrentLanguage = szLanguage
        End If
    Else
        'utilisation du .res
        G_szCurrentLanguage = ""
        LoadLanguage = False
    End If

End Function

