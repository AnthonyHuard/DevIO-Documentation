#define SEPARATOR				"_"
#define SEPARATOR2				"/"
#define PARAMETER_SCHEDULE		"I"
#define DEFAULT_PLANNING_COUNT	8
#define INACTIVE_PERIODE		"Inactive"
#define ACTIVE_PERIODE			"Active"
#define DISABLE_SHEDULE			"Disable"
#define ENABLE_SHEDULE			"Enable"

#define DEFAULT_NAME_STORE_SCHEDULE		"Store_Schedule"
#define DEFAULT_NAME_STORE_OPEN			"Opening"
#define DEFAULT_NAME_HOLIDAY			"Holiday"
#define DEFAULT_NAME_PROGRAM			"Program"
#define DEFAULT_NAME_LIGHT_SCHEDULE		"ZONE"
#define DEFAULT_NAME_SCHEDULE			"Ref_Schedule"
#define DEFAULT_NAME_SCHEDULE_UNUSED	"Unused"
#define DEFAULT_NAME_SCHEDULE_UNAMED	"Unnamed"
// BLOC TYPE
#define BLOC_INPUT			"INPUT"
#define BLOC_OUTPUT			"OUTPUT"
#define BLOC_GD				"GD"
#define BLOC_GD_PARAMETERS	"GD_PARAM"
#define BLOC_SENSOR			"SENSOR"
#define BLOC_RELAYS			"RELAYS"
#define BLOC_METER			"METER"
#define BLOC_ZONE_STATE		"ZONE_STATE"
#define BLOC_STATISTICS		"STATISTICS"

#define BLOC_INPUT_H			"INPUT_H"
#define BLOC_OUTPUT_H			"OUTPUT_H"
#define BLOC_GD_H				"GD_H"
#define BLOC_GD_PARAMETERS_H	"GD_PARAM_H"
#define BLOC_SENSOR_H			"SENSOR_H"
#define BLOC_RELAYS_H			"RELAYS_H"
#define BLOC_METER_H			"METER_H"
#define BLOC_ZONE_STATE_H		"ZONE_STATE_H"
// DATA ADDRESS METER
#define KW_ADR				"kw"
#define KWH_ADR				"kwh"
#define PK_ADR				"pk"
#define ACC_KWH_H_ADR		"acc_kwh_h"
#define ACC_KWH_LH_ADR		"acc_kwh_lh"
#define ACC_KWH_D_ADR		"acc_kwh_d"


// NODE OFFSET
#define INPUT_NODE_OFFSET		0
#define RELAYS_NODE_OFFSET		8
#define SENSOR_NODE_OFFSET		16
#define OUTPUT_NODE_OFFSET		32
#define ZONE_NODE_OFFSET		251
#define GD_PARAM_NODE_OFFSET	252
#define GD_NODE_OFFSET			253
#define METER_NODE_OFFSET		254
#define UNKNOWN_NODE_OFFSET		255
#define STATISTICS_OFFSET		256

// NODE TYPE
#define INPUT_TYPE		0
#define RELAY_TYPE		1
#define SENSOR_TYPE		2
#define OUTPUT_TYPE		3
#define METER_TYPE		6
#define GD_TYPE			16
#define UNKNOWN_TYPE	255

// XML NODE NAME
#define XML_NODE_RESPONSE		"resp"
#define XML_NODE_INPUT			"input"
#define XML_NODE_RELAY			"relay"
#define XML_NODE_SENSOR			"sensor"
#define XML_NODE_OUTPUT			"var_output"
#define XML_NODE_DATA			"data"
#define XML_NODE_SAMPLE			"y"
#define XML_NODE_TIME_ZONE		"timezone"
#define XML_NODE_DAY_LIGHTS		"daylightsavings"
#define XML_NODE_DATA_COUNT		"total_number"
#define XML_NODE_STOP_TIME		"stoptime"
#define XML_NODE_START_TIME		"starttime"
#define XML_NODE_YEAR			"year"
#define XML_NODE_MONTH			"month"
#define XML_NODE_DAY			"day"
#define XML_NODE_HOUR			"hour"
#define XML_NODE_MINUTE			"minute"
#define XML_NODE_SECOND			"second"
#define XML_NODE_EPOCH			"epoch"
#define XML_NODE_SCHEDULES		"schedules"
#define XML_NODE_SCHEDULE		"schedule"
#define XML_NODE_SH				"sh"
#define XML_NODE_SCH_DETAIL		"sch_detail"
#define XML_NODE_ON_TIME		"on_time"
#define XML_NODE_OFF_TIME		"off_time"
#define XML_NODE_WEEKDAYS		"weekdays"
#define XML_NODE_DAYS			"days"
#define XML_NODE_DESC			"desc"
#define XML_NODE_ENABLE			"enable"
#define XML_NODE_HOLIDAYS_COUNT			"holiday_count"
#define XML_NODE_HOLIDAY		"holiday"
#define XML_NODE_HOLIDAYS		"holidays"
#define XML_NODE_START			"start"
#define XML_NODE_END			"end"
#define XML_NODE_OPEN			"open"
#define XML_NODE_CLOSE			"close"
#define XML_NODE_ID				"id"
#define XML_NODE_DAYS			"days"
#define XML_NODE_DAY			"day"

#define XML_NODE_DEVICE			"device"
#define XML_NODE_NAME			"name"
#define XML_NODE_INDEX			"index"
#define XML_NODE_TYPE			"type"
#define XML_NODE_STYPE			"stype"
#define XML_NODE_ZONE			"zone"
#define XML_NODE_ON				"on"
#define XML_NODE_OFF			"off"

#define XML_NODE_METER			"meter"
#define XML_NODE_KW				"kw"
#define XML_NODE_KWH			"kwh"
#define XML_NODE_PK				"pk"
#define XML_NODE_ACC_KWH_H		"acc_kwh_hourly"
#define XML_NODE_ACC_KWH_LH		"acc_kwh_last_hour"
#define XML_NODE_ACC_KWH_D		"acc_kwh_daily"
#define XML_NODE_PK_EPOCH		"pk_epoch"
#define XML_NODE_KWH_RESER_EPOCH		"kwh_reset_epoch"
// XML ATTRIBUTE
#define XML_ATTRIBUT_ACTION			"action"
#define XML_ATTRIBUT_ERROR			"error"
#define XML_ATTRIBUT_NODE			"node"
#define XML_ATTRIBUT_POINT			"point"
#define XML_ATTRIBUT_MOD			"mod"
#define XML_ATTRIBUT_NAME			"name"
#define XML_ATTRIBUT_SAMPLE_RATE	"actual_sample_rate"
#define XML_ATTRIBUT_CID			"cid"
#define XML_ATTRIBUT_VID			"vid"
#define XML_ATTRIBUT_VAL			"val"
#define XML_ATTRIBUT_VALUE			"value"
#define XML_ATTRIBUT_ID				"id"
#define XML_ATTRIBUT_INDEX			"index"
#define XML_ATTRIBUT_TYPE			"type"
#define XML_ATTRIBUT_STATUS			"status"
#define XML_ATTRIBUT_COUNT			"count"

// INPUT & RELAY STATE
enum INPUT_STATE
{
	ON,
	OFF,
	NOT_ONLINE,
	BAD_PARAMETER
};
