Attribute VB_Name = "ModDevioDAO"
Option Explicit


Public Const SELECTFROM = "Select * From "
Public Const DELETEFROM = "Delete * From "
Public Const ALTERTABLE = "Alter Table "
Public Const SELECTDISTINCT = "Select Distinct "
Public Const SELECTMAX = "Select Max ("
Public Const SELECTFIELD = "Select "
Public Const ASMAXFROM = ") As lMax From "
Public Const DROPTABLE = "Drop Table "
Public Const JOINT = ", "
Public Const FROM = " From "
Public Const WHERE = " Where "
Public Const ET = " And "
Public Const OU = " Or "
Public Const ORDERBY = " Order by "
Public Const ORDERNEXT = ", "
Public Const DESC = " Desc"
Public Const ISNUL = " is Null"
Public Const ISNOTNUL = " is not Null"
Public Const ISLIKE = " Like " & """"
Public Const EQUAL = " = "
Public Const NOTEQUAL = " <> "
Public Const ISTRUE = " = True "
Public Const ISFALSE = " = False "
Public Const SUP = " > "
Public Const INF = " < "
Public Const SUPEQ = " >= "
Public Const INFEQ = " <= "
Public Const COUNT = "Select Count (*) From "
Public Const LIKEALL = "*"
Public Const LIKEONE = "?"
Public Const LIKEFIG = "#"

Public Const DEF_DB_FIELD_CREATE_TABLE = "DefFieldCreate"

Public Const MAX_CONDITION_DB = 3

'donnee d'une bd
Public Type S_CONDITIONS_DB
    iCondition As Integer
    szField(MAX_CONDITION_DB) As String
    vCondition(MAX_CONDITION_DB) As Variant
End Type


Public Function rsCount(rsRequest As Recordset) As Long
'Compte nb enregistrement dans requette et se place en 1ere position
    If rsRequest.RecordCount > 0 Then
        rsRequest.MoveLast
        rsCount = rsRequest.RecordCount
        rsRequest.MoveFirst
    Else
        rsCount = 0
    End If
    
End Function

Public Function CCheck(bValue As Boolean) As Integer

    If bValue = False Then
        CCheck = Unchecked
    Else
        CCheck = Checked
    End If

End Function

Public Function DbNull(vField As Variant, Optional vDefault As Variant = "") As Variant
    
    If IsNull(vField) Then
        DbNull = vDefault
    Else
        DbNull = vField
    End If

End Function

Public Function DbDeleteTable(DB As Database, szTable As String) As Boolean
Dim szReq As String

    'init
    DbDeleteTable = False
    
    szReq = DROPTABLE & szTable
    
    On Error GoTo EndFunction
    DB.Execute (szReq)
    On Error GoTo 0
    
    DbDeleteTable = True
    
EndFunction:
    
    
End Function

Public Function DbRenameTable(DB As Database, szOldName As String, szNewName As String) As Boolean
Dim szReq As String
Dim rs As Recordset

    'init
    DbRenameTable = False
    
    szReq = "Select " & szOldName & ".*" & " INTO " & szNewName & " FROM " & szOldName
    
    On Error GoTo EndFunction
    DB.Execute (szReq)
    On Error GoTo 0
    
    DbRenameTable = DbDeleteTable(DB, szOldName)
    
    'Set rs = DB.OpenRecordset(szNewName)
    'Set rs = Nothing
    
EndFunction:


End Function

Public Function DBCreateTable(DB As Database, szTable As String, Optional szFieldCreation As String = DEF_DB_FIELD_CREATE_TABLE) As Boolean
Dim tableNew As TableDef
Dim fieldNew As field

    If DbTableExist(DB, szTable) = False Then
        Set tableNew = DB.CreateTableDef(szTable)
        
        'Creation d'un champ numerique automatique
        'il est ensuite soit a renommer, soit a supprimer
        Set fieldNew = tableNew.CreateField(szFieldCreation, dbInteger)
        Call tableNew.Fields.Append(fieldNew)
        
        'Ajout de la table
        DB.TableDefs.Append tableNew
        
        DBCreateTable = True
    Else
        DBCreateTable = False
    End If

End Function

Public Function DbAddField(DB As Database, szTable As String, szField As String, iType As Integer, bAllowZeroLength As Boolean, Optional iSize As Integer = 0, Optional vDefault As Variant) As Boolean
Dim tdTableDef As TableDef
Dim NewField As field

    'retour
    DbAddField = False
    
    On Error GoTo EndFunction
    Set tdTableDef = DB.TableDefs(szTable)
    
    If iSize <> 0 Then
        Set NewField = tdTableDef.CreateField(szField, iType, iSize)
    Else
        Set NewField = tdTableDef.CreateField(szField, iType)
    End If
    
    'AllowZeroLength: non par defaut ou non utilise
    If bAllowZeroLength = True Then
        NewField.AllowZeroLength = bAllowZeroLength
    End If
    
    If IsMissing(vDefault) = False Then
        NewField.DefaultValue = vDefault
    End If
    
    tdTableDef.Fields.Append NewField
    
    'retour OK
    DbAddField = True
    On Error GoTo 0
    
    
EndFunction:


End Function

Public Sub DbUpdateFieldValue(DB As Database, szTable As String, szField As String, vValue As Variant)
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim bCancel As Boolean
Dim iType As Integer

    Set rs = DB.OpenRecordset("SELECT " & szField & " FROM " & szTable)
    lCount = rs.RecordCount
    
    If lCount > 0 Then
        rs.MoveLast
        lCount = rs.RecordCount
        rs.MoveFirst
    End If
    
    If lCount > 0 Then
        rs.MoveFirst
        iType = rs(szField).Type
        bCancel = False
        
        For lIndex = 1 To lCount
            rs.Edit
            
            Select Case iType
                Case dbText
                    rs(szField) = Mid(CStr(vValue), 1, rs(szField).Size)
                Case dbMemo
                    rs(szField) = CStr(vValue)
                Case dbBoolean
                    rs(szField) = CBool(vValue)
                Case dbByte
                    rs(szField) = CByte(vValue)
                Case dbInteger
                    rs(szField) = CInt(vValue)
                Case dbLong
                    rs(szField) = CLng(vValue)
                Case dbSingle
                    rs(szField) = CSng(vValue)
                Case dbDouble
                    rs(szField) = CDbl(vValue)
                Case Else
                    bCancel = True
            End Select
            
            If bCancel = True Then
                bCancel = False
                rs.CancelUpdate
            Else
                rs.Update
            End If
            
            rs.MoveNext
        Next lIndex
    End If
    rs.Close
    
End Sub

Public Function DbRenameField(DB As Database, szTable As String, szOldField As String, szNewField As String) As Boolean
Dim tdTableDef As TableDef
Dim rs As Recordset

    'init
    DbRenameField = False
    
    'selection champ table
    On Error GoTo EndFunction
    Set rs = DB.OpenRecordset("SELECT " & szOldField & " FROM " & szTable)
    On Error GoTo 0

    rs.Close
    
    On Error GoTo EndFunction
    Set tdTableDef = DB.TableDefs(szTable)
    tdTableDef(szOldField).Name = szNewField
    On Error GoTo 0
    
    DbRenameField = True

EndFunction:


End Function

Public Sub DbCopyFieldValues(DB As Database, szTable As String, szFieldFrom As String, szFieldTo As String, iSize As Integer)
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long

    Set rs = DB.OpenRecordset(szTable)
    lCount = rsCount(rs)
    
    For lIndex = 1 To lCount
        rs.Edit
        rs(szFieldTo) = Mid(rs(szFieldFrom), 1, iSize)
        rs.Update
        
        rs.MoveNext
    Next lIndex
    
    'fermeture rs
    rs.Close

End Sub

Public Function DbChangeFieldSize(DB As Database, szTable As String, szField As String, bAllowZeroLength As Boolean, iSize As Integer) As Boolean
Dim tdTableDef As TableDef
Dim NewField As field
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long

    'init
    DbChangeFieldSize = False
    
    'ouverture table
    On Error GoTo EndFunction
    Set rs = DB.OpenRecordset("SELECT " & szField & " FROM " & szTable)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    
    'si taille non correcte
    If rs.Fields(szField).Size < iSize Then
        'fermeture rs
        rs.Close
        
        'creation champ temporaire
        Set tdTableDef = DB.TableDefs(szTable)
        Set NewField = tdTableDef.CreateField(szField & CH_USCORE, dbText, iSize)
        NewField.AllowZeroLength = bAllowZeroLength
        tdTableDef.Fields.Append NewField
        
        'si donnees a recopier
        If lCount > 0 Then
            'recopie donnees
            'Set rs = Db.OpenRecordset(szTable)
            'rs.MoveFirst
            
            'For lIndex = 1 To lCount
            '    rs.Edit
            '    rs(szField & CH_USCORE) = rs(szField)
            '    rs.Update
                
            '    rs.MoveNext
            'Next lIndex
            
            'rs.Close
            
            Call DbCopyFieldValues(DB, szTable, szField, szField & CH_USCORE, iSize)
        End If
        
        'suppression champ initial
        Set tdTableDef = DB.TableDefs(szTable)
        tdTableDef.Fields.Delete (szField)
        
        'renommage champ temporaire
        Set tdTableDef = DB.TableDefs(szTable)
        tdTableDef(szField & CH_USCORE).Name = szField
    End If
    
    DbChangeFieldSize = True
    
EndFunction:


End Function

Public Function DbDeleteField(DB As Database, szTable As String, szField As String) As Boolean
Dim tdTableDef As TableDef
Dim rs As Recordset

    DbDeleteField = False
    
    'ouverture table
    On Error GoTo EndFunction
    Set rs = DB.OpenRecordset("SELECT " & szField & " FROM " & szTable)
    On Error GoTo 0

    'deverouillage
    rs.Close
    
    'suppression du champs
    Set tdTableDef = DB.TableDefs(szTable)
    tdTableDef.Fields.Delete (szField)

EndFunction:
    DbDeleteField = True

End Function

Public Function DbChangeFieldAllowZeroLength(DB As Database, szTable As String, szField As String, bAllowZeroLength As Boolean) As Boolean
Dim tdTableDef As TableDef
Dim NewField As field
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iSize As Integer

    'init
    DbChangeFieldAllowZeroLength = False
    
    'ouverture table
    On Error GoTo EndFunction
    Set rs = DB.OpenRecordset("SELECT " & szField & " FROM " & szTable)
    On Error GoTo 0
    
    lCount = rsCount(rs)
    
    'si taille non correcte
    If rs.Fields(szField).AllowZeroLength <> bAllowZeroLength Then
        iSize = rs.Fields(szField).Size
        
        'fermeture rs
        rs.Close
        
        'creation champ temporaire
        Set tdTableDef = DB.TableDefs(szTable)
        Set NewField = tdTableDef.CreateField(szField & CH_USCORE, dbText, iSize)
        NewField.AllowZeroLength = bAllowZeroLength
        tdTableDef.Fields.Append NewField
        
        'si donnees a recopier
        If lCount > 0 Then
            Call DbCopyFieldValues(DB, szTable, szField, szField & CH_USCORE, iSize)
        End If
        
        'suppression champ initial
        Set tdTableDef = DB.TableDefs(szTable)
        tdTableDef.Fields.Delete (szField)
        
        'renommage champ temporaire
        Set tdTableDef = DB.TableDefs(szTable)
        tdTableDef(szField & CH_USCORE).Name = szField
    End If
    
    DbChangeFieldAllowZeroLength = True
    
EndFunction:


End Function

Public Function DbTableExist(DB As Database, szTable As String) As Boolean
Dim rs As Recordset

    'init
    DbTableExist = False
    
    On Error GoTo EndFunction
    Set rs = DB.OpenRecordset(szTable)
    On Error GoTo 0
        
    DbTableExist = True
    
EndFunction:


End Function

Public Function DbOpen(DB As Database, szFile As String) As Boolean

    'init
    DbOpen = False
    
    'ouverture DB
    On Error GoTo EndFunction
    Set DB = OpenDatabase(szFile)
    On Error GoTo 0
    
    DbOpen = True
    
EndFunction:


End Function

Public Function DbReadItem(DB As Database, szTable As String, szItem As String, szField As String, vCondition As Variant, Optional szReq As String = "") As Variant
Dim rs As Recordset
Dim iIndex As Integer
Dim bNull As Integer

    If szReq = "" Then
        szReq = "SELECT " & szItem & " FROM " & szTable & _
                WHERE & szField & " = " & vCondition
    End If
            
    Set rs = DB.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        If IsNull(rs(szItem)) = False Then
            Select Case rs.Fields(szItem).Type
                Case dbBoolean
                    DbReadItem = CBool(rs(szItem))
                Case dbText
                    DbReadItem = CStr(rs(szItem))
                Case dbMemo
                    DbReadItem = CStr(rs(szItem))
                Case dbInteger
                    DbReadItem = CInt(rs(szItem))
                Case dbLong
                    DbReadItem = CLng(rs(szItem))
                Case dbDouble
                    DbReadItem = CDbl(rs(szItem))
                Case Else
                    DbReadItem = rs(szItem)
            End Select
        Else
            bNull = True
        End If
    Else
        bNull = True
    End If
    
    If bNull = True Then
        Select Case rs.Fields(szItem).Type
            Case dbBoolean
                DbReadItem = False
            Case dbText
                DbReadItem = ""
            Case dbMemo
                DbReadItem = ""
            Case dbInteger
                DbReadItem = -1
            Case dbLong
                DbReadItem = -1
            Case dbDouble
                DbReadItem = -1
            Case Else
                DbReadItem = -1
        End Select
    End If
    
    rs.Close
    
End Function

Public Function DbReadItemMulti(DB As Database, szTable As String, szItem As String, sConditions As S_CONDITIONS_DB) As Variant
Dim szReq As String
Dim iIndex As Integer

    szReq = "SELECT " & szItem & " FROM " & szTable & _
            WHERE & sConditions.szField(0) & " = " & sConditions.vCondition(0)
            
    For iIndex = 2 To sConditions.iCondition
        szReq = szReq & ET & sConditions.szField(iIndex - 1) & " = " & sConditions.vCondition(iIndex - 1)
    Next iIndex
    
    DbReadItemMulti = DbReadItem(DB, szTable, szItem, "", "", szReq)
    
End Function

Public Function DbWriteItem(DB As Database, szTable As String, szItem As String, szField As String, vCondition As Variant, vValue As Variant, Optional szReq As String = "") As Boolean
Dim rs As Recordset

    DbWriteItem = True
    
    If szReq = "" Then
        szReq = SELECTFROM & szTable & WHERE & _
                szField & " = " & vCondition
    End If
    
    Set rs = DB.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        rs.Edit
        
        Select Case rs.Fields(szItem).Type
            Case dbBoolean
                rs(szItem) = CBool(vValue)
            Case dbText
                rs(szItem) = CStr(vValue)
            Case dbMemo
                rs(szItem) = CStr(vValue)
            Case dbInteger
                rs(szItem) = CInt(vValue)
            Case dbLong
                rs(szItem) = CLng(vValue)
            Case dbDouble
                rs(szItem) = CDbl(vValue)
            Case Else
                rs(szItem) = vValue
        End Select
        
        rs.Update
    Else
        DbWriteItem = False
    End If
    
    rs.Close
    
End Function

Public Function DbWriteItemMulti(DB As Database, szTable As String, szItem As String, sConditions As S_CONDITIONS_DB, vValue As Variant) As Boolean
Dim szReq As String
Dim iIndex As Integer

    szReq = SELECTFROM & szTable & WHERE & _
            sConditions.szField(0) & " = " & sConditions.vCondition(0)
    
    For iIndex = 2 To sConditions.iCondition
        szReq = szReq & ET & sConditions.szField(iIndex - 1) & " = " & sConditions.vCondition(iIndex - 1)
    Next iIndex
    
    DbWriteItemMulti = DbWriteItem(DB, szTable, szItem, "", "", vValue, szReq)
    
End Function

Public Sub DBCreateIndex(DB As Database, szTable As String, szField As String)
Dim szReq As String

    szReq = "create index toto on " & szTable & " (" & szField & ")"
    DB.Execute (szReq)

End Sub

Public Sub DBCreatePrimaryKey(DB As Database, szTable As String, szField As String)
Dim szReq As String

    szReq = ALTERTABLE & szTable & " add constraint pk_colonne_b PRIMARY KEY (" & szField & ")"
    DB.Execute (szReq)

End Sub

