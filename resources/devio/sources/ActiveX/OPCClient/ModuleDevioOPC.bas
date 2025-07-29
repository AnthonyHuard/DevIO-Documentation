Attribute VB_Name = "ModuleDevioOPC"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE


'icones
Public Const IDX_ICO_GROUP = 1
Public Const IDX_ICO_INPUT = 2
Public Const IDX_ICO_OUTPUT = 3
Public Const IDX_ICO_IO = 4
Public Const IDX_ICO_ITEM = 5
Public Const IDX_ICO_EQPT = 6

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

Public Const OPCDEVIO_DATA_BOOL = 1
Public Const OPCDEVIO_DATA_BYTE = 2
Public Const OPCDEVIO_DATA_CHAR = 3
Public Const OPCDEVIO_DATA_USHORT = 4
Public Const OPCDEVIO_DATA_SHORT = 5
Public Const OPCDEVIO_DATA_INT = 6
Public Const OPCDEVIO_DATA_UINT = 7
Public Const OPCDEVIO_DATA_ULONG = 8
Public Const OPCDEVIO_DATA_LONG = 9
Public Const OPCDEVIO_DATA_FLOAT = 10
Public Const OPCDEVIO_DATA_DOUBLE = 11
Public Const OPCDEVIO_DATA_STRING = 12
Public Const OPCDEVIO_DATA_DAY_TIME = 13
Public Const OPCDEVIO_DATA_ARRAY = 14
Public Const OPCDEVIO_MAX_OBJECTS = 15
Public Const OPCDEVIO_DATA_NULL = 16

'types de serveur
Public Const SOCLT_BROWSE_SERVER_REG_DA10A = 1
Public Const SOCLT_BROWSE_SERVER_CAT_DA10A = 2
Public Const SOCLT_BROWSE_SERVER_CAT_DA20 = 4
Public Const SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V10A = 3
Public Const SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V20 = 4
Public Const SOCLT_BROWSE_SERVER_LOCAL_REMOTE_ALL = 5

Public Const TIME_REFRESH_SERVER = 1000
Public Const DEF_TIMEOUT_EQUIPMENT = TIME_REFRESH_SERVER

Public Const EMPTY_BLOC_ADDRESS = "NO_ADDRESS_NEEDED"

Public Const ARG_OPC_SEP = "-OPCSEP"
Public Const DEF_OPC_PATH_SEP = "." 'separateur de DevIO !

'contexte
Public G_sContextServer As S_CONTEXT_SERVER

Public Type S_CONTEXT_SERVER
    iSelectionTypeIO As Integer
    szAddress As String
    szPath As String
    szRemote As String
    szServer As String
    szBrowsePath As String
    bConnected As Boolean
    lNbrGrpsItems As Long
    lIndexTree As Long
End Type

Public Type S_BROWSE_ITEM
    szPath As String
    szName As String
    lParam As Long
    bItem As Boolean
    iType As Integer
    iIO As Integer
End Type
Public G_sBrowseItem() As S_BROWSE_ITEM
Public G_sTree() As S_BROWSE_ITEM


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public G_szSelection As String
Public G_iIndexFormat As Integer

'gestion du serveur
Public G_bServerInit As Boolean



'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

Public Declare Function OPCClientInitIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" () As Integer
Public Declare Function OPCClientServerIsConnectIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" (sServerName As String) As Boolean
Public Declare Function OPCClientConnectIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" (sServerOPC As S_SERVER_OPC) As Integer
Public Declare Function OPCClientDisconnectIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" () As Boolean
'Public Declare Function OPCClientBrowseItemIHMVB Lib "DevIOIEOPCCLIENT_DLLIHM.dll" (sBrowseGroup As S_BROWSE, sBrowseItem As S_BROWSE, sItemType As S_ITEM_TYPE) As Integer
Public Declare Function OPCClientBrowseIHMVB Lib "DevIOIEOPCClient_DLLIHM.dll" (sBrowseOPC As S_BROWSE_OPC, ByVal szSeparator As String, ByRef plNbrGrpsItems As Long, ppsaPath() As String, ppsaName() As String, ppsaItem() As Integer, ppsaParam() As Long, ppsaType() As Integer, ppsaIO() As Integer) As Integer


Public Function OPCClientInit() As Boolean
Dim iRetour As Integer

    'init
    OPCClientInit = False
    
    'init du client OPC
    If G_bServerInit = False Then
        iRetour = OPCClientInitIHMVB
    
        If iRetour = 0 Then
            G_bServerInit = True
            OPCClientInit = True
        Else
            MsgBox DllLoadResString(1251), vbCritical, "OPCClientInit " & iRetour
        End If
    Else
        OPCClientInit = True
    End If

End Function

Public Function GetIndexDevioType(iFormat As Integer) As Integer

    'init
    GetIndexDevioType = DEVIO_MAX_OBJECTS
    
    Select Case iFormat
        Case OPCDEVIO_DATA_BOOL
            GetIndexDevioType = IDX_BOOL
        Case OPCDEVIO_DATA_BYTE
            GetIndexDevioType = IDX_BYTE
        Case OPCDEVIO_DATA_CHAR
            GetIndexDevioType = IDX_CHAR
        Case OPCDEVIO_DATA_USHORT
            GetIndexDevioType = IDX_USHORT
        Case OPCDEVIO_DATA_SHORT
            GetIndexDevioType = IDX_SHORT
        Case OPCDEVIO_DATA_INT
            GetIndexDevioType = IDX_INT
        Case OPCDEVIO_DATA_UINT
            GetIndexDevioType = IDX_UINT
        Case OPCDEVIO_DATA_ULONG
            GetIndexDevioType = IDX_ULONG
        Case OPCDEVIO_DATA_LONG
            GetIndexDevioType = IDX_LONG
        Case OPCDEVIO_DATA_FLOAT
            GetIndexDevioType = IDX_FLOAT
        Case OPCDEVIO_DATA_DOUBLE
            GetIndexDevioType = IDX_DOUBLE
        Case OPCDEVIO_DATA_STRING
            GetIndexDevioType = IDX_STRING
        Case OPCDEVIO_DATA_DAY_TIME
            GetIndexDevioType = COMBO_NO_SELECTION
        Case OPCDEVIO_DATA_ARRAY
            GetIndexDevioType = COMBO_NO_SELECTION
        Case OPCDEVIO_MAX_OBJECTS
            GetIndexDevioType = COMBO_NO_SELECTION
        Case OPCDEVIO_DATA_NULL
            GetIndexDevioType = COMBO_NO_SELECTION
        Case Else
            GetIndexDevioType = COMBO_NO_SELECTION
    End Select
    
End Function

Public Function BrowseServer(szRemote As String, szServer As String, szPathSeparator, sTree As S_BROWSE_ITEM) As Boolean
Dim bRetour As Boolean
Dim iRetour As Integer
Dim lIndex As Long
Dim sServerOPC As S_SERVER_OPC
Dim lNbrGrpsItems As Long
Dim sBrowseOPC As S_BROWSE_OPC
Dim bConnect As Boolean
Dim ppsaPath() As String
Dim ppsaName() As String
Dim ppsaItem() As Integer
Dim ppsaParam() As Long
Dim ppsaType() As Integer
Dim ppsaIO() As Integer

    'init
    BrowseServer = True
    bConnect = False
    
    'verif si init a faire
    bRetour = OPCClientInit
    
    If bRetour = True Then
        'connection au serveur
        sServerOPC.ulServerVersion = SOCLT_BROWSE_SERVER_LOCAL_REMOTE_V20
        sServerOPC.ulTimeRefresh = TIME_REFRESH_SERVER
        sServerOPC.acNameServer2Connect = CPointerNotNull(szServer)
        sServerOPC.acNameGroup = ""
        sServerOPC.acRemoteAdr = CPointerNotNull(szRemote)
        
        'rajouter \\ si nom machine reseau
        'If sServerOPC.acRemoteAdr <> "" Then
        '    sServerOPC.acRemoteAdr = "\\" & sServerOPC.acRemoteAdr
        'End If
        
        'si connection a faire
        If G_sContextServer.szRemote = sServerOPC.acRemoteAdr And G_sContextServer.szServer = sServerOPC.acNameServer2Connect Then
            If G_sContextServer.bConnected = True Then
                iRetour = 0
            Else
                'connection au serveur
                bConnect = True
            End If
        Else
            If G_sContextServer.bConnected = True Then
                'deconnexion du serveur
                OPCClientDisconnectIHMVB
                G_sContextServer.bConnected = False
                
                'il faudra reinitialiser
                G_bServerInit = False
                
                OPCClientInit
            End If
            
            'connection au serveur
            bConnect = True
        End If
        
        If bConnect = True Then
            iRetour = OPCClientConnectIHMVB(sServerOPC)
        End If
        
        If iRetour = 0 Then
            G_sContextServer.bConnected = True
            G_sContextServer.szRemote = sServerOPC.acRemoteAdr
            G_sContextServer.szServer = sServerOPC.acNameServer2Connect
            
            ReDim ppsaPath(1) As String
            ReDim ppsaName(1) As String
            ReDim ppsaItem(1) As Integer
            ReDim ppsaParam(1) As Long
            ReDim ppsaType(1) As Integer
            ReDim ppsaIO(1) As Integer
            
            
            'memo du noeud pere en 0
            ReDim G_sBrowseItem(0)
            G_sBrowseItem(0) = sTree
            
            sBrowseOPC.achPath = CPointerNotNull(sTree.szPath)
            sBrowseOPC.achName = CPointerNotNull(sTree.szName)
            sBrowseOPC.lParam = sTree.lParam
            
            'browse des groupes et des items
            iRetour = OPCClientBrowseIHMVB(sBrowseOPC, szPathSeparator, lNbrGrpsItems, ppsaPath, ppsaName, ppsaItem, ppsaParam, ppsaType, ppsaIO)
            If iRetour = 0 Then
                'memo du serveur browse
                G_sContextServer.szRemote = sServerOPC.acRemoteAdr
                G_sContextServer.szServer = sServerOPC.acNameServer2Connect
                
                'nombre total de donnees: groupes + items
                G_sContextServer.lNbrGrpsItems = lNbrGrpsItems
                
                'si qqch recupere
                If lNbrGrpsItems > 0 Then
                    'redimentionnement
                    ReDim Preserve G_sBrowseItem(lNbrGrpsItems)
                    
                    For lIndex = 0 To lNbrGrpsItems - 1
                        G_sBrowseItem(lIndex + 1).szName = ppsaName(lIndex)
                        G_sBrowseItem(lIndex + 1).szPath = ppsaPath(lIndex)
                        G_sBrowseItem(lIndex + 1).lParam = ppsaParam(lIndex)
                        G_sBrowseItem(lIndex + 1).bItem = CBool(ppsaItem(lIndex))
                        G_sBrowseItem(lIndex + 1).iType = ppsaType(lIndex)
                        G_sBrowseItem(lIndex + 1).iIO = ppsaIO(lIndex)
                    Next lIndex
                    
                End If
            Else
                MsgBox DllLoadResString(1254), vbCritical, "OPCClientBrowseItem " & iRetour
                BrowseServer = False
            End If
            
            'deconnexion du serveur
            'OPCClientDisconnectIHMVB
            
            'il faudra reinitialiser
            'G_bServerInit = False
            
        Else
            BrowseServer = False
            MsgBox DllLoadResString(1253), vbCritical, "OPCClientConnect " & iRetour
        End If
    Else
        BrowseServer = False
    End If

End Function

Public Sub GetRemoteAndServer(szRemoteServer As String, szRemote As String, szServer As String)
Dim iIndex As Integer

    If szRemoteServer <> "" Then
        If Mid(szRemoteServer, 1, 1) = CH_BACKSLASH Then
            'nom de la machine réseau présent: recherche du / suivant
            For iIndex = 3 To Len(szRemoteServer)
                If Mid(szRemoteServer, iIndex, 1) = CH_BACKSLASH Then
                    'enleve les 2 1er char (\\)
                    szRemote = Mid(szRemoteServer, 3, iIndex - 3)
                    szServer = Mid(szRemoteServer, iIndex + 1)
                    'sortie du for
                    Exit For
                End If
            Next iIndex
            
        Else
            szRemote = ""
            szServer = szRemoteServer
        End If
    End If
    
End Sub

Public Function GetPathSeparator(szParameters As String) As String
Dim iIndex As Integer
Dim szWord() As String
Dim iArg As Integer

    iArg = 0
    ReDim szWord(0)
    szWord(0) = szParameters
    iArg = GetArgLineKeyword(szWord())
    
    For iIndex = 1 To iArg
        If szWord(iIndex) = ARG_OPC_SEP Then
            GetPathSeparator = GetArgNextKeyword(szWord(), iIndex, iArg)
            'l'argument est entre doubles cotes, 1 caractere
            GetPathSeparator = Mid(GetPathSeparator, Len(CH_2COTES) + 1, Len(DEF_OPC_PATH_SEP))
        End If
    Next iIndex
    
    If GetPathSeparator = "" Then
        GetPathSeparator = DEF_OPC_PATH_SEP
    End If
    
End Function
