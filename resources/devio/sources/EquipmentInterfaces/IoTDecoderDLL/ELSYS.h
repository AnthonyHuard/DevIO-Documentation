#include "CommonAdr.h"
#define ADDRESS_SEPARATOR	"_"

//Model = suffix Bloc
#define MODEL_ELSYS_ERS			"ELSYS-ERS"
#define MODEL_ELSYS_ERS_LITE	"ELSYS-ERS-LITE"
#define MODEL_ELSYS_ERS_DESK	"ELSYS-ERS-DESK"
#define MODEL_ELSYS_ERS_EYE		"ELSYS-ERS-EYE"
#define MODEL_ELSYS_ELT_1		"ELSYS-ELT-1"
#define MODEL_ELSYS_ELT_2_HP	"ELSYS-ELT-2-HP"
#define MODEL_ELSYS_ESM_5K		"ELSYS-ESM-5K"

#define ADD_TEMP				"TEMP"
#define ADD_IR_EXT_TEMP			"IR-EXT-TEMP"	
#define ADD_IR_INT_TEMP			"IR-INT-TEMP"
#define ADD_EXT_TEMP1			"EXT-TEMP1"	
#define ADD_EXT_TEMP2			"EXT-TEMP2"	
#define ADD_HR					"HR"
#define ADD_ACC_X				"ACC-X"
#define ADD_ACC_Y				"ACC-Y"
#define ADD_ACC_Z				"ACC-Z"
#define ADD_ACC_MOTION			"ACC-MOTION"	
#define ADD_LUM					"LUM"
#define ADD_MOTION				"MOTION"
#define ADD_ACC_MOTION			"ACC-MOTION"
#define ADD_CO2					"CO2"
#define ADD_VDD 				"VDD"			
#define ADD_ANALOG1				"ANALOG1"
#define ADD_ANALOG2				"ANALOG2"	
#define ADD_LAT					"LAT"	
#define ADD_LONG				"LONG"	
#define ADD_PULSE1				"PULSE1"		
#define ADD_PULSE1_ABS			"PULSE1-ABS"
#define ADD_PULSE2				"PULSE2"	
#define ADD_PULSE2_ABS			"PULSE2-ABS"
#define ADD_EXT_DIGITAL			"EXT-DIGITAL"	
#define ADD_EXT_DISTANCE		"EXT-DISTANCE"	
#define ADD_OCCUPANCY			"OCCUPANCY"	
#define ADD_WATERLEAK			"WATERLEAK"		
#define ADD_PRESSURE			"PRESSURE"	
#define ADD_SOUND				"SOUND"	
	
// Downlink
#define ADR_APPSKEY		"01"	// "AppSKey"	String[16]
#define ADR_NWKSKEY		"02"	// "NwkSKey"	String[16]
#define ADR_APPEUI		"04"	// "AppEui"		String[16]
#define ADR_DEVADDR		"06"	// "DevAddr"	Ulong
#define ADR_OTA			"07"	// "OTA"		Byte
#define ADR_PORT		"08"	// "Port"		Byte
#define ADR_ACK			"0A"	// "ACK"		Byte
#define ADR_DRDEF		"0B"	// "DrDef"		Byte
#define ADR_DRMIN		"0D"	// "DrMin"		Byte
#define ADR_DRMAX		"0C"	// "DrMax"		Byte
#define ADR_EXTCFG		"10"	// "ExtCfg"		Byte
#define ADR_PIRCFG		"11"	// "PirCfg"		Byte
#define ADR_CO2CFG		"12"	// "Co2Cfg"		Byte
#define ADR_ACCCFG		"13"	// "AccCfg"		Ulong
#define ADR_SPLPER		"14"	// "SplPer"		Ulong
#define ADR_TEMPPER		"15"	// "TempPer"	Ulong
#define ADR_LIGHTPER	"17"	// "LightPer"	Ulong
#define ADR_PIRPER		"18"	// "PirPer"		Ulong
#define ADR_CO2PER		"19"	// "Co2Per"		Ulong
#define ADR_EXTPER		"1A"	// "ExtPer"		Ulong
#define ADR_EXTPWRTIME	"1B"	// "ExtPwrTime"	Ulong
#define ADR_TRIGGTIME	"1C"	// "TriggTime"	Ulong
#define ADR_ACCPER		"1D"	// "AccPer"		Ulong
#define ADR_VDDPER		"1E"	// "VddPer"		Ulong
#define ADR_SENDPER		"1F"	// "SendPer"	Ulong
#define ADR_PRESSPER	"23"	// "PressPer"	Ulong
#define ADR_SOUNDPER	"24"	// "SoundPer"	Ulong
#define ADR_LINK		"22"	// "Link"		Ulong
#define ADR_EXTERNAL	"FA"	// "External"	Byte
#define ADR_SLEEP		"FC"	// "Sleep"		Ulong
#define ADR_REBOOT		"FE"	// "Reboot"		null
