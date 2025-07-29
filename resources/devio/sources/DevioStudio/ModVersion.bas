Attribute VB_Name = "ModVersion"
Option Explicit

Public Const CURRENT_DB_VERSION = 8

Public Const STUDIO_VERSION_PACK = "120910"



Public Function CheckVersionTableDB() As Integer
Dim tdfPerso As TableDef
Dim fieldPerso As field
    
    'init
    CheckVersionTableDB = 0
    
    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_VERSION)
    On Error GoTo 0
    
    If rsCount(G_TabProjets(G_IndProjetSelect).RstProjet) = 1 Then
        CheckVersionTableDB = G_TabProjets(G_IndProjetSelect).RstProjet(COL_VERSION)
    End If
    
    GoTo Suite


TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_VERSION)
    
    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_VERSION, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
    'ajout d'un enregistrement
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_VERSION)
    
    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_VERSION) = CheckVersionTableDB
    G_TabProjets(G_IndProjetSelect).RstProjet.Update
    
    
Suite:

    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing


End Function

Public Function UpdateTableDB(iVersion As Integer, szFile As String)

    Select Case iVersion
        Case 0
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CARTES_OLD, TABLE_CARTES)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFCANAL_OLD, TABLE_INTERFCANAL)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL_OLD, TABLE_CANAL)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL_OLD, TABLE_PARAMCANAL)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFEQ_OLD, TABLE_INTERFEQ)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES_OLD, TABLE_TACHES)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKUF_OLD, TABLE_LNKUF)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKABAQUE_OLD, TABLE_LNKABAQUE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CONTEXTE_OLD, TABLE_CONTEXTE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKCONTEXTE_OLD, TABLE_LNKCONTEXTE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERV_OLD, TABLE_INTERV)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTDONNEES_OLD, TABLE_ROUTDONNEES)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INHIBE_OLD, TABLE_INHIBE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTFICHIERS_OLD, TABLE_ROUTFICHIERS)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTVARLOG_OLD, TABLE_ROUTVARLOG)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTVARPHY_OLD, TABLE_ROUTVARPHY)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO_OLD, TABLE_DICO)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LISTESCENARIO_OLD, TABLE_LISTESCENARIO)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EVTFAMILLE_OLD, TABLE_EVTFAMILLE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_APPLEXT_OLD, TDB_APPLEXT)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TRIGGER_OLD, TABLE_TRIGGER)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DOC_OLD, TABLE_DOC)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ABAQUE_OLD, TABLE_ABAQUE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_BLOC_OLD, TDB_IHM_BLOC)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_DATE_OLD, TDB_IHM_DATE)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_DATA_HISTORY_OLD, TDB_IHM_DATA_HISTORY)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_PC_OLD, TDB_IHM_PC)
            Call DbRenameTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_TYPELINKIC_OLD, TDB_TYPELINKIC)
            
         Case 1
            'si passe par la version 0, les tables dont le nom a change ne peuvent plus etre ouvertes
            G_TabProjets(G_IndProjetSelect).DbProjet.Close
            Set G_TabProjets(G_IndProjetSelect).DbProjet = OpenDatabase(szFile)
            
            Call MajVersion5_6_A_X_X
    
        Case 2
            Call CreateTableExploitServer
            Call CreateTableExploitOption
            Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_OPTIONSEXP_OLD)
            'Modif CF 12/02/07 Appel de CreateTableSnmp
            Call CreateTableSnmp
            
            If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_IDEQ_UF, dbLong, False, 0, 0) = True Then
                Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_IDEQ_UF, 0)
            End If
            
            If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_IDIC_PARAMCANAL, dbLong, False, 0, 0) = True Then
                'refaire tous les liens PC,IC, canaux !
                Call UpdateIDICPC
            End If
            
            Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_PC, COL_IHM_PC_IDIC, dbLong, False, 0, 0)
            
        Case 3
            'Call UpdateFieldServerArgWD
            'Call CreateTableConnection
            Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_GMT_TACHES, dbInteger, False, 0, TZ_GMT)
        
        Case 4
            'rien a faire ici, permet de savoir si on est à jour suite à l'ajout de la gestion de la version pack de la db
            'Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_VERSION, COL_VERSION_PACK, dbstring, False, 6, STUDIO_VERSION_PACK)
        
        Case 5
            Call CreateTableConnection
            Call UpdateTableConnectionCall
            Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CONNECTION_OLD)
            Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_EXP_OPTION, COL_EXP_PARAM, dbInteger, False, 0, 0)
            Call UpdateTableExploitOptionParam
            Call DbDeleteField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_EXP_OPTION, COL_EXP_PARAM_OLD)
        
        Case 6
            Call CreateTableMDB(TABLE_ROUTVARALARM)
            Call CreateTableMDB(TABLE_VARALARM)
            
        Case 7
            Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARALARM, COL_TYPEINF_VARALARM, dbInteger, False, 0, -1)
            Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARALARM, COL_TYPEINF_VARALARM, DEVIO_UNSIGNIFIANT_VBINT)
            Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARALARM, COL_TYPESUP_VARALARM, dbInteger, False, 0, -1)
            Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARALARM, COL_TYPESUP_VARALARM, DEVIO_UNSIGNIFIANT_VBINT)
            
        Case CURRENT_DB_VERSION
            'suppression eventuelle des tables qui servent a rien (presentes lors de la creation d'un nouveau projet)
            If DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_VERSION_DEVIO) = True Then
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_OBJETS)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PROJETS)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LOGICIEL)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INSTRUCTIONS)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_TYPECARD)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_TYPEDATA)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_EXP_DEVIO)
                Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_TYPELINKIC_DEVIO)
            End If
        
        Case Else
        
    End Select

End Function

Public Sub UpdateVersionTableDB(iVersion As Integer)

    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_VERSION)
    
    If rsCount(G_TabProjets(G_IndProjetSelect).RstProjet) = 1 Then
        G_TabProjets(G_IndProjetSelect).RstProjet.Edit
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_VERSION) = iVersion
        'inutile
        'G_TabProjets(G_IndProjetSelect).RstProjet(COL_VERSION_PACK) = szPack
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    End If
    
End Sub

Public Sub MajVersion5_6_A_X_X()
Dim tdfPerso As TableDef
Dim chRepScript  As String
Dim VntTempo As Variant
Dim ChNomProjet As String
Dim cpt As Integer
Dim Texte As String
Dim iIndex As Integer
    
    Call CreateTableScript
    Call CreateTableTache
    Call CreateTableTrigger
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CARTES, COL_SNMP_CARTES, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFCANAL, COL_SNMP_INTERFCANAL, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL, COL_SNMP_CANAL, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFEQ, COL_SNMP_INTERFEQ, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EQ, COL_SNMP_EQ, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_BLOCS, COL_SNMP_BLOCS, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DONNEES, COL_SNMP_DONNEES, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_HISTO, COL_SNMP_HISTO, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_FICHIERS, COL_SNMP_FICHIERS, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DATATION, COL_SNMP_DATATION, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARLOG, COL_SNMP_VARLOG, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCHRONO, COL_SNMP_VARCHRONO, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCOMPTEUR, COL_SNMP_VARCOMPTEUR, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARPHYSI, COL_SNMP_VARPHYSI, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_SCRIPT, COL_SNMP_SCRIPT, dbBoolean, False, 0, False)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_SNMP_TACHES, dbBoolean, False, 0, False)
    Call CreateTableUF
    Call CreateTableLnkUF
    Call CreateTableContexte
    Call CreateTableLnkContexte
    Call CreateTableInterpolation
    Call CreateTableAbaque
    Call CreateTableLnkAbaque
    Call CreateTableListeScenario
    Call CreateTableEvtFamille
    'Call CreateTableOptionExp
    'Call AjoutChpsParamCanal
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_RTSCONTROL_PARAMCANAL, dbByte, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_CTSFLOWCONTROL_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_DSRFLOWCONTROL_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_DTRFLOWCONTROL_PARAMCANAL, dbByte, False, 0, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_DSRSENSITIVITY_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_TXCONTINUEONXOFF_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_OUTXONXOFF_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_INXONXOFF_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_ERRORCHAR_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_NULL_PARAMCANAL, dbBoolean, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_XONLIMIT_PARAMCANAL, dbLong, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_XOFFLIMIT_PARAMCANAL, dbLong, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_XONCHAR_PARAMCANAL, dbByte, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_XOFFCHAR_PARAMCANAL, dbByte, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_VALERRORCHAR_PARAMCANAL, dbByte, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_EOFCHAR_PARAMCANAL, dbByte, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_EVTCHAR_PARAMCANAL, dbByte, False, 0)
    'Modif CF 12/02/07 Appel de CreateTableSnmp déplacé dans UpdateTableDB Case 2
    'Call CreateTableSnmp
    'Call AjoutChpsTache
    'Call AjoutChpsCanal
    'Call AjoutChpsCanal2
    For iIndex = 1 To DEVIO_MAX_INCOMING_CALL_DESTINATION
        Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL, COL_IDIE_CANAL & CStr(iIndex), dbLong, False, 0)
        If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL, COL_PARAMIE_CANAL & CStr(iIndex), dbText, True, MAX_CAR_PARAM) = False Then
            Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL, COL_PARAMIE_CANAL & CStr(iIndex), True)
        End If
    Next iIndex
    'Call AjoutChpsOptionExp
    Call CreateTableLnkHisto
    'Call AjoutChpsLnkHisto
    Call CreateTableCommonIHM
    Call CreateTableAdvanceIHM
    Call CreateTableEquipmentIHM
    Call CreateTableBlocIHM
    Call CreateTableDataIHM
    Call CreateTableDateIHM
    Call CreateTableFileIHM
    Call CreateTableHistoryIHM
    Call CreateTableDataHistoryIHM
    Call CreateTableChannelIHM
    Call CreateTablePChannelIHM
    Call CreateTableTypeLinkIC
    Call CreateTableApplicationsExtensions
    'Call AjoutChpsTache2
    Call CreateTableAcquisition
    
    'modif taille champ adresse pour blocs
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_BLOCS, COL_ADRESSE_BLOCS, True, MAX_CAR_ADRESSE)
    
    'ajout des champ equation sur donnees
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DONNEES, COL_EQ_INPUT_DONNEES, dbMemo, True, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DONNEES, COL_EQ_OUTPUT_DONNEES, dbMemo, True, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_DATA, COL_IHM_DATA_INPUT, dbMemo, True, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_DATA, COL_IHM_DATA_OUTPUT, dbMemo, True, 0)
    
    'ajout champ modele equipement
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EQ, COL_MODELE_EQ, dbText, True, 0)
    
    'ajout champ num equipement dans dico
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO, COL_NUMEQ_DICO, dbLong, False, 0, 0)
    
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO, COL_DESCRIPTION_DICO, dbText, True, MAX_CAR_DESCRIPTION)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO, COL_NUMBLOC_DICO, dbLong, False, 0, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO, COL_NUMTYPEINTERNE_DICO, dbLong, False, 0, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_DICO, COL_SNMP_DICO, dbBoolean, False, 0, False)
    
    'ajout champ ID equipement pour variables
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARLOG, COL_IDEQ_VARLOG, dbLong, False, 0, 0) = True Then
        Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARLOG, COL_IDEQ_VARLOG, 0)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARPHYSI, COL_IDEQ_VARPHYSI, dbLong, False, 0, 0) = True Then
        Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARPHYSI, COL_IDEQ_VARPHYSI, 0)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCOMPTEUR, COL_IDEQ_VARCOMPTEUR, dbLong, False, 0, 0) = True Then
        Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCOMPTEUR, COL_IDEQ_VARCOMPTEUR, 0)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCHRONO, COL_IDEQ_VARCHRONO, dbLong, False, 0, 0) = True Then
        Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_VARCHRONO, COL_IDEQ_VARCHRONO, 0)
    End If
    
    'modif du champ adresse connexion
    Call DbRenameField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EQ, COL_TELEPHONE_EQ_OLD, COL_CONNECTION1_EQ)
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EQ, COL_CONNECTION1_EQ, True, MAX_CAR_CONNECTION)
    Call DbRenameField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_EQUIPMENT, COL_IHM_EQUIPMENT_TELEPHONE_OLD, COL_CONNECTION1_EQ)
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_EQUIPMENT, COL_IHM_EQUIPMENT_CONNECTION & "1", True, MAX_CAR_CONNECTION)
    
    'ajout des autres champs adresse connexion
    For iIndex = 2 To DEVIO_MAX_INCOMING_CALL_DESTINATION
        Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_EQ, COL_CONNECTION_EQ & CStr(iIndex), dbText, True, MAX_CAR_CONNECTION)
        Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_EQUIPMENT, COL_IHM_EQUIPMENT_CONNECTION & CStr(iIndex), dbText, True, MAX_CAR_CONNECTION)
    Next iIndex
    
    'modif taille champ arguments
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFEQ, COL_ARG_INTERFEQ, True, MAX_CAR_ARG)
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERFCANAL, COL_ARG_INTERFCANAL, True, MAX_CAR_ARG)
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CANAL, COL_ARG_CANAL, True, MAX_CAR_ARG)
    Call DbChangeFieldSize(G_TabProjets(G_IndProjetSelect).DbProjet, TDB_IHM_CHANNEL, COL_IHM_CHANNEL_ARG, True, MAX_CAR_ARG)
    
    'suppression de ces tables qui sont desormais dans DevioStudio.mdb
    Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).RstProjet, TABLE_TYPECARTES)
    Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).RstProjet, TABLE_TYPEINTERFCANAL)
    Call DbDeleteTable(G_TabProjets(G_IndProjetSelect).RstProjet, TABLE_TYPEDONNEES)
    
End Sub

Private Sub CreateTableScript()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim rs As Recordset

    ''''''''''''''''''''''''''''''''''
    'Debut Table Script
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table SCRIPT pour savoir si elle existe
    On Error GoTo TableInexistante1
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SCRIPT)
    On Error GoTo 0
    GoTo Suite1

TableInexistante1:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_SCRIPT)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_SCRIPT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_SCRIPT, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_SCRIPT, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_SCRIPT, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_SCRIPT, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_SCRIPT, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_SCRIPT, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_SCRIPT, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_SCRIPT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_SCRIPT, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_SCRIPT, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_SCRIPT & "(" & COL_ID_SCRIPT & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_SCRIPT & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_SCRIPT & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
    'creation du rep script
    G_TabProjets(G_IndProjetSelect).CheminScript = _
                G_TabProjets(G_IndProjetSelect).Chemin _
                & CH_BACKSLASH & G_TabProjets(G_IndProjetSelect).NomProjet & REPSCRIPT
    CreateAFolder (G_TabProjets(G_IndProjetSelect).CheminScript)

Suite1:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_SCRIPT, COL_DESCRIPTION_SCRIPT, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_SCRIPT, COL_DESCRIPTION_SCRIPT, True)
    End If
    
End Sub

Private Sub CreateTableTache()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table Tache
    ''''''''''''''''''''''''''''''''''

    'on ouvre la table TACHE pour savoir si elle existe
    On Error GoTo TableInexistante2
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TACHES)
    On Error GoTo 0
    GoTo Suite2

TableInexistante2:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_TACHES)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_TACHES, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_FICHIER_TACHES, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARG_TACHES, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_CHEXE_TACHES, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPE_TACHES, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SYNCHRONE_TACHES, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_PERIODE_TACHES, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_TACHES, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_TACHES, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_TACHES, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_TACHES, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_TACHES, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_TACHES, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_TACHES, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_TACHES, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ANNEEDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ANNEEFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MOISDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MOISFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_JOURDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_JOURFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_HEUREDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_HEUREFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MINUTEDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MINUTEFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SECONDEDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SECONDEFIN_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_JOURSEMDEB_TACHES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_JOURSEMFIN_TACHES, dbLong)
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_TACHES & "(" & COL_ID_TACHES & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_TACHES & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_TACHES & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
Suite2:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing
    
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_ARG_TACHES, dbText, True, MAX_CAR_ARG)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_CHEXE_TACHES, dbText, True, MAX_CAR_PATH)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_IDENTITE_TACHES, dbLong, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_TYPEENTITE_TACHES, dbInteger, False, 0)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_IDENTITEEQ_TACHES, dbLong, False, 0)
    
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_DESCRIPTION_TACHES, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_DESCRIPTION_TACHES, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_FICHIER_TACHES, dbText, True, MAX_CAR_PATH) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_FICHIER_TACHES, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_ARG_TACHES, dbText, True, DEVIO_LEN_ARGUMENTS) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_ARG_TACHES, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_CHEXE_TACHES, dbText, True, MAX_CAR_PATH) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_TACHES, COL_CHEXE_TACHES, True)
    End If
    
End Sub

Private Sub CreateTableTrigger()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table TRIGGER pour savoir si elle existe
    On Error GoTo TableInexistante3
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TRIGGER)
    On Error GoTo 0
    GoTo Suite3

TableInexistante3:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_TRIGGER)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDSOURCE_TRIGGER, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPESOURCE_TRIGGER, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMOSOURCE_TRIGGER, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDDESTI_TRIGGER, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDESTI_TRIGGER, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMODESTI_TRIGGER, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite3:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableUF()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table uf
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table uf pour savoir si elle existe
    On Error GoTo TableInexistante4
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_UF)
    On Error GoTo 0
    GoTo Suite4

TableInexistante4:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_UF)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_UF, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_UF, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_UF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_UF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_UF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SNMP_UF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_UF, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_UF, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_UF, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_UF, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_UF, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_UF, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_UF & "(" & COL_ID_UF & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_UF & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_UF & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    ''''''''''''''''''''''''''''''''''
    'Fin Table uf
    ''''''''''''''''''''''''''''''''''

Suite4:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing
    
    'Modif CF 12/02/07 modif du champ ID
    Call DbRenameField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_ID_UF_OLD, COL_ID_UF)
        
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_IDEQ_UF, dbLong, False, 0) = True Then
        Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_IDEQ_UF, 0)
    End If
    
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_DESCRIPTION_UF, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_UF, COL_DESCRIPTION_UF, True)
    End If

End Sub

Private Sub CreateTableLnkUF()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table LNKUF pour savoir si elle existe
    On Error GoTo TableInexistante5
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKUF)
    On Error GoTo 0
    GoTo Suite5

TableInexistante5:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_LNKUF)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDSOURCE_LNKUF, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPESOURCE_LNKUF, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDDESTI_LNKUF, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDESTI_LNKUF, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMODESTI_LNKUF, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite5:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableContexte()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table contexte
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table uf pour savoir si elle existe
    On Error GoTo TableInexistante6
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONTEXTE)
    On Error GoTo 0
    GoTo Suite6

TableInexistante6:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_CONTEXTE)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_CONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_CONTEXTE, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_CONTEXTE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_CONTEXTE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_CONTEXTE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SNMP_CONTEXTE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_CONTEXTE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_CONTEXTE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_CONTEXTE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_CONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_CONTEXTE, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_CONTEXTE, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TPSAMONT_CONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TPSAVAL_CONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDTRIGGER_CONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPETRIGGER_CONTEXTE, dbInteger)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_CONTEXTE & "(" & COL_ID_CONTEXTE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_CONTEXTE & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_CONTEXTE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    ''''''''''''''''''''''''''''''''''
    'Fin Table CONTEXTE
    ''''''''''''''''''''''''''''''''''

Suite6:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CONTEXTE, COL_DESCRIPTION_CONTEXTE, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_CONTEXTE, COL_DESCRIPTION_CONTEXTE, True)
    End If

End Sub

Private Sub CreateTableLnkContexte()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table LNKUF pour savoir si elle existe
    On Error GoTo TableInexistante7
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKCONTEXTE)
    On Error GoTo 0
    GoTo Suite7

TableInexistante7:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_LNKCONTEXTE)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDSOURCE_LNKCONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPESOURCE_LNKCONTEXTE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDDESTI_LNKCONTEXTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDESTI_LNKCONTEXTE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMODESTI_LNKCONTEXTE, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite7:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableInterpolation()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table interpolation
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table uf pour savoir si elle existe
    On Error GoTo TableInexistante8
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERPOLATION)
    On Error GoTo 0
    GoTo Suite8

TableInexistante8:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_INTERPOLATION)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_INTERPOLATION, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_INTERPOLATION, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_INTERPOLATION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_INTERPOLATION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_INTERPOLATION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SNMP_INTERPOLATION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_INTERPOLATION, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_INTERPOLATION, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_INTERPOLATION, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_INTERPOLATION, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_INTERPOLATION, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_LIBELLEX_INTERPOLATION, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_LIBELLEY_INTERPOLATION, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_INTERPOLATION, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_INTERPOLATION & "(" & COL_ID_INTERPOLATION & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_INTERPOLATION & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_INTERPOLATION & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    ''''''''''''''''''''''''''''''''''
    'Fin Table interpolation
    ''''''''''''''''''''''''''''''''''

Suite8:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_DESCRIPTION_INTERPOLATION, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_DESCRIPTION_INTERPOLATION, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_LIBELLEX_INTERPOLATION, dbText, True, 0) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_LIBELLEX_INTERPOLATION, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_LIBELLEY_INTERPOLATION, dbText, True, 0) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_INTERPOLATION, COL_LIBELLEY_INTERPOLATION, True)
    End If

End Sub

Private Sub CreateTableAbaque()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table Abaque
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table uf pour savoir si elle existe
    On Error GoTo TableInexistante9
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ABAQUE)
    On Error GoTo 0
    GoTo Suite9

TableInexistante9:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_ABAQUE)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_ABAQUE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_ABAQUE, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_OPC_ABAQUE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DDE_ABAQUE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARCHIVE_ABAQUE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_SNMP_ABAQUE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_EVT_ABAQUE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEM_ABAQUE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DEMVALINIT_ABAQUE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INTERV_ABAQUE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DOC_ABAQUE, dbLong)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESCRIPTION_ABAQUE, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_ABAQUE & "(" & COL_ID_ABAQUE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_ABAQUE & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_ABAQUE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    ''''''''''''''''''''''''''''''''''
    'Fin Table ABAQUE
    ''''''''''''''''''''''''''''''''''

Suite9:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ABAQUE, COL_DESCRIPTION_ABAQUE, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ABAQUE, COL_DESCRIPTION_ABAQUE, True)
    End If

End Sub

Private Sub CreateTableLnkAbaque()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table LNKUF pour savoir si elle existe
    On Error GoTo TableInexistante10
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKABAQUE)
    On Error GoTo 0
    GoTo Suite10

TableInexistante10:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_LNKABAQUE)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDSOURCE_LNKABAQUE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPESOURCE_LNKABAQUE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDDESTI_LNKABAQUE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDESTI_LNKABAQUE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMODESTI_LNKABAQUE, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_COEFF_LNKABAQUE, dbDouble)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite10:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableListeScenario()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table liste scenario pour savoir si elle existe
    On Error GoTo TableInexistante11
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LISTESCENARIO)
    On Error GoTo 0
    GoTo Suite11

TableInexistante11:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_LISTESCENARIO)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMO_LISTESCENARIO, dbText)
   'tdfPerso.Fields.Append tdfPerso.CreateField(COL_DESC_LISTESCENARIO, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_DATEENREG_LISTESCENARIO, dbDate)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite11:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LISTESCENARIO, COL_DESC_LISTESCENARIO, dbText, True, MAX_CAR_DESCRIPTION) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LISTESCENARIO, COL_DESC_LISTESCENARIO, True)
    End If

End Sub

Private Sub CreateTableEvtFamille()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim i As Integer

    ''''''''''''''''''''''''''''''''''
    'Debut Table EvtFamille
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table EvtFamille pour savoir si elle existe
    On Error GoTo TableInexistante12
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EVTFAMILLE)
    On Error GoTo 0
    GoTo Suite12

TableInexistante12:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_EVTFAMILLE)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_EVTFAMILLE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_FLAG_EVTFAMILLE, dbBoolean)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_EVTFAMILLE & "(" & COL_ID_EVTFAMILLE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_EVTFAMILLE & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_EVTFAMILLE & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
    'creation des 255 familles
    'On enregistre le nouveau
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EVTFAMILLE)
    For i = 0 To 255
        G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_EVTFAMILLE) = i
        G_TabProjets(G_IndProjetSelect).RstProjet(COL_FLAG_EVTFAMILLE) = True
        'Maj dans la table
        G_TabProjets(G_IndProjetSelect).RstProjet.Update
    Next i
    ''''''''''''''''''''''''''''''''''
    'Fin Table evt famille
    ''''''''''''''''''''''''''''''''''

Suite12:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableOptionExp()

Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    ''''''''''''''''''''''''''''''''''
    'Debut Table OptionExp
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table EvtFamille pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_OPTIONSEXP)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ID_OPTIONSEXP, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_INIT_OPTIONSEXP, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ARG_OPTIONSEXP, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ADRBASESNMP_OPTIONSEXP, dbMemo)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_CPTSNMP_OPTIONSEXP, dbLong)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    Texte = "create index toto on " & TABLE_OPTIONSEXP & "(" & COL_ID_OPTIONSEXP & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)

    Texte = "alter table " & TABLE_OPTIONSEXP & " add constraint pk_colonne_b PRIMARY KEY (" & COL_ID_OPTIONSEXP & ")"
    G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
    
    'init des champs
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
    G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_OPTIONSEXP) = 1
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_INIT_OPTIONSEXP) = DEVIO_START_DEFAULT
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_OPTIONSEXP) = CHAINE_ESPACE
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRBASESNMP_OPTIONSEXP) = CHAINE_ESPACE
    G_TabProjets(G_IndProjetSelect).RstProjet(COL_CPTSNMP_OPTIONSEXP) = 0
    'Maj dans la table
    G_TabProjets(G_IndProjetSelect).RstProjet.Update
    ''''''''''''''''''''''''''''''''''
    'Fin Table OptionExp
    ''''''''''''''''''''''''''''''''''

Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing
    
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_OPTIONSEXP, COL_NOMSERVEUR_OPTIONSEXP, dbText, True, MAX_CAR_SERVER)

End Sub

Private Sub AjoutChpsParamCanal()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table param canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        On Error GoTo ChampsInexistant2
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_RTSCONTROL_PARAMCANAL)
        On Error GoTo 0
    End If
    GoTo Suite14

ChampsInexistant2:
    'Creation des champs avance param canal
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_PARAMCANAL)
    Set NouveauChamps = tdfPerso.CreateField(COL_RTSCONTROL_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_CTSFLOWCONTROL_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_DSRFLOWCONTROL_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_DTRFLOWCONTROL_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_DSRSENSITIVITY_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_TXCONTINUEONXOFF_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_OUTXONXOFF_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_INXONXOFF_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_ERRORCHAR_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_NULL_PARAMCANAL, dbBoolean)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_XONLIMIT_PARAMCANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_XOFFLIMIT_PARAMCANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_XONCHAR_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_XOFFCHAR_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_VALERRORCHAR_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_EOFCHAR_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_EVTCHAR_PARAMCANAL, dbByte)
    tdfPerso.Fields.Append NouveauChamps
    
Suite14:

End Sub

Private Sub CreateTableSnmp()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim i As Integer
Dim rstTmp As Recordset
Dim VntTempo  As Variant
Dim lNumType  As Long
Dim szAdrSnmp  As String
Dim lIDSnmp As Long
Dim tabId() As TableListe

    ''''''''''''''''''''''''''''''''''
    'Debut Table snmp
    ''''''''''''''''''''''''''''''''''
    'on ouvre la table snmp pour savoir si elle existe
    On Error GoTo TableInexistante15
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SNMP)
    On Error GoTo 0
    GoTo Suite15

TableInexistante15:
    On Error GoTo 0
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_SNMP)
    
    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_NUMTYPE_SNMP, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPE_SNMP, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_ADR_SNMP, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

    ''''''''''''''''''''''''''''''''''
    'Fin Table snmp
    ''''''''''''''''''''''''''''''''''
    '''''''''''''''''''''''''''''''''''''
    'creation d'une nouvelle adresse SNMP pour tous les eq existants
    '''''''''''''''''''''''''''''''''''''
    'recupere le nouveau id
    Texte = "SELECT * FROM " & TABLE_EQ
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        ReDim tabId(cpt)
        For i = 0 To cpt - 1
            VntTempo = rstTmp(COL_ID_EQ)
            If IsNull(VntTempo) Then
                tabId(i).lID = 0
            Else
                tabId(i).lID = CLng(VntTempo)
            End If
            rstTmp.MoveNext
        Next i
    End If
    
    'pour tous les eq
    For i = 0 To cpt - 1
        'recup l ID Snmp
        lIDSnmp = RecupIDSnmp()
        
        'affectation de l'adr snmp
        szAdrSnmp = CStr(lIDSnmp)
        Call MajTableSnmp(tabId(i).lID, DEVIO_EQUIPMENT, szAdrSnmp)
    Next i
    
    '''''''''''''''''''''''''''''''''''''
    'creation d'une nouvelle adresse SNMP pour tous les blocs existants
    '''''''''''''''''''''''''''''''''''''
    'recupere le nouveau id
    Texte = "SELECT * FROM " & TABLE_BLOCS
    Set rstTmp = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    cpt = rstTmp.RecordCount
    If (cpt > 0) Then
        rstTmp.MoveLast
        cpt = rstTmp.RecordCount
        rstTmp.MoveFirst
        ReDim tabId(cpt)
        For i = 0 To cpt - 1
            VntTempo = rstTmp(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                tabId(i).lID = 0
            Else
                tabId(i).lID = CLng(VntTempo)
            End If
            rstTmp.MoveNext
        Next i
    End If
    'pour tous les blocs
    For i = 0 To cpt - 1
        'recup l ID Snmp
        lIDSnmp = RecupIDSnmp()
        
        'affectation de l'adr snmp
        szAdrSnmp = CStr(lIDSnmp)
        Call MajTableSnmp(tabId(i).lID, DEVIO_BLOC, szAdrSnmp)
    Next i
    

Suite15:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub AjoutChpsTache()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table tache
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TACHES)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'on test si le chps argument existe
        On Error GoTo ChampsInexistant3
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARG_TACHES)
        On Error GoTo 0
    Else
        'Creation des champs arg et chemin d'exe dans la table tache
        G_TabProjets(G_IndProjetSelect).RstProjet.Close
        On Error GoTo Suite16
        Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_TACHES)
        Set NouveauChamps = tdfPerso.CreateField(COL_ARG_TACHES, dbText)
        tdfPerso.Fields.Append NouveauChamps
        Set NouveauChamps = tdfPerso.CreateField(COL_CHEXE_TACHES, dbText)
        tdfPerso.Fields.Append NouveauChamps
        On Error GoTo 0
    End If
    GoTo Suite16

ChampsInexistant3:
    'Creation des champs arg et chemin d'exe dans la table tache
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_TACHES)
    Set NouveauChamps = tdfPerso.CreateField(COL_ARG_TACHES, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_CHEXE_TACHES, dbText)
    tdfPerso.Fields.Append NouveauChamps
    
Suite16:

End Sub

Private Sub AjoutChpsCanal()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        On Error GoTo ChampsInexistant3
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDIE1_CANAL)
        On Error GoTo 0
    End If
    GoTo Suite14

ChampsInexistant3:
    'Creation des champs IE de 1 a 8
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_CANAL)
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE1_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE2_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE3_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE4_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE5_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE6_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE7_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDIE8_CANAL, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    
Suite14:

End Sub

Private Sub AjoutChpsCanal2()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        On Error GoTo ChampsInexistant5
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMIE1_CANAL)
        On Error GoTo 0
    End If
    GoTo Suite18

ChampsInexistant5:
    'Creation des champs IE de 1 a 8
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_CANAL)
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE1_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE2_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE3_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE4_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE5_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE6_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE7_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_PARAMIE8_CANAL, dbText)
    tdfPerso.Fields.Append NouveauChamps
    
Suite18:

End Sub

Private Sub AjoutChpsOptionExp()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table option
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_OPTIONSEXP)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        On Error GoTo ChampsInexistant4
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NOMSERVEUR_OPTIONSEXP)
        On Error GoTo 0
    End If
    GoTo Suite15

ChampsInexistant4:
    'Creation du champ COL_NOMSERVEUR_OPTIONSEXP
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_OPTIONSEXP)
    Set NouveauChamps = tdfPerso.CreateField(COL_NOMSERVEUR_OPTIONSEXP, dbText)
    tdfPerso.Fields.Append NouveauChamps
Suite15:

End Sub

Private Sub CreateTableLnkHisto()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String

    'on ouvre la table LNKUF pour savoir si elle existe
    On Error GoTo TableInexistante16
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKHISTO)
    On Error GoTo 0
    GoTo Suite17

TableInexistante16:

    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_LNKHISTO)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDHISTO_LNKHISTO, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IDDONNEE_LNKHISTO, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDONNEE_LNKHISTO, dbInteger)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_ADRBLOC_LNKHISTO, dbText)
    'tdfPerso.Fields.Append tdfPerso.CreateField(COL_ADRDONNEE_LNKHISTO, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMODONNEE_LNKHISTO, dbText)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_MNEMOHISTO_LNKHISTO, dbText)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso

Suite17:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_MNEMODONNEE_LNKHISTO, dbText, True, MAX_CAR_MNEMO)
    Call DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_MNEMOHISTO_LNKHISTO, dbText, True, MAX_CAR_MNEMO)

    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_ADRBLOC_LNKHISTO, dbText, True, DEVIO_LEN_ADDRESS) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_ADRBLOC_LNKHISTO, True)
    End If
    If DbAddField(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_ADRDONNEE_LNKHISTO, dbText, True, DEVIO_LEN_ADDRESS) = False Then
        Call DbChangeFieldAllowZeroLength(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_LNKHISTO, COL_ADRDONNEE_LNKHISTO, True)
    End If

End Sub

Private Sub AjoutChpsLnkHisto()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table canal
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_LNKHISTO)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        On Error GoTo ChampsInexistant
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMODONNEE_LNKHISTO)
        On Error GoTo 0
    Else
        G_TabProjets(G_IndProjetSelect).RstProjet.Close
        On Error GoTo Suite
        Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_LNKHISTO)
        Set NouveauChamps = tdfPerso.CreateField(COL_MNEMODONNEE_LNKHISTO, dbText)
        tdfPerso.Fields.Append NouveauChamps
        Set NouveauChamps = tdfPerso.CreateField(COL_MNEMOHISTO_LNKHISTO, dbText)
        tdfPerso.Fields.Append NouveauChamps
        On Error GoTo 0
    End If
    GoTo Suite

ChampsInexistant:
    'Creation des champs
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_LNKHISTO)
    Set NouveauChamps = tdfPerso.CreateField(COL_MNEMODONNEE_LNKHISTO, dbText)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_MNEMOHISTO_LNKHISTO, dbText)
    tdfPerso.Fields.Append NouveauChamps
    
Suite:

End Sub

Private Sub CreateTableCommonIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_COMMON)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_COMMON)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_COMMON_NEW, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_COMMON_CANCEL, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_COMMON_DOCUMENTATION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_COMMON_INTERVENTION, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_COMMON_START, dbBoolean)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_COMMON_ADDRESSEQPT, dbText, MAX_CAR_ADRESSE_EQ)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_COMMON_PARAMETERSEQPT, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_COMMON_ARGUMENTSIE, dbText, MAX_CAR_ARG)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableAdvanceIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_ADVANCE)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_ADVANCE)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_OPC, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_DDE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_ARCHIVE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_SNMP, dbBoolean)
    
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_EVT, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_DEM, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_DEMVALINIT, dbDouble)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_IDINTERV, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_ADVANCE_IDDOC, dbLong)
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableEquipmentIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim iIndex As Integer

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_EQUIPMENT)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_EQUIPMENT)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_IDINTERFEQUIPMENTS, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_TYPELINK, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_INACTIVITE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_TIMEOUTSESSION, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_TIMEOUT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_MAXTENTATIVES, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_CONNECTPHYSIQUE, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_MODEL, dbBoolean)
    For iIndex = 1 To MAX_EQ_CANAUX
        tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_IDCANAL & CStr(iIndex), dbLong)
        tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_EQUIPMENT_IDPARAMCANAL & CStr(iIndex), dbLong)
    Next iIndex
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_ADRESSE, dbText, MAX_CAR_ADRESSE_EQ)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_MODEL_NAME, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_PREFIXE, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    For iIndex = 1 To MAX_EQ_CANAUX
        Set fieldPerso = tdfPerso.CreateField(COL_IHM_EQUIPMENT_CONNECTION & CStr(iIndex), dbText, MAX_CAR_DESCRIPTION)
        fieldPerso.AllowZeroLength = True
        tdfPerso.Fields.Append fieldPerso
    Next iIndex
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableBlocIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_BLOC)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_BLOC)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_BLOC_IDBLOC, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_BLOC_PERIODE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_BLOC_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_BLOC_IOTYPE, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_BLOC_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_BLOC_ADRESSE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_BLOC_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_BLOC_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableDataIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_DATA)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_DATA)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_IDDONNEES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_PERIODE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_IOTYPE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_IDBLOC, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_DELTA, dbDouble)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_PRIORITE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_TYPEDONNEES, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATA_NBELT, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATA_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATA_ADRESSE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATA_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATA_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableDateIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_DATE)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_DATE)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_IDDATATION, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_PERIODE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_IOTYPE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_IDBLOC, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_DATE_PRIORITE, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSEJOUR, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSEMOIS, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSEANNEE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSEHEURE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSEMINUTE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSESECONDE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSENUMJOUR, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_ADRESSENUMSEMAINE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_DATE_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableFileIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_FILE)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_FILE)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_IDFICHIERS, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_PERIODE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_IOTYPE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_IDBLOC, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_FILE_PRIORITE, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_DIRSOURCE, dbText, 255)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_DIRDESTI, dbText, 255)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_ADRESSE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_FILE_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableHistoryIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_HISTORY)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_HISTORY)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_HISTORY_IDHISTO, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_HISTORY_PERIODE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_HISTORY_IDEQ, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_HISTORY_IOTYPE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_HISTORY_PRIORITE, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_NOM, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_DIRFICHIER, dbText, 255)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_HEUREFIXE, dbText, 255)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_ADRESSE, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_HISTORY_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso

    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableDataHistoryIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_DATA_HISTORY)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_DATA_HISTORY)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_IDDONNEE_LNKHISTO, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_TYPEDONNEE_LNKHISTO, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_ADRBLOC_LNKHISTO, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_ADRDONNEE_LNKHISTO, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_MNEMODONNEE_LNKHISTO, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso

    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableChannelIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim iIndex As Integer

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_CHANNEL)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_CHANNEL)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_ID, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_IDINTERFCANAL, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_IDCARTE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_IDPARAMCANAL, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_ECRAN, dbBoolean)
    
    For iIndex = 1 To MAX_INTERFEQ
        tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_CHANNEL_IDIE & CStr(iIndex), dbLong)
    Next iIndex
    
    For iIndex = 1 To MAX_INTERFEQ
        Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_PARAMIE & CStr(iIndex), dbText)
        fieldPerso.AllowZeroLength = True
        tdfPerso.Fields.Append fieldPerso
    Next iIndex
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_MNEMO, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_ADRESSE, dbText, MAX_CAR_ADRESSE_EQ)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_PARAMETER, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_CHANNEL_ARG, dbText, MAX_CAR_ARG)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing
    
End Sub

Private Sub CreateTablePChannelIHM()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_IHM_PC)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_IHM_PC)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_ID, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_VITESSE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_PARITE, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_STOPBIT, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_DATA, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_INACTIVITE, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_TIMEOUT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_RTSCONTROL, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_CTSFLOWCONTROL, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_DSRFLOWCONTROL, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_DTRFLOWCONTROL, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_DSRSENSITIVITY, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_TXCONTINUEONXOFF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_OUTXONXOFF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_INXONXOFF, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_ERRORCHAR, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_NULL, dbBoolean)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_XONLIMIT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_XOFFLIMIT, dbLong)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_XONCHAR, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_XOFFCHAR, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_VALERRORCHAR, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_EOFCHAR, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_IHM_PC_EVTCHAR, dbByte)
    
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_PC_MNEMO, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_PC_PARAM, dbText, MAX_CAR_PARAM)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_IHM_PC_DESCRIPTION, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing
    
End Sub

Private Sub CreateTableTypeLinkIC()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim rs As Recordset
Dim szReq As String
Dim rsReq As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    'Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPELINKIC)
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_TYPELINKIC)
    GoTo Suite

TableInexistante:
    'Set tdfPerso = G_DbDevioStudio.CreateTableDef(TDB_TYPELINKIC)
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_TYPELINKIC)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_ID, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_TYPELINKIC_NAME, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = False
    tdfPerso.Fields.Append fieldPerso
    
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_DESC, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_ORDER, dbInteger)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_PHONE, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_RAS, dbByte)
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPELINKIC_TCP, dbByte)

    'Ajoute la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
    'ajout des enregistrements de deviostudio.mdb
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_TYPELINKIC)
    
    szReq = SELECTFROM & TDB_TYPELINKIC_DEVIO & ORDERBY & COL_TYPELINKIC_ID
    Set rsReq = G_DbDevioStudio.OpenRecordset(szReq)
    iCount = rsCount(rsReq)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            rs.AddNew
            rs(COL_TYPELINKIC_ID) = rsReq(COL_TYPELINKIC_ID)
            rs(COL_TYPELINKIC_NAME) = rsReq(COL_TYPELINKIC_NAME)
            rs(COL_TYPELINKIC_ORDER) = rsReq(COL_TYPELINKIC_ORDER)
            rs(COL_TYPELINKIC_DESC) = rsReq(COL_TYPELINKIC_DESC)
            rs(COL_TYPELINKIC_PHONE) = rsReq(COL_TYPELINKIC_PHONE)
            rs(COL_TYPELINKIC_RAS) = rsReq(COL_TYPELINKIC_RAS)
            rs(COL_TYPELINKIC_TCP) = rsReq(COL_TYPELINKIC_TCP)
            rs.Update
    
            rsReq.MoveNext
        Next iIndex
    End If
    
    'ajoute les enregistrements
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_DIRECT_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_DIRECT_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_DIRECT_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_DIRECT_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_DIRECT_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_DIRECT_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_DIRECT_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_ETHERNET_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_ETHERNET_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_ETHERNET_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_ETHERNET_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_ETHERNET_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_ETHERNET_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_ETHERNET_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_ISDN_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_ISDN_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_ISDN_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_ISDN_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_ISDN_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_ISDN_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_ISDN_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_PSTN_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_PSTN_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_PSTN_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_PSTN_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_PSTN_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_PSTN_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_PSTN_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_LC_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_LC_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_LC_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_LC_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_LC_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_LC_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_LC_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_NO_INTERFACE_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_NO_INTERFACE_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_NO_INTERFACE_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_NO_INTERFACE_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_NO_INTERFACE_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_NO_INTERFACE_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_NO_INTERFACE_IP
    'rs.Update
    'rs.AddNew
    'rs(COL_TYPELINKIC_ID) = LINKIC_RAS_ID
    'rs(COL_TYPELINKIC_NAME) = LINKIC_RAS_NAME
    'rs(COL_TYPELINKIC_ORDER) = LINKIC_RAS_ORDER
    'rs(COL_TYPELINKIC_DESC) = LINKIC_RAS_DESC
    'rs(COL_TYPELINKIC_PHONE) = LINKIC_RAS_PHONE
    'rs(COL_TYPELINKIC_RAS) = LINKIC_RAS_RAS
    'rs(COL_TYPELINKIC_TCP) = LINKIC_RAS_IP
    'rs.Update
   
Suite:
    Set rs = Nothing

End Sub

Public Sub CreateTableTypeCard()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim rs As Recordset

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPECARD)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_DbDevioStudio.CreateTableDef(TDB_TYPECARD)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPECARD_ID, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_TYPECARD_NAME, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = False
    tdfPerso.Fields.Append fieldPerso
    
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPECARD_ORDER, dbInteger)

    'Ajoute la table dans la base de données
    G_DbDevioStudio.TableDefs.Append tdfPerso
    
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPECARD)
    
    'ajoute les enregistrements
    rs.AddNew
    rs(COL_TYPECARD_ID) = CARD_UC_ID
    rs(COL_TYPECARD_NAME) = CARD_UC_NAME
    rs(COL_TYPECARD_ORDER) = CARD_UC_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPECARD_ID) = CARD_RIC_ID
    rs(COL_TYPECARD_NAME) = CARD_RIC_NAME
    rs(COL_TYPECARD_ORDER) = CARD_RIC_ORDER
    rs.Update
    
Suite:
    Set rs = Nothing

End Sub

Public Sub CreateTableTypeData()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim rs As Recordset

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPEDATA)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_DbDevioStudio.CreateTableDef(TDB_TYPEDATA)

    'Creation des champs dans la table
    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDATA_ID, dbInteger)
    
    Set fieldPerso = tdfPerso.CreateField(COL_TYPEDATA_NAME, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = False
    tdfPerso.Fields.Append fieldPerso

    tdfPerso.Fields.Append tdfPerso.CreateField(COL_TYPEDATA_ORDER, dbInteger)

    'Ajoute la table dans la base de données
    G_DbDevioStudio.TableDefs.Append tdfPerso
    
    Set rs = G_DbDevioStudio.OpenRecordset(TDB_TYPEDATA)
    
    'ajoute les enregistrements
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_BOOL_ID
    rs(COL_TYPEDATA_NAME) = DATA_BOOL_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_BOOL_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_BYTE_ID
    rs(COL_TYPEDATA_NAME) = DATA_BYTE_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_BYTE_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_UCHAR_ID
    rs(COL_TYPEDATA_NAME) = DATA_UCHAR_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_UCHAR_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_CHAR_ID
    rs(COL_TYPEDATA_NAME) = DATA_CHAR_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_CHAR_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_USHORT_ID
    rs(COL_TYPEDATA_NAME) = DATA_USHORT_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_USHORT_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_SHORT_ID
    rs(COL_TYPEDATA_NAME) = DATA_SHORT_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_SHORT_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_UINT_ID
    rs(COL_TYPEDATA_NAME) = DATA_UINT_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_UINT_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_INT_ID
    rs(COL_TYPEDATA_NAME) = DATA_INT_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_INT_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_ULONG_ID
    rs(COL_TYPEDATA_NAME) = DATA_ULONG_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_ULONG_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_LONG_ID
    rs(COL_TYPEDATA_NAME) = DATA_LONG_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_LONG_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_FLOAT_ID
    rs(COL_TYPEDATA_NAME) = DATA_FLOAT_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_FLOAT_ORDER
    rs.Update
    rs.AddNew
    rs(COL_TYPEDATA_ID) = DATA_DOUBLE_ID
    rs(COL_TYPEDATA_NAME) = DATA_DOUBLE_NAME
    rs(COL_TYPEDATA_ORDER) = DATA_DOUBLE_ORDER
    rs.Update
    
Suite:
    Set rs = Nothing

End Sub

Private Sub CreateTableApplicationsExtensions()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_APPLEXT)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_APPLEXT)

    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_APPL_AUTO, dbLong)
    fieldPerso.Attributes = dbAutoIncrField
    tdfPerso.Fields.Append fieldPerso
    
    
    Set fieldPerso = tdfPerso.CreateField(COL_APPL_MNEMO, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = False
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_APPL_DESC, dbText, MAX_CAR_DESCRIPTION)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_APPL_ACTIVEX, dbText, ((LEN_CLASS_ACTIVEX - Len(CH_POINT) - Len(CLASS_NAME_AX_APPLEXT)) / 2) + LEN_EXT_ACTIVEX)
    fieldPerso.AllowZeroLength = False
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub AjoutChpsTache2()
Dim tdfPerso As TableDef
Dim cpt As Integer
Dim Texte As String
Dim VntTempo As Variant
Dim NouveauChamps As field

    'on ouvre la table tache
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_TACHES)
    cpt = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (cpt > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        'on test si le chps entite existe
        On Error GoTo ChampsInexistant
        VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDENTITE_TACHES)
        On Error GoTo 0
    Else
        'Creation des champs entites dans la table tache
        G_TabProjets(G_IndProjetSelect).RstProjet.Close
        On Error GoTo Suite
        Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_TACHES)
        Set NouveauChamps = tdfPerso.CreateField(COL_IDENTITE_TACHES, dbLong)
        tdfPerso.Fields.Append NouveauChamps
        Set NouveauChamps = tdfPerso.CreateField(COL_TYPEENTITE_TACHES, dbInteger)
        tdfPerso.Fields.Append NouveauChamps
        Set NouveauChamps = tdfPerso.CreateField(COL_IDENTITEEQ_TACHES, dbLong)
        tdfPerso.Fields.Append NouveauChamps
        On Error GoTo 0
    End If
    GoTo Suite

ChampsInexistant:
    'Creation des champs arg et chemin d'exe dans la table tache
    G_TabProjets(G_IndProjetSelect).RstProjet.Close
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs(TABLE_TACHES)
    Set NouveauChamps = tdfPerso.CreateField(COL_IDENTITE_TACHES, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_TYPEENTITE_TACHES, dbInteger)
    tdfPerso.Fields.Append NouveauChamps
    Set NouveauChamps = tdfPerso.CreateField(COL_IDENTITEEQ_TACHES, dbLong)
    tdfPerso.Fields.Append NouveauChamps
    
Suite:

End Sub

Private Sub CreateTableAcquisition()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ACQUISITION)
    On Error GoTo 0
    
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_ACQUISITION)

    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_ID_ACQUISITION, dbLong)
    fieldPerso.Attributes = dbAutoIncrField
    tdfPerso.Fields.Append fieldPerso
    
    Set fieldPerso = tdfPerso.CreateField(COL_IDSOURCE_ACQUISITION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_TYPESOURCE_ACQUISITION, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_MNEMOSOURCE_ACQUISITION, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    Set fieldPerso = tdfPerso.CreateField(COL_IDDESTI_ACQUISITION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_TYPEDESTI_ACQUISITION, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_MNEMODESTI_ACQUISITION, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Function UpdateExploitServer(szField As String, vDefault As Variant) As Variant
Dim szReq As String
Dim rs As Recordset

    'init
    UpdateExploitServer = vDefault
    
    szReq = "SELECT " & szField & " FROM " & TABLE_OPTIONSEXP_OLD
    
    On Error GoTo EndFunction
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    On Error GoTo 0
    
    If rsCount(rs) = 1 Then
        UpdateExploitServer = rs(szField)
    End If
    
EndFunction:


End Function

Private Sub CreateTableExploitServer()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim rs As Recordset

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_SERVER)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_EXP_SERVER)
    
    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_START, dbInteger)
    fieldPerso.DefaultValue = DEVIO_START_HOT
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_ARG, dbText, MAX_CAR_ARG)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_SERVER, dbText, MAX_CAR_SERVER)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_SNMP, dbText, MAX_CAR_ADRESSE)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_COUNT_SNMP, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_SERVICE, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_IE, dbText, MAX_CAR_PATH)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
    'ajout d'un enregistrement
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_SERVER)
    rs.AddNew
    rs(COL_EXP_START) = DEVIO_START_COLD
    rs(COL_EXP_ARG) = ""
    rs(COL_EXP_SERVER) = UpdateExploitServer(COL_NOMSERVEUR_OPTIONSEXP_OLD, "")
    rs(COL_EXP_SNMP) = UpdateExploitServer(COL_ADRBASESNMP_OPTIONSEXP_OLD, "")
    rs(COL_EXP_COUNT_SNMP) = UpdateExploitServer(COL_CPTSNMP_OPTIONSEXP_OLD, 0)
    rs(COL_EXP_SERVICE) = ARG_DEF_SERVICE
    rs(COL_EXP_IE) = ""
    
    'Maj dans la table
    rs.Update
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub CreateTableExploitOption()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim szReq As String
Dim rs As Recordset
Dim rsReq As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_OPTION)
    On Error GoTo 0
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TDB_EXP_OPTION)
    
    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_ID, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_KEY, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_LOGIC, dbBoolean)
    fieldPerso.DefaultValue = True
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_CHECK, dbBoolean)
    fieldPerso.DefaultValue = False
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_PARAM, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_EXP_VALUE, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
    'ajout des enregistrements de deviostudio.mdb
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_OPTION)
    
    szReq = SELECTFROM & TDB_EXP_DEVIO & ORDERBY & COL_EXP_ID
    Set rsReq = G_DbDevioStudio.OpenRecordset(szReq)
    iCount = rsCount(rsReq)
    
    If iCount = argid_max - 1 Then
        For iIndex = 1 To iCount
            rs.AddNew
            rs(COL_EXP_ID) = rsReq(COL_EXP_ID)
            rs(COL_EXP_KEY) = rsReq(COL_EXP_KEY)
            rs(COL_EXP_LOGIC) = rsReq(COL_EXP_LOGIC)
            rs(COL_EXP_CHECK) = rsReq(COL_EXP_CHECK)
            'rs(COL_EXP_PARAM_OLD) = rsReq(COL_EXP_PARAM_OLD)
            rs(COL_EXP_VALUE) = rsReq(COL_EXP_VALUE)
            rs.Update
            
            rsReq.MoveNext
        Next iIndex
    End If
    
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Function CheckDuplicationPC(lIDCanal As Long, lIdParam As Long) As Long
Dim szReq As String
Dim rs As Recordset
Dim rsPC As Recordset
Dim szParam As String
Dim lIdIC As Long

    'init
    CheckDuplicationPC = 0
    
    'recup du nom PC
    szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_ID_PARAMCANAL & " = " & lIdParam
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        szParam = rs(COL_MNEMO_PARAMCANAL)
    Else
        szParam = ""
    End If
    
    'recup de l'ID IC
    szReq = SELECTFROM & TABLE_CANAL & WHERE & COL_ID_CANAL & " = " & lIDCanal
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        lIdIC = rs(COL_IDINTERFCANAL_CANAL)
    Else
        lIdIC = 0
    End If
    
    'recherche du nouvel ID des PC
    If szParam <> "" And lIdIC <> 0 Then
        szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
                COL_IDIC_PARAMCANAL & " = " & lIdIC & ET & _
                COL_MNEMO_PARAMCANAL & " = " & CH_2COTES & szParam & CH_2COTES
        Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
        
        If rsCount(rs) = 0 Then
            'inexistant: duplication des PC avec un IDIC !
            szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
                    COL_IDIC_PARAMCANAL & " = 0" & ET & _
                    COL_MNEMO_PARAMCANAL & " = " & CH_2COTES & szParam & CH_2COTES
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
            
            If rsCount(rs) = 1 Then
                Set rsPC = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
                
                rsPC.AddNew
                
                'recup nouvel ID
                CheckDuplicationPC = rsPC(COL_ID_PARAMCANAL)
                
                rsPC(COL_IDIC_PARAMCANAL) = lIdIC
                rsPC(COL_MNEMO_PARAMCANAL) = rs(COL_MNEMO_PARAMCANAL)
                rsPC(COL_DESCRIPTION_PARAMCANAL) = rs(COL_DESCRIPTION_PARAMCANAL)
                rsPC(COL_PARAM_PARAMCANAL) = rs(COL_PARAM_PARAMCANAL)
                rsPC(COL_VITESSE_PARAMCANAL) = rs(COL_VITESSE_PARAMCANAL)
                rsPC(COL_PARITE_PARAMCANAL) = rs(COL_PARITE_PARAMCANAL)
                rsPC(COL_STOPBIT_PARAMCANAL) = rs(COL_STOPBIT_PARAMCANAL)
                rsPC(COL_DATA_PARAMCANAL) = rs(COL_DATA_PARAMCANAL)
                rsPC(COL_INACTIVITE_PARAMCANAL) = rs(COL_INACTIVITE_PARAMCANAL)
                rsPC(COL_TIMEOUT_PARAMCANAL) = rs(COL_TIMEOUT_PARAMCANAL)
                rsPC(COL_RTSCONTROL_PARAMCANAL) = rs(COL_RTSCONTROL_PARAMCANAL)
                rsPC(COL_CTSFLOWCONTROL_PARAMCANAL) = rs(COL_CTSFLOWCONTROL_PARAMCANAL)
                rsPC(COL_DSRFLOWCONTROL_PARAMCANAL) = rs(COL_DSRFLOWCONTROL_PARAMCANAL)
                rsPC(COL_DTRFLOWCONTROL_PARAMCANAL) = rs(COL_DTRFLOWCONTROL_PARAMCANAL)
                rsPC(COL_DSRSENSITIVITY_PARAMCANAL) = rs(COL_DSRSENSITIVITY_PARAMCANAL)
                rsPC(COL_TXCONTINUEONXOFF_PARAMCANAL) = rs(COL_TXCONTINUEONXOFF_PARAMCANAL)
                rsPC(COL_OUTXONXOFF_PARAMCANAL) = rs(COL_OUTXONXOFF_PARAMCANAL)
                rsPC(COL_INXONXOFF_PARAMCANAL) = rs(COL_INXONXOFF_PARAMCANAL)
                rsPC(COL_ERRORCHAR_PARAMCANAL) = rs(COL_ERRORCHAR_PARAMCANAL)
                rsPC(COL_NULL_PARAMCANAL) = rs(COL_NULL_PARAMCANAL)
                rsPC(COL_XONLIMIT_PARAMCANAL) = rs(COL_XONLIMIT_PARAMCANAL)
                rsPC(COL_XOFFLIMIT_PARAMCANAL) = rs(COL_XOFFLIMIT_PARAMCANAL)
                rsPC(COL_XONCHAR_PARAMCANAL) = rs(COL_XONCHAR_PARAMCANAL)
                rsPC(COL_XOFFCHAR_PARAMCANAL) = rs(COL_XOFFCHAR_PARAMCANAL)
                rsPC(COL_VALERRORCHAR_PARAMCANAL) = rs(COL_VALERRORCHAR_PARAMCANAL)
                rsPC(COL_EOFCHAR_PARAMCANAL) = rs(COL_EOFCHAR_PARAMCANAL)
                rsPC(COL_EVTCHAR_PARAMCANAL) = rs(COL_EVTCHAR_PARAMCANAL)
                rsPC(COL_INTERV_PARAMCANAL) = rs(COL_INTERV_PARAMCANAL)
                rsPC(COL_DOC_PARAMCANAL) = rs(COL_DOC_PARAMCANAL)
                rsPC.Update
            Else
            End If
        Else
            CheckDuplicationPC = rs(COL_ID_PARAMCANAL)
        End If
        
    Else
    End If

End Function

Private Sub UpdateIDICPC()
Dim szReq As String
Dim rs As Recordset
Dim rsPC As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim i As Integer
Dim lIdPC As Long
Dim iCount As Integer

    'positionne tout les PC a 0 pour l'instant sauf Param_null
    'Call DbUpdateFieldValue(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_PARAMCANAL, COL_IDIC_PARAMCANAL, 0)
    
    'param_null appartient à canal_null
    'szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & COL_ID_PARAMCANAL & " = " & ID_NULL_ENTITY
    'Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    'If rsCount(rs) > 0 Then
    '    rs.Edit
    '    rs(COL_IDIC_PARAMCANAL) = ID_NULL_ENTITY
    '    rs.Update
    'End If
    
    'positionne tout les PC a 0 pour l'instant sauf Param_null
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        For lIndex = 1 To lCount
            rs.Edit
            If rs(COL_ID_PARAMCANAL) = ID_NULL_ENTITY Then
                'param_null appartient à canal_null
                rs(COL_IDIC_PARAMCANAL) = ID_NULL_ENTITY
            Else
                rs(COL_IDIC_PARAMCANAL) = 0
            End If
            rs.Update
            
            rs.MoveNext
        Next lIndex
        
        'si PC presents en plus de Param_null
        If lCount > 1 Then
            'traitement dans la table equipement
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_EQ)
            lCount = rsCount(rs)
            
            If lCount > 0 Then
                For lIndex = 1 To lCount
                    For i = 1 To 8
                        'action sur canaux utilisant des parametres autre que Param_null
                        If rs(COL_IDCANAL_EQ & CStr(i)) <> 0 And rs(COL_IDPARAMCANAL_EQ & CStr(i)) <> 0 _
                        And rs(COL_IDPARAMCANAL_EQ & CStr(i)) <> ID_NULL_ENTITY Then
                            lIdPC = CheckDuplicationPC(rs(COL_IDCANAL_EQ & CStr(i)), rs(COL_IDPARAMCANAL_EQ & CStr(i)))
                            
                            'modification dans la table equipement
                            rs.Edit
                            If lIdPC <> 0 Then
                                rs(COL_IDPARAMCANAL_EQ & CStr(i)) = lIdPC
                            Else
                                'erreur: affectation a Param_null
                                rs(COL_IDPARAMCANAL_EQ & CStr(i)) = ID_NULL_ENTITY
                            End If
                            rs.Update
                            
                        End If
                    Next i
                
                    rs.MoveNext
                Next lIndex
            End If
            
            'traitement dans la table canal
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CANAL)
            lCount = rsCount(rs)
            
            If lCount > 0 Then
                For lIndex = 1 To lCount
                    'action sur canaux utilisant des parametres autre que Param_null
                    If rs(COL_IDPARAMCANAL_CANAL) <> 0 And rs(COL_IDPARAMCANAL_CANAL) <> ID_NULL_ENTITY Then
                        lIdPC = CheckDuplicationPC(rs(COL_ID_CANAL), rs(COL_IDPARAMCANAL_CANAL))
                        
                        'modification dans la table equipement
                        rs.Edit
                        If lIdPC <> 0 Then
                            rs(COL_IDPARAMCANAL_CANAL) = lIdPC
                        Else
                            'erreur: affectation a Param_null
                            rs(COL_IDPARAMCANAL_CANAL) = ID_NULL_ENTITY
                        End If
                        rs.Update
                    End If
                    
                    rs.MoveNext
                Next lIndex
            End If
            
            'supprime les PC sources
            szReq = DELETEFROM & TABLE_PARAMCANAL & WHERE & _
                    COL_IDIC_PARAMCANAL & " = " & 0 & ET & _
                    COL_ID_PARAMCANAL & " <> " & ID_NULL_ENTITY
            G_TabProjets(G_IndProjetSelect).DbProjet.Execute (szReq)
            
            'renommage des doublons
            Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_PARAMCANAL)
            lCount = rsCount(rs)
            
            If lCount > 0 Then
                For lIndex = 1 To lCount
                    szReq = SELECTFROM & TABLE_PARAMCANAL & WHERE & _
                            COL_ID_PARAMCANAL & " <> " & rs(COL_ID_PARAMCANAL) & ET & _
                            COL_MNEMO_PARAMCANAL & " = " & CH_2COTES & rs(COL_MNEMO_PARAMCANAL) & CH_2COTES
                    Set rsPC = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
                    
                    iCount = rsCount(rsPC)
                    If iCount > 0 Then
                        For i = 1 To iCount
                            'renommage des doublons
                            rsPC.Edit
                            rsPC(COL_MNEMO_PARAMCANAL) = rsPC(COL_MNEMO_PARAMCANAL) & CH_USCORE & rsPC(COL_IDIC_PARAMCANAL)
                            rsPC.Update
                            
                            rsPC.MoveNext
                        Next i
                        
                        'renomme aussi le 1er
                        rs.Edit
                        rs(COL_MNEMO_PARAMCANAL) = rs(COL_MNEMO_PARAMCANAL) & CH_USCORE & rs(COL_IDIC_PARAMCANAL)
                        rs.Update
                    End If
                    
                    rs.MoveNext
                Next lIndex
            End If
        End If
   End If
   
End Sub

Private Sub UpdateFieldServerArgWD()
Dim szReq As String
Dim rs As Recordset

    szReq = SELECTFROM & TDB_EXP_OPTION & WHERE & COL_EXP_ID & " = " & argid_wd
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    
    If rsCount(rs) = 1 Then
        If rs(COL_EXP_PARAM_OLD) = False Then
            rs.Edit
            rs(COL_EXP_PARAM_OLD) = True
            'on enleve le parametrage au cas ou
            rs(COL_EXP_CHECK) = False
            rs.Update
        End If
    End If
    
End Sub

Private Sub CreateTableConnection()
Dim tdfPerso As TableDef
Dim fieldPerso As field

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION)
    On Error GoTo 0
    
    GoTo Suite

TableInexistante:
    Set tdfPerso = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(TABLE_CONNECTION)

    'Creation des champs dans la table
    Set fieldPerso = tdfPerso.CreateField(COL_ID_CONNECTION, dbLong)
    fieldPerso.Attributes = dbAutoIncrField
    tdfPerso.Fields.Append fieldPerso
    
    Set fieldPerso = tdfPerso.CreateField(COL_TRY_CONNECTION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_INTERVAL_CONNECTION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    
    Set fieldPerso = tdfPerso.CreateField(COL_IDSOURCE_CONNECTION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_TYPESOURCE_CONNECTION, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_MNEMOSOURCE_CONNECTION, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    Set fieldPerso = tdfPerso.CreateField(COL_IDDESTI_CONNECTION, dbLong)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_TYPEDESTI_CONNECTION, dbInteger)
    fieldPerso.DefaultValue = 0
    tdfPerso.Fields.Append fieldPerso
    Set fieldPerso = tdfPerso.CreateField(COL_MNEMODESTI_CONNECTION, dbText, MAX_CAR_MNEMO)
    fieldPerso.AllowZeroLength = True
    tdfPerso.Fields.Append fieldPerso
    
    'Ajout la table dans la base de données
    G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append tdfPerso
    
Suite:
    Set G_TabProjets(G_IndProjetSelect).RstProjet = Nothing

End Sub

Private Sub UpdateTableConnectionCall()
Dim tdfPerso As TableDef
Dim fieldPerso As field
Dim rsOld As Recordset
Dim rsNew As Recordset
Dim iCount As Integer
Dim iIndex As Integer

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableInexistante
    Set rsOld = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION_OLD)
    On Error GoTo 0
    
    iCount = rsCount(rsOld)
    If iCount > 0 Then
        Set rsNew = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_CONNECTION)
        
        For iIndex = 1 To iCount
            rsNew.AddNew
            rsNew(COL_ID_CONNECTION) = rsOld(COL_ID_CONNECTION)
            rsNew(COL_IDSOURCE_CONNECTION) = rsOld(COL_IDSOURCE_CONNECTION)
            rsNew(COL_TYPESOURCE_CONNECTION) = rsOld(COL_TYPESOURCE_CONNECTION)
            rsNew(COL_MNEMOSOURCE_CONNECTION) = rsOld(COL_MNEMOSOURCE_CONNECTION)
            rsNew(COL_IDDESTI_CONNECTION) = rsOld(COL_IDDESTI_CONNECTION)
            rsNew(COL_TYPEDESTI_CONNECTION) = rsOld(COL_TYPEDESTI_CONNECTION)
            rsNew(COL_MNEMODESTI_CONNECTION) = rsOld(COL_MNEMODESTI_CONNECTION)
            rsNew(COL_TRY_CONNECTION) = rsOld(COL_TRY_CONNECTION)
            rsNew(COL_INTERVAL_CONNECTION) = rsOld(COL_INTERVAL_CONNECTION)
            rsNew.Update
            
            rsOld.MoveNext
        Next iIndex
    End If
    
TableInexistante:
    
End Sub

Private Sub UpdateTableExploitOptionParam()
Dim szReq As String
Dim rs As Recordset
Dim iCount As Integer
Dim iIndex As Integer
Dim iParam As Integer

    szReq = SELECTFROM & TDB_EXP_OPTION & ORDERBY & COL_EXP_ID
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = rsCount(rs)
    
    If iCount > 0 Then
        For iIndex = 1 To iCount
            Select Case rs(COL_EXP_ID)
                Case argid_wd
                    iParam = 2
                Case argid_dbsave
                    iParam = 1
                Case argid_all_periodic
                    iParam = 1
                Case argid_chrono
                    iParam = 1
                Case argid_portcmd
                    iParam = 1
                Case Else
                    iParam = 0
            End Select
            
            rs.Edit
            rs(COL_EXP_PARAM) = iParam
            rs.Update
            
            rs.MoveNext
        Next iIndex
    End If
    
End Sub

Private Sub CreateTableMdbROUTVARALARM(fieldDB As field, tableDB As TableDef)

    Set fieldDB = tableDB.CreateField(COL_ID_ROUTVARALARM, dbLong)
        fieldDB.Attributes = dbAutoIncrField
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_IDSOURCE_ROUTVARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_IDDESTI_ROUTVARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)

End Sub

Private Sub CreateTableMdbVARALARM(fieldDB As field, tableDB As TableDef)

    Set fieldDB = tableDB.CreateField(COL_ID_VARALARM, dbLong)
        fieldDB.Attributes = dbAutoIncrField
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_MNEMO_VARALARM, dbText, DEVIO_LEN_OBJECT_NAME)
        fieldDB.AllowZeroLength = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_EQUATION_VARALARM, dbMemo)
        fieldDB.AllowZeroLength = True
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DELTA_VARALARM, dbDouble)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_IOTYPE_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_OPC_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DDE_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_ARCHIVE_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DEM_VARALARM, dbByte)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DEMVALINIT_VARALARM, dbDouble)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DOC_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_INTERV_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_EVT_VARALARM, dbByte)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DESCRIPTION_VARALARM, dbText, DEVIO_LEN_OBJECT_DESCRIPTION)
        fieldDB.AllowZeroLength = True
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_SNMP_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_IDEQ_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_SOURCETYPE_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_SOURCEID_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_ONSTATE_VARALARM, dbInteger)
        fieldDB.DefaultValue = COMBO_NO_SELECTION
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_PULSEFRONT_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_PULSEBACK_VARALARM, dbBoolean)
        fieldDB.DefaultValue = False
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_ACK_VARALARM, dbInteger)
        fieldDB.DefaultValue = COMBO_NO_SELECTION
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_END_VARALARM, dbInteger)
        fieldDB.DefaultValue = COMBO_NO_SELECTION
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_SIGNINF_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_TYPEINF_VARALARM, dbInteger)
        fieldDB.DefaultValue = DEVIO_UNSIGNIFIANT_VBINT
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_VALUEINF_VARALARM, dbDouble)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_SIGNSUP_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_TYPESUP_VARALARM, dbInteger)
        fieldDB.DefaultValue = DEVIO_UNSIGNIFIANT_VBINT
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_VALUESUP_VARALARM, dbDouble)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_OPERATOR_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_MASKTYPE_VARALARM, dbInteger)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_MASKID_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DELAYON_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_DELAYOFF_VARALARM, dbLong)
        fieldDB.DefaultValue = 0
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_MESSAGEON_VARALARM, dbText, DEVIO_LEN_OBJECT_DESCRIPTION)
        fieldDB.AllowZeroLength = True
        Call tableDB.Fields.Append(fieldDB)
    Set fieldDB = tableDB.CreateField(COL_MESSAGEOFF_VARALARM, dbText, DEVIO_LEN_OBJECT_DESCRIPTION)
        fieldDB.AllowZeroLength = True
        Call tableDB.Fields.Append(fieldDB)

End Sub

Private Sub CreateTableMDB(szTable As String)
Dim tableDB As TableDef
Dim fieldDB As field
Dim rs As Recordset

    'on ouvre la table pour savoir si elle existe
    On Error GoTo TableKO
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szTable)
    On Error GoTo 0
    
    GoTo TableOK

TableKO:
    Set tableDB = G_TabProjets(G_IndProjetSelect).DbProjet.CreateTableDef(szTable)

    'Creation des champs dans la table
    Select Case szTable
    Case TABLE_ROUTVARALARM
        Call CreateTableMdbROUTVARALARM(fieldDB, tableDB)
    Case TABLE_VARALARM
        Call CreateTableMdbVARALARM(fieldDB, tableDB)
    Case Else
    End Select
    
    'Ajout de la table dans la base de données
    Call G_TabProjets(G_IndProjetSelect).DbProjet.TableDefs.Append(tableDB)
    
    'ajout des index et/ou cles
    Select Case szTable
    Case TABLE_ROUTVARALARM
        Call DBCreateIndex(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTVARALARM, COL_ID_ROUTVARALARM)
        Call DBCreatePrimaryKey(G_TabProjets(G_IndProjetSelect).DbProjet, TABLE_ROUTVARALARM, COL_ID_ROUTVARALARM)
        
    Case TABLE_VARALARM
        Call DBCreateIndex(G_TabProjets(G_IndProjetSelect).DbProjet, szTable, COL_ID_VARALARM)
        Call DBCreatePrimaryKey(G_TabProjets(G_IndProjetSelect).DbProjet, szTable, COL_ID_VARALARM)
        
    Case Else
    End Select

TableOK:
    Set rs = Nothing

End Sub

