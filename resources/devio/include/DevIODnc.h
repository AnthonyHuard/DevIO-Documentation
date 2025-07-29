//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 01 69 18 73 00				                  |
//                      Fax:   01 69 07 85 53					              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2004					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

// 
#define DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE_BIN		"-BIN"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE_ASCII		"-ASC"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_TYPE			"-FT"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_NUMBER			"-FN"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_SIZE_LINE		"-SL"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_RING_SIZE		"-RS"
#define DEVIO_DNC_PREFIXE_PARAM_FILE_ADRESS			"@"

#define DEVIO_DNC_PREFIXE_FILE_AXE_CALIBRATION		"AXE"
#define DEVIO_DNC_PREFIXE_FILE_MACROS				"MAC"
#define DEVIO_DNC_PREFIXE_FILE_MACHINE_PARAMETERS	"PRM"
#define DEVIO_DNC_PREFIXE_FILE_BIN_ASM				"ASM"
#define DEVIO_DNC_PREFIXE_FILE_BIN_LADDER			"LAD"
#define DEVIO_DNC_PREFIXE_FILE_C_LANGAGE			"C"	
#define DEVIO_DNC_PREFIXE_FILE_TEXT					"TXT"
#define DEVIO_DNC_PREFIXE_FILE_EEPROM				"EEP"	
#define DEVIO_DNC_PREFIXE_FILE_DNC_PASS				"PAS"
#define DEVIO_DNC_PREFIXE_FILE_UTILITY				"UTL"
#define DEVIO_DNC_PREFIXE_FILE_DNC_MEM				"MEM"

#define DEVIO_DNC_PREFIXE_ADR_IN_PROCESS			"FILE_PROCESSING"	// BOOL (= TRUE durant le transfert)
#define DEVIO_DNC_PREFIXE_ADR_STATE					"FILE_STATE"		// BYTE
#define DEVIO_DNC_PREFIXE_ADR_POURCENT_FILE_LOAD	"FILE_%_LOAD"		// DOUBLE
#define DEVIO_DNC_PREFIXE_ADR_FILE_SIZE				"FILE_SIZE"			// ULONG	
#define DEVIO_DNC_PREFIXE_ADR_CURRENT_LINE			"FILE_LINE"			// ARRAY (max 122)

#define DEVIO_DNC_FILE_TYPE_DEFAULT					DEVIO_TYPE_FILE_DNC_MEM
#define DEVIO_DNC_FILE_SIZE_LINE_DEFAULT			128
