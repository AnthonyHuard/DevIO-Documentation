#ifndef _iotdecoders_mclimate_h_
#define _iotdecoders_mclimate_h_ 1

#include "CommonAdr.h"

//Model = suffix Bloc
#define MODEL_MCLIMATE_TVALVE		"MCLIMATE-TVALVE"
#define MODEL_MCLIMATE_FLOOD		"MCLIMATE-FLOOD"
#define MODEL_MCLIMATE_TVALVE_OLD	"MCLIMATE-TVALVE-OLD"
#define MODEL_MCLIMATE_FLOOD_OLD	"MCLIMATE-FLOOD-OLD"

#define ADD_KIND					"KIND"



#define ADD_ValveState											"VS"
#define ADD_BoxTamperStatus										"BTS"
#define ADD_FloodDetectorWireStatus								"FDWS"
#define ADD_FloodDetectionStatus								"FDS"
#define ADD_MagnetDetectionStatus								"MDS"
#define ADD_AlarmValidatedIndicator								"AVI"
#define ADD_ManualValveOpenIndicator							"MVOI"
#define ADD_ManualValveCloseIndicator							"MVCI"
#define ADD_InReducedAccessModeControlsTheValveCloseTimeMin		"VCT"
#define ADD_InReducedAccessModeControlsTheValveOpenTimeMin		"VOT"
#define ADD_TemperatureSensor1ValueC							"TEMP1"
#define ADD_TemperatureSensor2ValueC							"TEMP2"
#define ADD_BatteryVoltage										"BATVOL"

#define ADD_VALVE_OPEN_CMD										"VALVE-OPEN-CMD"
#define ADD_VALVE_CLOSE_CMD										"VALVE-CLOSE-CMD"
#define ADD_VALVE_OPENCLOSE_CMD									"VALVE-OPEN-CLOSE-CMD"

#define ADD_LED_OPEN_ON_CMD										"LED-OPEN-ON-CMD"
#define ADD_LED_CLOSE_ON_CMD									"LED-CLOSE-ON-CMD"
#define ADD_LED_LEAKAGE_ON_CMD									"LED-LEAKAGE-ON-CMD"
#define ADD_LED_FLOOD_ON_CMD									"LED-FLOOD-ON-CMD"
#define ADD_LED_OPEN_FAST_CMD									"LED-OPEN-FAST-CMD"
#define ADD_LED_CLOSE_FAST_CMD									"LED-CLOSE-FAST-CMD"
#define ADD_LED_LEAKAGE_FAST_CMD								"LED-LEAKAGE-FAST-CMD"
#define ADD_LED_FLOOD_FAST_CMD									"LED-FLOOD-FAST-CMD"
#define ADD_LED_OPEN_SLOW_CMD									"LED-OPEN-SLOW-CMD"
#define ADD_LED_CLOSE_SLOW_CMD									"LED-CLOSE-SLOW-CMD"
#define ADD_LED_LEAKAGE_SLOW_CMD								"LED-LEAKAGE-SLOW-CMD"
#define ADD_LED_FLOOD_SLOW_CMD									"LED-FLOOD-SLOW-CMD"
#define ADD_LED_OPEN_OFF_CMD									"LED-OPEN-OFF-CMD"
#define ADD_LED_CLOSE_OFF_CMD									"LED-CLOSE-OFF-CMD"
#define ADD_LED_LEAKAGE_OFF_CMD									"LED-LEAKAGE-OFF-CMD"
#define ADD_LED_FLOOD_OFF_CMD									"LED-FLOOD-OFF-CMD"

#define ADD_VALVE_OPEN_TIME										"VALVE-OPEN-TIME"
#define ADD_VALVE_CLOSE_TIME									"VALVE-CLOSE-TIME"
#define ADD_LED_ID												"LED-ID"
#define ADD_LED_BEHAVIOR										"LED-BEHAVIOR"
#define ADD_LED_DURATION										"LED-DURATION"
#define ADD_BUZZER_VOLUME										"BUZZER-VOLUME"
#define ADD_BUZZER_PITCH										"BUZZER-PITCH"
#define ADD_BUZZER_DURATION										"BUZZER-DURATION"
#define ADD_BUZZER_ONTIME										"BUZZER-ONTIME"
#define ADD_BUZZER_OFFTIME										"BUZZER-OFFTIME"

#define ADD_SEND_COMMAND										"SEND-COMMAND"

#define ADD_BUZZER_CONTROL_CMD									"BUZZER-CONTROL-CMD"
#define ADD_RELOAD_EMERGENCY_OPENINGS							"RELOAD-EMERGENCY-OPENINGS"
#define ADD_MANUAL_VALVE_CONTROL								"MANUAL-VALVE-CONTROL"
#define ADD_GET_FLOW_TEMP										"GET-FLOW-TEMP"
#define ADD_SET_FLOOD_ALARM										"SET-FLOOD-ALARM"
#define ADD_KEEPALIVE_PERIOD									"SET-KEEP-ALIVE"
#define ADD_REQUEST_DATA										"REQUEST-DATA"
#define ADD_SET_WORKING_VOLTAGE									"WORKING-VOLTAGE"
#define ADD_ENABLE_FLOOD_SENSOR									"ENABLE-FLOOD-SENSOR"

// Downlink Commands
#define CMD_VALVE_OPENING_CLOSING								"01"
#define CMD_GET_FLOW_TEMP										"01"
#define CMD_LED_ACTIVATION										"02"
#define CMD_BUZZER_CONTROL										"03"
#define CMD_RELOAD_EMERGENCY_OPENINGS							"04"
#define CMD_SET_FLOW_FLOOD_ALARM								"04"
#define CMD_MANUAL_VALVE_CONTROL								"05"
#define CMD_SET_FLOW_KEEPALIVE_PERIOD							"05"
#define CMD_SET_FLOOD_ALARM										"06"
#define CMD_SET_KEEPALIVE_PERIOD								"07"
#define CMD_REQUEST_DATA										"08"
#define CMD_SET_WORKING_VOLTAGE									"09"
#define CMD_ENABLE_FLOOD_SENSOR									"0A"

#endif // _iotdecoders_mclimate_h_