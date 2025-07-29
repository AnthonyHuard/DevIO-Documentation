Attribute VB_Name = "ModuleDevio"
Option Explicit


Public Function GetFatherPath(szPath) As String
Dim iIndex As Integer

    'par defaut (si racine)
    GetFatherPath = szPath
    
    'considere qu'on est dans DevIO\Bin
    For iIndex = Len(szPath) To 1 Step -1
        If Mid(szPath, iIndex, 1) = "\" Then
            GetFatherPath = Mid(szPath, 1, iIndex - 1)
            Exit For
        End If
    Next iIndex

End Function

Public Function IncrementTabulation(iTab As Integer)
    
    IncrementTabulation = iTab
    iTab = iTab + 1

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

Public Function GetDecimalSeparator() As String
    GetDecimalSeparator = Mid(Val("0.2"), 2, 1)
End Function

Public Function CheckInputChar(tbText As TextBox, iKeyAscii As Integer, Optional bNegative As Boolean = False, Optional iDecimal As Integer = -1, Optional szSpecific As String) As Integer
Dim szDecimalSeparator As String
Dim iPosition As Integer
    
    'toujour retourner 0 pour reaffectation du KeyAscii en sortie et eviter la double recopie
    CheckInputChar = 0
    
    'action particuliere de la touche "Retour arrière"
    If iKeyAscii = 8 Then
        tbText.SelText = ""
        iPosition = tbText.SelStart
        
        If iPosition <> 0 Then
            Select Case True
                Case iPosition = 1 And Len(tbText.Text) > 1
                    tbText.Text = Mid(tbText.Text, 2)
                    
                Case iPosition = Len(tbText.Text)
                    tbText = Left(tbText.Text, iPosition - 1)
                    
                Case Else
                    tbText.Text = Left(tbText.Text, iPosition - 1) & Mid(tbText.Text, iPosition + 1)
                    
            End Select
            
            tbText.SelStart = iPosition - 1
        End If
        
        'sortie
        Exit Function
        
    End If
    
    'si champ numerique, szSpecific = ""
    If szSpecific = "" Then
        'liste initiale
        szSpecific = "0123456789"
        
        'si decimale autorisee
        If iDecimal >= 0 Then
            'recup du separateur décimal du systeme
            szDecimalSeparator = GetDecimalSeparator
            
            szSpecific = szSpecific & szDecimalSeparator
            
            'si "." saisi: remplace par vrai separateur
            If iKeyAscii = 46 Then iKeyAscii = Asc(szDecimalSeparator)
            'si "," saisie: remplace par vrai separateur
            If iKeyAscii = 44 Then iKeyAscii = Asc(szDecimalSeparator)
        End If
        
        'si nombre negatif autorise
        If bNegative = True Then
            szSpecific = szSpecific & Chr(45)
        End If
        
        'sortie si caractere non present dans la liste
        If InStr(szSpecific, Chr(iKeyAscii)) = 0 Then Exit Function
        
        'sortie si 2eme virgule
        If Chr(iKeyAscii) = szDecimalSeparator _
        And InStr(tbText.Text, szDecimalSeparator) <> 0 _
        And InStr(tbText.SelText, szDecimalSeparator) = 0 Then
            Exit Function
        End If
        
        'sortie si signe "-" pas en 1ere position
        If iKeyAscii = 45 And tbText.SelStart <> 0 Then Exit Function
        
        'sortie si 2eme signe "-"
        If iKeyAscii = 45 _
        And InStr(tbText.Text, Chr(45)) <> 0 _
        And InStr(tbText.SelText, Chr(45)) = 0 Then
            Exit Function
        End If
        
        'sortie si ecriture devant le signe "-" sauf si remplacement de texte
        If InStr(tbText.Text, Chr(45)) <> 0 _
        And tbText.SelStart = 0 And tbText.SelLength = 0 Then
            Exit Function
        End If
        
        'OK
        tbText.SelText = Chr(iKeyAscii)
    Else
        'champ specifique
        If InStr(szSpecific, Chr(iKeyAscii)) <> 0 Then tbText.SelText = Chr(iKeyAscii)
    End If

End Function

Public Function CheckInputCharCombo(combo As ComboBox, iKeyAscii As Integer, Optional bNegative As Boolean = False, Optional iDecimal As Integer = -1, Optional szSpecific As String) As Integer
Dim szDecimalSeparator As String
Dim iPosition As Integer
    
    'toujour retourner 0 pour reaffectation du KeyAscii en sortie et eviter la double recopie
    CheckInputCharCombo = 0
    
    'action particuliere de la touche "Retour arrière"
    If iKeyAscii = 8 Then
        combo.SelText = ""
        iPosition = combo.SelStart
        
        If iPosition <> 0 Then
            Select Case True
                Case iPosition = 1 And Len(combo.Text) > 1
                    combo.Text = Mid(combo.Text, 2)
                    
                Case iPosition = Len(combo.Text)
                    combo = Left(combo.Text, iPosition - 1)
                    
                Case Else
                    combo.Text = Left(combo.Text, iPosition - 1) & Mid(combo.Text, iPosition + 1)
                    
            End Select
            
            combo.SelStart = iPosition - 1
        End If
        
        'sortie
        Exit Function
        
    End If
    
    'si champ numerique, szSpecific = ""
    If szSpecific = "" Then
        'liste initiale
        szSpecific = "0123456789"
        
        'si decimale autorisee
        If iDecimal >= 0 Then
            'recup du separateur décimal du systeme
            szDecimalSeparator = GetDecimalSeparator
            
            szSpecific = szSpecific & szDecimalSeparator
            
            'si "." saisi: remplace par vrai separateur
            If iKeyAscii = 46 Then iKeyAscii = Asc(szDecimalSeparator)
            'si "," saisie: remplace par vrai separateur
            If iKeyAscii = 44 Then iKeyAscii = Asc(szDecimalSeparator)
        End If
        
        'si nombre negatif autorise
        If bNegative = True Then
            szSpecific = szSpecific & Chr(45)
        End If
        
        'sortie si caractere non present dans la liste
        If InStr(szSpecific, Chr(iKeyAscii)) = 0 Then Exit Function
        
        'sortie si 2eme virgule
        If Chr(iKeyAscii) = szDecimalSeparator _
        And InStr(combo.Text, szDecimalSeparator) <> 0 _
        And InStr(combo.SelText, szDecimalSeparator) = 0 Then
            Exit Function
        End If
        
        'sortie si signe "-" pas en 1ere position
        If iKeyAscii = 45 And combo.SelStart <> 0 Then Exit Function
        
        'sortie si 2eme signe "-"
        If iKeyAscii = 45 _
        And InStr(combo.Text, Chr(45)) <> 0 _
        And InStr(combo.SelText, Chr(45)) = 0 Then
            Exit Function
        End If
        
        'sortie si ecriture devant le signe "-" sauf si remplacement de texte
        If InStr(combo.Text, Chr(45)) <> 0 _
        And combo.SelStart = 0 And combo.SelLength = 0 Then
            Exit Function
        End If
        
        'OK
        combo.SelText = Chr(iKeyAscii)
    Else
        'champ specifique
        If InStr(szSpecific, Chr(iKeyAscii)) <> 0 Then combo.SelText = Chr(iKeyAscii)
    End If

End Function

Public Sub CheckChangeCharCombo(combo As ComboBox, szOldValue As String)
Dim iIndex As Integer

    If combo.Text <> "" Then
        For iIndex = 0 To combo.ListCount - 1
            If combo.Text = combo.List(iIndex) Then
                Exit For
            End If
        Next iIndex
        
        If iIndex >= combo.ListCount Then
            combo.Text = szOldValue
        End If
    End If
    
End Sub

