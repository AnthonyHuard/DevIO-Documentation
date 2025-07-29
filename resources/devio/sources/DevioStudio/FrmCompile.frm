VERSION 5.00
Begin VB.Form FrmCompile 
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Compilation"
   ClientHeight    =   5265
   ClientLeft      =   45
   ClientTop       =   330
   ClientWidth     =   8400
   ControlBox      =   0   'False
   Icon            =   "FrmCompile.frx":0000
   KeyPreview      =   -1  'True
   LinkTopic       =   "Form1"
   LockControls    =   -1  'True
   MaxButton       =   0   'False
   MinButton       =   0   'False
   ScaleHeight     =   5265
   ScaleWidth      =   8400
   StartUpPosition =   1  'CenterOwner
   Tag             =   "5174"
   WhatsThisHelp   =   -1  'True
   Begin VB.CommandButton BtFermer 
      Caption         =   "Fermer"
      Height          =   375
      Left            =   3473
      TabIndex        =   1
      Tag             =   "5293"
      Top             =   4680
      Width           =   1455
   End
   Begin VB.Timer Timer1 
      Enabled         =   0   'False
      Interval        =   500
      Left            =   480
      Top             =   4560
   End
   Begin VB.ListBox ListMessage 
      Height          =   4155
      Left            =   248
      TabIndex        =   0
      Top             =   240
      Width           =   7905
   End
End
Attribute VB_Name = "FrmCompile"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim M_TabCarte() As TableType
Dim M_CptCarte As Long
Dim M_TabInterfCanal() As TableType
Dim M_CptInterfCanal As Long
Dim M_TabParamCanal() As TableType
Dim M_CptParamCanal As Long
Dim M_TabCanal() As TableType
Dim M_CptCanal As Long
Dim M_TabInterfEq() As TableType
Dim M_CptInterfEq As Long
Dim M_TabEq() As TableType
Dim M_CptEq As Long
Dim M_TabBloc() As TableTypeBloc
Dim M_CptBloc As Long
Dim M_TabSnmp() As TableSnmp
Dim M_CptSnmp As Long

Dim M_RepPseudo As String
Dim M_RepHisto As String
Dim M_RepContext As String
Dim M_RepBlocSingle As String
Dim M_RepIndex As String
Dim M_szAdrBaseSnmp As String


Dim VntTempo As Variant


Private Sub Form_KeyDown(KeyCode As Integer, Shift As Integer)
    'si c'est la touche ECHAP on ferme la fenetre
    If (KeyCode = vbKeyEscape) Then
        If (BtFermer.Enabled = True) Then
            Unload Me
        End If
    End If
End Sub


Private Sub BtFermer_Click()
    Unload Me
End Sub


Private Sub Form_Load()
Dim RepBD As String
    DllLoadResStrings Me
    BtFermer.Enabled = False
    DllLoadResStrings Me
    Me.Caption = Me.Caption & G_TabProjets(G_IndProjetSelect).szRepCompile
    ListMessage.AddItem (DllLoadResString(CLng(5182)))
    If (G_bNouveauProjet <> True) Then
        Timer1.Enabled = True
    End If
End Sub

Sub CreationBDTR()
Dim stDico As INFO_DICO
Dim rs As Recordset
Dim lIndexRoute As Long
Dim Texte As String
Dim usRetour As Integer
Dim chNomFic As String
Dim msg As String, titre As String
Dim style As Long
Dim reponse As Integer

    stDico.lNumType = DEVIO_UNSIGNIFIANT_L
    
    'si compile complete
    If (G_iCompileFull = Checked) Then
        'purger la table dico
        Texte = "DELETE * FROM " & TABLE_DICO
        G_TabProjets(G_IndProjetSelect).DbProjet.Execute (Texte)
        G_lHandleDico = FORCED_HANDLE_FIRST_FREE
        
        ListMessage.Clear
        
        'suppression des fichier sous rep bin
        If G_iCompileValue = Checked Then
            M_RepIndex = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_INDEX
            fsoCreateFolder (M_RepIndex)
            'conservation des fichiers contenant des valeurs + le fichier des equipements
            'qui sera la reference en matiere de presence en cas d'erreur de compil
            '(tous ces fichiers ne sont pas forcement presents sauf le fichier des equipements
            'car il faut des equipements pour avoir des valeurs)
            Texte = M_RepIndex & CH_BACKSLASH & "Equipment" & EXT_DVO
            If fsoFileExists(Texte) = False Then
                Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "Data*" & EXT_DVO
                Call fsoMoveFile(Texte, M_RepIndex)
                Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "Equipment" & EXT_DVO
                Call fsoMoveFile(Texte, M_RepIndex & CH_BACKSLASH)
            End If
        End If
        
        Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "*" & EXT_TXT
        DeleteAFile (Texte)
        Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "*" & EXT_XML
        DeleteAFile (Texte)
        Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "*" & EXT_TMP
        DeleteAFile (Texte)
        Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & "*" & EXT_DVO
        DeleteAFile (Texte)
        Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_BLOCSINGLE & CH_BACKSLASH & "*" & EXT_DVO
        DeleteAFile (Texte)
    End If
    
    'creation du rep des pseudos
    M_RepPseudo = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_PSEUDO
    CreateAFolder (M_RepPseudo)
    'creation du rep des hitos
    M_RepHisto = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_HISTO
    CreateAFolder (M_RepHisto)
    'creation rep Context
    M_RepContext = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_CONTEXT
    CreateAFolder (M_RepContext)
    'creation rep Bloc
    M_RepBlocSingle = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_BLOCSINGLE
    CreateAFolder (M_RepBlocSingle)
  
    'suppression des fichier pseudo sous rep bin
    Texte = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_PSEUDO & CH_BACKSLASH & "*" & EXT_ALL
    DeleteAFile (Texte)
    
    'Init
    usRetour = DevIODBVBTRInitConfiguration(G_TabProjets(G_IndProjetSelect).szRepCompile)
    If (usRetour <> DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5001)) & _
            CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5177)))
    End If
    
    'on recup l'adresse de base snmp
    M_szAdrBaseSnmp = ""
    Set rs = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_SERVER)
    
    If rsCount(rs) = 1 Then
        M_szAdrBaseSnmp = rs(COL_EXP_SNMP)
    End If
    
    If M_szAdrBaseSnmp = "" Or M_szAdrBaseSnmp = CHAINE_ESPACE Then
        M_szAdrBaseSnmp = ADR_BASE_SNMP
    End If

    'Creations des fichiers bin
    
    'si compilation max
    If G_iCompileFull = Checked Then
        If usRetour = DEVIO_RETOUR_OK Then
            usRetour = CreationServerStartArgFile
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinInterfCanal(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinParamCanal(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinCarte(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinInterfEq(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinCanal(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinEq(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = CreationBlocSingleTR
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinDonnees(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinVarLog(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinVarPhy(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinVarCpt(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinVarChrono(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = CreationScript
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinContexte(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinUF(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinFichier(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinHisto(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinDatation(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinTache(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = MajBDBinVarAlarm(stDico)
        End If
        If (usRetour = DEVIO_RETOUR_OK) Then
            usRetour = CreationDicoTR
        End If
        'recup des index et valeurs
        If (usRetour = DEVIO_RETOUR_OK) Then
            If G_iCompileValue = Checked Then
                Call CreationStartMessageList(5708)
                usRetour = DevioDBVBRecoveryIndexes()
                FrmCompile.ListMessage.AddItem ("=======================================")
                Call fsoDeleteFolder(M_RepIndex)
            End If
        Else
            'les fichiers contenants les valeurs sont conserves
        End If
    Else
        If G_iCompileDico = Checked Then
            Call CreationDicoTXT(G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & FILE_DICTIONNARY_TXT)
        End If
    End If
    
    'compilation min
    If G_iCompileFull = Unchecked Then
        If usRetour = DEVIO_RETOUR_OK Then
            usRetour = DevioDBVBDeleteFilesPartial
        End If
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationLnkHistoTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        lIndexRoute = 0
        usRetour = CreationRoutDonneesTR(lIndexRoute)
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationRoutFichiersTR(lIndexRoute)
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationRoutVarLogTR(lIndexRoute)
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationRoutVarAlarmTR(lIndexRoute)
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationRoutVarPhyTR(lIndexRoute)
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationInhibeTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationConnectionTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationAcquisitionTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationLnkContexteTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationLnkUFTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationLnkTaskTR
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        'usRetour = CreationInterpolation
    End If
    If (usRetour = DEVIO_RETOUR_OK) Then
        'usRetour = CreationAbaque
    End If
    
    'compilation min
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationSnmpTR
    End If
    
    'compilation min
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = DevIODBVBTRCreateTabMemDonnees()
        If (usRetour = DEVIO_RETOUR_OK) Then
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoVarLog
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoVarAlarm
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoVarPhy
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoVarCompteur
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoVarChrono
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                'usRetour = CreationPseudoScript
            End If
            If (usRetour = DEVIO_RETOUR_OK) Then
                usRetour = CreationPseudoDonnee
            End If
            
            Call DevIODBVBTRDeleteTabMemDonnees
        Else
            usRetour = DEVIO_RETOUR_ERRMEM
            ListMessage.AddItem (DllLoadResString(CLng(5194)))
        End If
    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        usRetour = CreationApplExt
    End If
    
    'si pas d'erreur on signal que la bd est correctement générée
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5178)))
        
        'on enregistre dans le fichier pro
        On Error GoTo ErreurOuvFic
        chNomFic = G_TabProjets(G_IndProjetSelect).CheminComplet + EXT_PRO
        Open (chNomFic) For Output Shared As #1
        On Error GoTo 0
        Print #1, CStr(G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin)
        Close #1
        'on enregistre dans le fichier version BD bin sous rep bin
        On Error GoTo ErreurOuvFic
        chNomFic = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & FIC_VERSION_BD_BIN
        Open (chNomFic) For Output Shared As #1
        On Error GoTo 0
        Print #1, CStr(G_TabProjets(G_IndProjetSelect).lLigneVersionBDBin)
        Close #1
        'permet d'incrementer la version a nouveau
        G_TabProjets(G_IndProjetSelect).bModif = False
        
        'initialisation fichier version d'horodatage de la DB pour demarrage avec redondance
        If (G_iCompileFull = Checked) Then
            On Error GoTo ErreurOuvFic
            chNomFic = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & FIC_VERSION_DB_TIME
            Open (chNomFic) For Output Shared As #1
            On Error GoTo 0
            Print #1, CStr(0)
            Close #1
        End If
    Else
        ListMessage.AddItem (DllLoadResString(CLng(5179)))
        
    End If
    
    GoTo fin
    
ErreurOuvFic:
'Emettre un message d'erreur impossible d'ouvrir le fichier
msg = DllLoadResString(CLng(5150)) & chNomFic
titre = DllLoadResString(CLng(5001))
style = vbOKOnly + vbCritical
reponse = MsgBox(msg, style, titre)
    
fin:
    
End Sub

Public Function CreationServerStartArgFile()
Dim rs As Recordset
Dim szServer As String
Dim iInit As Integer
Dim szArgService As String
Dim szArgOption As String
Dim szArgMore As String

    'init
    szServer = ""
    iInit = DEVIO_START_COLD
    szArgService = ""
    szArgOption = ""
    szArgMore = ""
    
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TDB_EXP_SERVER)
    
    If rsCount(rs) = 1 Then
        szServer = rs(COL_EXP_SERVER)
        iInit = rs(COL_EXP_START)
        szArgMore = rs(COL_EXP_ARG)
        
        If rs(COL_EXP_SERVICE) <> 0 Then
            szArgService = rs(COL_EXP_SERVICE)
            
            If rs(COL_EXP_IE) <> "" Then
                szArgService = ARG_SERVICE_IE & szArgService & CH_SPACE & rs(COL_EXP_IE)
            Else
                szArgService = ARG_SERVICE_ALL & szArgService
            End If
        End If
    End If
    
    szArgOption = ReadExpArgOption
    
    Call FrmExploit.WriteFileExploit(szServer, iInit, szArgService, szArgOption, szArgMore)
    
End Function

Public Function CreationBlocSingleTR()
Dim szReq As String
Dim usRetour As Integer
Dim TabBloc As DEVIODBBLOC
Dim TabDico() As TableDico
Dim IDCanal    As Long
Dim rstTmp As Recordset
Dim rstTmp2 As Recordset
Dim CptDonnees As Long
Dim Mnemo As String
Dim TabHandle() As Long
Dim i As Long
Dim szAdrSnmp As String
Dim Cptbloc As Long
Dim usIdType As Long
Dim stDico As INFO_DICO
Dim iIndex As Integer
Dim IDBlocEq As Long
Dim NomEq As String
Dim Texte As String
Dim cpt As Long

    usRetour = 0
    
    ListMessage.AddItem ("=======================================")
    
    ' creation du dico pour les entites suceptibles d'appartenir a un bloc
    ListMessage.AddItem ("Debut creation dico donnees")
    
    For iIndex = DEVIO_DATA_BOOL To DEVIO_DATA_STRING
        Call CreationDicoEntityTR(iIndex)
    Next iIndex
    Call CreationDicoEntityTR(DEVIO_DATA_DAY_TIME)
    Call CreationDicoEntityTR(DEVIO_DATA_FILE)
    
    ListMessage.AddItem ("Fin creation dico donnees")
    
    'ouverture de la table
    'ouvrir la table des bloc
    szReq = SELECTFROM & TABLE_BLOCS & ORDERBY & COL_ID_BLOCS
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (Cptbloc > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        Cptbloc = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(Cptbloc)
        ReDim Preserve G_TabSnmp(G_CptSnmp + Cptbloc)
        For i = 0 To Cptbloc - 1
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_BLOCS)
            If IsNull(VntTempo) Then
                usIdType = 0
            Else
                usIdType = CLng(VntTempo)
                
            End If
            
            TabDico(i).lNumTypeInterne = usIdType
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_BLOCS)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabBloc.pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabBloc.pszNom = CStr(VntTempo)
            End If
            
            'adresse
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADRESSE_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.pszAdresse = CHAINE_VIDE
            Else
                TabBloc.pszAdresse = CStr(VntTempo)
            End If
            
            'parametre
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PARAMETER_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.pszParam = CHAINE_VIDE
            Else
                TabBloc.pszParam = CStr(VntTempo)
            End If
            
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.pszDescription = CHAINE_VIDE
            Else
                TabBloc.pszDescription = CStr(VntTempo)
            End If
            TabDico(i).szDescription = TabBloc.pszDescription
            
            'type IO
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.usIOType = 0
            Else
                TabBloc.usIOType = CInt(VntTempo)
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.bOpc = 0
            Else
                TabBloc.bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.bDDE = 0
            Else
                TabBloc.bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.bArchive = 0
            Else
                TabBloc.bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.bSnmp = 0
            Else
                TabBloc.bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.usEvt = 0
            Else
                TabBloc.usEvt = CInt(VntTempo)
            End If
            
            'Periode
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_PERIODE_BLOCS)
            If IsNull(VntTempo) Then
                TabBloc.lPeriode = 0
            Else
                TabBloc.lPeriode = CLng(VntTempo)
            End If
            
            
            'Debut ===================================
            'Num eq (Dico)
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_BLOCS)
            If IsNull(VntTempo) Then
                IDBlocEq = 0
            Else
                IDBlocEq = CLng(VntTempo)
            End If
            
            If (IDBlocEq > 0) Then
                'recupere le nom de l'eq
                NomEq = RenseigneNomEq(IDBlocEq)
                
                'rechercher dans la table DICO L'indice de l'eq select.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & NomEq & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_EQUIPMENT
                Set rstTmp = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp.RecordCount
                If (cpt > 0) Then
                    rstTmp.MoveLast
                    VntTempo = rstTmp(COL_NUMTYPE_DICO)
                    If IsNull(VntTempo) Then
                        TabBloc.lNumEq = DEVIO_UNSIGNIFIANT_L
                    Else
                        TabBloc.lNumEq = CLng(VntTempo)
                    End If
                End If
            Else
                TabBloc.lNumEq = DEVIO_UNSIGNIFIANT_L
            End If
            
            
            'handle
'            TabBloc.lHandle = TabHandle(i)
'            TabDico(i).lHandle = TabHandle(i)
            TabBloc.lHandle = G_lHandleDico
            TabDico(i).lHandle = G_lHandleDico
            TabDico(i).lNumType = i
            TabDico(i).usType = DEVIO_BLOC
            TabDico(i).IDEq = IDBlocEq
            TabDico(i).bSnmp = TabBloc.bSnmp

            TabBloc.lNumBloc = i
            
            stDico.lHandle = TabDico(i).lHandle
            stDico.szMnemo = TabDico(i).szNom
            stDico.lNumType = TabDico(i).lNumType
            stDico.usType = TabDico(i).usType
            stDico.lNumEq = TabDico(i).IDEq
            stDico.lNumBloc = TabDico(i).lNumTypeInterne
            stDico.lNumTypeInterne = TabDico(i).lNumTypeInterne
            stDico.szDescription = TabDico(i).szDescription
            stDico.bSnmp = TabDico(i).bSnmp
            
            usRetour = MajBDBinBlocElement(TabBloc, stDico, False)
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'affectation de l'adr snmp a chaine_vide
                szAdrSnmp = CHAINE_VIDE
                Call MajTabSnmp(IDBlocEq, 0, usIdType, DEVIO_BLOC, TabBloc.bSnmp, _
                            szAdrSnmp, TabBloc.pszNom, TabBloc.pszDescription)
            
                ListMessage.AddItem (DllLoadResString(CLng(5084)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & TabDico(i).szNom)
                ' incremente le handle
                G_lHandleDico = G_lHandleDico + 1
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5084)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & TabDico(i).szNom & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case DEVIO_RETOUR_ERRELTBLOC
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5084)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & TabDico(i).szNom & CH_GUILEMET & CHAINE_ESPACE & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & DllLoadResString(CLng(5469)))

                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5084)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & TabDico(i).szNom)
                End Select
                Exit For
            End If
            
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            
        Next i
    End If
    
    'si pas d'erreur
    If (usRetour = DEVIO_RETOUR_OK) Then
        'renseigner la table dico
        For i = 0 To Cptbloc - 1
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DICO) = TabDico(i).szDescription
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO) = TabDico(i).usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMEQ_DICO) = TabDico(i).IDEq
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMBLOC_DICO) = TabDico(i).lNumTypeInterne
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPEINTERNE_DICO) = TabDico(i).lNumTypeInterne
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_DICO) = TabDico(i).bSnmp
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        Next i
        'message
        ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                            DllLoadResString(CLng(5084)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                            & (Cptbloc))
        ListMessage.AddItem ("=======================================")
    End If
    
CreationBlocSingleTR = usRetour
End Function

Public Function CreationScript()
Dim usRetour As Integer
Dim TabVar As DEVIODBSCRIPT
Dim TabDico() As TableDico
Dim szAdrSnmp As String
Dim lIDVar As Long
Dim CptVar As Long
Dim i As Long
Dim Demarrage As Integer

    usRetour = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_SCRIPT)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim Preserve G_TabSnmp(G_CptSnmp + CptVar)
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'id
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_SCRIPT)
            If IsNull(VntTempo) Then
                lIDVar = 0
            Else
                lIDVar = CLng(VntTempo)
            End If
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.pszNom = CHAINE_VIDE
                TabDico(i).szNom = CHAINE_VIDE
            Else
                TabVar.pszNom = CStr(VntTempo)
                TabDico(i).szNom = CStr(VntTempo)
            End If
           
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.pszDescription = CHAINE_VIDE
            Else
                TabVar.pszDescription = CStr(VntTempo)
            End If
            
            'val def
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEMVALINIT_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.dValDem = 0
            Else
                TabVar.dValDem = CDbl(VntTempo)
            End If
            
            'demarrage
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DEM_SCRIPT)
            If IsNull(VntTempo) Then
                Demarrage = 0
            Else
                Demarrage = CInt(VntTempo)
            End If
            'suivant le type de dem
            Select Case Demarrage
            Case 1 To 2
                TabVar.shDemFroid = Demarrage
            Case Else
                TabVar.shDemFroid = 0
            End Select
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.bOpc = 0
            Else
                TabVar.bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.bDDE = 0
            Else
                TabVar.bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.bArchive = 0
            Else
                TabVar.bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.bSnmp = 0
            Else
                TabVar.bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_SCRIPT)
            If IsNull(VntTempo) Then
                TabVar.usEvt = 0
            Else
                TabVar.usEvt = CInt(VntTempo)
            End If
            
            'handle
            TabVar.lHandle = G_lHandleDico
            
            TabDico(i).lHandle = G_lHandleDico
            TabDico(i).usType = DEVIO_SCRIPT
            TabDico(i).lNumType = i
            
            'creation du fichier
            usRetour = DevIODBVBCreateScript(TabVar)
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'affectation de l'adr snmp a chaine_vide
                szAdrSnmp = CHAINE_VIDE
                            
                Call MajTabSnmp(0, 0, lIDVar, DEVIO_SCRIPT, TabVar.bSnmp, _
                        szAdrSnmp, TabVar.pszNom, TabVar.pszDescription)
            
                ListMessage.AddItem (DllLoadResString(CLng(5254)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & TabVar.pszNom)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5254)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & TabVar.pszNom & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5254)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & TabVar.pszNom)
                End Select
                Exit For
            
            End If
            
            ' incremente le handle
            G_lHandleDico = G_lHandleDico + 1
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            
        Next i
    End If
    
    'si pas d'erreur
    If (usRetour = DEVIO_RETOUR_OK) Then
        'renseigner la table dico
        For i = 0 To CptVar - 1
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO) = TabDico(i).usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMEQ_DICO) = 0
            'Maj dans la table dico
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        Next i
        
        'message
        ListMessage.AddItem (DllLoadResString(CLng(5176)) & _
                            DllLoadResString(CLng(5254)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                            & (CptVar))
        ListMessage.AddItem ("=======================================")
    End If
CreationScript = usRetour
End Function

Public Function CreationRoutDonneesTR(lIndexRoute As Long)
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim Y As Long
Dim Texte As String
Dim CptRout As Long
Dim i As Long
Dim cptSource As Long
Dim Mnemo As String
Dim TypeDonnees As Integer
Dim lIDEq As Long
Dim NbElts As Integer
Dim rstTmp As Recordset
Dim cpt As Long
Dim NumDonnees As Long
Dim cptDesti As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = SELECTFROM & TABLE_ROUTDONNEES & WHERE & _
            COL_IDSOURCE_ROUTDONNEES & " > 0" & ORDERBY & COL_ID_ROUTDONNEES
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptRout > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabRout2(CptRout)
        For i = 0 To CptRout - 1
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTDONNEES)
            If IsNull(VntTempo) Then
                TabRout2(i).lSource = 0
            Else
                TabRout2(i).lSource = CLng(VntTempo)
            End If
            'Desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTDONNEES)
            If IsNull(VntTempo) Then
                TabRout2(i).lDesti = 0
            Else
                TabRout2(i).lDesti = CLng(VntTempo)
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    'renseigner le fichier
    For i = 0 To CptRout - 1
        'recuperer le mnemo et le type de l'id source dans la table donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & " = " & TabRout2(i).lSource
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'Nb Elts pour connaitre si type tableau
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            If (NbElts > 1) Then
                TypeDonnees = DEVIO_DATA_ARRAY
            End If
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lSource = NumDonnees
            TabRout.usTypeSource = TypeDonnees
            
        End If
        'recuperer le mnemo et le type de l'id desti dans la table donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & " = " & TabRout2(i).lDesti
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptDesti > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            
            'num eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'Nb Elts pour connaitre si type tableau
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            If (NbElts > 1) Then
                TypeDonnees = DEVIO_DATA_ARRAY
            End If
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lDesti = NumDonnees
            TabRout.usTypeDesti = TypeDonnees
            
        End If
        
        'securite
        If (cptDesti > 0 And cptSource > 0) Then
            'creation du fichier
            usRetour = DevIODBVBTRCreateRoutage(lIndexRoute, TabRout)
            Y = Y + 1
            lIndexRoute = lIndexRoute + 1
        End If

        DoEvents
    Next i
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5184)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationRoutDonneesTR = usRetour
End Function
Public Function CreationRoutFichiersTR(lIndexRoute As Long)
Dim usRetour As Integer
Dim TabRout  As DEVIODBLINK
Dim TabRout2() As TableRout
Dim Y As Long
Dim Texte As String
Dim CptRout As Long
Dim i As Long
Dim cptSource As Long
Dim Mnemo As String
Dim TypeFichier As Integer
Dim lIDEq As Long
Dim NbElts As Integer
Dim rstTmp As Recordset
Dim cpt As Long
Dim NumFichier As Long
Dim cptDesti As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage fichiers
    Texte = SELECTFROM & TABLE_ROUTFICHIERS & WHERE & _
            COL_IDSOURCE_ROUTFICHIERS & " > 0" & ORDERBY & COL_ID_ROUTFICHIERS
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptRout > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabRout2(CptRout)
        For i = 0 To CptRout - 1
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTFICHIERS)
            If IsNull(VntTempo) Then
                TabRout2(i).lSource = 0
            Else
                TabRout2(i).lSource = CLng(VntTempo)
            End If
            'Desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTFICHIERS)
            If IsNull(VntTempo) Then
                TabRout2(i).lDesti = 0
            Else
                TabRout2(i).lDesti = CLng(VntTempo)
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    'renseigner le fichier
    For i = 0 To CptRout - 1
        'recuperer le mnemo de l'id source dans la table fichiers
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                & COL_ID_FICHIERS & " = " & TabRout2(i).lSource
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'init le type fichier
            TypeFichier = DEVIO_DATA_FILE
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeFichier _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumFichier = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lSource = NumFichier
            TabRout.usTypeSource = TypeFichier
            
        End If
        'recuperer le mnemo de l'id desti dans la table donnees
        Texte = "SELECT * FROM " & TABLE_FICHIERS & " WHERE " _
                & COL_ID_FICHIERS & " = " & TabRout2(i).lDesti
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptDesti > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_FICHIERS)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_FICHIERS)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'init le type fichier
            TypeFichier = DEVIO_DATA_FILE
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeFichier _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumFichier = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lDesti = NumFichier
            TabRout.usTypeDesti = TypeFichier
            
        End If
        
        'securite
        If (cptDesti > 0 And cptSource > 0) Then
            'creation du fichier
            usRetour = DevIODBVBTRCreateRoutage(lIndexRoute, TabRout)
            Y = Y + 1
            lIndexRoute = lIndexRoute + 1
        End If
        DoEvents
    Next i
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5185)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationRoutFichiersTR = usRetour
End Function
Public Function CreationRoutVarLogTR(lIndexRoute As Long)
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim Y As Long
Dim Texte As String
Dim CptRout As Long
Dim i As Long
Dim cptSource As Long
Dim Mnemo As String
Dim TypeDonnees As Integer
Dim lIDEq As Long
Dim NbElts As Integer
Dim rstTmp As Recordset
Dim cpt As Long
Dim NumDonnees As Long
Dim cptDesti As Long
Dim TypeFichier As Integer
Dim NumFichier As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = SELECTFROM & TABLE_ROUTVARLOG & WHERE & _
            COL_IDSOURCE_ROUTVARLOG & " > 0" & ORDERBY & COL_ID_ROUTVARLOG
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptRout > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabRout2(CptRout)
        For i = 0 To CptRout - 1
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARLOG)
            If IsNull(VntTempo) Then
                TabRout2(i).lSource = 0
            Else
                TabRout2(i).lSource = CLng(VntTempo)
            End If
            'Desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARLOG)
            If IsNull(VntTempo) Then
                TabRout2(i).lDesti = 0
            Else
                TabRout2(i).lDesti = CLng(VntTempo)
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i

    End If
    'renseigner le fichier
    For i = 0 To CptRout - 1
        'recuperer le mnemo et le type de l'id source dans la table donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & " = " & TabRout2(i).lSource
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'Nb Elts pour connaitre si type tableau
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            If (NbElts > 1) Then
                TypeDonnees = DEVIO_DATA_ARRAY
            End If
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lSource = NumDonnees
            TabRout.usTypeSource = TypeDonnees
            
        End If
        'recuperer le mnemo et le type de l'id desti dans la table var log
        Texte = "SELECT * FROM " & TABLE_VARLOG & " WHERE " _
                & COL_ID_VARLOG & " = " & TabRout2(i).lDesti
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptDesti > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = CHAINE_VIDE
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type var log
            TypeDonnees = DEVIO_DATA_LOGICAL
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lDesti = NumDonnees
            TabRout.usTypeDesti = TypeDonnees
            
        End If
        
        'securite
        If (cptDesti > 0 And cptSource > 0) Then
            'creation du fichier
            usRetour = DevIODBVBTRCreateRoutage(lIndexRoute, TabRout)
            Y = Y + 1
            lIndexRoute = lIndexRoute + 1
        End If

        DoEvents
    Next i
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5220)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationRoutVarLogTR = usRetour
End Function

Public Function CreationRoutVarAlarmTR(lIndexRoute As Long)
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim Y As Long
Dim Texte As String
Dim CptRout As Long
Dim i As Long
Dim cptSource As Long
Dim Mnemo As String
Dim TypeDonnees As Integer
Dim lIDEq As Long
Dim NbElts As Integer
Dim rstTmp As Recordset
Dim cpt As Long
Dim NumDonnees As Long
Dim cptDesti As Long
Dim TypeFichier As Integer
Dim NumFichier As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = SELECTFROM & TABLE_ROUTVARALARM & WHERE & _
            COL_IDSOURCE_ROUTVARALARM & " > 0" & ORDERBY & COL_ID_ROUTVARALARM
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptRout > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabRout2(CptRout)
        For i = 0 To CptRout - 1
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARALARM)
            If IsNull(VntTempo) Then
                TabRout2(i).lSource = 0
            Else
                TabRout2(i).lSource = CLng(VntTempo)
            End If
            'Desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARALARM)
            If IsNull(VntTempo) Then
                TabRout2(i).lDesti = 0
            Else
                TabRout2(i).lDesti = CLng(VntTempo)
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i

    End If
    'renseigner le fichier
    For i = 0 To CptRout - 1
        'recuperer le mnemo et le type de l'id source dans la table donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & " = " & TabRout2(i).lSource
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            'Nb Elts pour connaitre si type tableau
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            If (NbElts > 1) Then
                TypeDonnees = DEVIO_DATA_ARRAY
            End If
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lSource = NumDonnees
            TabRout.usTypeSource = TypeDonnees
            
        End If
        'recuperer le mnemo et le type de l'id desti dans la table var alarm
        Texte = "SELECT * FROM " & TABLE_VARALARM & " WHERE " _
                & COL_ID_VARALARM & " = " & TabRout2(i).lDesti
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptDesti > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARALARM)
            If IsNull(VntTempo) Then
                lIDEq = CHAINE_VIDE
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type var alarm
            TypeDonnees = DEVIO_DATA_ALARM
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lDesti = NumDonnees
            TabRout.usTypeDesti = TypeDonnees
            
        End If
        
        'securite
        If (cptDesti > 0 And cptSource > 0) Then
            'creation du fichier
            usRetour = DevIODBVBTRCreateRoutage(lIndexRoute, TabRout)
            Y = Y + 1
            lIndexRoute = lIndexRoute + 1
        End If

        DoEvents
    Next i
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5229)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationRoutVarAlarmTR = usRetour
End Function

Public Function CreationRoutVarPhyTR(lIndexRoute As Long)
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim Y As Long
Dim Texte As String
Dim CptRout As Long
Dim i As Long
Dim cptSource As Long
Dim Mnemo As String
Dim TypeDonnees As Integer
Dim lIDEq As Long
Dim NbElts As Integer
Dim rstTmp As Recordset
Dim cpt As Long
Dim NumDonnees As Long
Dim cptDesti As Long
Dim TypeFichier As Integer
Dim NumFichier As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = SELECTFROM & TABLE_ROUTVARPHY & WHERE & _
            COL_IDSOURCE_ROUTVARPHY & " > 0" & ORDERBY & COL_ID_ROUTVARPHY
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptRout > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptRout = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabRout2(CptRout)
        For i = 0 To CptRout - 1
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_ROUTVARPHY)
            If IsNull(VntTempo) Then
                TabRout2(i).lSource = 0
            Else
                TabRout2(i).lSource = CLng(VntTempo)
            End If
            'Desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_ROUTVARPHY)
            If IsNull(VntTempo) Then
                TabRout2(i).lDesti = 0
            Else
                TabRout2(i).lDesti = CLng(VntTempo)
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    'renseigner le fichier
    For i = 0 To CptRout - 1
        'recuperer le mnemo et le type de l'id source dans la table donnees
        Texte = "SELECT * FROM " & TABLE_DONNEES & " WHERE " _
                & COL_ID_DONNEES & " = " & TabRout2(i).lSource
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptSource = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptSource > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DONNEES)
            If IsNull(VntTempo) Then
                TypeDonnees = 0
            Else
                TypeDonnees = CInt(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CInt(VntTempo)
            End If
            
            'Nb Elts pour connaitre si type tableau
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NBELT_DONNEES)
            If IsNull(VntTempo) Then
                NbElts = 0
            Else
                NbElts = CInt(VntTempo)
            End If
            If (NbElts > 1) Then
                TypeDonnees = DEVIO_DATA_ARRAY
            End If
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lSource = NumDonnees
            TabRout.usTypeSource = TypeDonnees
            
        End If
        'recuperer le mnemo et le type de l'id desti dans la table donnees
        Texte = "SELECT * FROM " & TABLE_VARPHYSI & " WHERE " _
                & COL_ID_VARPHYSI & " = " & TabRout2(i).lDesti
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        cptDesti = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (cptDesti > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                Mnemo = CHAINE_VIDE
            Else
                Mnemo = CStr(VntTempo)
            End If
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARPHYSI)
            If IsNull(VntTempo) Then
                lIDEq = CHAINE_VIDE
            Else
                lIDEq = CLng(VntTempo)
            End If
            'type var phy
            TypeDonnees = DEVIO_DATA_PHYSICAL
            
            'rechercher dans la table DICO L'id de la donnees.
            Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                    & " AND " & COL_TYPE_DICO & " = " & TypeDonnees _
                    & " AND " & COL_NUMEQ_DICO & " = " & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                NumDonnees = rstTmp(COL_NUMTYPE_DICO)
            End If
            TabRout.lDesti = NumDonnees
            TabRout.usTypeDesti = TypeDonnees
            
        End If
        
        'securite
        If (cptDesti > 0 And cptSource > 0) Then
            'creation du fichier
            usRetour = DevIODBVBTRCreateRoutage(lIndexRoute, TabRout)
            Y = Y + 1
            lIndexRoute = lIndexRoute + 1
        End If
        DoEvents
    Next i
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5221)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationRoutVarPhyTR = usRetour
End Function

Public Function CreationInhibeTR()
Dim usRetour As Integer
Dim TabInhibe As DEVIODBLINK
Dim MnemoSource As String
Dim MnemoDesti As String
Dim lIdSource As Long
Dim usTypeSource As Integer
Dim lIDEq As Long
Dim lIDDesti As Long
Dim usTypeDesti As Integer
Dim bSource As Boolean
Dim bDesti As Boolean
Dim i As Long
Dim Y As Long
Dim Texte As String
Dim CptInhibe As Long
Dim rstTmp As Recordset
Dim cpt As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table des inhibitions
    Texte = SELECTFROM & TABLE_INHIBE & WHERE & _
            COL_IDDESTI_INHIBE & " > 0" & ORDERBY & COL_ID_INHIBE
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptInhibe = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptInhibe > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptInhibe = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        'ReDim TabRout2(CptInhibe)
        For i = 0 To CptInhibe - 1
            'init
            bDesti = False
            bSource = False
            'ID source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_INHIBE)
            If IsNull(VntTempo) Then
                lIdSource = 0
            Else
                lIdSource = CLng(VntTempo)
            End If
            'type source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_INHIBE)
            If IsNull(VntTempo) Then
                usTypeSource = 0
            Else
                usTypeSource = CInt(VntTempo)
            End If
            Call RechercheMnemo(lIdSource, usTypeSource, MnemoSource, lIDEq)
            
            'rechercher dans la table dico le num et le type de l'entite source
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoSource & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabInhibe.lSource = 0
                Else
                    TabInhibe.lSource = CLng(VntTempo)
                    bSource = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabInhibe.usTypeSource = 0
                Else
                    TabInhibe.usTypeSource = CInt(VntTempo)
                End If
            End If
           
            'ID desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_INHIBE)
            If IsNull(VntTempo) Then
                lIDDesti = 0
            Else
                lIDDesti = CLng(VntTempo)
            End If
            'type desti
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_INHIBE)
            If IsNull(VntTempo) Then
                usTypeDesti = 0
            Else
                usTypeDesti = CInt(VntTempo)
            End If
            Call RechercheMnemo(lIDDesti, usTypeDesti, MnemoDesti, lIDEq)
           
            'rechercher dans la table dico le num et le type de l'entite desti
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoDesti & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabInhibe.lDesti = 0
                Else
                    TabInhibe.lDesti = CLng(VntTempo)
                    bDesti = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabInhibe.usTypeDesti = 0
                Else
                    TabInhibe.usTypeDesti = CInt(VntTempo)
                End If
            End If
            
            DoEvents
            
            If (bDesti = True And bSource = True) Then
                usRetour = DevIODBVBTRCreateInhibe(Y, TabInhibe)
                Y = Y + 1
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5231)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationInhibeTR = usRetour
End Function

Public Function CreationDicoTR()
Dim usRetour As Integer
Dim TabDico() As DEVIODBDICO
Dim lIDEq As Long
Dim CptDico As Long
Dim TabDesc() As DEVIODBDESCRIPTION
Dim Texte As String
Dim i As Long
Dim bOK As Boolean

    usRetour = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table
    Texte = "SELECT * FROM " & TABLE_DICO & " ORDER BY " & COL_HANDLE_DICO
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptDico = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptDico > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptDico = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptDico)
        ReDim TabDesc(CptDico)
        For i = 0 To CptDico - 1
            'non utilise pour l'instant
            TabDico(i).pszBlock = CHAINE_VIDE
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO)
            If IsNull(VntTempo) Then
                TabDico(i).pszNom = CHAINE_VIDE
            Else
                TabDico(i).pszNom = CStr(VntTempo)
            End If
           
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DICO)
            If IsNull(VntTempo) Then
                TabDesc(i).pszDescription = CHAINE_VIDE
            Else
                TabDesc(i).pszDescription = CStr(VntTempo)
            End If
           
            'Handle
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_HANDLE_DICO)
            If IsNull(VntTempo) Then
                TabDico(i).lHandle = 0
            Else
                TabDico(i).lHandle = CLng(VntTempo)
            End If
           
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO)
            If IsNull(VntTempo) Then
                TabDico(i).usType = 0
            Else
                TabDico(i).usType = CInt(VntTempo)
            End If
           
            'num dans le type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO)
            If IsNull(VntTempo) Then
                TabDico(i).lNumType = 0
            Else
                TabDico(i).lNumType = CLng(VntTempo)
            End If
            
            'recherche l'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMEQ_DICO)
            If IsNull(VntTempo) Then
                lIDEq = 0
                bOK = False
            Else
                lIDEq = CLng(VntTempo)
            End If
            TabDico(i).pszEquipment = RenseigneNomEq(lIDEq)
            
            ' incremente le handle
            G_lHandleDico = G_lHandleDico + 1
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    'creation du fichier dico
    usRetour = DevIODBVBTRCreateDico(DEVIO_UNSIGNIFIANT_L, CptDico, TabDico(0))
    
    'creation du fichier description
    usRetour = DevIODBVBTRCreateDescription(DEVIO_UNSIGNIFIANT_L, CptDico, TabDesc(0))
    
    'si pas d'erreur
    If (usRetour = DEVIO_RETOUR_OK) Then
    Else
        'suivant l'erreur
        Select Case usRetour
        
        Case DEVIO_RETOUR_ERROPENFLE
            'message d'erreur
            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5180)) & CHAINE_ESPACE _
                                & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
        Case Else
            'message d'erreur
            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                & DllLoadResString(CLng(5180)))
        End Select
    
    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5181)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationDicoTR = usRetour
End Function

Public Function CreationSnmpTR()
Dim usRetour As Integer
Dim TabSnmp As DEVIODBSNMP
Dim bSnmp As Boolean
Dim szAdrEntite As String
Dim usType As Integer
Dim lNumType As Long
Dim szMnemo As String
Dim szDesc As String
Dim lIDBloc As Long
Dim lIDEq As Long
Dim AdrEq As String
Dim AdrBloc As String
Dim szAdrSnmp As String
Dim TabSnmpInt() As TableSnmp
Dim CptTableDicoSnmp As Long
Dim z As Long
Dim Texte As String
Dim i As Long
Dim CptTableSnmp As Long
Dim Y As Long
Dim rstTmp As Recordset
Dim cpt As Long

    usRetour = 0
    z = 0
    'Call CreationSnmp
    ListMessage.AddItem ("=======================================")

    'on renseigne l'adresse de base
    TabSnmp.bAdrBase = True
    TabSnmp.lNumType = 0
    TabSnmp.pszAddress = M_szAdrBaseSnmp
    TabSnmp.pszDesc = CHAINE_VIDE
    TabSnmp.pszMnemo = CHAINE_VIDE
    TabSnmp.usType = 0
    usRetour = DevIODBVBTRCreateFicSnmp(z, TabSnmp)
    z = z + 1
    
    If (usRetour = DEVIO_RETOUR_OK) Then
    
        'recuperer par rapport au dico tous les enreg snmp
        Texte = "SELECT * FROM " & TABLE_DICO & " WHERE " _
                & COL_SNMP_DICO & "=" & -1 & ORDERBY & COL_TYPE_DICO
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        CptTableDicoSnmp = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptTableDicoSnmp > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptTableDicoSnmp = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            ReDim TabSnmpInt(CptTableDicoSnmp)
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 0 To CptTableDicoSnmp - 1
                'le mnemo
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).szMnemo = CHAINE_VIDE
                Else
                    TabSnmpInt(i).szMnemo = CStr(VntTempo)
                End If
                'le num type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPEINTERNE_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).usIdType = 0
                Else
                    TabSnmpInt(i).usIdType = CLng(VntTempo)
                End If
                'la description
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).szDesc = CHAINE_VIDE
                Else
                    TabSnmpInt(i).szDesc = CStr(VntTempo)
                End If
                'le num bloc
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMBLOC_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).usIDBloc = 0
                Else
                    TabSnmpInt(i).usIDBloc = CLng(VntTempo)
                End If
                'le num eq
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMEQ_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).usIDEq = 0
                Else
                    TabSnmpInt(i).usIDEq = CLng(VntTempo)
                End If
                'le type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabSnmpInt(i).usType = 0
                Else
                    TabSnmpInt(i).usType = CInt(VntTempo)
                End If
                
                ' CT 8/2/8: pb
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
        
        'par rapport a la table SNMP
        'pour recuperer une partie des adresses SNMP
        TabSnmp.bAdrBase = False
        Texte = "SELECT * FROM " & TABLE_SNMP & ORDERBY & COL_TYPE_SNMP
        Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
        CptTableSnmp = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        If (CptTableSnmp > 0) Then
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
            CptTableSnmp = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
            For i = 0 To CptTableSnmp - 1
                bSnmp = False
                'le type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_SNMP)
                If IsNull(VntTempo) Then
                    usType = 0
                Else
                    usType = CInt(VntTempo)
                End If
                'le num dans le type
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_SNMP)
                If IsNull(VntTempo) Then
                    lNumType = 0
                Else
                    lNumType = CLng(VntTempo)
                End If
                'l'adresse
                VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ADR_SNMP)
                If IsNull(VntTempo) Then
                    szAdrEntite = CHAINE_VIDE
                Else
                    szAdrEntite = CStr(VntTempo)
                End If
                
                'suivant le type
                If ((usType >= DEVIO_DATA_PHYSICAL) And (usType <= DEVIO_DATA_CHRONOMETER)) _
                Or (usType = DEVIO_GROUP) Then
                'si type variables (logique,phys .......)
                    For Y = 0 To CptTableDicoSnmp - 1
                        'si l'entite correspond (Type et num dans le type)
                        If (TabSnmpInt(Y).usType = usType) And (TabSnmpInt(Y).usIdType = lNumType) Then
                                'rechercher l'adresse snmp de l'eqpt
                                If (TabSnmpInt(Y).usIDEq > 0) Then
                                    Texte = "SELECT " & COL_ADR_SNMP & " FROM " & TABLE_SNMP _
                                            & " WHERE " & COL_NUMTYPE_SNMP & " = " & TabSnmpInt(Y).usIDEq _
                                            & " AND " & COL_TYPE_SNMP & " = " & DEVIO_EQUIPMENT
                                    Set rstTmp = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = rstTmp.RecordCount
                                    If (cpt > 0) Then
                                        rstTmp.MoveLast
                                        VntTempo = rstTmp(COL_ADR_SNMP)
                                        If IsNull(VntTempo) Then
                                            AdrEq = CHAINE_VIDE
                                        Else
                                            AdrEq = CStr(VntTempo)
                                        End If
                                    End If
                                    
                                    TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT & CStr(DEVIO_EQUIPMENT) _
                                                        & CH_POINT & AdrEq & CH_POINT & CStr(usType)
                                Else
                                    TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT & CStr(DEVIO_EQUIPMENT) _
                                                        & CH_POINT & CH_ZERO & CH_POINT & CStr(usType)
                                End If
                                'TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT & DEVIO_VARIABLE _
                                '                    & CH_POINT & CH_UN
                                
                                bSnmp = True
                            Exit For
                        End If
                    Next Y
                ElseIf (usType >= DEVIO_INTERPOLATION) And (usType <= DEVIO_ABAQUE) Then
                'si type algo (interpolation ou abaque)
                    For Y = 0 To CptTableDicoSnmp - 1
                        'si l'entite correspond (Type et num dans le type)
                        If (TabSnmpInt(Y).usType = usType) And (TabSnmpInt(Y).usIdType = lNumType) Then
                                TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT & DEVIO_ALGO _
                                                    & CH_POINT & CH_UN
                                bSnmp = True
                            Exit For
                        End If
                    Next Y
                ElseIf (usType = DEVIO_BLOC) Or (usType = DEVIO_DATA_HISTORICAL) Then
                'si type bloc ou histo
                    For Y = 0 To CptTableDicoSnmp - 1
                        'si l'entite correspond (Type et num dans le type)
                        If (TabSnmpInt(Y).usType = usType) And (TabSnmpInt(Y).usIdType = lNumType) Then
                                'rechercher l'adresse snmp de l'eq
                                Texte = "SELECT " & COL_ADR_SNMP & " FROM " & TABLE_SNMP _
                                        & " WHERE " & COL_NUMTYPE_SNMP & " = " & TabSnmpInt(Y).usIDEq _
                                        & " AND " & COL_TYPE_SNMP & " = " & DEVIO_EQUIPMENT
                                Set rstTmp = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = rstTmp.RecordCount
                                If (cpt > 0) Then
                                    rstTmp.MoveLast
                                    VntTempo = rstTmp(COL_ADR_SNMP)
                                    If IsNull(VntTempo) Then
                                        AdrEq = CHAINE_VIDE
                                    Else
                                        AdrEq = CStr(VntTempo)
                                    End If
                                End If
                                TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT _
                                                & CStr(DEVIO_EQUIPMENT) & CH_POINT & AdrEq _
                                                & CH_POINT & CStr(usType)
                                bSnmp = True
                            Exit For
                        End If
                    Next Y
                    
                ElseIf ((usType >= DEVIO_DATA_BOOL) And (usType <= DEVIO_DATA_STRING)) _
                        Or (usType = DEVIO_DATA_FILE) Or (usType = DEVIO_DATA_DAY_TIME) Then
                'Type donnees ou fichier ou datation
                    For Y = 0 To CptTableDicoSnmp - 1
                        'si l'entite correspond (Type et num dans le type)
                        If (TabSnmpInt(Y).usType = usType) And (TabSnmpInt(Y).usIdType = lNumType) Then
                                'rechercher l'adresse snmp de l'eq
                                Texte = "SELECT " & COL_ADR_SNMP & " FROM " & TABLE_SNMP _
                                        & " WHERE " & COL_NUMTYPE_SNMP & " = " & TabSnmpInt(Y).usIDEq _
                                        & " AND " & COL_TYPE_SNMP & " = " & DEVIO_EQUIPMENT
                                Set rstTmp = _
                                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                cpt = rstTmp.RecordCount
                                If (cpt > 0) Then
                                    rstTmp.MoveLast
                                    VntTempo = rstTmp(COL_ADR_SNMP)
                                    If IsNull(VntTempo) Then
                                        AdrEq = CHAINE_VIDE
                                    Else
                                        AdrEq = CStr(VntTempo)
                                    End If
                                End If
                                'rechercher l'adresse snmp du bloc
                                If (TabSnmpInt(Y).usIDBloc > 0) Then
                                    Texte = "SELECT " & COL_ADR_SNMP & " FROM " & TABLE_SNMP _
                                            & " WHERE " & COL_NUMTYPE_SNMP & " = " & TabSnmpInt(Y).usIDBloc _
                                            & " AND " & COL_TYPE_SNMP & " = " & DEVIO_BLOC
                                    Set rstTmp = _
                                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                                    cpt = rstTmp.RecordCount
                                    If (cpt > 0) Then
                                        rstTmp.MoveLast
                                        VntTempo = rstTmp(COL_ADR_SNMP)
                                        If IsNull(VntTempo) Then
                                            AdrBloc = CHAINE_VIDE
                                        Else
                                            AdrBloc = CStr(VntTempo)
                                        End If
                                    End If
                                    TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT _
                                                    & CStr(DEVIO_EQUIPMENT) & CH_POINT & AdrEq _
                                                    & CH_POINT & CStr(DEVIO_BLOC) & CH_POINT _
                                                    & AdrBloc & CH_POINT & CStr(usType)
                                Else
                                    TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT _
                                                    & CStr(DEVIO_EQUIPMENT) & CH_POINT & AdrEq _
                                                    & CH_POINT & CStr(DEVIO_BLOC) & CH_POINT _
                                                    & CH_ZERO & CH_POINT & CStr(usType)
                                End If
                                bSnmp = True
                            Exit For
                        End If
                    Next Y
                Else 'tous les autres types
                    For Y = 0 To CptTableDicoSnmp - 1
                        'si l'entite correspond (Type et num dans le type)
                        If (TabSnmpInt(Y).usType = usType) And (TabSnmpInt(Y).usIdType = lNumType) Then
                                TabSnmpInt(Y).szAdr = CH_POINT & szAdrEntite & CH_POINT & CStr(usType)
                                bSnmp = True
                            Exit For
                        End If
                    Next Y
                    
                    
                    
                End If
                'si entite de type Snmp
                If (bSnmp) Then
                    'type
                    TabSnmp.usType = TabSnmpInt(Y).usType
                    
                    'num dans le type
                    TabSnmp.lNumType = TabSnmpInt(Y).usIdType
                    
                    'mnemo
                    TabSnmp.pszMnemo = TabSnmpInt(Y).szMnemo
                    
                    'description
                    TabSnmp.pszDesc = TabSnmpInt(Y).szDesc
                    
                    'adresse snmp
                    TabSnmp.pszAddress = TabSnmpInt(Y).szAdr
                    
                    'creation du fichier
                    usRetour = DevIODBVBTRCreateFicSnmp(z, TabSnmp)
                    z = z + 1
                    
                    'si pas d'erreur
                    If (usRetour = DEVIO_RETOUR_OK) Then
                        ListMessage.AddItem (DllLoadResString(CLng(5416))) & TabSnmpInt(Y).szAdr
                    Else
                        'suivant l'erreur
                        Select Case usRetour
                        
                        Case DEVIO_RETOUR_ERROPENFLE
                            'message d'erreur
                            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5415)) & CHAINE_ESPACE _
                                                & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                        Case Else
                            'message d'erreur
                            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                                & DllLoadResString(CLng(5415)))
                        End Select
                        Exit For
                    
                    End If
                End If
                            
                DoEvents
                
                G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            Next i
        End If
    
    Else
        'suivant l'erreur
        Select Case usRetour
        
        Case DEVIO_RETOUR_ERROPENFLE
            'message d'erreur
            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5415)) & CHAINE_ESPACE _
                                & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
        Case Else
            'message d'erreur
            ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                & DllLoadResString(CLng(5415)))
        End Select
    End If
    

    ListMessage.AddItem ("=======================================")

CreationSnmpTR = usRetour
End Function

Public Function CreationPseudoDonnee()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq As Long
Dim bPSD As Boolean
Dim NomEq As String
Dim CptVar As Long
Dim i As Long
Dim IOType As Integer

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var log dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_DONNEES & _
            " WHERE " & COL_EQ_INPUT_DONNEES & " <> '" & CHAINE_VIDE & "'" & _
            " OR " & COL_EQ_OUTPUT_DONNEES & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DONNEES)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_DONNEES)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
           
            'equations
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_INPUT_DONNEES)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation1 = Equation1
           
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQ_OUTPUT_DONNEES)
            If IsNull(VntTempo) Then
                Equation2 = CHAINE_VIDE
            Else
                Equation2 = CStr(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation2 = Equation2
            
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IOTYPE_DONNEES)
            If IsNull(VntTempo) Then
                IOType = 0
            Else
                IOType = CInt(VntTempo)
            End If
            
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
            
            bPSD = False
            
            'suivant le type IO
            If (IOType = TYPE_ES) Then
                'creation du fichier
                If Equation1 <> "" Then
                    If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                        bPSD = True
                        usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "_1")
                    End If
                End If
                If Equation2 <> "" Then
                    If Mid(Equation2, 1, Len(EXT_PSD)) = EXT_PSD Then
                        bPSD = True
                        usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation2, M_RepPseudo, "_2")
                    End If
                End If
                
                If bPSD = False Then
                    usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, Equation2, M_RepPseudo, True)
                End If
            Else
                'creation du fichier
                If Equation1 <> "" Then
                    If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                        usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "")
                    Else
                        usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, Equation2, M_RepPseudo, False)
                    End If
                End If
                If Equation2 <> "" Then
                    If Mid(Equation2, 1, Len(EXT_PSD)) = EXT_PSD Then
                        usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation2, M_RepPseudo, "")
                    Else
                        usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, Equation2, M_RepPseudo, False)
                    End If
                End If
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5094)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5602)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5602)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoDonnee = usRetour
End Function

Public Function CreationPseudoVarLog()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq As Long
Dim NomEq As String
Dim CptVar As Long
Dim i As Long

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var log dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_VARLOG & _
            " WHERE " & COL_EQUATION_VARLOG & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARLOG)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
           
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARLOG)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation1 = Equation1
           
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
            
            'creation du fichier
            If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "")
            Else
                usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, CHAINE_VIDE, M_RepPseudo, False)
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5100)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5100)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5100)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoVarLog = usRetour
End Function

Public Function CreationPseudoVarAlarm()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq As Long
Dim NomEq As String
Dim CptVar As Long
Dim i As Long

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var alarm dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_VARALARM & _
            " WHERE " & COL_EQUATION_VARALARM & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARALARM)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARALARM)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
           
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARALARM)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation1 = Equation1
           
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
            
            'creation du fichier
            If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "")
            Else
                usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, CHAINE_VIDE, M_RepPseudo, False)
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5112)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5112)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5112)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoVarAlarm = usRetour
End Function

Public Function CreationPseudoVarPhy()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq  As Long
Dim NomEq As String
Dim CptVar As Long
Dim i As Long

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var log dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_VARPHYSI & _
            " WHERE " & COL_EQUATION_VARPHYSI & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARPHYSI)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
           
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARPHYSI)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation1 = Equation1
            
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
           
            'creation du fichier
            If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "")
            Else
                usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, CHAINE_VIDE, M_RepPseudo, False)
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5101)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5101)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5101)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoVarPhy = usRetour
End Function
Public Function CreationPseudoVarCompteur()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq  As Long
Dim NomEq As String
Dim CptVar As Long
Dim i As Long

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var log dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_VARCOMPTEUR & _
            " WHERE " & COL_EQUATION_VARCOMPTEUR & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'equation
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EQUATION_VARCOMPTEUR)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
            
            ' on ajoute EGAL devant l'equation
            Equation1 = Equation1
           
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
           
            'creation du fichier
            If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "")
            Else
                usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, CHAINE_VIDE, M_RepPseudo, False)
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5102)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5102)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5102)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoVarCompteur = usRetour
End Function

Public Function CreationPseudoVarChrono()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim lIDEq  As Long
Dim NomEq As String
Dim CptVar As Long
Dim i As Long

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select toutes les var log dont le pseudo n'est pas chaine vide
    Texte = "SELECT * FROM " & TABLE_VARCHRONO & _
            " WHERE " & COL_STARTEQUATION_VARCHRONO & " <> '" & CHAINE_VIDE & "'"
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptVar > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptVar = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptVar)
        For i = 0 To CptVar - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_VARCHRONO)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'equation dem
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STARTEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                Equation1 = CHAINE_VIDE
            Else
                Equation1 = CStr(VntTempo)
            End If
            
            ' on ajoute Egal devant l'equation
            Equation1 = Equation1
           
            'equation arret
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_STOPEQUATION_VARCHRONO)
            If IsNull(VntTempo) Then
                Equation2 = CHAINE_VIDE
            Else
                Equation2 = CStr(VntTempo)
            End If
            
            ' on ajoute egal devant l'equation
            Equation2 = Equation2
           
            'id eq
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDEQ_VARLOG)
            If IsNull(VntTempo) Then
                lIDEq = 0
            Else
                lIDEq = CLng(VntTempo)
            End If
           
            If (lIDEq > 0) Then
                NomEq = RenseigneNomEq(lIDEq)
                NomVar = NomEq & SEPARATEUR_NOMLONG & NomVar
            End If
           
            'creation du fichier
            If Mid(Equation1, 1, Len(EXT_PSD)) = EXT_PSD Then
                usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation1, M_RepPseudo, "_1")
                If usRetour = DEVIO_RETOUR_OK Then
                    usRetour = WriteVarFicPseudo(NomEq, NomVar, Equation2, M_RepPseudo, "_2")
                End If
            Else
                usRetour = DevIODBVBTRCreateVarFicPseudo(NomVar, Equation1, Equation2, M_RepPseudo, True)
            End If
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                    & DllLoadResString(CLng(5102)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5198)) _
                                        & CHAINE_ESPACE & DllLoadResString(CLng(5103)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5198)) & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5103)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & NomVar)
                End Select
                Exit For
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoVarChrono = usRetour
End Function

Public Function CreationPseudoScript()
Dim usRetour As Integer
Dim Texte As String
Dim NomVar As String
Dim Equation1 As String
Dim Equation2 As String
Dim CptScript As Long
Dim i As Long
Dim szSource As String
Dim szDesti As String

    usRetour = 0
    ListMessage.AddItem ("=======================================")
    
    'select tous les scripts
    Texte = "SELECT * FROM " & TABLE_SCRIPT
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptScript > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptScript = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptScript)
        For i = 0 To CptScript - 1
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_SCRIPT)
            If IsNull(VntTempo) Then
                NomVar = CHAINE_VIDE
            Else
                NomVar = CStr(VntTempo)
            End If
           
            'construction complete du nom du fichier script
            szSource = G_TabProjets(G_IndProjetSelect).CheminScript _
                        & CH_BACKSLASH & NomVar & EXT_CMP
                        
            'copier le fichier script sous le rep bin\pseudo
            szDesti = G_TabProjets(G_IndProjetSelect).szRepCompile & CH_BACKSLASH & REP_PSEUDO & CH_BACKSLASH & NomVar & EXT_CMP
        
            Call CopyAFile(szSource, szDesti)
            
            'creation du fichier
            usRetour = DevIODBVBCreateScriptPseudo(szDesti)
            
            'detruire le fichier desti
            DeleteAFile (szDesti)
            
            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                ListMessage.AddItem (DllLoadResString(CLng(5271)) & CHAINE_ESPACE _
                                    & NomVar)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5271)) _
                                        & CH_GUILEMET & NomVar & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5271)) & CHAINE_ESPACE _
                                        & NomVar)
                End Select
                Exit For
            End If

            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    ListMessage.AddItem ("=======================================")
    
CreationPseudoScript = usRetour
End Function

Public Function CreationLnkUFTR()
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim IDDesti  As Long
Dim lIDEq As Long
Dim TypeDesti As Integer
Dim MnemoDesti As String
Dim Y As Long
Dim Texte As String
Dim CptLnkUF As Long
Dim i As Long
Dim bDesti As Boolean
Dim bSource As Boolean
Dim IDSource As Long
Dim rstTmp As Recordset
Dim cpt As Long
Dim Mnemo As String
Dim rstTmp2 As Recordset
Dim NumDonnees As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = "SELECT * FROM " & TABLE_LNKUF & " WHERE " _
            & COL_IDSOURCE_LNKUF & " > 0" & ORDERBY & COL_IDSOURCE_LNKUF & ORDERNEXT & COL_IDDESTI_LNKUF
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptLnkUF = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptLnkUF > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptLnkUF = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 0 To CptLnkUF - 1
            'init
            bDesti = False
            bSource = False
        
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKUF)
            If IsNull(VntTempo) Then
                IDSource = 0
            Else
                IDSource = CLng(VntTempo)
            End If
            
            'recuperer le mnemo  dans la table uf
            Texte = "SELECT * FROM " & TABLE_UF & " WHERE " _
                    & COL_ID_UF & " = " & IDSource
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo
                VntTempo = rstTmp(COL_MNEMO_UF)
                If IsNull(VntTempo) Then
                    Mnemo = CHAINE_VIDE
                Else
                    Mnemo = CStr(VntTempo)
                End If
                
                'rechercher dans la table DICO L'id de la donnees.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_GROUP
                Set rstTmp2 = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp2.RecordCount
                If (cpt > 0) Then
                    rstTmp2.MoveLast
                    NumDonnees = rstTmp2(COL_NUMTYPE_DICO)
                End If
                bSource = True
                TabRout.lSource = NumDonnees
                TabRout.usTypeSource = DEVIO_GROUP
                
            End If
            'Desti
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKUF)
            If IsNull(VntTempo) Then
                IDDesti = 0
            Else
                IDDesti = CLng(VntTempo)
            End If
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKUF)
            If IsNull(VntTempo) Then
                TypeDesti = 0
            Else
                TypeDesti = CLng(VntTempo)
            End If
            
            Call RechercheMnemo(IDDesti, TypeDesti, MnemoDesti, lIDEq)
            
            'rechercher dans la table dico le num et le type de l'entite desti
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoDesti & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.lDesti = 0
                Else
                    TabRout.lDesti = CLng(VntTempo)
                    bDesti = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.usTypeDesti = 0
                Else
                    TabRout.usTypeDesti = CInt(VntTempo)
                End If
                bDesti = True
            End If
            If (bDesti = True And bSource = True) Then
                'creation du fichier
                usRetour = DevIODBVBTRCreateLnkUF(Y, TabRout)
                Y = Y + 1
            End If
            
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i

    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5291)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationLnkUFTR = usRetour
End Function

Public Function CreationLnkContexteTR()
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim IDDesti As Long
Dim lIDEq As Long
Dim TypeDesti As Integer
Dim MnemoDesti As String
Dim Y As Long
Dim Texte As String
Dim CptLnkCONTEXTE As Long
Dim i As Long
Dim bDesti As Boolean
Dim bSource As Boolean
Dim IDSource As Long
Dim rstTmp As Recordset
Dim cpt As Long
Dim Mnemo As String
Dim rstTmp2 As Recordset
Dim NumDonnees As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table routage donnees
    Texte = SELECTFROM & TABLE_LNKCONTEXTE & WHERE _
            & COL_IDSOURCE_LNKCONTEXTE & " > 0" & ORDERBY & COL_IDSOURCE_LNKCONTEXTE & ORDERNEXT & COL_IDDESTI_LNKCONTEXTE
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptLnkCONTEXTE = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptLnkCONTEXTE > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptLnkCONTEXTE = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 0 To CptLnkCONTEXTE - 1
            'init
            bDesti = False
            bSource = False
        
            'Source
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_LNKCONTEXTE)
            If IsNull(VntTempo) Then
                IDSource = 0
            Else
                IDSource = CLng(VntTempo)
            End If
            
            'recuperer le mnemo  dans la table CONTEXTE
            Texte = "SELECT * FROM " & TABLE_CONTEXTE & " WHERE " _
                    & COL_ID_CONTEXTE & " = " & IDSource
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'Mnemo
                VntTempo = rstTmp(COL_MNEMO_CONTEXTE)
                If IsNull(VntTempo) Then
                    Mnemo = CHAINE_VIDE
                Else
                    Mnemo = CStr(VntTempo)
                End If
                
                'rechercher dans la table DICO L'id de la donnees.
                Texte = "SELECT " & COL_NUMTYPE_DICO & " FROM " & TABLE_DICO _
                        & " WHERE " & COL_MNEMO_DICO & " = '" & Mnemo & "'" _
                        & " AND " & COL_TYPE_DICO & " = " & DEVIO_CONTEXT
                Set rstTmp2 = _
                G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                cpt = rstTmp2.RecordCount
                If (cpt > 0) Then
                    rstTmp2.MoveLast
                    NumDonnees = rstTmp2(COL_NUMTYPE_DICO)
                End If
                bSource = True
                TabRout.lSource = NumDonnees
                TabRout.usTypeSource = DEVIO_CONTEXT
                
            End If
            'Desti
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_LNKCONTEXTE)
            If IsNull(VntTempo) Then
                IDDesti = 0
            Else
                IDDesti = CLng(VntTempo)
            End If
            'type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_LNKCONTEXTE)
            If IsNull(VntTempo) Then
                TypeDesti = 0
            Else
                TypeDesti = CLng(VntTempo)
            End If
            
            Call RechercheMnemo(IDDesti, TypeDesti, MnemoDesti, lIDEq)
            
            'rechercher dans la table dico le num et le type de l'entite desti
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoDesti & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.lDesti = 0
                Else
                    TabRout.lDesti = CLng(VntTempo)
                    bDesti = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.usTypeDesti = 0
                Else
                    TabRout.usTypeDesti = CInt(VntTempo)
                End If
                bDesti = True
            End If
            If (bDesti = True And bSource = True) Then
                'creation du fichier
                usRetour = DevIODBVBTRCreateLnkContext(Y, TabRout)
                Y = Y + 1
            End If
            
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i

    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5300)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationLnkContexteTR = usRetour
End Function

Public Function CreationLnkTaskTR()
Dim usRetour As Integer
Dim TabRout As DEVIODBLINK
Dim TabRout2() As TableRout
Dim IDDesti, lIdSource As Long
Dim lIDEq As Long
Dim TypeDesti, TypeSource As Integer
Dim MnemoDesti  As String
Dim MnemoSource As String
Dim Y As Long
Dim Texte As String
Dim CptLnkTask As Long
Dim i As Long
Dim bDesti As Boolean
Dim bSource As Boolean
Dim rstTmp As Recordset
Dim cpt As Long
Dim lIDDesti As Long

    usRetour = 0
    Y = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouverture de la table
    Texte = "SELECT * FROM " & TABLE_TRIGGER & " WHERE " _
            & COL_IDSOURCE_TRIGGER & " > 0" & ORDERBY & COL_IDSOURCE_TRIGGER & ORDERNEXT & COL_IDDESTI_TRIGGER
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
    CptLnkTask = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptLnkTask > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptLnkTask = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        For i = 0 To CptLnkTask - 1
            '@@ BG Attention inversion du source et du desti pour etre en phase
            ' avec DevioAPI
            'init
            bDesti = False
            bSource = False
            'source
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDSOURCE_TRIGGER)
            If IsNull(VntTempo) Then
                lIdSource = 0
            Else
                lIdSource = CLng(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPESOURCE_TRIGGER)
            If IsNull(VntTempo) Then
                TypeSource = 0
            Else
                TypeSource = CInt(VntTempo)
            End If
            Call RechercheMnemo(lIdSource, TypeSource, MnemoSource, lIDEq)
            
            'rechercher dans la table dico le num et le type de l'entite source
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoSource & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.lDesti = 0
                Else
                    TabRout.lDesti = CLng(VntTempo)
                    bSource = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.usTypeDesti = 0
                Else
                    TabRout.usTypeDesti = CInt(VntTempo)
                End If
            End If
           
            ' Desti
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_IDDESTI_TRIGGER)
            If IsNull(VntTempo) Then
                lIDDesti = 0
            Else
                lIDDesti = CLng(VntTempo)
            End If
            'Type
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPEDESTI_TRIGGER)
            If IsNull(VntTempo) Then
                TypeDesti = 0
            Else
                TypeDesti = CInt(VntTempo)
            End If
            Call RechercheMnemo(lIDDesti, TypeDesti, MnemoDesti, lIDEq)
            
            'rechercher dans la table dico le num et le type de l'entite desti
            Texte = "SELECT * FROM " & TABLE_DICO _
                    & " WHERE " & COL_MNEMO_DICO & " = '" & MnemoDesti & "'" _
                    & " AND " & COL_NUMEQ_DICO & "=" & lIDEq
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            cpt = rstTmp.RecordCount
            If (cpt > 0) Then
                rstTmp.MoveLast
                'num dans type
                VntTempo = rstTmp(COL_NUMTYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.lSource = 0
                Else
                    TabRout.lSource = CLng(VntTempo)
                    bDesti = True
                End If
                'type
                VntTempo = rstTmp(COL_TYPE_DICO)
                If IsNull(VntTempo) Then
                    TabRout.usTypeSource = 0
                Else
                    TabRout.usTypeSource = CInt(VntTempo)
                End If
            End If
            If (bDesti = True And bSource = True) Then
                usRetour = DevIODBVBTRCreateLnkTask(Y, TabRout)
                Y = Y + 1
            End If
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next i
    End If
    
    If (usRetour = DEVIO_RETOUR_OK) Then
        ListMessage.AddItem (DllLoadResString(CLng(5292)))
    End If
    ListMessage.AddItem ("=======================================")
    
CreationLnkTaskTR = usRetour
End Function

Public Function CreationInterpolation()
Dim usRetour As Integer
Dim TabInterpolation As DEVIODBINTERPOLATION
Dim TabDico() As TableDico
Dim rstTmp As Recordset
Dim Mnemo As String
Dim TabHandle() As Long
Dim tabPoints() As TablePoints
Dim CptPoints As Long
Dim szAdrSnmp As String
Dim usID  As Long
Dim CptInterpolation As Long
Dim i As Long
Dim szNomTablePoints As String
Dim Y As Long
Dim VntTempo As Variant

    usRetour = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouvrir la table des interpolation
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_INTERPOLATION)
    CptInterpolation = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptInterpolation > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptInterpolation = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        ReDim TabDico(CptInterpolation)
        
        'ReDim Preserve M_TabSnmp(M_CptSnmp + CptInterpolation)
        ReDim Preserve G_TabSnmp(G_CptSnmp + CptInterpolation)
        
        For i = 0 To CptInterpolation - 1
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_INTERPOLATION)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
        
            'lecture de la table des valeurs
            szNomTablePoints = TABLE_POINT & CStr(usID)
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szNomTablePoints)
            CptPoints = rstTmp.RecordCount
            If (CptPoints > 0) Then
                rstTmp.MoveLast
                CptPoints = rstTmp.RecordCount
                ReDim tabPoints(CptPoints)
                rstTmp.MoveFirst
                For Y = 0 To CptPoints - 1
                    'x
                    VntTempo = rstTmp(COL_VALX_TABLE_POINT)
                    If IsNull(VntTempo) Then
                        tabPoints(Y).dblX = 0
                    Else
                        tabPoints(Y).dblX = CDbl(VntTempo)
                    End If
                    'y
                    VntTempo = rstTmp(COL_VALY_TABLE_POINT)
                    If IsNull(VntTempo) Then
                        tabPoints(Y).dblY = 0
                    Else
                        tabPoints(Y).dblY = CDbl(VntTempo)
                    End If
                    rstTmp.MoveNext
                Next Y
            End If
            rstTmp.Close
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabInterpolation.pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabInterpolation.pszNom = CStr(VntTempo)
            End If
            
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.pszDescription = CHAINE_VIDE
            Else
                TabInterpolation.pszDescription = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.bOpc = 0
            Else
                TabInterpolation.bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.bDDE = 0
            Else
                TabInterpolation.bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.bArchive = 0
            Else
                TabInterpolation.bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.bSnmp = 0
            Else
                TabInterpolation.bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_INTERPOLATION)
            If IsNull(VntTempo) Then
                TabInterpolation.usEvt = 0
            Else
                TabInterpolation.usEvt = CInt(VntTempo)
            End If
            
            'handle
'            TabBloc.lHandle = TabHandle(i)
'            TabDico(i).lHandle = TabHandle(i)
            TabInterpolation.lHandle = G_lHandleDico
            TabDico(i).lHandle = G_lHandleDico
            TabDico(i).lNumType = i
            TabDico(i).usType = DEVIO_INTERPOLATION
            
            TabInterpolation.bElt1 = True
            
            If (CptPoints > 0) Then
                TabInterpolation.lNbElts = CptPoints
                'pour toutes les valeurs
                For Y = 0 To CptPoints - 1
                    TabInterpolation.dValX = tabPoints(Y).dblX
                    TabInterpolation.dValY = tabPoints(Y).dblY
                    
                    usRetour = DevIODBVBCreateInterpolation(TabInterpolation)
                    If (usRetour <> DEVIO_RETOUR_OK) Then
                        Exit For
                    End If
                    DoEvents
                
                    TabInterpolation.bElt1 = False
                Next Y
            Else
                TabInterpolation.dValX = 0
                TabInterpolation.dValY = 0
                TabInterpolation.lNbElts = 1
                'usRetour = DevIODBVBCreateInterpolation(TabInterpolation)
                usRetour = DevIODBVBCreateInterpolation(TabInterpolation)
                If (usRetour <> DEVIO_RETOUR_OK) Then
                    Exit For
                End If
                DoEvents
            
            End If

            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'affectation de l'adr snmp a chaine_vide
                szAdrSnmp = CHAINE_VIDE
                            
                Call MajTabSnmp(0, 0, usID, DEVIO_INTERPOLATION, TabInterpolation.bSnmp, _
                        szAdrSnmp, TabInterpolation.pszNom, TabInterpolation.pszDescription)
            
                ListMessage.AddItem (DllLoadResString(CLng(5304)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & TabDico(i).szNom)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5304)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & TabDico(i).szNom & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5304)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & TabDico(i).szNom)
                End Select
                Exit For
            End If
            
            ' incremente le handle
            G_lHandleDico = G_lHandleDico + 1
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            
        Next i
    End If
    
    'si pas d'erreur
    If (usRetour = DEVIO_RETOUR_OK) Then
        'renseigner la table dico
        For i = 0 To CptInterpolation - 1
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO) = TabDico(i).usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMEQ_DICO) = 0
            'Maj dans la table dico
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        Next i
        'message
        ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                            DllLoadResString(CLng(5304)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                            & (CptInterpolation))
        ListMessage.AddItem ("=======================================")
    End If
CreationInterpolation = usRetour
End Function

Public Function CreationAbaque()
Dim usRetour As Integer
Dim TabAbaque As DEVIODBABAQUE
Dim TabDico() As TableDico
Dim rstTmp As Recordset
Dim TabObjetAbaque() As TableObjetAbaque
Dim CptObjetAbaque As Long
Dim szAdrSnmp As String
Dim usID As Long
Dim CptAbaque As Long
Dim i As Long
Dim Y As Long
Dim VntTempo As Variant
Dim Texte As String
Dim cpt As Long

    usRetour = 0
    
    ListMessage.AddItem ("=======================================")
    
    'ouvrir la table des abaques
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_ABAQUE)
    CptAbaque = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    If (CptAbaque > 0) Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        CptAbaque = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        
        'ReDim Preserve M_TabSnmp(M_CptSnmp + CptAbaque)
        ReDim Preserve G_TabSnmp(G_CptSnmp + CptAbaque)
        
        ReDim TabDico(CptAbaque)
        For i = 0 To CptAbaque - 1
            'ID
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ID_ABAQUE)
            If IsNull(VntTempo) Then
                usID = 0
            Else
                usID = CLng(VntTempo)
            End If
        
            'lecture de la table des interpolatio appartenant a cet abaque
            Texte = "SELECT * FROM " & TABLE_LNKABAQUE & " WHERE " & _
                    COL_IDSOURCE_LNKABAQUE & "=" & usID
            Set rstTmp = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
            CptObjetAbaque = rstTmp.RecordCount
            If (CptObjetAbaque > 0) Then
                rstTmp.MoveLast
                CptObjetAbaque = rstTmp.RecordCount
                ReDim TabObjetAbaque(CptObjetAbaque)
                rstTmp.MoveFirst
                For Y = 0 To CptObjetAbaque - 1
                    'nom
                    VntTempo = rstTmp(COL_MNEMODESTI_LNKABAQUE)
                    If IsNull(VntTempo) Then
                        TabObjetAbaque(Y).szNom = CHAINE_VIDE
                    Else
                        TabObjetAbaque(Y).szNom = CStr(VntTempo)
                    End If
                    'coeff
                    VntTempo = rstTmp(COL_COEFF_LNKABAQUE)
                    If IsNull(VntTempo) Then
                        TabObjetAbaque(Y).dCoeff = 0
                    Else
                        TabObjetAbaque(Y).dCoeff = CDbl(VntTempo)
                    End If
                    rstTmp.MoveNext
                Next Y
            End If
            rstTmp.Close
            
            'Mnemo
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_ABAQUE)
            If IsNull(VntTempo) Then
                TabDico(i).szNom = CHAINE_VIDE
                TabAbaque.pszNom = CHAINE_VIDE
            Else
                TabDico(i).szNom = CStr(VntTempo)
                TabAbaque.pszNom = CStr(VntTempo)
            End If
            
            'description
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DESCRIPTION_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.pszDescription = CHAINE_VIDE
            Else
                TabAbaque.pszDescription = CStr(VntTempo)
            End If
            
            'OPC
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_OPC_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.bOpc = 0
            Else
                TabAbaque.bOpc = CBool(VntTempo)
            End If
            
            'DDE
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_DDE_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.bDDE = 0
            Else
                TabAbaque.bDDE = CBool(VntTempo)
            End If
           
            'Archive
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_ARCHIVE_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.bArchive = 0
            Else
                TabAbaque.bArchive = CBool(VntTempo)
            End If
            
            'snmp
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_SNMP_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.bSnmp = 0
            Else
                TabAbaque.bSnmp = CBool(VntTempo)
            End If
            
            'Evt
            VntTempo = G_TabProjets(G_IndProjetSelect).RstProjet(COL_EVT_ABAQUE)
            If IsNull(VntTempo) Then
                TabAbaque.usEvt = 0
            Else
                TabAbaque.usEvt = CInt(VntTempo)
            End If
            
            'handle
'            TabBloc.lHandle = TabHandle(i)
'            TabDico(i).lHandle = TabHandle(i)
            TabAbaque.lHandle = G_lHandleDico
            TabDico(i).lHandle = G_lHandleDico
            TabDico(i).lNumType = i
            TabDico(i).usType = DEVIO_ABAQUE
            
            TabAbaque.bElt1 = True
            
            If (CptObjetAbaque > 0) Then
                TabAbaque.lNbElts = CptObjetAbaque
                'pour toutes les valeurs
                For Y = 0 To CptObjetAbaque - 1
                    TabAbaque.dCoeff = TabObjetAbaque(Y).dCoeff
                    TabAbaque.pszNomObjet = TabObjetAbaque(Y).szNom
                    
                    'retrouver le handle de l'objet abaque
                    Texte = "SELECT " & COL_HANDLE_DICO & " FROM " & TABLE_DICO _
                            & " WHERE " & COL_MNEMO_DICO & " = '" & TabAbaque.pszNomObjet & "'"
                    Set rstTmp = _
                    G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(Texte)
                    cpt = rstTmp.RecordCount
                    If (cpt > 0) Then
                        rstTmp.MoveLast
                        TabAbaque.lNumObjet = rstTmp(COL_HANDLE_DICO)
                    End If
                    
                    usRetour = DevIODBVBCreateAbaque(TabAbaque)
                    If (usRetour <> DEVIO_RETOUR_OK) Then
                        Exit For
                    End If
                    DoEvents
                
                    TabAbaque.bElt1 = False
                Next Y
            Else
                TabAbaque.dCoeff = 0
                TabAbaque.pszNomObjet = CHAINE_VIDE
                TabAbaque.lNumObjet = DEVIO_UNSIGNIFIANT
                TabAbaque.lNbElts = 1
                usRetour = DevIODBVBCreateAbaque(TabAbaque)
                If (usRetour <> DEVIO_RETOUR_OK) Then
                    Exit For
                End If
                DoEvents
            
            End If

            'si pas d'erreur
            If (usRetour = DEVIO_RETOUR_OK) Then
                'affectation de l'adr snmp a chaine_vide
                szAdrSnmp = CHAINE_VIDE
                            
                Call MajTabSnmp(0, 0, usID, DEVIO_ABAQUE, TabAbaque.bSnmp, _
                            szAdrSnmp, TabAbaque.pszNom, TabAbaque.pszDescription)
            
                ListMessage.AddItem (DllLoadResString(CLng(5312)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                    & TabDico(i).szNom)
            Else
                'suivant l'erreur
                Select Case usRetour
                
                Case DEVIO_RETOUR_ERROPENFLE
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CHAINE_ESPACE & DllLoadResString(CLng(5312)) & CHAINE_ESPACE _
                                        & CH_GUILEMET & TabDico(i).szNom & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(CLng(5470)))
                Case Else
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(CLng(5001)) & CH_SPACE & CH_2POINTS & CH_SPACE & usRetour & CHAINE_ESPACE _
                                        & DllLoadResString(CLng(5312)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                        & TabDico(i).szNom)
                End Select
                Exit For
            End If
            
            ' incremente le handle
            G_lHandleDico = G_lHandleDico + 1
            DoEvents
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
            
        Next i
    End If
    
    'si pas d'erreur
    If (usRetour = DEVIO_RETOUR_OK) Then
        'renseigner la table dico
        For i = 0 To CptAbaque - 1
            'On enregistre le nouveau
            Set G_TabProjets(G_IndProjetSelect).RstProjet = _
            G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(TABLE_DICO)
            G_TabProjets(G_IndProjetSelect).RstProjet.AddNew
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_MNEMO_DICO) = TabDico(i).szNom
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_HANDLE_DICO) = TabDico(i).lHandle
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_TYPE_DICO) = TabDico(i).usType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO) = TabDico(i).lNumType
            G_TabProjets(G_IndProjetSelect).RstProjet(COL_NUMTYPE_DICO) = 0
            'Maj dans la table dico
            G_TabProjets(G_IndProjetSelect).RstProjet.Update
        Next i
        'message
        ListMessage.AddItem (DllLoadResString(CLng(5175)) & _
                            DllLoadResString(CLng(5312)) & CH_SPACE & CH_2POINTS & CH_SPACE _
                            & (CptAbaque))
        ListMessage.AddItem ("=======================================")
    End If
CreationAbaque = usRetour
End Function

Public Function CreationDicoTXT(szFile As String)
Dim szReq As String
Dim rs As Recordset
Dim lCount As Long
Dim lIndex As Long
Dim iIndex As Integer
Dim szHandle As String
Dim szMnemoLong As String
Dim szMnemo As String
Dim szType As String
Dim szNumType As String

    On Error GoTo ErrorOpenFile
    Open szFile For Output Shared As #1
    On Error GoTo 0

    szReq = SELECTFROM & TABLE_DICO & ORDERBY & COL_HANDLE_DICO
    Set rs = G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    lCount = rsCount(rs)
    
    If lCount > 0 Then
        For lIndex = 1 To lCount
            szMnemo = rs(COL_MNEMO_DICO)
            
            szHandle = CStr(rs(COL_HANDLE_DICO))
            For iIndex = Len(CStr(rs(COL_HANDLE_DICO))) + 1 To 10
                szHandle = "0" & szHandle
            Next iIndex
            
            If szMnemo <> MNEMO_DICO_SUPPRIME Then
                
                szNumType = CStr(rs(COL_NUMTYPE_DICO))
                For iIndex = Len(CStr(rs(COL_NUMTYPE_DICO))) + 1 To 6
                    szNumType = "0" & szNumType
                Next iIndex
                
                Select Case rs(COL_TYPE_DICO)
                Case DEVIO_CHANNEL_INTERFACE
                    szType = "canal Interface"
                    szMnemoLong = szMnemo
                Case DEVIO_CHANNEL_PARAMETERS
                    szType = "canal parameters"
                    szMnemoLong = szMnemo
                Case DEVIO_BOARD
                    szType = "board"
                    szMnemoLong = szMnemo
                Case DEVIO_CHANNEL
                    szType = "canal"
                    szMnemoLong = szMnemo
                Case DEVIO_EQUIPMENT_INTERFACE
                    szType = "equipment interface"
                    szMnemoLong = szMnemo
                Case DEVIO_EQUIPMENT
                    szType = "equipment"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_BLOC
                    szType = "bloc"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_BOOL
                    szType = "bool"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_BYTE
                    szType = "byte"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_UCHAR
                    szType = "uchar"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_CHAR
                    szType = "char"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_USHORT
                    szType = "ushort"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_SHORT
                    szType = "short"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_UINT
                    szType = "uint"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_INT
                    szType = "int"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_ULONG
                    szType = "ulong"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_LONG
                    szType = "long"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_FLOAT
                    szType = "float"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_DOUBLE
                    szType = "double"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_ARRAY
                    szType = "array"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_STRUCTURE
                    szType = "structure"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_STRING
                    szType = "string"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_DAY_TIME
                    szType = "day Time"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_HISTORICAL
                    szType = "historical"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_FILE
                    szType = "file"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_PHYSICAL
                    szType = "physical"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_LOGICAL
                    szType = "logical"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_ALARM
                    szType = "alarm"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_COUNTER
                    szType = "counter"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_DATA_CHRONOMETER
                    szType = "chronometer"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_TASK
                    szType = "task"
                    szMnemoLong = szMnemo
                Case DEVIO_GROUP
                    szType = "group"
                    szMnemoLong = GetLongMnemo(rs(COL_NUMEQ_DICO), szMnemo)
                Case DEVIO_SCRIPT
                    szType = "script"
                    szMnemoLong = szMnemo
                Case DEVIO_GROUP_CONTEXT
                    szType = "context group"
                    szMnemoLong = szMnemo
                Case DEVIO_CURVE_XY
                    szType = "interpolation"
                    szMnemoLong = szMnemo
                Case DEVIO_CURVE_XYZ
                    szType = "abaque"
                    szMnemoLong = szMnemo
                Case Else
                    szType = ""
                    szMnemoLong = ""
                End Select
                
                Print #1, szHandle & Chr(9) & szMnemoLong & Chr(9) & szMnemo & Chr(9) & szType & Chr(9) & rs(COL_TYPE_DICO) & Chr(9) & szNumType & Chr(13)
            Else
                Print #1, szHandle & Chr(13)
            End If
            
            rs.MoveNext
        Next lIndex
    End If


    Close #1

    GoTo EndFunction
    
ErrorOpenFile:

EndFunction:

End Function

Public Function CreationApplExt()
Dim szReq As String
Dim iCount As Integer
Dim iIndex As Integer
Dim iObject As Integer
Dim szMessage As String
Dim iReturn As Integer
Dim oObject As Object

    ListMessage.AddItem ("=======================================")

    'verif si le projet possede des applications (distinctes)
    szReq = "SELECT DISTINCT " & COL_APPL_ACTIVEX & " FROM " & TDB_APPLEXT
    Set G_TabProjets(G_IndProjetSelect).RstProjet = _
        G_TabProjets(G_IndProjetSelect).DbProjet.OpenRecordset(szReq)
    iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
    
    If iCount > 0 Then
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveLast
        iCount = G_TabProjets(G_IndProjetSelect).RstProjet.RecordCount
        G_TabProjets(G_IndProjetSelect).RstProjet.MoveFirst
        
        For iIndex = 1 To iCount
            'recup de l'indice de l'objet
            iObject = ApplExtCreateObject(G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX), False)
            
            If iObject < G_TabProjets(G_IndProjetSelect).iCountApplExt Then
                Set oObject = G_TabProjets(G_IndProjetSelect).sListApplExt(iObject).oActiveX
            
                'utilisation de l'objet
                On Error GoTo ErrorObject
                iReturn = oObject.DevioApplExtCompile(G_TabProjets(G_IndProjetSelect).szRepCompile, szMessage)
                On Error GoTo 0
                
                'erreur de compilation gerees par: message ou code retour d'erreur
                'si il y a un message d'erreur: c'est qu'il y a eu une erreur
                If szMessage <> "" Then
                    'message d'erreur
                    ListMessage.AddItem (DllLoadResString(5001) & CHAINE_ESPACE & DllLoadResString(5635) & CHAINE_ESPACE _
                                        & CH_GUILEMET & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX) & CH_GUILEMET & CHAINE_ESPACE _
                                        & CH_SPACE & CH_2POINTS & CH_SPACE & szMessage)
                                        
                    iReturn = DEVIO_RETOUR_NO_OK
                    
                    'sortie
                    Exit For
                    
                Else
                    'selon le retour
                    Select Case iReturn
                        Case DEVIO_RETOUR_OK
                            'compilation application OK
                            ListMessage.AddItem (DllLoadResString(5635) & CH_SPACE & CH_2POINTS & CH_SPACE & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX))
                            
                        Case DEVIO_RETOUR_ERROPENFLE
                            'message d'erreur
                            ListMessage.AddItem (DllLoadResString(5001) & CHAINE_ESPACE & DllLoadResString(5635) & CHAINE_ESPACE _
                                                & CH_GUILEMET & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX) & CH_GUILEMET & CHAINE_ESPACE _
                                                & CH_SPACE & CH_2POINTS & CH_SPACE & DllLoadResString(5470))
                            
                            'sortie
                            Exit For
                            
                        Case Else
                            'message d'erreur
                            ListMessage.AddItem (DllLoadResString(5001) & CH_SPACE & CH_2POINTS & CH_SPACE & iReturn & CHAINE_ESPACE _
                                                & DllLoadResString(5635) & CH_SPACE & CH_2POINTS & CH_SPACE _
                                                & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX))
                            
                            'sortie
                            Exit For
                            
                    End Select
                End If
                
                
            Else
                'probleme createobject
                iReturn = DEVIO_RETOUR_NO_OK
                
                ListMessage.AddItem (DllLoadResString(5635) & CH_GUILEMET & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX) & CH_GUILEMET & DllLoadResString(5636))
                
                'sortie du for car compilation incorrecte
                Exit For
            End If
            
            G_TabProjets(G_IndProjetSelect).RstProjet.MoveNext
        Next iIndex
        
    End If
    
    
    
    GoTo NoErrorObject
    
    
ErrorObject:
    'probleme appel objet
    iReturn = DEVIO_RETOUR_NO_OK
    
    ListMessage.AddItem (DllLoadResString(5635) & CH_GUILEMET & G_TabProjets(G_IndProjetSelect).RstProjet(COL_APPL_ACTIVEX) & CH_GUILEMET & DllLoadResString(5637))
    
NoErrorObject:
    If iReturn = DEVIO_RETOUR_OK Then
        ListMessage.AddItem (DllLoadResString(5634) & iCount)
    End If
    
    ListMessage.AddItem ("=======================================")

    
    CreationApplExt = iReturn

End Function

Public Sub Timer1_Timer()
    Me.Timer1.Enabled = False
    Call CreationBDTR
    Me.BtFermer.Enabled = True
    'on va a la fin de la liste
    Me.ListMessage.ListIndex = Me.ListMessage.ListCount - 1
End Sub



