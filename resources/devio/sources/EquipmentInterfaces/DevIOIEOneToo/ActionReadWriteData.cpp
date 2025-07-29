//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Equipment.h"
#include "ActionReadWriteData.h"
#include "EventChannel.h"
#include "ActionReadResult.h"

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#define BOOST_ASSIGN_MAX_PARAMS	10
#include "boost/assign.hpp"
#include "boost/regex.hpp"

namespace DevIO { namespace OneTooIE {


const ActionReadWriteData::CommandList ActionReadWriteData::commandList = 
{
				{5,  {5,  true, true,	DEVIO_DATA_FLOAT,	ActionData::None, "Fall detection threshold value"}},
				{6,  {6,  true, false,	DEVIO_DATA_USHORT,	ActionData::GetWrenchInfo, wiBatteryLevel, "Battery percentage"}},
				{10, {10, true, true,	DEVIO_DATA_FLOAT,	ActionData::AddSequence, opProgAngleTarget, "Angle release point"}},
				{13, {13, true, false,	DEVIO_DATA_FLOAT,	ActionData::None, opCurAngle, "Current release angle value"}}, // CURRENT_VALUES
				{15, {15, true, false,	DEVIO_DATA_ULONG,	ActionData::GetWrenchInfo, wiNombreDeSerrages, "Release number"}},
				{16, {16, true, false,	DEVIO_DATA_ULONG,	ActionData::None, "Release number since the last calibration"}},
				{17, {17, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Feature activation state"}},
				{18, {18, true, false,	DEVIO_DATA_USHORT,	ActionData::GetWrenchInfo, wiNumeroDeSerie, "Wrench serial number"}},
				{19, {19, true, false,	DEVIO_DATA_STRING,	ActionData::GetWrenchInfo, wiSoftwareVersion, "Software version and subversion"}},
				{20, {20, true, false,	DEVIO_DATA_STRING,	ActionData::GetWrenchInfo, wiDateDeCalibration, "Calibration Date"}},
				{22, {22, true, true,	DEVIO_DATA_ULONG,	ActionData::None, "Automatic turn off time"}}, //?
				{24, {24, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Current temperature"}},
				{25, {25, true, false,	DEVIO_DATA_FLOAT,	ActionData::None, opCurTorque, "Current torque value"}}, // CURRENT_VALUES
				{26, {26, true, true,	DEVIO_DATA_FLOAT,	ActionData::AddSequence, opProgTorqueTarget, "Torque release point"}},
				{27, {27, true, true,	DEVIO_DATA_FLOAT,	ActionData::CompensationFactor, "Torque compensation factor"}},
				{28, {28, true, true,	DEVIO_DATA_FLOAT,	ActionData::AddSequence, opSnugTorque, "Preloading value for angle modes"}},
				{29, {29, true, true,	DEVIO_DATA_BOOL,	ActionData::ResetZero, "Set zeroing"}},
				{30, {30, true, true,	DEVIO_DATA_USHORT,	ActionData::AddSequence, opProgType, "Wrench mode"}},
				{31, {31, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Wrench current status"}}, //?
				{32, {32, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Malfunction state"}}, //?
				{33, {33, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Malfunction alert"}}, //?
				{35, {35, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Wrench task flag"}},
				{36, {36, true, true,	DEVIO_BLOC,			ActionData::GetResult, "Get torquing parameters"}},
				{37, {37, true, true,	DEVIO_DATA_USHORT,	ActionData::None, "Acknowledge torquing"}},
				{40, {40, true, true,	DEVIO_DATA_BOOL,	ActionData::None, "Set current time"}},
				{41, {41, true, true,	DEVIO_DATA_BOOL,	ActionData::None, "Set current date"}},
				{44, {44, false, true,	DEVIO_DATA_ULONG,	ActionData::GetCurrentValues, "Start streaming"}},
				{45, {45, false, false,	DEVIO_DATA_USHORT,	ActionData::None, "Stop streaming"}},
				{46, {46, true, false,	DEVIO_DATA_STRING,	ActionData::GetWrenchInfo, wiSoftwareVersion, "Software full version"}},
				{47, {47, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Reset release number since last calibration"}},
				{48, {48, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "No release mode"}},
				{49, {49, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "No automatic rearmament mode"}},
				{50, {50, false, true,	DEVIO_DATA_BOOL,	ActionData::StartSequence, "Rearm wrench"}},

				// Spécifique OneToo
				{100, {100, true, true,	DEVIO_DATA_BYTE,	ActionData::AddSequence, opProgAccessory, "Accessory"}},
				{101, {101, true, true,	DEVIO_DATA_STRING,	ActionData::GetStatus, opIdSeq, "Current sequence"}},
				{102, {102, true, true,	DEVIO_DATA_STRING,	ActionData::AddSequence, opInAddress, "Set sequence parameter"}},
				{103, {103, true, false,	DEVIO_DATA_STRING,	ActionData::GetWrenchInfo, wiInAddress, "Get wrench info"}},

//				{1,  {1,  true, false,	DEVIO_DATA_FLOAT,	ActionData::None, "Current acceleration value"}},
//				{2,  {2,  true, false,	DEVIO_DATA_FLOAT,	ActionData::None, "Acceleration maximum value"}},
//				{3,  {3,  true, false,	DEVIO_DATA_FLOAT,	ActionData::None, "Norm maximal value"}},
//				{4,  {4,  true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Reset maximum parameters"}},
//				{7,  {7,  true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Low battery threshold value"}},
//				{8,  {8,  true, false,	DEVIO_DATA_STRING,	ActionData::None, "Current time"}},
//				{9,  {9,  true, false,	DEVIO_DATA_STRING,	ActionData::None, "Current date"}},
//				{11, {11, true, false,	DEVIO_DATA_FLOAT,	ActionData::None, "Current angle value"}},
//				{12, {12, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Reset angle on all axis"}},
//				{14, {14, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Lock sensor state"}},
//				{21, {21, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Turn off power supply"}},
//				{23, {23, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Temperature variation detection threshold value"}},
//				{27, {27, true, false,	DEVIO_DATA_FLOAT,	ActionData::None, "Torque compensation factor"}},
//				{34, {34, true, false,	DEVIO_DATA_USHORT,	ActionData::None, "Wrench locking state"}},
//				{38, {38, true, false,	DEVIO_BLOC,			ActionData::None, "Oldest unconfirmed torquing"}},
//				{39, {39, true, false,	DEVIO_BLOC,			ActionData::None, "All unconfirmed torquing"}},
//				{42, {42, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Get oldest unconfirmed torquing"}},
//				{43, {43, true, false,	DEVIO_DATA_BOOL,	ActionData::None, "Get all unconfirmed torquing"}},
};


const ActionReadWriteData::RecordTypes ActionReadWriteData::recordTypes =
{ 
	DEVIO_DATA_ULONG, // [0] : torquingId
	DEVIO_DATA_USHORT, // [1]  : year
	DEVIO_DATA_USHORT, // [2]  : month
	DEVIO_DATA_USHORT, // [3]  : date
	DEVIO_DATA_USHORT, // [4]  : hours
	DEVIO_DATA_USHORT, // [5]  : minutes
	DEVIO_DATA_USHORT, // [6]  : seconds
	DEVIO_DATA_USHORT, // [7]  : mode
	DEVIO_DATA_USHORT, // [8]  : informationFlag
	DEVIO_DATA_DOUBLE, // [9]  : torqueMax
	DEVIO_DATA_DOUBLE, // [10] : torqueSetPoint
	DEVIO_DATA_ULONG,  // [11] : torquingTime
	DEVIO_DATA_DOUBLE, // [12] : angleSetPoint
	DEVIO_DATA_DOUBLE, // [13] : angleMax
	DEVIO_DATA_DOUBLE, // [14] : angle40_100
	DEVIO_DATA_DOUBLE, // [15] : preloadingSetPoint
	DEVIO_DATA_DOUBLE, // [16] : preloadingValue
};

const ActionReadWriteData::FieldList ActionReadWriteData::fieldList = 
{
	{1, {
		{-2,   {-2, DEVIO_DATA_ULONG, "stop_streaming"}},
		{0x00, {0x00, NULL, "unknown"}},
		{0x04, {0x04, NULL, "end_cmd"}},
		{0x20, {0x20, DEVIO_DATA_BYTE, "type", true}},
		{0x21, {0x21, DEVIO_DATA_BYTE, "length", true}},
		{0x22, {0x22, DEVIO_DATA_STRING, "seq_barcode"}},
		{0x23, {0x23, DEVIO_DATA_BYTE, "err_code"}},
		{0x24, {0x24, NULL, "answer", true}},
		{0x25, {0x25, DEVIO_DATA_BYTE, "status"}},
		{0x26, {0x26, DEVIO_DATA_USHORT, "screw_num"}},
		{0x27, {0x27, DEVIO_DATA_BYTE, "info_code", true}},
		{0x28, {0x28, DEVIO_DATA_FLOAT, "torque_min", 0.001, &Equipment::torqueCompensationFactor}},
		{0x29, {0x29, DEVIO_DATA_FLOAT, "torque_max", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2A, {0x2A, DEVIO_DATA_FLOAT, "torque_target", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2B, {0x2B, DEVIO_DATA_FLOAT, "torque_safety", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2C, {0x2C, DEVIO_DATA_BYTE, "seq_auto"}},
		{0x2D, {0x2D, DEVIO_DATA_USHORT, "prog_reset_auto"}},
		{0x2E, {0x2E, DEVIO_DATA_BYTE, "extension"}},
		{0x2F, {0x2F, DEVIO_DATA_USHORT, "index"}}, // VERSION
		{0x30, {0x30, DEVIO_DATA_BYTE, "minutes"}},
		{0x31, {0x31, DEVIO_DATA_FLOAT, "prog_threshold_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x32, {0x32, DEVIO_DATA_BYTE, "seq_time"}},
		{0x33, {0x33, NULL, "start_sequence"}},
		{0x34, {0x34, NULL, "get_status"}},
		{0x35, {0x35, NULL, "get_result"}},
		{0x36, {0x36, NULL, "manage_seq"}},
		{0x37, {0x37, NULL, "get_seq_free_id"}},
		{0x38, {0x38, NULL, "del_seq"}},
		{0x39, {0x39, NULL, "add_seq_prog"}},
		{0x3A, {0x3A, DEVIO_DATA_STRING, "prog_barcode"}},
		{0x3B, {0x3B, DEVIO_DATA_BYTE, "prog_direction"}},
		{0x3C, {0x3C, DEVIO_DATA_FLOAT, "angle_min", 0.001}},
		{0x3D, {0x3D, DEVIO_DATA_FLOAT, "angle_target", 0.001}},
		{0x3E, {0x3E, DEVIO_DATA_FLOAT, "angle_max", 0.001}},
		{0x3F, {0x3F, DEVIO_DATA_USHORT, "chk"}},
		{0x40, {0x40, DEVIO_DATA_FLOAT, "torque_apply", 0.001, &Equipment::torqueCompensationFactor}},
		{0x41, {0x41, DEVIO_DATA_BYTE, "prog_accessory"}},
		{0x42, {0x42, DEVIO_DATA_STRING, "barcode"}},
		{0x43, {0x43, DEVIO_DATA_USHORT, "pgm_num"}},
		{0x44, {0x44, DEVIO_DATA_BYTE, "pgm_state"}},
		{0x45, {0x45, DEVIO_DATA_BYTE, "prog_pt_enable"}},
		{0x46, {0x46, DEVIO_DATA_STRING, "free_id"}},
		{0x47, {0x47, DEVIO_DATA_BYTE, "action"}},
		{0x48, {0x48, DEVIO_DATA_BYTE, "hours"}},
		{0x49, {0x49, DEVIO_DATA_FLOAT, "prog_angle_target", 0.001}},
		{0x4A, {0x4A, DEVIO_DATA_BYTE, "day"}},
		{0x4B, {0x4B, DEVIO_DATA_USHORT, "batch_cnt"}},
		{0x4C, {0x4C, DEVIO_DATA_FLOAT, "prog_pt_torque_value", 0.001, &Equipment::torqueCompensationFactor}},
		{0x4D, {0x4D, DEVIO_DATA_BYTE, "month"}},
		{0x4E, {0x4E, DEVIO_DATA_BYTE, "management_code"}},
		{0x4F, {0x4F, DEVIO_DATA_BYTE, "seq_jump"}},
		{0x50, {0x50, DEVIO_DATA_USHORT, "prog_id"}},
		{0x51, {0x51, DEVIO_DATA_USHORT, "prog_batchcount"}},
		{0x52, {0x52, DEVIO_DATA_USHORT, "req_num"}},
		{0x53, {0x53, DEVIO_DATA_USHORT, "seq_num"}},
		{0x54, {0x54, DEVIO_DATA_FLOAT, "prog_torque_target", 0.001, &Equipment::torqueCompensationFactor}},
		{0x55, {0x55, DEVIO_DATA_STRING, "user_name"}},
		{0x56, {0x56, NULL, "get_current_values"}},
		{0x57, {0x57, DEVIO_DATA_USHORT, "batch_num"}},
		{0x58, {0x58, DEVIO_DATA_FLOAT, "max_torque", 0.001}},
		{0x59, {0x59, DEVIO_DATA_USHORT, "year"}},
		{0x5A, {0x5A, DEVIO_DATA_BYTE, "batch_state"}},
		{0x5B, {0x5B, DEVIO_DATA_USHORT, "from_index"}}, // VERSION
		{0x5C, {0x5C, DEVIO_DATA_FLOAT, "prog_threshold_torque_angle", 0.001, &Equipment::torqueCompensationFactor}},
		{0x5D, {0x5D, DEVIO_DATA_USHORT, "to_index"}}, // VERSION
		{0x5E, {0x5E, DEVIO_DATA_BYTE, "seq_state"}},
		{0x5F, {0x5F, DEVIO_DATA_USHORT, "seq_id"}},
		{0x60, {0x60, DEVIO_DATA_STRING, "seq_name"}},
		{0x61, {0x61, DEVIO_DATA_FLOAT, "angle_apply", 0.001}},
		{0x62, {0x62, DEVIO_DATA_STRING, "curve_angle"}},
		{0x63, {0x63, DEVIO_DATA_BYTE, "curve"}},
		{0x64, {0x64, DEVIO_DATA_STRING, "curve_torque"}},
		{0x65, {0x65, DEVIO_DATA_BYTE, "bat_level", 20.0}},
		{0x66, {0x66, DEVIO_DATA_BYTE, "seq_retry"}},
		{0x67, {0x67, DEVIO_DATA_FLOAT, "snug_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x68, {0x68, DEVIO_DATA_FLOAT, "prog_pt_threshold", 0.001, &Equipment::torqueCompensationFactor}},
		{0x69, {0x69, DEVIO_DATA_STRING, "id_seq"}},
		{0x6A, {0x6A, DEVIO_DATA_FLOAT, "prog_pt_min_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x6B, {0x6B, DEVIO_DATA_FLOAT, "prog_pt_max_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x6C, {0x6C, DEVIO_DATA_USHORT, "limit"}},
		{0x6D, {0x6D, DEVIO_DATA_FLOAT, "prog_min_angle", 0.001}},
		{0x6E, {0x6E, DEVIO_DATA_STRING, "device_name"}},
		{0x6F, {0x6F, DEVIO_DATA_FLOAT, "prog_max_angle", 0.001}},
		{0x70, {0x70, DEVIO_DATA_STRING, "prog_name"}},
		{0x71, {0x71, DEVIO_DATA_BYTE, "config_error_code"}},
		{0x72, {0x72, DEVIO_DATA_FLOAT, "cur_angle", 0.001}},
		{0x73, {0x73, DEVIO_DATA_BYTE, "secondes"}},
		{0x74, {0x74, DEVIO_DATA_FLOAT, "cur_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x75, {0x75, DEVIO_DATA_BYTE, "prog_type"}},
		{0x76, {0x76, DEVIO_DATA_FLOAT, "prog_pt_start_angle", 0.001}},
		{0x77, {0x77, DEVIO_DATA_USHORT, "wrench_id"}},
		{0x78, {0x78, DEVIO_DATA_USHORT, "index_res"}}, // VERSION
		{0x79, {0x79, DEVIO_DATA_BYTE, "prog_pt_strategy"}},
		{0x7A, {0x7A, DEVIO_DATA_FLOAT, "prog_pt_total_angle", 0.001}},
		{0x7B, {0x7B, DEVIO_DATA_FLOAT, "prog_min_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x7C, {0x7C, DEVIO_DATA_FLOAT, "prog_safety_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x7D, {0x7D, DEVIO_DATA_FLOAT, "prog_max_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x7E, {0x7E, DEVIO_DATA_BYTE, "show_index"}},
		{0x80, {0x80, NULL, "manage_device"}},
		{0x81, {0x81, NULL, "get_last_index"}},
		{0x85, {0x85, NULL, "get_wrench_info"}},
	}},
	{ 2, {
		{-2,   {-2, DEVIO_DATA_ULONG, "stop_streaming"}},
		{0x00, {0x00, NULL, "unknown"}},
		{0x04, {0x04, NULL, "end_cmd"}},
		{0x20, {0x20, DEVIO_DATA_BYTE, "type", true}},
		{0x21, {0x21, DEVIO_DATA_BYTE, "length", true}},
		{0x22, {0x22, DEVIO_DATA_STRING, "seq_barcode"}},
		{0x23, {0x23, DEVIO_DATA_BYTE, "err_code"}},
		{0x24, {0x24, NULL, "answer", true}},
		{0x25, {0x25, DEVIO_DATA_BYTE, "status"}},
		{0x26, {0x26, DEVIO_DATA_USHORT, "screw_num"}},
		{0x27, {0x27, DEVIO_DATA_USHORT, "info_code", true}},
		{0x28, {0x28, DEVIO_DATA_FLOAT, "torque_min", 0.001, &Equipment::torqueCompensationFactor}},
		{0x29, {0x29, DEVIO_DATA_FLOAT, "torque_max", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2A, {0x2A, DEVIO_DATA_FLOAT, "torque_target", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2B, {0x2B, DEVIO_DATA_FLOAT, "torque_safety", 0.001, &Equipment::torqueCompensationFactor}},
		{0x2C, {0x2C, DEVIO_DATA_BYTE, "seq_auto"}},
		{0x2D, {0x2D, DEVIO_DATA_USHORT, "prog_reset_auto"}},
		{0x2E, {0x2E, DEVIO_DATA_BYTE, "extension"}},
		{0x2F, {0x2F, DEVIO_DATA_ULONG, "index"}}, // VERSION
		{0x30, {0x30, DEVIO_DATA_BYTE, "minutes"}},
		{0x31, {0x31, DEVIO_DATA_FLOAT, "prog_threshold_torque", 0.001}},
		{0x32, {0x32, DEVIO_DATA_BYTE, "seq_time"}},
		{0x33, {0x33, NULL, "start_sequence"}},
		{0x34, {0x34, NULL, "get_status"}},
		{0x35, {0x35, NULL, "get_result"}},
		{0x36, {0x36, NULL, "manage_seq"}},
		{0x37, {0x37, NULL, "get_seq_free_id"}},
		{0x38, {0x38, NULL, "del_seq"}},
		{0x39, {0x39, NULL, "add_seq_prog"}},
		{0x3A, {0x3A, DEVIO_DATA_STRING, "prog_barcode"}},
		{0x3B, {0x3B, DEVIO_DATA_BYTE, "prog_direction"}},
		{0x3C, {0x3C, DEVIO_DATA_FLOAT, "angle_min", 0.001}},
		{0x3D, {0x3D, DEVIO_DATA_FLOAT, "angle_target", 0.001}},
		{0x3E, {0x3E, DEVIO_DATA_FLOAT, "angle_max", 0.001}},
		{0x3F, {0x3F, DEVIO_DATA_USHORT, "chk"}},
		{0x40, {0x40, DEVIO_DATA_FLOAT, "torque_apply", 0.001, &Equipment::torqueCompensationFactor}},
		{0x41, {0x41, DEVIO_DATA_BYTE, "prog_accessory"}},
		{0x42, {0x42, DEVIO_DATA_STRING, "barcode"}},
		{0x43, {0x43, DEVIO_DATA_USHORT, "pgm_num"}},
		{0x44, {0x44, DEVIO_DATA_BYTE, "pgm_state"}},
		{0x45, {0x45, DEVIO_DATA_BYTE, "prog_pt_enable"}},
		{0x46, {0x46, DEVIO_DATA_STRING, "free_id"}},
		{0x47, {0x47, DEVIO_DATA_BYTE, "action"}},
		{0x48, {0x48, DEVIO_DATA_BYTE, "hours"}},
		{0x49, {0x49, DEVIO_DATA_FLOAT, "prog_angle_target", 0.001}},
		{0x4A, {0x4A, DEVIO_DATA_BYTE, "day"}},
		{0x4B, {0x4B, DEVIO_DATA_USHORT, "batch_cnt"}},
		{0x4C, {0x4C, DEVIO_DATA_FLOAT, "prog_pt_torque_value", 0.001}},
		{0x4D, {0x4D, DEVIO_DATA_BYTE, "month"}},
		{0x4E, {0x4E, DEVIO_DATA_BYTE, "management_code"}},
		{0x4F, {0x4F, DEVIO_DATA_BYTE, "seq_jump"}},
		{0x50, {0x50, DEVIO_DATA_USHORT, "prog_id"}},
		{0x51, {0x51, DEVIO_DATA_USHORT, "prog_batchcount"}},
		{0x52, {0x52, DEVIO_DATA_USHORT, "req_num"}},
		{0x53, {0x53, DEVIO_DATA_USHORT, "seq_num"}},
		{0x54, {0x54, DEVIO_DATA_FLOAT, "prog_torque_target", 0.001, &Equipment::torqueCompensationFactor}},
		{0x55, {0x55, DEVIO_DATA_STRING, "user_name"}},
		{0x56, {0x56, NULL, "get_current_values"}},
		{0x57, {0x57, DEVIO_DATA_USHORT, "batch_num"}},
		{0x58, {0x58, DEVIO_DATA_FLOAT, "max_torque", 0.001}},
		{0x59, {0x59, DEVIO_DATA_USHORT, "year"}},
		{0x5A, {0x5A, DEVIO_DATA_BYTE, "batch_state"}},
		{0x5B, {0x5B, DEVIO_DATA_ULONG, "from_index"}}, // VERSION
		{0x5C, {0x5C, DEVIO_DATA_FLOAT, "prog_threshold_torque_angle", 0.001}},
		{0x5D, {0x5D, DEVIO_DATA_ULONG, "to_index"}}, // VERSION
		{0x5E, {0x5E, DEVIO_DATA_BYTE, "seq_state"}},
		{0x5F, {0x5F, DEVIO_DATA_USHORT, "seq_id"}},
		{0x60, {0x60, DEVIO_DATA_STRING, "seq_name"}},
		{0x61, {0x61, DEVIO_DATA_FLOAT, "angle_apply", 0.001}},
		{0x62, {0x62, DEVIO_DATA_STRING, "curve_angle"}},
		{0x63, {0x63, DEVIO_DATA_BYTE, "curve"}},
		{0x64, {0x64, DEVIO_DATA_STRING, "curve_torque"}},
		{0x65, {0x65, DEVIO_DATA_BYTE, "bat_level", 20.0}},
		{0x66, {0x66, DEVIO_DATA_BYTE, "seq_retry"}},
		{0x67, {0x67, DEVIO_DATA_FLOAT, "snug_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x68, {0x68, DEVIO_DATA_FLOAT, "prog_pt_threshold", 0.001}},
		{0x69, {0x69, DEVIO_DATA_STRING, "id_seq"}},
		{0x6A, {0x6A, DEVIO_DATA_FLOAT, "prog_pt_min_torque", 0.001}},
		{0x6B, {0x6B, DEVIO_DATA_FLOAT, "prog_pt_max_torque", 0.001}},
		{0x6C, {0x6C, DEVIO_DATA_USHORT, "limit"}},
		{0x6D, {0x6D, DEVIO_DATA_FLOAT, "prog_min_angle", 0.001}},
		{0x6E, {0x6E, DEVIO_DATA_STRING, "device_name"}},
		{0x6F, {0x6F, DEVIO_DATA_FLOAT, "prog_max_angle", 0.001}},
		{0x70, {0x70, DEVIO_DATA_STRING, "prog_name"}},
		{0x71, {0x71, DEVIO_DATA_BYTE, "config_error_code"}},
		{0x72, {0x72, DEVIO_DATA_FLOAT, "cur_angle", 0.001}},
		{0x73, {0x73, DEVIO_DATA_BYTE, "secondes"}},
		{0x74, {0x74, DEVIO_DATA_FLOAT, "cur_torque", 0.001, &Equipment::torqueCompensationFactor}},
		{0x75, {0x75, DEVIO_DATA_BYTE, "prog_type"}},
		{0x76, {0x76, DEVIO_DATA_FLOAT, "prog_pt_start_angle", 0.001}},
		{0x77, {0x77, DEVIO_DATA_USHORT, "wrench_id"}},
		{0x78, {0x78, DEVIO_DATA_USHORT, "index_res"}}, // VERSION
		{0x79, {0x79, DEVIO_DATA_BYTE, "prog_pt_strategy"}},
		{0x7A, {0x7A, DEVIO_DATA_FLOAT, "prog_pt_total_angle", 0.001}},
		{0x7B, {0x7B, DEVIO_DATA_FLOAT, "prog_min_torque", 0.001}},
		{0x7C, {0x7C, DEVIO_DATA_FLOAT, "prog_safety_torque", 0.001}},
		{0x7D, {0x7D, DEVIO_DATA_FLOAT, "prog_max_torque", 0.001}},
		{0x7E, {0x7E, DEVIO_DATA_BYTE, "show_index"}},
		{0x80, {0x80, NULL, "manage_device"}},
		{0x81, {0x81, NULL, "get_last_index"}},
		{0x85, {0x85, NULL, "get_wrench_info"}},
} },
};

const ActionReadWriteData::WrenchInfoCodeList ActionReadWriteData::wrenchInfoCodeList = 
{
				//{0,  {0, "etat_wifi", DEVIO_DATA_UINT}},
				//{1,  {1, "numero_de_serie", DEVIO_DATA_UINT}},
				//{2,  {2, "date_de_calibration", DEVIO_DATA_STRING}},
				//{3,  {3, "nombre_daccessoires_connectes", DEVIO_DATA_UINT}},
				//{4,  {4, "id_accessoire_1", DEVIO_DATA_STRING}},
				//{5,  {5, "id_accessoire_2", DEVIO_DATA_STRING}},
				//{6,  {6, "bouton_1_programme", DEVIO_DATA_UINT}},
				//{7,  {7, "bouton_2_programme", DEVIO_DATA_UINT}},
				//{8,  {8, "nombre_de_serrages", DEVIO_DATA_UINT}},
				//{9,  {9, "couple_tournevis_maxi", DEVIO_DATA_FLOAT, 0.001}},
				//{10, {10, "flexion_maxi_1", DEVIO_DATA_FLOAT, 0.001}},
				//{11, {11, "flexion_maxi_2", DEVIO_DATA_FLOAT, 0.001}},
				//{12, {12, "zero_tournevis", DEVIO_DATA_ULONG}},
				//{13, {13, "zero_flexion_1", DEVIO_DATA_ULONG}},
				//{14, {14, "zero_flexion_2", DEVIO_DATA_ULONG}},
				//{15, {15, "hostname", DEVIO_DATA_STRING}},
				//{16, {16, "id_1", DEVIO_DATA_STRING}},
				//{17, {17, "level_1", DEVIO_DATA_BYTE}},
				//{18, {18, "length_1", DEVIO_DATA_FLOAT, 0.001}},
				//{19, {19, "coef_1", DEVIO_DATA_FLOAT, 0.001}},
				//{20, {20, "torque_max_1", DEVIO_DATA_FLOAT, 0.001}},
				//{21, {21, "flexion_1", DEVIO_DATA_FLOAT, 0.001}},
				//{22, {22, "note_1", DEVIO_DATA_STRING}},
				//{23, {23, "id_2", DEVIO_DATA_STRING}},
				//{24, {24, "level_2", DEVIO_DATA_BYTE}},
				//{25, {25, "length_2", DEVIO_DATA_FLOAT, 0.001}},
				//{26, {26, "coef_2", DEVIO_DATA_FLOAT, 0.001}},
				//{27, {27, "torque_max_2", DEVIO_DATA_FLOAT, 0.001}},
				//{28, {28, "flexion_2", DEVIO_DATA_FLOAT, 0.001}},
				//{29, {29, "note_2", DEVIO_DATA_STRING}},
				//{30, {30, "protocole_version", DEVIO_DATA_STRING}},
				//{31, {31, "software_version", DEVIO_DATA_STRING}},
				//{32, {32, "battery_level", DEVIO_DATA_BYTE, 20.}},


{  0, {0x0000, "WifiStrength", DEVIO_DATA_UINT}},
{  1, {0x0001, "SerialNumber", DEVIO_DATA_UINT}},
{  2, {0x0002, "VerificationDate", DEVIO_DATA_STRING}},
{  3, {0x0003, "ConnectedAccessoryNumber", DEVIO_DATA_STRING}},
{  4, {0x0004, "ROMAccessory1", DEVIO_DATA_STRING}},
{  5, {0x0005, "ROMAccessory2", DEVIO_DATA_STRING}},
{  6, {0x0006, "ProgrammedButton1", DEVIO_DATA_UINT}},
{  7, {0x0007, "ProgrammedButton1", DEVIO_DATA_UINT}},
{  8, {0x0008, "GlobalTightenCount", DEVIO_DATA_UINT}},
{  9, {0x0009, "MaxScrewGage", DEVIO_DATA_UINT}},
{ 10, {0x000A, "MaxFlexion1Gage", DEVIO_DATA_UINT}},
{ 11, {0x000B, "MaxFlexion2Gage", DEVIO_DATA_UINT}},
{ 12, {0x000C, "ScrewdriverZero", DEVIO_DATA_UINT}},
{ 13, {0x000D, "Flexion1Zero", DEVIO_DATA_UINT}},
{ 14, {0x000E, "Flexion2Zero", DEVIO_DATA_UINT}},
{ 15, {0x000F, "Hostname", DEVIO_DATA_STRING}},
{ 16, {0x0010, "SerialNumberAccessory1", DEVIO_DATA_STRING}},
{ 17, {0x0011, "Level1", DEVIO_DATA_UINT}},
{ 18, {0x0012, "Length1", DEVIO_DATA_UINT}},
{ 19, {0x0013, "Coef1", DEVIO_DATA_UINT}},
{ 20, {0x0014, "TorqueMax1", DEVIO_DATA_UINT}},
{ 21, {0x0015, "Flexion1", DEVIO_DATA_UINT }},
{ 22, {0x0016, "Note1", DEVIO_DATA_STRING }},
{ 23, {0x0017, "SerialNumberAccessory2", DEVIO_DATA_STRING}},
{ 24, {0x0018, "Level2", DEVIO_DATA_UINT}},
{ 25, {0x0019, "Length2", DEVIO_DATA_UINT}},
{ 26, {0x001A, "Coef2", DEVIO_DATA_UINT}},
{ 27, {0x001B, "TorqueMax2", DEVIO_DATA_UINT}},
{ 28, {0x001C, "Flexion2", DEVIO_DATA_UINT}},
{ 29, {0x001D, "Note2", DEVIO_DATA_STRING}},
{ 30, {0x001E, "ProtocoleVersion", DEVIO_DATA_STRING}},
{ 31, {0x001F, "SoftVersion", DEVIO_DATA_STRING}},
{ 32, {0x0020, "BatteryLevel", DEVIO_DATA_UINT}},
{ 33, {0x0021, "AA0Factor", DEVIO_DATA_DOUBLE}},
{ 34, {0x0022, "BB0Factor", DEVIO_DATA_DOUBLE}},
{ 35, {0x0023, "CC0Factor", DEVIO_DATA_DOUBLE}},
{ 36, {0x0024, "AAFactor", DEVIO_DATA_DOUBLE}},
{ 37, {0x0025, "BBFactor", DEVIO_DATA_DOUBLE}},
{ 38, {0x0026, "CCFactor", DEVIO_DATA_DOUBLE}},
{ 39, {0x0027, "ScOffsetFactor", DEVIO_DATA_DOUBLE}},
{ 40, {0x0028, "ScGainFactor", DEVIO_DATA_DOUBLE}},
{ 41, {0x0029, "FlexAngleFactor", DEVIO_DATA_DOUBLE}},
{ 42, {0x002A, "ScAngleFactor", DEVIO_DATA_DOUBLE}},
{ 43, {0x002B, "Frequency", DEVIO_DATA_UINT}},
{ 44, {0x002C, "OpenProtocolVersion", DEVIO_DATA_STRING}},
{ 45, {0x002D, "EcoMode", DEVIO_DATA_UINT}},
{ 46, {0x002E, "Active1Wire", DEVIO_DATA_UINT}},
{ 47, {0x002F, "DefaultLength", DEVIO_DATA_UINT}},
{ 48, {0x0030, "DefaultMaxTorque", DEVIO_DATA_UINT}},
{ 49, {0x0031, "DefaultCorFactor", DEVIO_DATA_UINT}},
{ 50, {0x0032, "DefaultFlexionFactor", DEVIO_DATA_UINT}},
{ 51, {0x0033, "BarcodeReader", DEVIO_DATA_UINT}},
{ 52, {0x0034, "BarcodeActive", DEVIO_DATA_UINT}},
{ 53, {0x0035, "SendJsonFile", DEVIO_DATA_UINT}},
{ 54, {0x0036, "URLFTPServer", DEVIO_DATA_STRING}},
{ 55, {0x0037, "NbScan", DEVIO_DATA_UINT}},
{ 56, {0x0038, "MaskScan1", DEVIO_DATA_STRING}},
{ 57, {0x0039, "MaskScan2", DEVIO_DATA_STRING}},
{ 58, {0x003A, "MaskScan3", DEVIO_DATA_STRING}},
{ 59, {0x003B, "MaskScan4", DEVIO_DATA_STRING}},
{ 60, {0x003C, "MaskScan5", DEVIO_DATA_STRING}},
{ 61, {0x003D, "MaskScan6", DEVIO_DATA_STRING}},
{ 62, {0x003E, "MaskScan7", DEVIO_DATA_STRING}},
{ 63, {0x003F, "MaskScan8", DEVIO_DATA_STRING}},
{ 64, {0x0040, "ActionScan1", DEVIO_DATA_STRING}},
{ 65, {0x0041, "ActionScan2", DEVIO_DATA_STRING}},
{ 66, {0x0042, "ActionScan3", DEVIO_DATA_STRING}},
{ 67, {0x0043, "ActionScan4", DEVIO_DATA_STRING}},
{ 68, {0x0044, "ActionScan5", DEVIO_DATA_STRING}},
{ 69, {0x0045, "ActionScan6", DEVIO_DATA_STRING}},
{ 70, {0x0046, "ActionScan7", DEVIO_DATA_STRING}},
{ 71, {0x0047, "ActionScan8", DEVIO_DATA_STRING}},
{ 72, {0x0048, "PLCInputBit0", DEVIO_DATA_UINT}},
{ 73, {0x0049, "PLCInputBit1", DEVIO_DATA_UINT}},
{ 74, {0x004A, "PLCInputBit2", DEVIO_DATA_UINT}},
{ 75, {0x004B, "PLCInputBit3", DEVIO_DATA_UINT}},
{ 76, {0x004C, "PLCInputBit4", DEVIO_DATA_UINT}},
{ 77, {0x004D, "PLCInputBit5", DEVIO_DATA_UINT}},
{ 78, {0x004E, "PLCInputBit6", DEVIO_DATA_UINT}},
{ 79, {0x004F, "PLCInputBit7", DEVIO_DATA_UINT}},
{ 80, {0x0050, "PLCInputBit8", DEVIO_DATA_UINT}},
{ 81, {0x0051, "PLCInputBit9", DEVIO_DATA_UINT}},
{ 82, {0x0052, "PLCInputBit10", DEVIO_DATA_UINT}},
{ 83, {0x0053, "PLCInputBit11", DEVIO_DATA_UINT}},
{ 84, {0x0054, "PLCInputBit12", DEVIO_DATA_UINT}},
{ 85, {0x0055, "PLCInputBit13", DEVIO_DATA_UINT}},
{ 86, {0x0056, "PLCInputBit14", DEVIO_DATA_UINT}},
{ 87, {0x0057, "PLCInputBit15", DEVIO_DATA_UINT}},
{ 88, {0x0058, "PLCOutpuBit0", DEVIO_DATA_UINT}},
{ 89, {0x0059, "PLCOutputBit1", DEVIO_DATA_UINT}},
{ 90, {0x005A, "PLCOutputBit2", DEVIO_DATA_UINT}},
{ 91, {0x005B, "PLCOutputBit3", DEVIO_DATA_UINT}},
{ 92, {0x005C, "PLCOutputBit4", DEVIO_DATA_UINT}},
{ 93, {0x005D, "PLCOutputbit5", DEVIO_DATA_UINT}},
{ 94, {0x005E, "PLCOutputBit6", DEVIO_DATA_UINT}},
{ 95, {0x005F, "PLCOutputBit7", DEVIO_DATA_UINT}},
{ 96, {0x0060, "PLCOutputBit8", DEVIO_DATA_UINT}},
{ 97, {0x0061, "PLCOutputBit9", DEVIO_DATA_UINT}},
{ 98, {0x0062, "PLCOutputBit10", DEVIO_DATA_UINT}},
{ 99, {0x0063, "PLCOutputBit11", DEVIO_DATA_UINT}},
{100, {0x0064, "PL OutputBit12", DEVIO_DATA_UINT}},
{101, {0x0065, "PLCOutputBit13", DEVIO_DATA_UINT}},
{102, {0x0066, "PLCOutputBit14", DEVIO_DATA_UINT}},
{103, {0x0067, "PLCOutputBit15", DEVIO_DATA_UINT}},
{104, {0x0068, "Flexion1Channel", DEVIO_DATA_UINT}},
{105, {0x0069, "Flexion2Channel", DEVIO_DATA_UINT}},
{106, {0x006A, "TorsionChannel", DEVIO_DATA_UINT}},
{107, {0x006B, "ADCMCUFirmwareVersion", DEVIO_DATA_STRING}},
{108, {0x006C, "IHMMCUFirmwareVersion", DEVIO_DATA_STRING}},
{109, {0x006D, "DeviceName", DEVIO_DATA_STRING}},
{110, {0x006E, "UserName", DEVIO_DATA_STRING}},
{111, {0x006F, "DisplayReportTime", DEVIO_DATA_UINT}},
{112, {0x0070, "BarcodeType1", DEVIO_DATA_UINT}},
{113, {0x0071, "BarcodeType2", DEVIO_DATA_UINT}},
{114, {0x0072, "BarcodeType3", DEVIO_DATA_UINT}},
{115, {0x0073, "BarcodeType4", DEVIO_DATA_UINT}},
{116, {0x0074, "BarcodeType5", DEVIO_DATA_UINT}},
{117, {0x0075, "BarcodeType6", DEVIO_DATA_UINT}},
{118, {0x0076, "BarcodeType7", DEVIO_DATA_UINT}},
{119, {0x0077, "BarcodeType8", DEVIO_DATA_UINT}},
{120, {0x0078, "BarcodeMinSize1", DEVIO_DATA_UINT}},
{121, {0x0079, "BarcodeMinSize2", DEVIO_DATA_UINT}},
{122, {0x007A, "BarcodeMinSize3", DEVIO_DATA_UINT}},
{123, {0x007B, "BarcodeMinSize4", DEVIO_DATA_UINT}},
{124, {0x007C, "BarcodeMinSize5", DEVIO_DATA_UINT}},
{125, {0x007D, "BarcodeMinSize6", DEVIO_DATA_UINT}},
{126, {0x007E, "BarcodeMinSize7", DEVIO_DATA_UINT}},
{127, {0x007F, "BarcodeMinSize8", DEVIO_DATA_UINT}},
{128, {0x0080, "BarcodeMaxSize1", DEVIO_DATA_UINT}},
{129, {0x0081, "BarcodeMaxSize2", DEVIO_DATA_UINT}},
{130, {0x0082, "BarcodeMaxSize3", DEVIO_DATA_UINT}},
{131, {0x0083, "BarcodeMaxSize4", DEVIO_DATA_UINT}},
{132, {0x0084, "BarcodeMaxSize5", DEVIO_DATA_UINT}},
{133, {0x0085, "BarcodeMaxSize6", DEVIO_DATA_UINT}},
{134, {0x0086, "BarcodeMaxSize7", DEVIO_DATA_UINT}},
{135, {0x0087, "BarcodeMaxSize8", DEVIO_DATA_UINT}},
{136, {0x0088, "ManualModeDefaultWorkType", DEVIO_DATA_UINT}},
{137, {0x0089, "ManualModeDefaultNumber", DEVIO_DATA_UINT}},
{138, {0x008A, "EnableAbortButton", DEVIO_DATA_UINT}},
{139, {0x008B, "OperatingModeBeginMode", DEVIO_DATA_UINT}},
{140, {0x008C, "NumberMaxResults", DEVIO_DATA_UINT}},
{141, {0x008D, "DatabaseResultCount", DEVIO_DATA_UINT}},
{142, {0x008E, "JsonFilesResultCount", DEVIO_DATA_UINT}},
{143, {0x008F, "FreeSpace", DEVIO_DATA_UINT}},
{144, {0x0090, "NbSequenceMax", DEVIO_DATA_UINT}},
{145, {0x0091, "NbProgramMax", DEVIO_DATA_UINT}},
{146, {0x0092, "SeqCount", DEVIO_DATA_UINT}},
{147, {0x0093, "ProgCount", DEVIO_DATA_UINT}},
{148, {0x0094, "DelayBetweenCalibration", DEVIO_DATA_UINT}},
{149, {0x0095, "AuthorizedTightenNumber", DEVIO_DATA_UINT}},
{150, {0x0096, "PartialTightenCount", DEVIO_DATA_UINT}},
{151, {0x0097, "TighteningLimitPrealert", DEVIO_DATA_UINT}},
{152, {0x0098, "TighteningLimitAlert", DEVIO_DATA_UINT }},
{153, {0x0099, "DeadlinePrewarning", DEVIO_DATA_UINT}},
{154, {0x009A, "DeadlineWarning", DEVIO_DATA_UINT}},
{155, {0x009B, "RemainingDays", DEVIO_DATA_UINT}},
{156, {0x009C, "MetroUserConnected", DEVIO_DATA_UINT}},
{157, {0x009D, "SoftwareFinition", DEVIO_DATA_UINT}},
{158, {0x009E, "MeasurementUnit", DEVIO_DATA_UINT}},
{159, {0x009F, "Langage", DEVIO_DATA_STRING}},
{160, {0x00A0, "ActiveTimeLimit", DEVIO_DATA_UINT}},
{161, {0x00A1, "TimeZone", DEVIO_DATA_STRING}},
{162, {0x00A2, "BarcodeMode", DEVIO_DATA_UINT}},
{163, {0x00A3, "NumberResults", DEVIO_DATA_UINT}},
{164, {0x00A4, "MutltiConnection", DEVIO_DATA_UINT}},
{165, {0x00A5, "BuzzerVolume", DEVIO_DATA_UINT}},



};

const ActionReadWriteData::RequestList ActionReadWriteData::requestList = 
{
				{GetStatus, {GetStatus, 0x34}},
				{GetResult, {GetResult, 0x35}},
				{GetCurrentValues, {GetCurrentValues, 0x56}},
				{AddSequence, {AddSequence, 0x39}},
				{StartSequence, {StartSequence, 0x33}},
				{GetWrenchInfo, {GetWrenchInfo, 0x85}},
				{GetSequenceFreeId, {GetSequenceFreeId, 0x37}},
				{ManageSequence, {ManageSequence, 0x36}},
				{DeleteSequence, {DeleteSequence, 0x38}},
				{ManageDevice, {ManageDevice, 0x36}},
//				{ ManageButtons, RequestDesc(ResetZero, 0x82}},
//				{ ResetZero, {ResetZero, 0x83}},
//				{ ResetParameters, {ResetParameters, 0x84}},
};

const ActionData::BlocToFieldsMap ActionData::blocToFields =
		boost::assign::map_list_of<std::string, FieldToBlocMap>
				( "", boost::assign::map_list_of<ActionData::FieldCode, ActionData::FieldToBloc>
										(ActionData::opIdSeq, FieldToBloc("#101"))
										(ActionData::opBatLevel, FieldToBloc("#6", DEVIO_DATA_USHORT))
										(ActionData::opStopStreaming, FieldToBloc("#44/100", DEVIO_DATA_ULONG))
										)
				( "CURRENT_VALUES", boost::assign::map_list_of<ActionData::FieldCode, ActionData::FieldToBloc>
										(ActionData::opCurAngle, FieldToBloc("#13"))
										(ActionData::opCurTorque, FieldToBloc("#25"))
										(ActionData::opIndex, FieldToBloc("#102/2F"))
										)
				( "#36/0", boost::assign::map_list_of<ActionData::FieldCode, ActionData::FieldToBloc>
										(ActionData::opIdSeq, FieldToBloc("[0]"))
										(ActionData::opIndex, FieldToBloc(""))
										(ActionData::opStatus, FieldToBloc(""))
										(ActionData::opSeqNum, FieldToBloc(""))
										(ActionData::opProgNum, FieldToBloc(""))
										(ActionData::opSeqState, FieldToBloc(""))
										(ActionData::opProgState, FieldToBloc(""))
										(ActionData::opBatchState, FieldToBloc("[8]"))
										(ActionData::opTorqueTarget, FieldToBloc("[10]", DEVIO_DATA_DOUBLE))
										(ActionData::opTorqueApply, FieldToBloc("[9]", DEVIO_DATA_DOUBLE))
										(ActionData::opAngleTarget, FieldToBloc("[12]", DEVIO_DATA_DOUBLE))
										(ActionData::opAngleApply, FieldToBloc("[13]", DEVIO_DATA_DOUBLE))
										(ActionData::opYear, FieldToBloc("[1]"))
										(ActionData::opMonth, FieldToBloc("[2]"))
										(ActionData::opDay, FieldToBloc("[3]"))
										(ActionData::opHours, FieldToBloc("[4]"))
										(ActionData::opMinutes, FieldToBloc("[5]"))
										(ActionData::opSecondes, FieldToBloc("[6]"))
										)
;

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment, opUnknown )
	, m_readWriteRequest( readWriteRequest )
	, m_nbRetry(0)
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}


void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}

ActionData::ActionData(Equipment & equipment, unsigned int rc, Request re)
	: Action( equipment )
	, m_responseCode( rc )
	, m_request(re)
	, m_failureReason(DEVIO_OK)
	, m_started( false )
	, m_occurences( 0 )
{
}

Action::Result ActionData::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): action time out") % m_equipment.id.equipmentAddress;
	m_failureReason = DEVIO_TIMEOUT_RESPONSE;
	return Failed;
}

std::string ActionData::cleanUp(const std::string& r, bool& ok, bool& error, size_t& rawlen)
{
	std::string result;
	bool escape = false, start = false;
	ok = false;
	error = false;
	size_t i = 0;
	for (; !ok && i < r.length(); ++i)
	{
		if (r[i] != '\x4' && !start)
			continue;
		if (escape)
		{
			result.append(1, r[i]);
			if (r[i] == '\xff')
				ok = true;
			else if (r[i] != '\x4')
			{
				i -= 1;
				error = true;
				break;
			}
			escape = false;
		}
		else if (r[i] == '\x4')
		{
			if (!result.empty())
				escape = true;
			else
			{
				start = true;
				result.append(1, r[i]);
			}
		}
		else
			result.append(1, r[i]);
	}

	rawlen = i;
	return result;
}

USHORT ActionData::parseAddress(bool read, PUCHAR pucAddress, std::string & command, size_t& descNo, std::string& param) const
{
	boost::regex ra("#([0-9]+)(?:/([0-9A-F]+))?"); // Avec paramètres ignorés
//	boost::regex ra("#([0-9]+)"); // Sans paramètre
	boost::cmatch mr;
	if ( !boost::regex_match( (PSZ)pucAddress, mr, ra ) )
		return DEVIO_NO_OK;

	descNo = atoi( mr.str(1).c_str() );

	CommandList::const_iterator it = commandList.find(descNo);
	if (it == commandList.end() || it->second.description.empty())
		return DEVIO_NO_OK;

	const CommandDesc& commandDesc = it->second;
	if ((!read || !commandDesc.readCommand) && (read || !commandDesc.writeCommand))
		return DEVIO_NO_OK;

	if (mr[2].matched)
		param = mr.str(2);

	return DEVIO_OK;
}

bool ActionData::parseField(const Equipment& eq, const FieldDesc& f, const std::string& r, Value::Ptr& v, int& s)
{
	return parseField(eq, f.devioType, f.scale, f.adjustmentFunction, f.code, f.description, r, v, -1, s);
}

bool ActionData::parseField(const Equipment& eq, USHORT t, double sc, AdjustmentFunction af, int c, const std::string& d, const std::string& r, Value::Ptr& v, int l, int& s)
{
	union {
		unsigned char auc[8];
		unsigned short aus[4];
		unsigned long aul[2];
		double d;
		float f;
	} tmpVal;

	_DEVIO_VALUE val = {0};

	if (t == DEVIO_DATA_STRING && (r.size() >= 1 || l >= 1))
	{
		val.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		val.sBuffer.usLength = (l == -1 ? r[0] : l) * 2;
		val.sBuffer.usLengthMax = (l == -1 ? r[0] : l) * 2;
		val.sBuffer.pvData = PVOID(r.data() + (l == -1 ? 1 : 0));
	}
	else if (t == DEVIO_DATA_STRING)
		return false;

	v.reset(new Value(t, val));

	DevIO::kit::RefValue value(static_cast<e_DEVIO_Objects>(t), v->devioValue);

	switch(t)
	{
	case DEVIO_DATA_BYTE:
		{
		BYTE data = BYTE(r[0]);
		if (af != 0)
			data = static_cast<BYTE>(data * ((eq).*(af))());
		if (sc == 1.0)
			value << data;
		else
			value << static_cast<double>(data) * sc;
		s = 1;
		break;
		}
	case DEVIO_DATA_USHORT:
		memcpy(&tmpVal, r.data(), 2);
		std::swap(tmpVal.auc[0], tmpVal.auc[1]);
		if (af != 0)
			tmpVal.aus[0] = static_cast<USHORT>(tmpVal.aus[0] * ((eq).*(af))());
		value << tmpVal.aus[0];
		s = 2;
		break;
	case DEVIO_DATA_UINT:
	case DEVIO_DATA_ULONG:
		memcpy(&tmpVal, r.data(), 4);
		std::swap(tmpVal.auc[0], tmpVal.auc[3]);
		std::swap(tmpVal.auc[1], tmpVal.auc[2]);
		if (af != 0)
			tmpVal.aul[0] = static_cast<ULONG>(tmpVal.aul[0] * ((eq).*(af))());
		value << tmpVal.aul[0];
		s = 4;
		break;
	case DEVIO_DATA_FLOAT:
		memcpy(&tmpVal, r.data(), 4);
		std::swap(tmpVal.auc[0], tmpVal.auc[3]);
		std::swap(tmpVal.auc[1], tmpVal.auc[2]);
		if (af != 0)
			tmpVal.aul[0] = static_cast<ULONG>(tmpVal.aul[0] * ((eq).*(af))());
		value << tmpVal.aul[0] * sc;
		s = 4;
		break;
	case DEVIO_DATA_STRING:
		if (l == 0 || (l == 1 && r[0] == '\0'))
			value << "";
		else if (l == -1 && r[0] != 0)
			value << std::string(r.data()+1, r[0]);
		else if (l != -1)
			value << std::string(r.data(), l);
		else
			value << std::string();
		s = (l == -1 ? 1 + r[0] : l);
		break;
	default:
		return false;
		break;
	}

	std::string valstr;
	value >> valstr;
	std::string sep;
	if (t == DEVIO_DATA_STRING)
		sep = "\"";
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n <- <%s.%s>(%X) : %s%s%s") % eq.id.equipmentAddress % d % c % sep % valstr % sep;

	return true;
}

bool ActionData::processBuffer(const Equipment& eq, const std::string& r, ValueMap& valueList, Request& req, size_t& len)
{
	if (r.size() == 0 || r[0] != '\x4' || r.find('\xff') == std::string::npos)
		return false;

	if ((unsigned char)r[1] == ActionData::opGetCurrentValues)
	{
		req = ActionData::GetCurrentValues;
		if (r.size() < 16 && (r.size() != 4 || r.find("\x04\x56\x04\xff") != 0))
		{
			// Fin de streaming
			_DEVIO_VALUE val = {0};
			valueList[opStopStreaming].reset(new Value(DEVIO_DATA_ULONG, val));
			len = 4;
			return true;
		}

		return processGetCurrentValues(eq, r, valueList, len);
	}

	if ((unsigned char)r[1] == ActionData::opGetWrenchInfo)
	{
		if (r.size() < 10)
			return false;

		req = ActionData::GetWrenchInfo;
		return processGetWrenchInfo(eq, r, valueList, len);
	}

	if (r.size() >= 4)
	{
		switch ((unsigned char)r[1])
		{
		case ActionData::opGetStatus: req = ActionData::GetStatus; break;
		case ActionData::opGetResult: req = ActionData::GetResult; break;
		case ActionData::opDelSeq: req = ActionData::DeleteSequence; break;
		case ActionData::opAddSeq: req = ActionData::AddSequence; break;
		case ActionData::opStartSeq: req = ActionData::StartSequence; break;
		case ActionData::opManageSeq: req = ActionData::ManageSequence; break;
		default: req = ActionData::None; break;
		}
		if (req != ActionData::None)
			return processResponse(eq, r, valueList, len);
	}

	return false;
}

bool ActionData::processGetCurrentValues(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len)
{
	if (r.size() >= 4 && r.find("\x04\x56\x04\xff") == 0)
	{
		// Fin de streaming
		_DEVIO_VALUE val = {0};
		valueList[opStopStreaming].reset(new Value(DEVIO_DATA_ULONG, val));
		len = 4;
		return true;
	}

	ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(1); // Forcer la version
	if (fli == ActionData::fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % eq.id.equipmentAddress % eq.version();
		return false;
	}

#define PARSE_FIELD(op, s) \
	do { \
		FieldListVersion::const_iterator ii; \
		if ((ii = fli->second.find(op)) == fli->second.end()) \
		{ \
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> : code (%X) : invalid") % eq.id.equipmentAddress % (int)op; \
			return false; \
		} \
		if (!parseField(eq, ii->second, r.substr(base,s), valueList[op])) \
			return false; \
		base += s; \
	} while (0)

	int base = 2;
	PARSE_FIELD(opIndex, 2);
	PARSE_FIELD(opCurTorque, 4);
	PARSE_FIELD(opCurAngle, 4);
	PARSE_FIELD(opWrenchId, 2);
	PARSE_FIELD(opExtension, 1);

	len = base + 1;

#undef PARSE_FIELD

	return true;
}

bool ActionData::processGetWrenchInfo(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len)
{
	ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(eq.version());
	if (fli == ActionData::fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % eq.id.equipmentAddress % eq.version();
		return false;
	}

	size_t base = 2;
	while (base < r.size() && r[base] != '\xff')
	{
		FieldListVersion::const_iterator it = fli->second.find(r[base]);
		if (it == fli->second.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> : code (%X) : invalid") % eq.id.equipmentAddress % (int)r[base];
			return false;
		}

		if (!it->second.wrenchInfoField)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> : code (%X) : invalid code for get_wrench_info") % eq.id.equipmentAddress % (int)r[base];
			return false;
		}

		int size;
		if (r[base] != opAnswer)
		{
			if (!parseField(eq, it->second, r.substr(base + 1), valueList[r[base]], size))
				return false;
		}
		else
		{
#define GET_WI_DATA(op, v) \
			ii = valueList.find(op); \
			if (ii == valueList.end()) \
				return false; \
			v = ii->second->devioValue.by

			ValueMap::const_iterator ii;
			int code, type, length;
			GET_WI_DATA(opInfoCode, code);
			GET_WI_DATA(opType, type);
			GET_WI_DATA(opLength, length);

			if (type != 0 && type != 1)
				return false;

			WrenchInfoCodeList::const_iterator wii = wrenchInfoCodeList.find(code);
			if (wii == wrenchInfoCodeList.end())
				return false;

			const WrenchInfoCodeDesc& wid = wii->second;
			if (!parseField(eq, wid.devioType, wid.scale, 0, wid.code, wid.description, r.substr(base + 1), valueList[code], length, size))
				return false;

#undef GET_WI_DATA
		}

		base += (size + 1);
	}

	if (valueList.empty())
		return false;

	len = base + 1;

	return true;
}

bool ActionData::processResponse(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len)
{
	ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(eq.version());
	if (fli == ActionData::fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % eq.id.equipmentAddress % eq.version();
		return false;
	}

	size_t base = 2;
	while (base < r.size() && r[base] != '\xff')
	{
		FieldListVersion::const_iterator it = fli->second.find(r[base]);
//DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n <%s> : code (%X)") % eq.id.equipmentAddress % (int)r[base];

		if (it == fli->second.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> : code (%X) : invalid") % eq.id.equipmentAddress % (int)r[base];
			return false;
		}

		int size;
		if (!parseField(eq, it->second, r.substr(base + 1), valueList[r[base]], size))
			return false;

		base += (size + 1);
	}

	if (valueList.empty())
		return false;

	len = base + 1;

	return true;
}

Action::Result ActionData::startCommand(const std::string& cmd)
{
	std::string command = cmd;
	if (cmd.length() > 0 && cmd[0] != '\x04')
	{
		command = "";
		size_t p = 0;
		while (p < cmd.length() - 1)
		{
			char* pt = 0;
			long octet = strtol(cmd.substr(p, 2).c_str(), &pt, 16);
			command.append((char*)&octet, 1);
			p += 2;
		}
	}

	markStart();

	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( command.size() ),
								(PBYTE) command.data(),
								0 );

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionData::processEvent(const EventChannel & evt)
{
	m_response += std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE|FOREGROUND_INTENSITY, "\n%s") % DevIO::kit::dump(m_response, "  ");

	if (m_response.find( m_equipment.notification() + "\r" ) == 0)
	{
		m_equipment.startAction(new ActionReadResult(m_equipment));
		m_response.erase(0, m_equipment.notification().length() + 1);
		if (m_response.empty())
			return StillActive;
	}

	bool ok = false, error = false;
	size_t rawlen = 0;
	std::string response = cleanUp(m_response, ok, error, rawlen);
	if (error)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): stuffing error") % m_equipment.id.equipmentAddress;
		m_equipment.stopTimer();
		return Failed;
	}

	// BUG dans reponse Get Result
	while (!ok && response.length() > 2 && response[response.length()-1] == '\xff')
	{
		ok = response[response.length()-2] == '\x4';
		response.erase(response.length()-2, 1);
	}
	// Fin BUG

	if (!ok)
		return StillActive;

	if (response.length() <= 2 || response[0] != '\x04' || (unsigned char)response[1] != m_responseCode)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> : response code (%X) invalid\n%s\n%s") % m_equipment.id.equipmentAddress % (unsigned int)response[1] % DevIO::kit::dump(response, "  ") % DevIO::kit::dump(m_response, "  ");
		// m_equipment.stopTimer();
		// return Failed;
		m_equipment.processUnsollicitedEvent(response);

		std::string::size_type p = m_response.find('\xff');
		if (p != std::string::npos)
			m_response.erase(0, p+1);
		return StillActive;
	}

	size_t len;
	Request req;
	if (!processBuffer(m_equipment, response, m_valueList, req, len))
	{
		m_equipment.stopTimer();
		return Failed;
	}

	if (req != m_request)
	{
		// TODO: unsolicited
		return StillActive;
	}

	if (req == ActionData::GetCurrentValues && len == 4)
	{
		m_equipment.processValues("", m_valueList);
		m_valueList.erase(opStopStreaming);
	}

	m_equipment.stopTimer();

	return m_failureReason == DEVIO_OK || m_failureReason == DEVIO_ILLEGAL ? Completed : StillActive;
}

std::string ActionData::formatRequest(Request r, ValueMap& vl)
{
	RequestBuilder builder(m_equipment, r, m_equipment.id.equipmentAddress);

	builder << vl;

	return builder.str();
}

ActionData::RequestBuilder::RequestBuilder(Equipment& eq, Request r, const std::string& wid)
	: m_wrenchId(wid)
	, m_equipment(eq)
	, m_version(eq.version())
{
	char buff[20];
	RequestList::const_iterator ii = requestList.find(r);
	if (ii == requestList.end())
		return;
	m_buffer = std::string("04") + _itoa(ii->second.code, buff, 16);

	FieldList::const_iterator fli = fieldList.find(eq.version());
	if (fli == fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % eq.id.equipmentAddress % eq.version();
		return;
	}

	FieldListVersion::const_iterator ii2 = fli->second.find(ii->second.code);
	if (ii2 != fli->second.end())
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n =><%s.%s>(%X)") % m_wrenchId % ii2->second.description % (int)ii->second.code;
}

ActionData::RequestBuilder& ActionData::RequestBuilder::operator<<(ValueMap& vl)
{
	FieldList::const_iterator fli = fieldList.find(m_version);
	if (fli == fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % m_equipment.id.equipmentAddress % m_version;
		return *this;
	}

	RequestBuilder& builder = *this;
	for (ValueMap::iterator ii = vl.begin(); ii != vl.end(); ++ii)
	{
		DevIO::kit::RefValue value(static_cast<e_DEVIO_Objects>(ii->second->devioType), ii->second->devioValue);

		FieldListVersion::const_iterator ifd = fli->second.find(ii->first);
		if (ifd == fli->second.end())
			continue;
		const FieldDesc& fd = ifd->second;
		if (fd.devioType == DEVIO_DATA_BYTE)
		{
			BYTE data;
			value >> data;
			if (fd.adjustmentFunction != 0)
				data = static_cast<BYTE>(data / ((m_equipment).*(fd.adjustmentFunction))());
			builder << Field<BYTE>((FieldCode)ii->first, data);
		}
		else if (fd.devioType == DEVIO_DATA_USHORT)
		{
			USHORT data;
			value >> data;
			if (fd.adjustmentFunction != 0)
				data = static_cast<USHORT>(data / ((m_equipment).*(fd.adjustmentFunction))());
			builder << Field<USHORT>((FieldCode)ii->first, data);
		}
		else if (fd.devioType == DEVIO_DATA_ULONG)
		{
			ULONG data;
			value >> data;
			if (fd.adjustmentFunction != 0)
				data = static_cast<ULONG>(data / ((m_equipment).*(fd.adjustmentFunction))());
			builder << Field<ULONG>((FieldCode)ii->first, data);
		}
		else if (fd.devioType == DEVIO_DATA_FLOAT)
		{
			double data;
			value >> data;
			if (fd.adjustmentFunction != 0)
				data = static_cast<double>(data / ((m_equipment).*(fd.adjustmentFunction))());
			builder << Field<ULONG>((FieldCode)ii->first, (ULONG)(data / fd.scale));
		}
		else if (fd.devioType == DEVIO_DATA_STRING)
		{
			std::string data;
			value >> data;
			builder << Field<const char*>((FieldCode)ii->first, data.c_str());
		}
	}

	return *this;
}

std::string ActionData::RequestBuilder::str()
{
	if (m_buffer.empty())
		return "";
	return m_buffer + "04ff";
}

void ActionData::markStart()
{
	m_start = DevIOTime::now();
	m_started = true;
}

DevIODuration ActionData::getDuration()
{
	if (m_started)
		return m_started = false, DevIOTime::now() - m_start;
	else
		return m_occurences > 0 ? m_duration / m_occurences : 0;
}

DevIODuration ActionData::getDuration(const DevIOTime& e)
{
	if (m_started)
		return m_started = false, (m_duration = (e - m_start));
	else
		return m_occurences > 0 ? m_duration / m_occurences : 0;
}

DevIODuration ActionData::addDuration(const DevIODuration& d)
{
	m_duration = m_duration + d;

//	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n ActionData::addDuration %s %s") % d % m_duration;

	if (d.lTimeT != 0 || d.sMs != 0)
		m_occurences += 1;
	return m_occurences > 0 ? m_duration / m_occurences : 0;
}

} }
