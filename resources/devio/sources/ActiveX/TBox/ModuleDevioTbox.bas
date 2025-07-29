Attribute VB_Name = "ModuleDevioTbox"
Option Explicit


'CONSTANTES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''

'langue par défaut
Public Const DEF_LANGUAGE = FR_LANGUAGE


'type d'equipement
Public Const TCOMMDEV_TBOX = "T-Box"
Public Const TCOMMDEV_TLOG = "T-Log"
Public Const TCOMMDEV_RM = "RM-xx series"
Public Const TCOMMDEV_LP = "Generic (JBus)"
Public Const IDX_TCOMMDEV_TBOX = 0
Public Const IDX_TCOMMDEV_TLOG = 1
Public Const IDX_TCOMMDEV_RM = 2
Public Const IDX_TCOMMDEV_LP = 3
Public Const ADR_EQ_TCOMMDEV_LP = "EQ_LP"
Public Const ADR_EQ_TCOMMDEV_FLOCOM = "EQ_FLOCOM"
Public Const ADR_EQ_TCOMMDEV_TBOXLP = "EQ_TBOXLP"
Public Const ADR_EQ_TCOMMDEV_TBOXLP300 = "EQ_TBOXLP300"
Public Const ADR_EQ_TCOMMDEV_TBOX = "EQ_TBOX"
Public Const ADR_EQ_TCOMMDEV_TBOX50 = ADR_EQ_TCOMMDEV_TBOX & "50"
Public Const ADR_EQ_TCOMMDEV_TBOX100 = ADR_EQ_TCOMMDEV_TBOX & "100"
Public Const ADR_EQ_TCOMMDEV_TBOX300 = ADR_EQ_TCOMMDEV_TBOX & "300"
Public Const ADR_EQ_TCOMMDEV_TLOG = "EQ_TLOG"
Public Const ADR_EQ_TCOMMDEV_TLOG100 = ADR_EQ_TCOMMDEV_TLOG & "100"
Public Const ADR_EQ_TCOMMDEV_TLOG200 = ADR_EQ_TCOMMDEV_TLOG & "200"
Public Const ADR_EQ_TCOMMDEV_RM = "EQ_RM"
Public Const ADR_EQ_TCOMMDEV_RM10 = ADR_EQ_TCOMMDEV_RM & "10"


'ADRESSES

'JBus
'Public Const TCOMM_IO_DIGITAL = "DIGITAL"
'Public Const TCOMM_IO_ANALOG16 = "ANALOG 16"
'Public Const TCOMM_IO_ANALOG32 = "ANALOG 32"
Public Const IDX_IO_DIGITAL = 0
Public Const IDX_IO_ANALOG16 = 1
Public Const IDX_IO_ANALOG32 = 2
Public Const ADR_TCOMM_IO_DIGITAL = "TCOMM_IO_DIGITAL"
Public Const ADR_TCOMM_IO_ANA16 = "TCOMM_IO_ANA16"
Public Const ADR_TCOMM_IO_ANA32 = "TCOMM_IO_ANA32"

Public Const IDX_HISTO_DIGITAL = 0
Public Const IDX_HISTO_ANALOG = 1
Public Const IDX_HISTO_SAMPLING = 2
Public Const IDX_HISTO_STATE = 3
Public Const IDX_HISTO_RETRIEVE = 4
Public Const IDX_HISTO_NUMBER = 5
Public Const ADR_HISTO_DIGITAL = "HISTO_DIG"
Public Const ADR_HISTO_ANALOG = "HISTO_ANA"
Public Const ADR_HISTO_SAMPLING = "SAMPLING"
Public Const ADR_HISTO_STATE = "DOWNLOAD_STATE"
Public Const ADR_HISTO_RETRIEVE = "DOWNLOAD_RETRIEVE_RECORDS"
Public Const ADR_HISTO_NUMBER = "DOWNLOAD_NUMBER_OF_RECORDS"

Public Const ADR_SYNCHRO = "SYNCHRONIZATION"


Public Const CH_IODIG = "IODIG_"
Public Const CH_IOANA = "IOANA_"

'TBox
Public Const TBOX_IODIG_IO = CH_IODIG & "IO" '(TBOX_IODIG_BASE+0) // IOD (I/O)
Public Const TBOX_IODIG_I4M = CH_IODIG & "I4M" '(TBOX_IODIG_BASE+1) // Test 4mA (by CPU)
Public Const TBOX_IODIG_DIR = CH_IODIG & "DIR" '(TBOX_IODIG_BASE+2) // DIR (Internal Register)
Public Const TBOX_IODIG_DTI = CH_IODIG & "DTI" '(TBOX_IODIG_BASE+3) // DTI (Timer Status)
Public Const TBOX_IODIG_DCN = CH_IODIG & "DCN" '(TBOX_IODIG_BASE+4) // DCN (Counter Status)
Public Const TBOX_IODIG_SPE = CH_IODIG & "SPE" '(TBOX_IODIG_BASE+5) // SPE (Digital Special Register)
Public Const TBOX_IODIG_STD = CH_IODIG & "STD" '(TBOX_IODIG_BASE+6) // STD (Storage Digital Register)
Public Const TBOX_IOANA_IOB = CH_IOANA & "IOB" '(TBOX_IOANA_BASE+0) // IOB (8-bits I/O)
Public Const TBOX_IOANA_I4M = CH_IOANA & "I4M" '(TBOX_IOANA_BASE+1) // I4M (8-bits I/O with 4-20 conversion done by CPU)
Public Const TBOX_IOANA_IOW = CH_IOANA & "IOW" '(TBOX_IOANA_BASE+2) // IOW (16-bits I/O)
Public Const TBOX_IOANA_AIR = CH_IOANA & "AIR" '(TBOX_IOANA_BASE+3) // AIR (Internal Register)
Public Const TBOX_IOANA_ATP = CH_IOANA & "ATP" '(TBOX_IOANA_BASE+4) // ATP (Timer Preset)
Public Const TBOX_IOANA_ACP = CH_IOANA & "ACP" '(TBOX_IOANA_BASE+5) // ACP (Counter Preset)
Public Const TBOX_IOANA_ATV = CH_IOANA & "ATV" '(TBOX_IOANA_BASE+6) // ATV (Timer Value)
Public Const TBOX_IOANA_ACV = CH_IOANA & "ACV" '(TBOX_IOANA_BASE+7) // ACV (Counter Value)
Public Const TBOX_IOANA_ECH = CH_IOANA & "ECH" '(TBOX_IOANA_BASE+8) // ECH (Sampling Table. Last sample stored)
Public Const TBOX_IOANA_SPE = CH_IOANA & "SPE" '(TBOX_IOANA_BASE+9) // SPE (Special Register)
Public Const TBOX_IOANA_STO = CH_IOANA & "STO" '(TBOX_IOANA_BASE+10) // STO (Storage Word Register)
Public Const TBOX_IOANA_STB = CH_IOANA & "STB" '(TBOX_IOANA_BASE+11) // STB (Storage Byte Register)
Public Const TBOX_IOANA_TOT = CH_IOANA & "TOT" '(TBOX_IOANA32_BASE+0) // TOT (Totalisator. 32-bits counter).
Public Const TBOX_IOANA_FLT = CH_IOANA & "FLT" '(TBOX_IOANA32_BASE+1) // FLT (Floating Point Register)
Public Const IDX_TBOX_IODIG_IO = 0 '(TBOX_IODIG_BASE+0) // IOD (I/O)
Public Const IDX_TBOX_IODIG_I4M = 1 '(TBOX_IODIG_BASE+1) // Test 4mA (by CPU)
Public Const IDX_TBOX_IODIG_DIR = 2 '(TBOX_IODIG_BASE+2) // DIR (Internal Register)
Public Const IDX_TBOX_IODIG_DTI = 3 '(TBOX_IODIG_BASE+3) // DTI (Timer Status)
Public Const IDX_TBOX_IODIG_DCN = 4 '(TBOX_IODIG_BASE+4) // DCN (Counter Status)
Public Const IDX_TBOX_IODIG_SPE = 5 '(TBOX_IODIG_BASE+5) // SPE (Digital Special Register)
Public Const IDX_TBOX_IODIG_STD = 6 '(TBOX_IODIG_BASE+6) // STD (Storage Digital Register)
Public Const IDX_TBOX_IOANA_IOB = 7 '(TBOX_IOANA_BASE+0) // IOB (8-bits I/O)
Public Const IDX_TBOX_IOANA_I4M = 8 '(TBOX_IOANA_BASE+1) // I4M (8-bits I/O with 4-20 conversion done by CPU)
Public Const IDX_TBOX_IOANA_IOW = 9 '(TBOX_IOANA_BASE+2) // IOW (16-bits I/O)
Public Const IDX_TBOX_IOANA_AIR = 10 '(TBOX_IOANA_BASE+3) // AIR (Internal Register)
Public Const IDX_TBOX_IOANA_ATP = 11 '(TBOX_IOANA_BASE+4) // ATP (Timer Preset)
Public Const IDX_TBOX_IOANA_ACP = 12 '(TBOX_IOANA_BASE+5) // ACP (Counter Preset)
Public Const IDX_TBOX_IOANA_ATV = 13 '(TBOX_IOANA_BASE+6) // ATV (Timer Value)
Public Const IDX_TBOX_IOANA_ACV = 14 '(TBOX_IOANA_BASE+7) // ACV (Counter Value)
Public Const IDX_TBOX_IOANA_ECH = 15 '(TBOX_IOANA_BASE+8) // ECH (Sampling Table. Last sample stored)
Public Const IDX_TBOX_IOANA_SPE = 16 '(TBOX_IOANA_BASE+9) // SPE (Special Register)
Public Const IDX_TBOX_IOANA_STO = 17 '(TBOX_IOANA_BASE+10) // STO (Storage Word Register)
Public Const IDX_TBOX_IOANA_STB = 18 '(TBOX_IOANA_BASE+11) // STB (Storage Byte Register)
Public Const IDX_TBOX_IOANA_TOT = 19 '(TBOX_IOANA32_BASE+0) // TOT (Totalisator. 32-bits counter).
Public Const IDX_TBOX_IOANA_FLT = 20 '(TBOX_IOANA32_BASE+1) // FLT (Floating Point Register)
Public Const ADR_TBOX_IODIG_IO = "TBOX_IODIG_IO" '(TBOX_IODIG_BASE+0) // IOD (I/O)
Public Const ADR_TBOX_IODIG_I4M = "TBOX_IODIG_I4M" '(TBOX_IODIG_BASE+1) // Test 4mA (by CPU)
Public Const ADR_TBOX_IODIG_DIR = "TBOX_IODIG_DIR" '(TBOX_IODIG_BASE+2) // DIR (Internal Register)
Public Const ADR_TBOX_IODIG_DTI = "TBOX_IODIG_DTI" '(TBOX_IODIG_BASE+3) // DTI (Timer Status)
Public Const ADR_TBOX_IODIG_DCN = "TBOX_IODIG_DCN" '(TBOX_IODIG_BASE+4) // DCN (Counter Status)
Public Const ADR_TBOX_IODIG_SPE = "TBOX_IODIG_SPE" '(TBOX_IODIG_BASE+5) // SPE (Digital Special Register)
Public Const ADR_TBOX_IODIG_STD = "TBOX_IODIG_STD" '(TBOX_IODIG_BASE+6) // STD (Storage Digital Register)
Public Const ADR_TBOX_IOANA_IOB = "TBOX_IOANA_IOB" '(TBOX_IOANA_BASE+0) // IOB (8-bits I/O)
Public Const ADR_TBOX_IOANA_I4M = "TBOX_IOANA_I4M" '(TBOX_IOANA_BASE+1) // I4M (8-bits I/O with 4-20 conversion done by CPU)
Public Const ADR_TBOX_IOANA_IOW = "TBOX_IOANA_IOW" '(TBOX_IOANA_BASE+2) // IOW (16-bits I/O)
Public Const ADR_TBOX_IOANA_AIR = "TBOX_IOANA_AIR" '(TBOX_IOANA_BASE+3) // AIR (Internal Register)
Public Const ADR_TBOX_IOANA_ATP = "TBOX_IOANA_ATP" '(TBOX_IOANA_BASE+4) // ATP (Timer Preset)
Public Const ADR_TBOX_IOANA_ACP = "TBOX_IOANA_ACP" '(TBOX_IOANA_BASE+5) // ACP (Counter Preset)
Public Const ADR_TBOX_IOANA_ATV = "TBOX_IOANA_ATV" '(TBOX_IOANA_BASE+6) // ATV (Timer Value)
Public Const ADR_TBOX_IOANA_ACV = "TBOX_IOANA_ACV" '(TBOX_IOANA_BASE+7) // ACV (Counter Value)
Public Const ADR_TBOX_IOANA_ECH = "TBOX_IOANA_ECH" '(TBOX_IOANA_BASE+8) // ECH (Sampling Table. Last sample stored)
Public Const ADR_TBOX_IOANA_SPE = "TBOX_IOANA_SPE" '(TBOX_IOANA_BASE+9) // SPE (Special Register)
Public Const ADR_TBOX_IOANA_STO = "TBOX_IOANA_STO" '(TBOX_IOANA_BASE+10) // STO (Storage Word Register)
Public Const ADR_TBOX_IOANA_STB = "TBOX_IOANA_STB" '(TBOX_IOANA_BASE+11) // STB (Storage Byte Register)
Public Const ADR_TBOX_IOANA_TOT = "TBOX_IOANA_TOT" '(TBOX_IOANA32_BASE+0) // TOT (Totalisator. 32-bits counter).
Public Const ADR_TBOX_IOANA_FLT = "TBOX_IOANA_FLT" '(TBOX_IOANA32_BASE+1) // FLT (Floating Point Register)

'TLog200
Public Const TLOG200_IODIG_IN = CH_IODIG & "IN" '(TLOG200_IODIG_BASE+0) // Inputs
Public Const TLOG200_IODIG_OUT = CH_IODIG & "OUT" '(TLOG200_IODIG_BASE+1) // Outputs
Public Const TLOG200_IODIG_SPE = CH_IODIG & "SPE" '(TLOG200_IODIG_BASE+2) // SPE       Special
Public Const TLOG200_IOANA_PMOY = CH_IOANA & "PMOY" '(TLOG200_IOANA_BASE+0) // Pressions moyennes
Public Const TLOG200_IOANA_PMIN = CH_IOANA & "PMIN" '(TLOG200_IOANA_BASE+1) // Pressions min
Public Const TLOG200_IOANA_PMAX = CH_IOANA & "PMAX" '(TLOG200_IOANA_BASE+2) // Pressions max
Public Const TLOG200_IOANA_FLOW = CH_IOANA & "FLOW" '(TLOG200_IOANA_BASE+3) // Debits
Public Const TLOG200_IOANA_PUNIT = CH_IOANA & "PUNIT" '(TLOG200_IOANA_BASE+4) // Unités echelle pressions
Public Const TLOG200_IOANA_FUNIT = CH_IOANA & "FUNIT" '(TLOG200_IOANA_BASE+5) // Unités echelle debits
Public Const TLOG200_IOANA_IUNIT = CH_IOANA & "IUNIT" '(TLOG200_IOANA_BASE+6) // Unités echelle index
Public Const TLOG200_IOANA_SPE = CH_IOANA & "SPE" '(TLOG200_IOANA_BASE+7) // SPE       Special
Public Const TLOG200_IOANA_INDEX = CH_IOANA & "INDEX" '(TLOG200_IOANA32_BASE+0) // Index
Public Const TLOG200_IOANA_PSCALE = CH_IOANA & "PSCALE" '(TLOG200_IOANA32_BASE+1) // Facteur echelle pressions
Public Const TLOG200_IOANA_FSCALE = CH_IOANA & "FSCALE" '(TLOG200_IOANA32_BASE+2) // Facteur echelle debits
Public Const TLOG200_IOANA_ISCALE = CH_IOANA & "ISCALE" '(TLOG200_IOANA32_BASE+3) // Facteur echelle index
Public Const TLOG200_IOANA_SYNC = CH_IOANA & "SYNC" '(TLOG200_IOANA32_BASE+4) // Facteur echelle pressions
Public Const IDX_T200_IODIG_IN = 0 '(TLOG200_IODIG_BASE+0) // Inputs
Public Const IDX_T200_IODIG_OUT = 1 '(TLOG200_IODIG_BASE+1) // Outputs
Public Const IDX_T200_IODIG_SPE = 2 '(TLOG200_IODIG_BASE+2) // SPE       Special
Public Const IDX_T200_IOANA_PMOY = 3 '(TLOG200_IOANA_BASE+0) // Pressions moyennes
Public Const IDX_T200_IOANA_PMIN = 4 '(TLOG200_IOANA_BASE+1) // Pressions min
Public Const IDX_T200_IOANA_PMAX = 5 '(TLOG200_IOANA_BASE+2) // Pressions max
Public Const IDX_T200_IOANA_FLOW = 6 '(TLOG200_IOANA_BASE+3) // Debits
Public Const IDX_T200_IOANA_PUNIT = 7 '(TLOG200_IOANA_BASE+4) // Unités echelle pressions
Public Const IDX_T200_IOANA_FUNIT = 8 '(TLOG200_IOANA_BASE+5) // Unités echelle debits
Public Const IDX_T200_IOANA_IUNIT = 9 '(TLOG200_IOANA_BASE+6) // Unités echelle index
Public Const IDX_T200_IOANA_SPE = 10 '(TLOG200_IOANA_BASE+7) // SPE       Special
Public Const IDX_T200_IOANA_INDEX = 11 '(TLOG200_IOANA32_BASE+0) // Index
Public Const IDX_T200_IOANA_PSCALE = 12 '(TLOG200_IOANA32_BASE+1) // Facteur echelle pressions
Public Const IDX_T200_IOANA_FSCALE = 13 '(TLOG200_IOANA32_BASE+2) // Facteur echelle debits
Public Const IDX_T200_IOANA_ISCALE = 14 '(TLOG200_IOANA32_BASE+3) // Facteur echelle index
Public Const IDX_T200_IOANA_SYNC = 15 '(TLOG200_IOANA32_BASE+4) // Facteur echelle pressions
Public Const ADR_T200_IODIG_IN = "TLOG200_IODIG_IN" '(TLOG200_IODIG_BASE+0) // Inputs
Public Const ADR_T200_IODIG_OUT = "TLOG200_IODIG_OUT" '(TLOG200_IODIG_BASE+1) // Outputs
Public Const ADR_T200_IODIG_SPE = "TLOG200_IODIG_SPE" '(TLOG200_IODIG_BASE+2) // SPE       Special
Public Const ADR_T200_IOANA_PMOY = "TLOG200_IOANA_PMOY" '(TLOG200_IOANA_BASE+0) // Pressions moyennes
Public Const ADR_T200_IOANA_PMIN = "TLOG200_IOANA_PMIN" '(TLOG200_IOANA_BASE+1) // Pressions min
Public Const ADR_T200_IOANA_PMAX = "TLOG200_IOANA_PMAX" '(TLOG200_IOANA_BASE+2) // Pressions max
Public Const ADR_T200_IOANA_FLOW = "TLOG200_IOANA_FLOW" '(TLOG200_IOANA_BASE+3) // Debits
Public Const ADR_T200_IOANA_PUNIT = "TLOG200_IOANA_PUNIT" '(TLOG200_IOANA_BASE+4) // Unités echelle pressions
Public Const ADR_T200_IOANA_FUNIT = "TLOG200_IOANA_FUNIT" '(TLOG200_IOANA_BASE+5) // Unités echelle debits
Public Const ADR_T200_IOANA_IUNIT = "TLOG200_IOANA_IUNIT" '(TLOG200_IOANA_BASE+6) // Unités echelle index
Public Const ADR_T200_IOANA_SPE = "TLOG200_IOANA_SPE" '(TLOG200_IOANA_BASE+7) // SPE       Special
Public Const ADR_T200_IOANA_INDEX = "TLOG200_IOANA_INDEX" '(TLOG200_IOANA32_BASE+0) // Index
Public Const ADR_T200_IOANA_PSCALE = "TLOG200_IOANA_PSCALE" '(TLOG200_IOANA32_BASE+1) // Facteur echelle pressions
Public Const ADR_T200_IOANA_FSCALE = "TLOG200_IOANA_FSCALE" '(TLOG200_IOANA32_BASE+2) // Facteur echelle debits
Public Const ADR_T200_IOANA_ISCALE = "TLOG200_IOANA_ISCALE" '(TLOG200_IOANA32_BASE+3) // Facteur echelle index
Public Const ADR_T200_IOANA_SYNC = "TLOG200_IOANA_SYNC" '(TLOG200_IOANA32_BASE+4) // Facteur echelle pressions

'RM-xx Series
Public Const RM_IODIG_IN = CH_IODIG & "IN" '(RM_IODIG_BASE+0)
Public Const RM_IODIG_OUT = CH_IODIG & "OUT" '(RM_IODIG_BASE+1)
Public Const RM_IODIG_INPOSRST = CH_IODIG & "INPOSRST" '(RM_IODIG_BASE+2)
Public Const RM_IOANA_IN = CH_IOANA & "IN" '(RM_IOANA_BASE+0)
Public Const IDX_RM_IODIG_IN = 0 '(RM_IODIG_BASE+0)
Public Const IDX_RM_IODIG_OUT = 1 '(RM_IODIG_BASE+1)
Public Const IDX_RM_IODIG_INPOSRST = 2 '(RM_IODIG_BASE+2)
Public Const IDX_RM_IOANA_IN = 3 '(RM_IOANA_BASE+0)
Public Const ADR_RM_IODIG_IN = "RM_IODIG_IN" '(RM_IODIG_BASE+0)
Public Const ADR_RM_IODIG_OUT = "RM_IODIG_OUT" '(RM_IODIG_BASE+1)
Public Const ADR_RM_IODIG_INPOSRST = "RM_IODIG_INPOSRST" '(RM_IODIG_BASE+2)
Public Const ADR_RM_IOANA_IN = "RM_IOANA_IN" '(RM_IOANA_BASE+0)

'donnees particulieres
Public Const ADR_TIME = "TIME"
Public Const ADR_ALARMS = "ALARMS"
Public Const ADR_END_DATA_UNIT = "[0]"
Public Const PARAM_TBOX_HISTO = "INTER_SEND_FOR_OPCDA "

Public Const NB_ALERT_ELEMENTS = 80

'Public Const SINGLE_WRITE_PARAMETER = "-SINGLEWRITE"

'tailles maxi
'Public Const LEN_STATION = 3
Public Const LEN_USER = 8
'Public Const LEN_PWD = 5
'Public Const LEN_OFFSET_ADDRESS = 5
'Public Const LEN_REGISTRE = 5
Public Const LEN_MODEM = 1
Public Const LEN_TEMPO_HISTO_TBOX = 5

Public Const MAX_STATION = 255
Public Const MAX_PWD = 65535
Public Const MAX_JBUS_ADDRESS = 65535
Public Const MAX_OFFSET = 65535
Public Const MAX_REGISTER = 65535
Public Const MAX_ALERT = 255
Public Const MAX_HISTO = MAX_USHORT
Public Const MAX_SAMPLING = 64
Public Const SIZEOF_INT = 4

'mots cles
Public Const ARG_TYPE = "TYPE"
Public Const ARG_GAP = "INTER_FRAME_GAP"

'formats
Public Const IDX_SHORT = 0
Public Const IDX_USHORT = 1
Public Const IDX_INT = 2
Public Const IDX_UINT = 3
Public Const IDX_LONG = 4
Public Const IDX_ULONG = 5
Public Const IDX_FLOAT = 6
Public Const IDX_BOOL = 7
Public Const IDX_HISTO_LONG = 0
Public Const IDX_HISTO_ULONG = 1
Public Const IDX_HISTO_FLOAT = 2


'VARIABLES ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''


Public G_szTypeEquipment As String


'STRUCTURES '''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''



'FONCTIONS ''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''''
Public Function LoadComboEquipment(ComboEquipment As ComboBox)

    'famille d'equipement
    ComboEquipment.Clear
    ComboEquipment.AddItem TCOMMDEV_TBOX, IDX_TCOMMDEV_TBOX
    ComboEquipment.AddItem TCOMMDEV_TLOG, IDX_TCOMMDEV_TLOG
    ComboEquipment.AddItem TCOMMDEV_RM, IDX_TCOMMDEV_RM
    ComboEquipment.AddItem TCOMMDEV_LP, IDX_TCOMMDEV_LP
    
End Function

Public Function LoadEquipment(CheckJBus As CheckBox) As Integer
Dim iIndex As Integer

    'init
    G_szTypeEquipment = ""
    
    'recherche du type d'equipement
    For iIndex = Len(sCommonWork.szParametersEqpt) To 1 Step -1
        If Mid(sCommonWork.szParametersEqpt, iIndex, 1) = CH_SPACE Then
            G_szTypeEquipment = Mid(sCommonWork.szParametersEqpt, iIndex + 1)
            'sortie
            Exit For
        End If
    Next iIndex

    'rappel du type d'equipement pour choix dans les listes d'adresses
    If G_szTypeEquipment = "" Then
        LoadEquipment = IDX_TCOMMDEV_LP
        'adresse JBus seulement
        CheckJBus.Value = Checked
        CheckJBus.Enabled = False
    Else
        If G_szTypeEquipment = ADR_EQ_TCOMMDEV_LP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_FLOCOM _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 _
        Then
            LoadEquipment = IDX_TCOMMDEV_LP
            'adresse JBus seulement
            CheckJBus.Value = Checked
            CheckJBus.Enabled = False
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX Then
            LoadEquipment = IDX_TCOMMDEV_TBOX
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG Then
            LoadEquipment = IDX_TCOMMDEV_TLOG
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM Then
            LoadEquipment = IDX_TCOMMDEV_RM
        Else
            LoadEquipment = COMBO_NO_SELECTION
            CheckJBus.Value = Checked
            CheckJBus.Enabled = False
        End If
    End If
    
End Function

Public Sub LoadComboAddress(iJBus As Integer, Combo As ComboBox)

    'clear
    Combo.Clear
    
    If iJBus <> Unchecked Then
        Combo.AddItem DllLoadResString(1450), IDX_IO_DIGITAL
        Combo.AddItem DllLoadResString(1451), IDX_IO_ANALOG16
        Combo.AddItem DllLoadResString(1452), IDX_IO_ANALOG32
    Else
        
        If G_szTypeEquipment = ADR_EQ_TCOMMDEV_LP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_FLOCOM _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 _
        Then
            Combo.AddItem DllLoadResString(1450), IDX_IO_DIGITAL
            Combo.AddItem DllLoadResString(1451), IDX_IO_ANALOG16
            Combo.AddItem DllLoadResString(1452), IDX_IO_ANALOG32
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX Then
            Combo.AddItem TBOX_IODIG_IO & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1350), IDX_TBOX_IODIG_IO '(TBOX_IODIG_BASE+0) // IOD (I/O)
            Combo.AddItem TBOX_IODIG_I4M & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1351), IDX_TBOX_IODIG_I4M  '(TBOX_IODIG_BASE+1) // Test 4mA (by CPU)
            Combo.AddItem TBOX_IODIG_DIR & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1352), IDX_TBOX_IODIG_DIR  '(TBOX_IODIG_BASE+2) // DIR (Internal Register)
            Combo.AddItem TBOX_IODIG_DTI & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1353), IDX_TBOX_IODIG_DTI  '(TBOX_IODIG_BASE+3) // DTI (Timer Status)
            Combo.AddItem TBOX_IODIG_DCN & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1354), IDX_TBOX_IODIG_DCN  '(TBOX_IODIG_BASE+4) // DCN (Counter Status)
            Combo.AddItem TBOX_IODIG_SPE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1355), IDX_TBOX_IODIG_SPE  '(TBOX_IODIG_BASE+5) // SPE (Digital Special Register)
            Combo.AddItem TBOX_IODIG_STD & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1356), IDX_TBOX_IODIG_STD  '(TBOX_IODIG_BASE+6) // STD (Storage Digital Register)
            Combo.AddItem TBOX_IOANA_IOB & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1357), IDX_TBOX_IOANA_IOB  '(TBOX_IOANA_BASE+0) // IOB (8-bits I/O)
            Combo.AddItem TBOX_IOANA_I4M & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1358), IDX_TBOX_IOANA_I4M  '(TBOX_IOANA_BASE+1) // I4M (8-bits I/O with 4-20 conversion done by CPU)
            Combo.AddItem TBOX_IOANA_IOW & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1359), IDX_TBOX_IOANA_IOW  '(TBOX_IOANA_BASE+2) // IOW (16-bits I/O)
            Combo.AddItem TBOX_IOANA_AIR & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1360), IDX_TBOX_IOANA_AIR  '(TBOX_IOANA_BASE+3) // AIR (Internal Register)
            Combo.AddItem TBOX_IOANA_ATP & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1361), IDX_TBOX_IOANA_ATP  '(TBOX_IOANA_BASE+4) // ATP (Timer Preset)
            Combo.AddItem TBOX_IOANA_ACP & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1362), IDX_TBOX_IOANA_ACP  '(TBOX_IOANA_BASE+5) // ACP (Counter Preset)
            Combo.AddItem TBOX_IOANA_ATV & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1363), IDX_TBOX_IOANA_ATV  '(TBOX_IOANA_BASE+6) // ATV (Timer Value)
            Combo.AddItem TBOX_IOANA_ACV & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1364), IDX_TBOX_IOANA_ACV  '(TBOX_IOANA_BASE+7) // ACV (Counter Value)
            Combo.AddItem TBOX_IOANA_ECH & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1365), IDX_TBOX_IOANA_ECH  '(TBOX_IOANA_BASE+8) // ECH (Sampling Table. Last sample stored)
            Combo.AddItem TBOX_IOANA_SPE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1366), IDX_TBOX_IOANA_SPE  '(TBOX_IOANA_BASE+9) // SPE (Special Register)
            Combo.AddItem TBOX_IOANA_STO & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1367), IDX_TBOX_IOANA_STO  '(TBOX_IOANA_BASE+10) // STO (Storage Word Register)
            Combo.AddItem TBOX_IOANA_STB & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1368), IDX_TBOX_IOANA_STB  '(TBOX_IOANA_BASE+11) // STB (Storage Byte Register)
            Combo.AddItem TBOX_IOANA_TOT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1369), IDX_TBOX_IOANA_TOT  '(TBOX_IOANA32_BASE+0) // TOT (Totalisator. 32-bits counter).
            Combo.AddItem TBOX_IOANA_FLT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1370), IDX_TBOX_IOANA_FLT  '(TBOX_IOANA32_BASE+1) // FLT (Floating Point Register)
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG Then
            Combo.AddItem TLOG200_IODIG_IN & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1380), IDX_T200_IODIG_IN  '(TLOG200_IODIG_BASE+0) // Inputs
            Combo.AddItem TLOG200_IODIG_OUT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1381), IDX_T200_IODIG_OUT  '(TLOG200_IODIG_BASE+1) // Outputs
            Combo.AddItem TLOG200_IODIG_SPE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1382), IDX_T200_IODIG_SPE  '(TLOG200_IODIG_BASE+2) // SPE       Special
            Combo.AddItem TLOG200_IOANA_PMOY & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1383), IDX_T200_IOANA_PMOY  '(TLOG200_IOANA_BASE+0) // Pressions moyennes
            Combo.AddItem TLOG200_IOANA_PMIN & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1384), IDX_T200_IOANA_PMIN  '(TLOG200_IOANA_BASE+1) // Pressions min
            Combo.AddItem TLOG200_IOANA_PMAX & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1385), IDX_T200_IOANA_PMAX  '(TLOG200_IOANA_BASE+2) // Pressions max
            Combo.AddItem TLOG200_IOANA_FLOW & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1386), IDX_T200_IOANA_FLOW  '(TLOG200_IOANA_BASE+3) // Debits
            Combo.AddItem TLOG200_IOANA_PUNIT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1387), IDX_T200_IOANA_PUNIT  '(TLOG200_IOANA_BASE+4) // Unités echelle pressions
            Combo.AddItem TLOG200_IOANA_FUNIT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1388), IDX_T200_IOANA_FUNIT  '(TLOG200_IOANA_BASE+5) // Unités echelle debits
            Combo.AddItem TLOG200_IOANA_IUNIT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1389), IDX_T200_IOANA_IUNIT  '(TLOG200_IOANA_BASE+6) // Unités echelle index
            Combo.AddItem TLOG200_IOANA_SPE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1390), IDX_T200_IOANA_SPE  '(TLOG200_IOANA_BASE+7) // SPE       Special
            Combo.AddItem TLOG200_IOANA_INDEX & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1391), IDX_T200_IOANA_INDEX  '(TLOG200_IOANA32_BASE+0) // Index
            Combo.AddItem TLOG200_IOANA_PSCALE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1392), IDX_T200_IOANA_PSCALE  '(TLOG200_IOANA32_BASE+1) // Facteur echelle pressions
            Combo.AddItem TLOG200_IOANA_FSCALE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1393), IDX_T200_IOANA_FSCALE  '(TLOG200_IOANA32_BASE+2) // Facteur echelle debits
            Combo.AddItem TLOG200_IOANA_ISCALE & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1394), IDX_T200_IOANA_ISCALE  '(TLOG200_IOANA32_BASE+3) // Facteur echelle index
            Combo.AddItem TLOG200_IOANA_SYNC & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1395), IDX_T200_IOANA_SYNC  '(TLOG200_IOANA32_BASE+4) // Facteur echelle pressions
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM Then
            Combo.AddItem RM_IODIG_IN & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1373), IDX_RM_IODIG_IN '(RM_IODIG_BASE+0)
            Combo.AddItem RM_IODIG_OUT & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1374), IDX_RM_IODIG_OUT '(RM_IODIG_BASE+1)
            Combo.AddItem RM_IODIG_INPOSRST & CH_SPACE & CH_MINUS & CH_SPACE, IDX_RM_IODIG_INPOSRST '(RM_IODIG_BASE+2)
            Combo.AddItem RM_IOANA_IN & CH_SPACE & CH_MINUS & CH_SPACE & DllLoadResString(1375), IDX_RM_IOANA_IN '(RM_IOANA_BASE+0)
            
        End If
    End If
    
End Sub

Public Function CheckEquipmentFamilly(szParameters As String) As Boolean

    'init
    CheckEquipmentFamilly = False
    
    If szParameters = "" Then
        CheckEquipmentFamilly = True
    Else
    
        If szParameters = ADR_EQ_TCOMMDEV_LP _
        Or szParameters = ADR_EQ_TCOMMDEV_FLOCOM _
        Or szParameters = ADR_EQ_TCOMMDEV_TBOXLP _
        Or szParameters = ADR_EQ_TCOMMDEV_TBOXLP300 _
        Then
            If G_szTypeEquipment = ADR_EQ_TCOMMDEV_LP _
            Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_FLOCOM _
            Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP _
            Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 _
            Then
                CheckEquipmentFamilly = True
            End If
            
        ElseIf Mid(szParameters, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM _
        And Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM _
        Then
            CheckEquipmentFamilly = True
        
        ElseIf Mid(szParameters, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX _
        And Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX _
        Then
            CheckEquipmentFamilly = True
        
        ElseIf Mid(szParameters, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG _
        And Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG _
        Then
            CheckEquipmentFamilly = True
        
        End If
        
    End If
    
End Function
Public Function LoadAddress(szAddress As String, szParameters As String, szOffset As String, CheckJBus As CheckBox, iFamily As Integer) As Integer
Dim iRegisterLength As Integer
Dim szSeparator As String

    'init
    LoadAddress = COMBO_NO_SELECTION
    iRegisterLength = 0
    szOffset = ""
    
    'szSeparator = CH_BRAQUET_ON
    szSeparator = CH_OPEN
    
    If Mid(szAddress, 1, Len(ADR_TCOMM_IO_DIGITAL)) = ADR_TCOMM_IO_DIGITAL And Mid(szAddress, Len(ADR_TCOMM_IO_DIGITAL) + 1, 1) = szSeparator Then
        CheckJBus = Checked
        LoadAddress = IDX_IO_DIGITAL
        iRegisterLength = Len(ADR_TCOMM_IO_DIGITAL)
        
    ElseIf Mid(szAddress, 1, Len(ADR_TCOMM_IO_ANA16)) = ADR_TCOMM_IO_ANA16 And Mid(szAddress, Len(ADR_TCOMM_IO_ANA16) + 1, 1) = szSeparator Then
        CheckJBus = Checked
        LoadAddress = IDX_IO_ANALOG16
        iRegisterLength = Len(ADR_TCOMM_IO_ANA16)
        
    ElseIf Mid(szAddress, 1, Len(ADR_TCOMM_IO_ANA32)) = ADR_TCOMM_IO_ANA32 And Mid(szAddress, Len(ADR_TCOMM_IO_ANA32) + 1, 1) = szSeparator Then
        CheckJBus = Checked
        LoadAddress = IDX_IO_ANALOG32
        iRegisterLength = Len(ADR_TCOMM_IO_ANA32)
    Else
        'verif si la famille d'equipement n'a pas ete modifiee pour les adresses non JBus
        'If CheckEquipmentFamilly(szParameters) = True Then
        If iFamily = IDX_TCOMMDEV_TBOX Then
            If Mid(szAddress, 1, Len(ADR_TBOX_IODIG_IO)) = ADR_TBOX_IODIG_IO And Mid(szAddress, Len(ADR_TBOX_IODIG_IO) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_IO
                iRegisterLength = Len(ADR_TBOX_IODIG_IO)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_I4M)) = ADR_TBOX_IODIG_I4M And Mid(szAddress, Len(ADR_TBOX_IODIG_I4M) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_I4M
                iRegisterLength = Len(ADR_TBOX_IODIG_I4M)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_DIR)) = ADR_TBOX_IODIG_DIR And Mid(szAddress, Len(ADR_TBOX_IODIG_DIR) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_DIR
                iRegisterLength = Len(ADR_TBOX_IODIG_DIR)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_DTI)) = ADR_TBOX_IODIG_DTI And Mid(szAddress, Len(ADR_TBOX_IODIG_DTI) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_DTI
                iRegisterLength = Len(ADR_TBOX_IODIG_DTI)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_DCN)) = ADR_TBOX_IODIG_DCN And Mid(szAddress, Len(ADR_TBOX_IODIG_DCN) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_DCN
                iRegisterLength = Len(ADR_TBOX_IODIG_DCN)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_SPE)) = ADR_TBOX_IODIG_SPE And Mid(szAddress, Len(ADR_TBOX_IODIG_SPE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_SPE
                iRegisterLength = Len(ADR_TBOX_IODIG_SPE)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IODIG_STD)) = ADR_TBOX_IODIG_STD And Mid(szAddress, Len(ADR_TBOX_IODIG_STD) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IODIG_STD
                iRegisterLength = Len(ADR_TBOX_IODIG_STD)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_IOB)) = ADR_TBOX_IOANA_IOB And Mid(szAddress, Len(ADR_TBOX_IOANA_IOB) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_IOB
                iRegisterLength = Len(ADR_TBOX_IOANA_IOB)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_I4M)) = ADR_TBOX_IOANA_I4M And Mid(szAddress, Len(ADR_TBOX_IOANA_I4M) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_I4M
                iRegisterLength = Len(ADR_TBOX_IOANA_I4M)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_IOW)) = ADR_TBOX_IOANA_IOW And Mid(szAddress, Len(ADR_TBOX_IOANA_IOW) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_IOW
                iRegisterLength = Len(ADR_TBOX_IOANA_IOW)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_AIR)) = ADR_TBOX_IOANA_AIR And Mid(szAddress, Len(ADR_TBOX_IOANA_AIR) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_AIR
                iRegisterLength = Len(ADR_TBOX_IOANA_AIR)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_ATP)) = ADR_TBOX_IOANA_ATP And Mid(szAddress, Len(ADR_TBOX_IOANA_ATP) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_ATP
                iRegisterLength = Len(ADR_TBOX_IOANA_ATP)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_ACP)) = ADR_TBOX_IOANA_ACP And Mid(szAddress, Len(ADR_TBOX_IOANA_ACP) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_ACP
                iRegisterLength = Len(ADR_TBOX_IOANA_ACP)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_ATV)) = ADR_TBOX_IOANA_ATV And Mid(szAddress, Len(ADR_TBOX_IOANA_ATV) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_ATV
                iRegisterLength = Len(ADR_TBOX_IOANA_ATV)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_ACV)) = ADR_TBOX_IOANA_ACV And Mid(szAddress, Len(ADR_TBOX_IOANA_ACV) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_ACV
                iRegisterLength = Len(ADR_TBOX_IOANA_ACV)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_ECH)) = ADR_TBOX_IOANA_ECH And Mid(szAddress, Len(ADR_TBOX_IOANA_ECH) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_ECH
                iRegisterLength = Len(ADR_TBOX_IOANA_ECH)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_SPE)) = ADR_TBOX_IOANA_SPE And Mid(szAddress, Len(ADR_TBOX_IOANA_SPE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_SPE
                iRegisterLength = Len(ADR_TBOX_IOANA_SPE)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_STO)) = ADR_TBOX_IOANA_STO And Mid(szAddress, Len(ADR_TBOX_IOANA_STO) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_STO
                iRegisterLength = Len(ADR_TBOX_IOANA_STO)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_STB)) = ADR_TBOX_IOANA_STB And Mid(szAddress, Len(ADR_TBOX_IOANA_STB) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_STB
                iRegisterLength = Len(ADR_TBOX_IOANA_STB)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_TOT)) = ADR_TBOX_IOANA_TOT And Mid(szAddress, Len(ADR_TBOX_IOANA_TOT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_TOT
                iRegisterLength = Len(ADR_TBOX_IOANA_TOT)
            ElseIf Mid(szAddress, 1, Len(ADR_TBOX_IOANA_FLT)) = ADR_TBOX_IOANA_FLT And Mid(szAddress, Len(ADR_TBOX_IOANA_FLT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_TBOX_IOANA_FLT
                iRegisterLength = Len(ADR_TBOX_IOANA_FLT)
            Else
                MsgBox DllLoadResString(1421), vbExclamation, DllLoadResString(1415)
            End If
        End If
            
        If iFamily = IDX_TCOMMDEV_TLOG Then
            If Mid(szAddress, 1, Len(ADR_T200_IODIG_IN)) = ADR_T200_IODIG_IN And Mid(szAddress, Len(ADR_T200_IODIG_IN) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IODIG_IN
                iRegisterLength = Len(ADR_T200_IODIG_IN)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IODIG_OUT)) = ADR_T200_IODIG_OUT And Mid(szAddress, Len(ADR_T200_IODIG_OUT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IODIG_OUT
                iRegisterLength = Len(ADR_T200_IODIG_OUT)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IODIG_SPE)) = ADR_T200_IODIG_SPE And Mid(szAddress, Len(ADR_T200_IODIG_SPE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IODIG_SPE
                iRegisterLength = Len(ADR_T200_IODIG_SPE)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_PMOY)) = ADR_T200_IOANA_PMOY And Mid(szAddress, Len(ADR_T200_IOANA_PMOY) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_PMOY
                iRegisterLength = Len(ADR_T200_IOANA_PMOY)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_PMIN)) = ADR_T200_IOANA_PMIN And Mid(szAddress, Len(ADR_T200_IOANA_PMIN) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_PMIN
                iRegisterLength = Len(ADR_T200_IOANA_PMIN)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_PMAX)) = ADR_T200_IOANA_PMAX And Mid(szAddress, Len(ADR_T200_IOANA_PMAX) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_PMAX
                iRegisterLength = Len(ADR_T200_IOANA_PMAX)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_FLOW)) = ADR_T200_IOANA_FLOW And Mid(szAddress, Len(ADR_T200_IOANA_FLOW) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_FLOW
                iRegisterLength = Len(ADR_T200_IOANA_FLOW)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_PUNIT)) = ADR_T200_IOANA_PUNIT And Mid(szAddress, Len(ADR_T200_IOANA_PUNIT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_PUNIT
                iRegisterLength = Len(ADR_T200_IOANA_PUNIT)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_FUNIT)) = ADR_T200_IOANA_FUNIT And Mid(szAddress, Len(ADR_T200_IOANA_FUNIT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_FUNIT
                iRegisterLength = Len(ADR_T200_IOANA_FUNIT)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_IUNIT)) = ADR_T200_IOANA_IUNIT And Mid(szAddress, Len(ADR_T200_IOANA_IUNIT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_IUNIT
                iRegisterLength = Len(ADR_T200_IOANA_IUNIT)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_SPE)) = ADR_T200_IOANA_SPE And Mid(szAddress, Len(ADR_T200_IOANA_SPE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_SPE
                iRegisterLength = Len(ADR_T200_IOANA_SPE)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_INDEX)) = ADR_T200_IOANA_INDEX And Mid(szAddress, Len(ADR_T200_IOANA_INDEX) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_INDEX
                iRegisterLength = Len(ADR_T200_IOANA_INDEX)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_PSCALE)) = ADR_T200_IOANA_PSCALE And Mid(szAddress, Len(ADR_T200_IOANA_PSCALE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_PSCALE
                iRegisterLength = Len(ADR_T200_IOANA_PSCALE)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_FSCALE)) = ADR_T200_IOANA_FSCALE And Mid(szAddress, Len(ADR_T200_IOANA_FSCALE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_FSCALE
                iRegisterLength = Len(ADR_T200_IOANA_FSCALE)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_ISCALE)) = ADR_T200_IOANA_ISCALE And Mid(szAddress, Len(ADR_T200_IOANA_ISCALE) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_ISCALE
                iRegisterLength = Len(ADR_T200_IOANA_ISCALE)
            ElseIf Mid(szAddress, 1, Len(ADR_T200_IOANA_SYNC)) = ADR_T200_IOANA_SYNC And Mid(szAddress, Len(ADR_T200_IOANA_SYNC) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_T200_IOANA_SYNC
                iRegisterLength = Len(ADR_T200_IOANA_SYNC)
            Else
                MsgBox DllLoadResString(1421), vbExclamation, DllLoadResString(1415)
            End If
        End If
        
        If iFamily = IDX_TCOMMDEV_RM Then
            If Mid(szAddress, 1, Len(ADR_RM_IODIG_IN)) = ADR_RM_IODIG_IN And Mid(szAddress, Len(ADR_RM_IODIG_IN) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_RM_IODIG_IN
                iRegisterLength = Len(ADR_RM_IODIG_IN)
            ElseIf Mid(szAddress, 1, Len(ADR_RM_IODIG_OUT)) = ADR_RM_IODIG_OUT And Mid(szAddress, Len(ADR_RM_IODIG_OUT) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_RM_IODIG_OUT
                iRegisterLength = Len(ADR_RM_IODIG_OUT)
            ElseIf Mid(szAddress, 1, Len(ADR_RM_IODIG_INPOSRST)) = ADR_RM_IODIG_INPOSRST And Mid(szAddress, Len(ADR_RM_IODIG_INPOSRST) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_RM_IODIG_INPOSRST
                iRegisterLength = Len(ADR_RM_IODIG_INPOSRST)
            ElseIf Mid(szAddress, 1, Len(ADR_RM_IOANA_IN)) = RM_IOANA_IN And Mid(szAddress, Len(ADR_RM_IOANA_IN) + 1, 1) = szSeparator Then
                CheckJBus = Unchecked
                LoadAddress = IDX_RM_IOANA_IN
                iRegisterLength = Len(ADR_RM_IOANA_IN)
            Else
                MsgBox DllLoadResString(1421), vbExclamation, DllLoadResString(1415)
            End If
        End If
        'Else
        '    MsgBox dllloadresstring(1421), vbExclamation, dllloadresstring(1415)
        'End If
    End If
    
    If iRegisterLength <> 0 Then
        'recupere apres le "[" et enleve le dernier "]"
        szOffset = Mid(Mid(szAddress, 1, Len(szAddress) - 1), iRegisterLength + 2)
    End If
    
End Function

Public Function SaveAddress(iJBus As Integer, iIndex As Integer) As String

    'init
    SaveAddress = ""
    
    If iJBus = Unchecked Then
        If G_szTypeEquipment = ADR_EQ_TCOMMDEV_LP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_FLOCOM _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP _
        Or G_szTypeEquipment = ADR_EQ_TCOMMDEV_TBOXLP300 _
        Then
            Select Case iIndex
                Case IDX_IO_DIGITAL
                    SaveAddress = ADR_TCOMM_IO_DIGITAL
                Case IDX_IO_ANALOG16
                    SaveAddress = ADR_TCOMM_IO_ANA16
                Case IDX_IO_ANALOG32
                    SaveAddress = ADR_TCOMM_IO_ANA32
            End Select
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TBOX)) = ADR_EQ_TCOMMDEV_TBOX Then
            Select Case iIndex
                Case IDX_TBOX_IODIG_IO
                    SaveAddress = ADR_TBOX_IODIG_IO
                Case IDX_TBOX_IODIG_I4M
                    SaveAddress = ADR_TBOX_IODIG_I4M
                Case IDX_TBOX_IODIG_DIR
                    SaveAddress = ADR_TBOX_IODIG_DIR
                Case IDX_TBOX_IODIG_DTI
                    SaveAddress = ADR_TBOX_IODIG_DTI
                Case IDX_TBOX_IODIG_DCN
                    SaveAddress = ADR_TBOX_IODIG_DCN
                Case IDX_TBOX_IODIG_SPE
                    SaveAddress = ADR_TBOX_IODIG_SPE
                Case IDX_TBOX_IODIG_STD
                    SaveAddress = ADR_TBOX_IODIG_STD
                Case IDX_TBOX_IOANA_IOB
                    SaveAddress = ADR_TBOX_IOANA_IOB
                Case IDX_TBOX_IOANA_I4M
                    SaveAddress = ADR_TBOX_IOANA_I4M
                Case IDX_TBOX_IOANA_IOW
                    SaveAddress = ADR_TBOX_IOANA_IOW
                Case IDX_TBOX_IOANA_AIR
                    SaveAddress = ADR_TBOX_IOANA_AIR
                Case IDX_TBOX_IOANA_ATP
                    SaveAddress = ADR_TBOX_IOANA_ATP
                Case IDX_TBOX_IOANA_ACP
                    SaveAddress = ADR_TBOX_IOANA_ACP
                Case IDX_TBOX_IOANA_ATV
                    SaveAddress = ADR_TBOX_IOANA_ATV
                Case IDX_TBOX_IOANA_ACV
                    SaveAddress = ADR_TBOX_IOANA_ACV
                Case IDX_TBOX_IOANA_ECH
                    SaveAddress = ADR_TBOX_IOANA_ECH
                Case IDX_TBOX_IOANA_SPE
                    SaveAddress = ADR_TBOX_IOANA_SPE
                Case IDX_TBOX_IOANA_STO
                    SaveAddress = ADR_TBOX_IOANA_STO
                Case IDX_TBOX_IOANA_STB
                    SaveAddress = ADR_TBOX_IOANA_STB
                Case IDX_TBOX_IOANA_TOT
                    SaveAddress = ADR_TBOX_IOANA_TOT
                Case IDX_TBOX_IOANA_FLT
                    SaveAddress = ADR_TBOX_IOANA_FLT
            End Select
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_TLOG)) = ADR_EQ_TCOMMDEV_TLOG Then
            Select Case iIndex
                Case IDX_T200_IODIG_IN
                    SaveAddress = ADR_T200_IODIG_IN
                Case IDX_T200_IODIG_OUT
                    SaveAddress = ADR_T200_IODIG_OUT
                Case IDX_T200_IODIG_SPE
                    SaveAddress = ADR_T200_IODIG_SPE
                Case IDX_T200_IOANA_PMOY
                    SaveAddress = ADR_T200_IOANA_PMOY
                Case IDX_T200_IOANA_PMIN
                    SaveAddress = ADR_T200_IOANA_PMIN
                Case IDX_T200_IOANA_PMAX
                    SaveAddress = ADR_T200_IOANA_PMAX
                Case IDX_T200_IOANA_FLOW
                    SaveAddress = ADR_T200_IOANA_FLOW
                Case IDX_T200_IOANA_PUNIT
                    SaveAddress = ADR_T200_IOANA_PUNIT
                Case IDX_T200_IOANA_FUNIT
                    SaveAddress = ADR_T200_IOANA_FUNIT
                Case IDX_T200_IOANA_IUNIT
                    SaveAddress = ADR_T200_IOANA_IUNIT
                Case IDX_T200_IOANA_SPE
                    SaveAddress = ADR_T200_IOANA_SPE
                Case IDX_T200_IOANA_INDEX
                    SaveAddress = ADR_T200_IOANA_INDEX
                Case IDX_T200_IOANA_PSCALE
                    SaveAddress = ADR_T200_IOANA_PSCALE
                Case IDX_T200_IOANA_FSCALE
                    SaveAddress = ADR_T200_IOANA_FSCALE
                Case IDX_T200_IOANA_ISCALE
                    SaveAddress = ADR_T200_IOANA_ISCALE
                Case IDX_T200_IOANA_SYNC
                    SaveAddress = ADR_T200_IOANA_SYNC
            End Select
            
        ElseIf Mid(G_szTypeEquipment, 1, Len(ADR_EQ_TCOMMDEV_RM)) = ADR_EQ_TCOMMDEV_RM Then
            Select Case iIndex
                Case IDX_RM_IODIG_IN
                    SaveAddress = ADR_RM_IODIG_IN
                Case IDX_RM_IODIG_OUT
                    SaveAddress = ADR_RM_IODIG_OUT
                Case IDX_RM_IODIG_INPOSRST
                    SaveAddress = ADR_RM_IODIG_INPOSRST
               Case IDX_RM_IOANA_IN
                    SaveAddress = ADR_RM_IOANA_IN
            End Select
            
        End If
        
    Else
        Select Case iIndex
            Case IDX_IO_DIGITAL
                SaveAddress = ADR_TCOMM_IO_DIGITAL
            Case IDX_IO_ANALOG16
                SaveAddress = ADR_TCOMM_IO_ANA16
            Case IDX_IO_ANALOG32
                SaveAddress = ADR_TCOMM_IO_ANA32
        End Select
    End If
    
End Function

Public Function CheckAddress(szMessage As String, iSelectionAddress, szOffset As TextBox, iJBus As Integer, bBloc As Boolean)

    'correction
    If CheckDecimalText(szOffset.Text) = True Then
        szOffset.Text = CStr(CLng(szOffset.Text))
    Else
        szOffset.Text = ""
    End If
    
    'verification
    If iSelectionAddress = COMBO_NO_SELECTION Then
        If iJBus = Unchecked Then
            szMessage = szMessage & Chr(13) & DllLoadResString(1418)
        Else
            szMessage = szMessage & Chr(13) & DllLoadResString(1426)
        End If
    End If
    
    If bBloc = True Then
        If szOffset.Text = "" Then
            If iJBus = Unchecked Then
                szMessage = szMessage & Chr(13) & DllLoadResString(1419)
            Else
                szMessage = szMessage & Chr(13) & DllLoadResString(1427)
            End If
        Else
            If iJBus = Unchecked Then
                If szOffset.Text > MAX_OFFSET Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1420) & MAX_OFFSET & CH_CLOSE
                End If
            Else
                If szOffset.Text > MAX_JBUS_ADDRESS Then
                    szMessage = szMessage & Chr(13) & DllLoadResString(1428) & MAX_JBUS_ADDRESS & CH_CLOSE
                End If
            End If
        End If
    End If
    
End Function

