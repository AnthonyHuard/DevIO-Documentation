Attribute VB_Name = "Variables"
Option Explicit

Public sEquipmentWork As S_IHM_EQUIPMENT

Public G_bAbout As Boolean

Public G_CommonDialogInitDir As String

Public G_CheminBaseGen As String
Public G_CheminBaseOri As String
Public G_CheminFicZip As String
Public G_ExtFicZip As String

Public G_CheminFicLogo As String

Public G_szApplicationTitle As String

Public G_DbDevioStudio As Database
Public G_RstDevioStudio As Recordset

Public G_iVersionDB As Integer

Public G_TabProjets(MAX_PROJET_OUV_DEV) As Projets
Public G_ComptProjet As Integer
Public G_IndProjetSelect As Integer
Public G_CheminIconBt As String
Public imIcones As ListImages
Public G_TabCanaux(MAX_EQ_CANAUX) As TableType
Public G_TabParamCanaux(MAX_EQ_CANAUX) As TableType
Public G_TabConnection(MAX_EQ_CANAUX) As String
Public G_szInterfEq As String
Public G_szDir As String
Public G_szDonneesSel As String
Public G_szTabDonneesSel() As String
Public G_CptTabDonneesSel As Long

Public G_lHandleDico As Long
Public G_szFiltreSup As String
Public G_usModeListeEntite As Integer
Public G_szTypeEntite As String

Public G_szDate As String

Public sSchedule As S_SCHEDULE

Public G_CptTrigger As Long
Public G_TableTrigger() As TableTrigger

Public G_CptLnkHisto As Long
Public G_TableLnkHisto() As TableLnkHisto
Public G_IdLnkHisto As Long

Public G_szNomTablePoints As String
Public G_szLibelleX As String
Public G_szLibelleY As String

Public G_usFctDevioStudio As Integer
Public G_bNoLogin As Boolean
Public G_bNoLogo As Boolean
Public G_bRdsStudio As Boolean
Public G_bDebug As Boolean
Public G_bWindowClasic As Boolean

Public G_szValeur As String
Public G_bAffListeEvt As Boolean
Public G_lFreqLecture As Long

Public G_NbEltListeSurv As Long
Public G_TabListeSurv() As TableListeEntite
Public G_IndTabListeSurv As Long
Public G_TypeAff As Integer
Public G_bAffEvt As Boolean

Public G_TabFamilleEvt(256) As Boolean

Public G_szScenarioSelect As String
Public G_szDescScenarioSelect As String
Public G_szSaveScenarioSelect As String

Public G_bFiltreEntite As Boolean

Public G_NbEltListeFiltreEntite As Long
Public G_TabListeFiltreEntite() As TableListeEntite

Public G_MaxProjetOuvert As Integer

Public G_bAppelFrmListeEntite As Boolean

Public G_ParamCanalAvance As TableParamCanalAvance

Public G_TabInit(MAX_ENTITE) As TableInit

Public G_lIDEqListeEntite As Long

Public G_bRestore As Boolean

Public G_ulTaskParamID As Long

Public SERVER As String
Public CARTES As String
Public INTERFCANAL As String
Public CANAL As String
Public PARAMCANAL As String
Public INTERFEQ As String
Public EQ As String
Public BLOC As String
Public DONNEES As String
Public DONNEES_E As String
Public DONNEES_S As String
Public DONNEES_ES As String
Public HISTO As String
Public FICHIERS As String
Public DATATION As String
Public VAR As String
Public VAR_LOG As String
Public VAR_ALARM As String
Public VAR_CHRONO As String
Public VAR_COMPT As String
Public VAR_PHYS As String
Public VAR_SCRIPT As String
Public VAR_TACHE As String
Public UF As String
Public CONTEXTE As String
Public ALGORITHME As String
Public INTERPOLATION As String
Public ABAQUE As String
Public VAR_EQ As String
Public UF_EQ As String
Public TASK_INHIBITION As String
Public TASK_PROGRAM As String
Public TASK_SCRIPT As String
Public TASK_CONNECTION As String
Public TASK_ACQUISITION As String
Public APPLEXT As String

Public G_bFrmCalendarValider As Boolean

Public G_TabSnmp() As TableSnmp
Public G_CptSnmp As Long

Public G_iCompileFull As Integer
Public G_iCompileDico As Integer
Public G_iCompileValue As Integer

Public G_bNouveauProjet As Boolean
