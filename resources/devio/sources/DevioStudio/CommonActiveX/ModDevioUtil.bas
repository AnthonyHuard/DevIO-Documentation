Attribute VB_Name = "ModDevioUtil"
Option Explicit

'type d'Active X
Public G_bDLLActiveX As Boolean


Public Const COMBO_NO_SELECTION = -1


'constantes pour les proprietes de SetWindowPos
Public Const HWND_TOP = 0
Public Const HWND_BOTTOM = 1
Public Const HWND_TOPMOST = -1
Public Const HWND_NOTOPMOST = -2
Public Const SWP_NOSIZE = &H1
Public Const SWP_NOMOVE = &H2
Public Const SWP_NOZORDER = &H4
Public Const SWP_NOREDRAW = &H8
Public Const SWP_NOACTIVATE = &H10
Public Const SWP_FRAMECHANGED = &H20 'The frame changed: send WM_NCCALCSIZE
Public Const SWP_SHOWWINDOW = &H40
Public Const SWP_HIDEWINDOW = &H80
Public Const SWP_NOCOPYBITS = &H100
Public Const SWP_NOOWNERZORDER = &H200 'Don't do owner Z ordering
Public Const SWP_NOSENDCHANGING = &H400 'Don't send WM_WINDOWPOSCHANGING
Public Const SWP_DRAWFRAME = SWP_FRAMECHANGED
Public Const SWP_NOREPOSITION = SWP_NOOWNERZORDER
Public Const SWP_DEFERERASE = &H2000 'WINVER >= 0x0400
Public Const SWP_ASYNCWINDOWPOS = &H4000 'WINVER >= 0x0400

'taille de champs en fonction du type
Public Const MIN_UNSIGNED = 0
Public Const MIN_UCHAR = MIN_UNSIGNED
Public Const MAX_UCHAR = 255
Public Const MAX_CHAR = (MAX_UCHAR - 1) / 2
Public Const MIN_CHAR = -MAX_CHAR - 1
Public Const MIN_BYTE = MIN_CHAR
Public Const MAX_BYTE = MAX_CHAR
Public Const MIN_USHORT = MIN_UNSIGNED
Public Const MAX_USHORT = 65535
Public Const MAX_SHORT = (MAX_USHORT - 1) / 2
Public Const MIN_SHORT = -MAX_SHORT - 1
Public Const MIN_ULONG = MIN_UNSIGNED
Public Const MAX_ULONG = 4294967295#
Public Const MAX_LONG = (MAX_ULONG - 1) / 2
Public Const MIN_LONG = -MAX_LONG - 1
Public Const MIN_UINT = MIN_ULONG
Public Const MAX_UINT = MAX_ULONG
Public Const MAX_INT = MAX_LONG
Public Const MIN_INT = MIN_LONG
Public Const MIN_BOOL = 0
Public Const MAX_BOOL = 1
Public Const MAX_FLOAT = 3.4E+38
Public Const MIN_FLOAT = -MAX_FLOAT
Public Const MAX_DOUBLE = 1.7E+308
Public Const MIN_DOUBLE = -MAX_DOUBLE
Public Const LEN_FLOAT_DIGIT = 7
Public Const LEN_FLOAT = LEN_FLOAT_DIGIT + 2
Public Const LEN_DOUBLE_DIGIT = 15
Public Const LEN_DOUBLE = LEN_DOUBLE_DIGIT + 2


Public Declare Function SetWindowPos Lib "user32" (ByVal hWnd As Long, ByVal hWndInsertAfter As Long, ByVal X As Long, ByVal Y As Long, ByVal cx As Long, ByVal cy As Long, ByVal wFlags As Long) As Long

Public Sub SetWindowPosTOPMOST(ByVal hWnd As Long)

    'en DLL, cette fonction n'est pas utile
    If G_bDLLActiveX = False Then
        On Error GoTo ErrorSetWindowPosTOPMOST
        SetWindowPos hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE Or SWP_NOSIZE
    End If
    
    GoTo EndSetWindowPosTOPMOST

ErrorSetWindowPosTOPMOST:
    MsgBox "Impossible to obtain a modal top most window !", vbCritical, "Error SetWindowPos"
    
EndSetWindowPosTOPMOST:

End Sub

Public Function CPointerNotNull(szString As String) As String
'renvoyer chaine vide lorsque le texte est effectivement vide
'sinon pb de pointeur null dans une interface avec du C

    If szString = "" Then
        CPointerNotNull = ""
    Else
        CPointerNotNull = szString
    End If
    
End Function

Public Function IncrementInteger(iIncrement As Integer, Optional bAfter As Boolean = False) As Integer

    If bAfter = False Then
        iIncrement = iIncrement + 1
        IncrementInteger = iIncrement
    Else
        IncrementInteger = iIncrement
        iIncrement = iIncrement + 1
    End If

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

Public Function GetArgLineKeyword(szWord() As String) As Integer
Dim iIndex As Integer
Dim iPosition As Integer
Dim szArg As String
Dim bArg As Boolean

    'init
    GetArgLineKeyword = 0
    iPosition = 1
    
    If szWord(0) <> "" Then
        'decoupe de la ligne des parametres entre les espaces
        For iIndex = 1 To Len(szWord(0))
            If Mid(szWord(0), iIndex, 1) = CH_SPACE Then
                '1 mot en plus ?
                If szArg = "" Then
                    szArg = Mid(szWord(0), iPosition, iIndex - iPosition)
                Else
                    szArg = szArg & " " & Mid(szWord(0), iPosition, iIndex - iPosition)
                End If
                
                If Left(szArg, 1) = CH_2COTES Then
                    If Right(szArg, 1) = CH_2COTES Then
                        bArg = True
                    End If
                Else
                    bArg = True
                End If
                
                If bArg = True Then
                    GetArgLineKeyword = GetArgLineKeyword + 1
                    ReDim Preserve szWord(GetArgLineKeyword)
                    szWord(GetArgLineKeyword) = szArg
                    bArg = False
                    szArg = ""
                End If
                
                'nouvelle position de l'indice
                iPosition = iIndex + 1
            End If
        Next iIndex
        
        'recup du dernier mot
        If szArg = "" Then
            szArg = Mid(szWord(0), iPosition)
        Else
            szArg = szArg & " " & Mid(szWord(0), iPosition, iIndex - iPosition)
        End If
        
        GetArgLineKeyword = GetArgLineKeyword + 1
        ReDim Preserve szWord(GetArgLineKeyword)
        szWord(GetArgLineKeyword) = szArg
        
    End If
    
End Function

Public Function GetArgNextKeyword(szWord() As String, iIndex As Integer, iMax As Integer, Optional bNegative As Boolean = False) As String

    GetArgNextKeyword = ""
    
    'l'argument suivant doit exister
    If iIndex < iMax Then
        'l'argument suivant ne doit pas etre un argument
        If bNegative = False Then
            If Mid(szWord(iIndex + 1), 1, 1) <> CH_ARG_START Then
                GetArgNextKeyword = szWord(iIndex + 1)
            End If
        Else
            GetArgNextKeyword = szWord(iIndex + 1)
        End If
    End If
    
End Function

Public Function a2number(szString As String, iMaxChar As Integer, szMaxType As String) As String
Dim iIndex As Integer
Dim szChar As String
Dim iMax As Integer

    If iMaxChar <= Len(szMaxType) Then
        If Len(szString) <= iMaxChar Then
            iMax = Len(szString)
        Else
            iMax = iMaxChar
        End If
    Else
        If Len(szString) <= Len(szMaxType) Then
            iMax = Len(szString)
        Else
            iMax = Len(szMaxType)
        End If
    End If
    
    For iIndex = 1 To iMax
        szChar = Mid(szString, iIndex, 1)
        If IsNumeric(szChar) Then
            a2number = a2number & szChar
        Else
            Exit For
        End If
    Next iIndex

End Function

Public Function a2i(szString As String, iLengthField As Integer) As String
    a2i = a2number(szString, iLengthField, CStr(MAX_SHORT))
End Function

Public Function a2l(szString As String, iLengthField As Integer) As String
    a2l = a2number(szString, iLengthField, CStr(MAX_LONG))
End Function

Public Function SearchFirstFreeIndexTable(DB As Database, szTable As String, szField As String, lFirstValue As Long) As Long
'recherche dans une liste d'indices CLASSES la 1ere place libre
Dim lIndex As Long
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long

    
    szReq = "Select " & szField & FROM & szTable & ORDERBY & szField
    Set rs = DB.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    'init (si pas d'index libre trouvé, prend le plus grand + 1 = lCount)
    SearchFirstFreeIndexTable = lCount + lFirstValue
    
    If lCount > 0 Then
        For lIndex = lFirstValue To lCount - 1 + lFirstValue
            If lIndex = rs(szField) Then
                rs.MoveNext
            Else
                SearchFirstFreeIndexTable = lIndex
                Exit For
            End If
        Next lIndex
        
    Else 'pas d'enregistrement
        SearchFirstFreeIndexTable = lFirstValue
    End If
    
    Set rs = Nothing
    
End Function

'peut on cocher SNMP dans les sous entites d'un equipement (ou bloc)
Public Function EnableCheckSNMP(dbProject As Database, lEquipmentId As Long, Optional lBlockID As Long = 0) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim szTable As String
Dim szID As String
Dim szSnmp As String

    If lEquipmentId = 0 Then
        'entites globales
        EnableCheckSNMP = True
    Else
        EnableCheckSNMP = False
        
        szReq = SELECTFROM & TABLE_EQ & WHERE & COL_ID_EQ & EQUAL & lEquipmentId
        Set rs = dbProject.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            If rs(COL_SNMP_EQ) = True Then
                If lBlockID <> 0 Then
                    szReq = SELECTFROM & TABLE_BLOCS & WHERE & COL_ID_BLOCS & EQUAL & lBlockID
                    Set rs = dbProject.OpenRecordset(szReq)
                    
                    If rsCount(rs) = 1 Then
                        If rs(COL_SNMP_BLOCS) = True Then
                            EnableCheckSNMP = True
                        End If
                    End If
                Else
                    EnableCheckSNMP = True
                End If
            End If
        End If
    End If

End Function

'peut on decocher SNMP pour un equipements (ou bloc) en fonction des abonnements de leur sous entites
Public Function EnableUncheckSNMP(dbProject As Database, lID As Long, Optional iType As Integer = DEVIO_EQUIPMENT, Optional iCheckOrder As Integer = 0) As Boolean
Dim szReq As String
Dim rs As Recordset
Dim szTable As String
Dim szFieldSNMP As String
Dim szFieldID As String
Dim iOrder As Integer

    iOrder = iCheckOrder
    
    If lID = 0 Then
        'nouvelle entite
        EnableUncheckSNMP = True
    Else
        EnableUncheckSNMP = False
        
        Select Case iCheckOrder
        Case 0
            szTable = TABLE_DONNEES
            szFieldSNMP = COL_SNMP_DONNEES
            If iType = DEVIO_BLOC Then
                szFieldID = COL_IDBLOC_DONNEES
            Else
                szFieldID = COL_IDEQ_DONNEES
            End If
            
        Case 1
            szTable = TABLE_DATATION
            szFieldSNMP = COL_SNMP_DATATION
            If iType = DEVIO_BLOC Then
                szFieldID = COL_IDBLOC_DATATION
            Else
                szFieldID = COL_IDEQ_DATATION
            End If
            
        Case 2
            szTable = TABLE_FICHIERS
            szFieldSNMP = COL_SNMP_FICHIERS
            If iType = DEVIO_BLOC Then
                szFieldID = COL_IDBLOC_FICHIERS
            Else
                szFieldID = COL_IDEQ_FICHIERS
            End If
            
        Case 3
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_HISTO
                szFieldSNMP = COL_SNMP_HISTO
                szFieldID = COL_IDEQ_HISTO
            End If
            
        Case 4
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_VARPHYSI
                szFieldSNMP = COL_SNMP_VARPHYSI
                szFieldID = COL_IDEQ_VARPHYSI
            End If
            
        Case 5
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_VARLOG
                szFieldSNMP = COL_SNMP_VARLOG
                szFieldID = COL_IDEQ_VARLOG
            End If
            
        Case 6
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_VARCOMPTEUR
                szFieldSNMP = COL_SNMP_VARCOMPTEUR
                szFieldID = COL_IDEQ_VARCOMPTEUR
            End If
            
        Case 7
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_VARCHRONO
                szFieldSNMP = COL_SNMP_VARCHRONO
                szFieldID = COL_IDEQ_VARCHRONO
            End If
            
        Case 8
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_UF
                szFieldSNMP = COL_SNMP_UF
                szFieldID = COL_IDEQ_UF
            End If
            
        Case 9
            If iType = DEVIO_BLOC Then
                EnableUncheckSNMP = True
            Else
                szTable = TABLE_BLOCS
                szFieldSNMP = COL_SNMP_BLOCS
                szFieldID = COL_IDEQ_BLOCS
            End If
            
        Case Else
            EnableUncheckSNMP = True
            
        End Select
    
    End If
    
    If EnableUncheckSNMP = False Then
        szReq = SELECTFROM & szTable & WHERE & szFieldID & EQUAL & lID & ET & szFieldSNMP & ISTRUE
        Set rs = dbProject.OpenRecordset(szReq)
        If rsCount(rs) = 0 Then
            EnableUncheckSNMP = EnableUncheckSNMP(dbProject, lID, iType, iOrder + 1)
        Else
            EnableUncheckSNMP = False
        End If
    End If
    
End Function

Public Function comboTextSelect(cb As ComboBox, Text As String) As Integer
Dim i As Integer

    comboTextSelect = COMBO_NO_SELECTION
    
    For i = 0 To cb.ListCount - 1
        If cb.List(i) = Text Then
            comboTextSelect = i
            Exit For
        End If
    Next i

End Function

Public Function ConvertCheck2Option(value As Integer) As Boolean
    
    If value = Checked Then
        ConvertCheck2Option = True
    Else
        ConvertCheck2Option = False
    End If
    
End Function

Public Function ConvertOption2Check(value As Boolean) As Integer

    If value = True Then
        ConvertOption2Check = Checked
    Else
        ConvertOption2Check = Unchecked
    End If
    
End Function
