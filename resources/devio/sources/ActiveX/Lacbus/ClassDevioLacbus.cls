VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "ClDevioIELacBus_IHM"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit


Public Function DevioCheckSupportedIhm(szLanguage As String, bIHMEquipment As Boolean, bIHMBloc As Boolean, bIHMData As Boolean, bIHMFile As Boolean, bIHMHistory As Boolean, bIHMDate As Boolean, bIHMChannel As Boolean, bIHMChannelParam As Boolean) As Boolean
Dim bLoadLanguage As Boolean

    'positionnement de la gestion de la langue
    If szLanguage = "" Then
        'si pas de langue dans DevIO, force le .RES de l'active X
        G_szLanguage = DEF_LANGUAGE
    Else
        '(l'un ou l'autre)
        G_szLanguage = "" 'langue DLL
        'G_szLanguage = DEF_LANGUAGE 'langue par defauf (.RES)
    End If
    
    'on place a true la ou les ihm(s) que l'on gere sinon false
    'True pour les entites pour lesquelles les fonctions existent, False sinon
    bIHMEquipment = True
    bIHMBloc = True
    bIHMData = True
    bIHMFile = False
    bIHMHistory = True
    bIHMDate = True
    bIHMChannel = False
    bIHMChannelParam = False
    
    If G_bLanguageLoaded = False Then
        'chargement d'une form pour conserver l'active X charge pour la langue
        FormDevioIco.Visible = False
        
        G_bEnd = False
        
        'chargement de la langue (si non imposee)
        If G_szLanguage = "" Then
            'si pas de langue recu: utilisation du .res
            If szLanguage = "" Then
                '.res: chargement OK
                G_bLanguageLoaded = True
                'memo langue courante
                G_szCurrentLanguage = ""
            Else
                bLoadLanguage = LoadLanguage(App.Path, szLanguage)
                If bLoadLanguage = False Then
                    MsgBox DllLoadResString(17) & szLanguage & Chr(13) & DllLoadResString(18) & DEF_LANGUAGE, vbExclamation, App.EXEName
                    'memo langue courante envoyee par DevIO
                    G_szCurrentLanguage = szLanguage
                Else
                    'memo langue courante
                    G_szCurrentLanguage = szLanguage
                End If
                
                '.res: chargement OK
                G_bLanguageLoaded = True
            End If
        Else
            '.res: chargement OK
            G_bLanguageLoaded = True
            'memo de la langue courante envoyee par DevIO (l'active X ne changera pas)
            If szLanguage = "" Then
                G_szCurrentLanguage = G_szLanguage
            Else
                G_szCurrentLanguage = szLanguage
            End If
        End If
    End If
    
    '.res: chargement OK
    DevioCheckSupportedIhm = True
    
    'c'est une DLL Active X: la gestion de la modalite n'est plus necessaire
    G_bDLLActiveX = True
    
    'chemin de la BD de la base SofBus pour utilisation avec Lacbus
    G_szPathEXEName = App.Path & CH_BACKSLASH & "DevIOIESofBusPL_IHM"
    
    'choix protocole dans equipement visible
    sSofbus.bVisible = True

    'tag des feuilles Lacbus
    sSofbus.lTagEqpt = 1217
    sSofbus.lTagBloc = 1310
    sSofbus.lTagHisto = 1155
    sSofbus.lTagTime = 1105
    
End Function

Public Sub DevioEndActiveX()

    'arret
    G_bEnd = True
    
    'déchargement des fenêtres eventuellement non dechargees
    Unload FormDevioIco

    'dechargement de la langue
    FreeDllLanguage G_hLoadedLanguage
    G_bLanguageLoaded = False
    G_szCurrentLanguage = ""
    
    'deconnection de la BD
    If sDBActiveX.bConnect = True Then
        sDBActiveX.dbActiveX.Close
        sDBActiveX.bConnect = False
    End If
    
End Sub

Public Sub DevioEquipmentIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_EQUIPMENT
Dim sAdvance As S_IHM_ADVANCE
    
    'lecture base
    IHMReadEquipment sCommon, sData, sAdvance, dbProject, True
    
    'memo struct commune Devio dans struct tempo
    sCommonWork = sCommon
    sEquipmentWork = sData
    
    'si nouveau
    If sCommon.bNew = False Then
        'memo structure Devio dans structure temporaire
        sAdvanceWork = sAdvance
    Else
        'parametres avances par defaut
        sAdvanceWork.bArchive = False
        sAdvanceWork.bDDE = False
        sAdvanceWork.bOpc = True
        sAdvanceWork.bSnmp = False
        sAdvanceWork.usDem = START_HOT
        sAdvanceWork.usDemValInit = 0
        sAdvanceWork.usEvt = sAdvance.usEvt
    End If
    
    'indisponibilite SNMP
    sAdvanceWork.bSnmpEnable = EnableUncheckSNMP(dbProject, sEquipmentWork.usIDEq)
    
    'equipement Sofbus ou Lacbus
    Call CheckSofBusArg(sCommonWork.szArgumentsIE, sCommonWork.szParametersEqpt, sCommon.bNew)
    
    FormDevioAxEquipmentSofbusPL.Show vbModal
    
    bCancel = sCommonWork.bCancel
    
    If bCancel = False Then
        'memo struct tempo dans struct Devio
        sData = sEquipmentWork
        sCommon = sCommonWork
        sAdvance = sAdvanceWork
        
        'ecriture base
        IHMWriteEquipment sCommon, sData, sAdvance, dbProject
    End If
    
End Sub

Public Sub DevioBlocIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_BLOC
Dim sAdvance As S_IHM_ADVANCE
Dim bUnic As Boolean

    'lecture base
    IHMReadBloc sCommon, sData, sAdvance, dbProject, True
    
    'memo struct commune Devio dans struct tempo
    sCommonWork = sCommon
    sBlocWork = sData
    
    'si nouveau
    If sCommon.bNew = False Then
        'memo structure Devio dans structure temporaire
        sAdvanceWork = sAdvance
    Else
        'parametres avances par defaut
        sAdvanceWork.bArchive = False
        sAdvanceWork.bDDE = False
        sAdvanceWork.bOpc = False
        sAdvanceWork.bSnmp = False
        sAdvanceWork.usDem = START_HOT
        sAdvanceWork.usDemValInit = 0
        sAdvanceWork.usEvt = sAdvance.usEvt
    End If
    
    'disponibilite/indisponibilite SNMP
    sAdvanceWork.bSnmpEnable = EnableCheckSNMP(dbProject, sBlocWork.usIDEq)
    If (sAdvanceWork.bSnmpEnable = True And sAdvanceWork.bSnmp = True) Then
        sAdvanceWork.bSnmpEnable = EnableUncheckSNMP(dbProject, sBlocWork.usIDBloc, DEVIO_BLOC)
    End If
    
    G_bUnicBlock = False
    
    While G_bUnicBlock = False
        'Sofbus/Lacbus ?
        Call CheckSofBusArg(sCommonWork.szArgumentsIE, sCommonWork.szParametersEqpt)
        
        FormDevioAxBlocSofbusPL.Show vbModal
        
        G_bUnicBlock = True
        
        bCancel = sCommonWork.bCancel
        
        If bCancel = False Then
            'famille par defaut
            If sCommon.bNew = True Then
                'le bloc doit etre unique en terme d'adresse SofBus
                G_bUnicBlock = CheckBlockAddressUnicity(0, dbProject, sBlocWork.szAdresse, CInt(sBlocWork.usIDEq))
            Else
                'le bloc doit etre unique en terme d'adresse SofBus
                G_bUnicBlock = CheckBlockAddressUnicity(1, dbProject, sBlocWork.szAdresse, CInt(sBlocWork.usIDEq))
            End If
            
            If G_bUnicBlock = False Then
                MsgBox DllLoadResString(1307), vbExclamation, App.EXEName
            End If
            
            'memo struct tempo dans struct Devio
            sData = sBlocWork
            sCommon = sCommonWork
            sAdvance = sAdvanceWork
            
            'ecriture base
            IHMWriteBloc sCommon, sData, sAdvance, dbProject
        End If
   Wend
   
End Sub

Public Sub DevioDataIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_DATA
Dim sAdvance As S_IHM_ADVANCE
    
    'memo de la base du projet pour acces dans la form
    Set G_dbProject = dbProject
    
    'lecture base
    IHMReadData sCommon, sData, sAdvance, dbProject, True
    
    'memo struct commune Devio dans struct tempo
    sCommonWork = sCommon
    sDataWork = sData
    
    'si nouveau
    If sCommon.bNew = False Then
        'memo struct Devio dans structure tempo
        sAdvanceWork = sAdvance
    Else
        'parametres avances par defaut
        sAdvanceWork.bArchive = False
        sAdvanceWork.bDDE = False
        sAdvanceWork.bOpc = True
        sAdvanceWork.bSnmp = False
        sAdvanceWork.usDem = START_HOT
        sAdvanceWork.usDemValInit = 0
        sAdvanceWork.usEvt = EVT_ALWAYS
    End If
    
    'Sofbus/Lacbus ?
    If CheckSofBusArg(sCommonWork.szArgumentsIE, sCommonWork.szParametersEqpt) = True Then
        FormDevioAxDataSofbusPL.Show vbModal
    Else
        FormDevioAxDataLacbus.Show vbModal
    End If
    
    bCancel = sCommonWork.bCancel
    
    If bCancel = False Then
        'famille par defaut
        If sCommon.bNew = True Then
            'si l'utilisateur n'a pas modifie
            If sAdvanceWork.usEvt = EVT_ALWAYS Then
                sAdvanceWork.usEvt = sDataWork.usTypeDonnees
            End If
        End If
        
        'memo struct tempo dans struct Devio
        sData = sDataWork
        sCommon = sCommonWork
        sAdvance = sAdvanceWork
        
        'ecriture base
        IHMWriteData sCommon, sData, sAdvance, dbProject
    End If
    
End Sub

Public Sub DevioHistoryIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_HISTORY
Dim sAdvance As S_IHM_ADVANCE
Dim szReq As String
Dim rs As Recordset

    'lecture base
    IHMReadHistory sCommon, sData, sAdvance, dbProject, True
    
    'connection a la base
    sDBActiveX.bConnect = DBConnectActiveX(G_szPathEXEName & EXT_MDB)
    
    'Sofbus/Lacbus ?
    Call CheckSofBusArg(sCommon.szArgumentsIE, sCommon.szParametersEqpt)
    
    'verif si le bloc UI H existe
    If sDBActiveX.bConnect = True Then
        szReq = SELECTFROM & sSofbus.szTableBloc & WHERE & COL_BLOC_TYPE & " = " & DEVIO_DATA_HISTORICAL
        Set rs = sDBActiveX.dbActiveX.OpenRecordset(szReq)
        
        If rsCount(rs) = 1 Then
            'chargement de toutes des donnees de l'equipement
            If GetAllHistoryDataEquipment(dbProject, sData.usIDEq, sData.usIDHisto, sCommon.bNew, rs(COL_BLOC_ADDRESS)) = True Then
                'adresses non modifiables
                G_bAddressDataBlockHistoryModify = False
            Else
                GetAllDataEquipment dbProject, sData.usIDEq, sData.usIDHisto, sCommon.bNew
                
                G_bAddressDataBlockHistoryModify = True
            End If
            
            FormDevioDataHistory.Visible = False
        
            'memo struct commune Devio dans struct tempo
            sCommonWork = sCommon
            sHistoryWork = sData
            
            'si nouveau
            If sCommon.bNew = False Then
                'memo struct Devio dans structure tempo
                sAdvanceWork = sAdvance
            Else
                'parametres avances par defaut
                sAdvanceWork.bArchive = False
                sAdvanceWork.bDDE = False
                sAdvanceWork.bOpc = True
                sAdvanceWork.bSnmp = False
                sAdvanceWork.usDem = START_HOT
                sAdvanceWork.usDemValInit = 0
                sAdvanceWork.usEvt = sAdvance.usEvt
            End If
            
            'disponibilite SNMP
            sAdvanceWork.bSnmpEnable = EnableCheckSNMP(dbProject, sHistoryWork.usIDEq)
            
            FormDevioAxHistorySofbusPL.Show vbModal
            
            bCancel = sCommonWork.bCancel
            
            If bCancel = False Then
                'memo struct tempo dans struct Devio
                sData = sHistoryWork
                sCommon = sCommonWork
                sAdvance = sAdvanceWork
                 
                'ecriture base
                IHMWriteHistory sCommon, sData, sAdvance, dbProject
                
                'enregistrement des donnees de l'historique
                WriteDataHistory dbProject
            End If
            
            'quitte fenetre des donnees
            G_bEnd = True
            Unload FormDevioDataHistory
            G_bEnd = False
            
        Else
            bCancel = True
            MsgBox DllLoadResString(1171), vbExclamation, App.EXEName
        End If
    Else
        bCancel = True
    End If
    
End Sub

Public Sub DevioFileIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_FILE
Dim sAdvance As S_IHM_ADVANCE

    'pas d'enregistrement a faire
    sCommon.bCancel = True
    sCommon.bNew = False
    
    bCancel = True
    
    MsgBox DllLoadResString(11), vbExclamation, DllLoadResString(12)
    
End Sub

Public Sub DevioDateIhm(dbProject As Database, bCancel As Boolean)
Dim sCommon As S_IHM_COMMON
Dim sData As S_IHM_DATE
Dim sAdvance As S_IHM_ADVANCE
    
    'pas d'enregistrement a faire
    sCommon.bCancel = True
    sCommon.bNew = False
    
    bCancel = True
    
    MsgBox DllLoadResString(11), vbExclamation, DllLoadResString(12)
    
End Sub
