#include "CommonAdr.h"
#define ADD_RESS_SEPARATOR	"_"

//Model = suffix Bloc
#define MODEL_NKE_PILOT			"NKE-PILOT"
#define MODEL_NKE_INO			"NKE-INO"
#define MODEL_NKE_TIC_PMEPMI	"NKE-TIC-PMEPMI"


//Periodic Data
#define ADD_MODE_STATUS			"ModeStatus"
#define ADD_DIx_RE				"DI(1?[0-9])"
#define ADD_DIx_FMT				"DI%1%"
#define ADD_RELAYx_STATUS_RE	"Relay([1-4])Status"
#define ADD_RELAYx_STATUS		"Relay%1%Status"

//NKE-TIC
#define ADD_ADS					"ADS"
#define ADD_MESURE1				"MESURE1"
#define ADD_DEBP				"Debp"
#define ADD_EAP_S				"EAP-S"
#define ADD_EAP_I				"EAP-I"
#define ADD_PATCOUR1			"PATCOUR1"
#define ADD_PS					"PS"
#define ADD_DATE				"DATE"

//Downlink Data
#define ADD_MODE_CMD			"ModeCMD"
#define ADD_RELAYx_CMD_RE		"Relay([1-4])CMD"
#define ADD_RELAYx_CMD			"Relay%1%CMD"
#define ADD_RELAYx_TOGGLE_RE	"Relay([1-4])Toggle"
#define ADD_RELAYx_TOGGLE		"Relay%1%Toggle"
#define ADD_RELAYx_PULSE_RE		"Relay([1-4])Pulse"
#define ADD_RELAYx_PULSE		"Relay%1%Pulse"
#define ADD_RELAYx_PULSETIME_RE	"Relay([1-4])PulseTime"
#define ADD_RELAYx_PULSETIME	"Relay%1%PulseTime"