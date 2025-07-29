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
#pragma warning( disable :4244 4267 4786 4275 4503 4251 4996)
#endif

#include "Equipment.h"
#include "MIDdata.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

	//MID0002	POSITIVE START COM. ACKNOWLEDGE
	const MidDataDescriptionList miDdataValuesList02 = {
		{{2, 4, 7, 9, 11, 16}, 0, "Datas by rev"},
		//REV 1
		{1, DEVIO_DATA_USHORT, {{22,4} /*, {22,4}, {22,4}, {22,4}, {22,4}, {22,4}*/}, 0, "Cell Id"},
		{2, DEVIO_DATA_USHORT, {{28,2} /*, {28,2}, {28,2}, {28,2}, {28,2}, {28,2}*/}, 0, "Channel Id"},
		{3, DEVIO_DATA_STRING, {{32,25}/*, {32,25}, {32,25}, {32,25}, {32,25}, {32,25}*/}, 0, "Controler Name"},
		//REV 2
		{4, DEVIO_DATA_STRING, {{}, {59,3}/*, {59,3}, {59,3}, {59,3}, {59,3}*/}, 0, "ACT supplier code" },
		//REV 3
		{5, DEVIO_DATA_STRING, {{}, {}, {64,19}/*, {64,19}, {64,19}, {64,19}*/}, 0, "Open Protocol version"},
		{6, DEVIO_DATA_STRING, {{}, {}, {85,19}/*, {85,19}, {85,19}, {85,19}*/}, 0, "Controler software version"},
		{7, DEVIO_DATA_STRING, {{}, {}, {106,19}/*, {106,19}, {106,19}, {106,19}*/}, 0, "Tool software version"},
		//REV 4
		{8, DEVIO_DATA_STRING, {{}, {}, {}, {127,24}/*, {127,24}, {127,24}*/}, 0, "RBU type"},
		{9, DEVIO_DATA_STRING, {{}, {}, {}, {153,10}/*, {153,10}, {153,10}*/}, 0, "Controler Serial Number"},
		//REV 5
		{10, DEVIO_DATA_USHORT, {{}, {}, {}, {}, {165,3}/*, {165,3}*/}, 0, "Controler system type"},
		{11, DEVIO_DATA_USHORT, {{}, {}, {}, {}, {165,3}/*, {165,3}*/}, 0, "Controler system sub-type"},
		//REV 6
		{12, DEVIO_DATA_USHORT, {{}, {}, {}, {}, {}, {175,1}}, 0, "Flag sequence number handling supported if =1"},
		{13, DEVIO_DATA_USHORT, {{}, {}, {}, {}, {}, {178,1}}, 0, "Flag linking functionality handling supported if =1"},
		{14, DEVIO_DATA_STRING, {{}, {}, {}, {}, {}, {181,10}}, 0, "Station / Cell Id"},
		{15, DEVIO_DATA_STRING, {{}, {}, {}, {}, {}, {193,25}}, 0, "Station / Cell Name"},
		{16, DEVIO_DATA_USHORT, {{}, {}, {}, {}, {}, {220,1}}, 0, "Connection Client Id"},
	};
	//MID0004	ERROR MID OPEN PROTOCOL
	const MidDataDescriptionList miDdataValuesList04 = {
		{0, "[02,02,02,02,02,02]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[20,4]", "[20,4]", 0, "MID in error"},
		{2, DEVIO_DATA_USHORT, "[24,2]", "[24,2]", 0, "Errorcode"},
	};
	//MID0005	Command accepted
	const MidDataDescriptionList miDdataValuesList05 = {
		{std::vector<int>({1}), 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, {{20,4}}, 0, "MID accepted"},
	};
	//MID0011
	const MidDataDescriptionList miDdataValuesList11 = {
		{0, "[02,03,04,04,04,04]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[20,3]", "[20,3]", 0, "Number of PSET"},
		{2, DEVIO_DATA_ARRAY, DEVIO_DATA_USHORT, 3, "[23,0]", "[23,0]", 0, "ID of present PSET"},
		{3, DEVIO_DATA_USHORT, "[,]", "[,]", 0, "Number of cycles (01 for a single PSET) 02 or more stages for multistages"},
		{4, DEVIO_DATA_STRING, "[,]", "[,]", 0, "MSET for multistage PSET for PSET"},
	};
	//MID0013
	const MidDataDescriptionList miDdataValuesList13 = {
		{0, "[10,12,12,12,12,12]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,3]", "[20,3]", 0, "PSET ID"},
		{2, DEVIO_DATA_STRING, "[27,25]", "[27,25]", 0, "PSET NAME"},
		{3, DEVIO_DATA_USHORT, "[54,1]", "[54,1]", 0, "Rotation direction"},
		{4, DEVIO_DATA_USHORT, "[57,2]", "[57,2]", 0, "Batch size"},
		{5, DEVIO_DATA_FLOAT,  "[61,6]", "[61,6]", 100, "Torque min limit x 100"},
		{6, DEVIO_DATA_FLOAT,  "[69,6]", "[69,6]", 100, "Torque max limit x 100"},
		{7, DEVIO_DATA_FLOAT,  "[77,6]", "[77,6]", 100, "Torque final target x 100"},
		{8, DEVIO_DATA_FLOAT,  "[85,5]", "[85,5]", 0, "Angle min x 100"},
		{9, DEVIO_DATA_FLOAT,  "[92,5]", "[92,5]", 0, "Angle max x 100"},
		{10, DEVIO_DATA_FLOAT, "[99,5]", "[99,5]", 0, "Angle final target x 100"},
		{11, DEVIO_DATA_FLOAT, "[,]", "[106,6]", 100, "Torque first target"},
		{12, DEVIO_DATA_FLOAT, "[,]", "[114,6]", 100, "Start final angle"},
	};
	//MID0015
	const MidDataDescriptionList miDdataValuesList15 = {
		{0, "[02,13,13,13,13,13]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, {{20,3},{22,3}}, 0, "PSET ID"},
		{0, DEVIO_DATA_ULONG, {{23,19,2}, {54,19,3}}, 0, "Last PSET change", true},
		{2, DEVIO_DATA_STRING, {{27,25}}, 0, "PSET NAME"},
		{4, DEVIO_DATA_USHORT, {{75,1}}, 0, "Rotation direction"},
		{5, DEVIO_DATA_USHORT, {{78,2}}, 0, "Batch size"},
		{6, DEVIO_DATA_FLOAT,  {{82,6}}, 100, "Torque min limit"},
		{7, DEVIO_DATA_FLOAT,  {{90,6}}, 100, "Torque max limit"},
		{8, DEVIO_DATA_FLOAT,  {{98,6}}, 100, "Torque final target"},
		{9, DEVIO_DATA_FLOAT,  {{106,5}}, 0, "Angle min"},
		{10, DEVIO_DATA_FLOAT, {{112,5}}, 0, "Angle max"},
		{11, DEVIO_DATA_FLOAT, {{119,5}}, 0, "Angle final target"},
		{12, DEVIO_DATA_FLOAT, {{126,6}}, 100, "Torque first target"},
		{13, DEVIO_DATA_FLOAT, {{134,6}}, 100, "Start final angle"},

	};
	//MID0022
	const MidDataDescriptionList miDdataValuesList22 =
		{
		{0, "[01,01,01,01,01,01]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[20,1]", "[20,1]", 0, "Lock at batch done status"},

		};
	//MID0031
	const MidDataDescriptionList miDdataValuesList31 =
		{
		{0, "[02,02,02,02,02,02]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[20,2]", "[20,4]", 0, "Number of JOBS"},
		{2, DEVIO_DATA_STRING, "[22,NB]", "[24,NB]", 0, "ID of present JOBS"},
		};
	//MID0033
	const MidDataDescriptionList miDdataValuesList33 = {
		{0, "[12,12,12,12,12,12]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_STRING, "[22,2]", "[22,4]", 0, "JOB ID"},
		{2, DEVIO_DATA_INT, "[26,25]", "[28,25]", 0, "JOB Name"},
		{3, DEVIO_DATA_STRING, "[53,1]", "[55,1]", 0, "Forced Order"},
		{4, DEVIO_DATA_STRING, "[56,4]", "[58,4]", 0, "Max time for first tightening"},
		{5, DEVIO_DATA_USHORT, "[62,5]", "[64,5]", 0, "Max time to complete job"},
		{6, DEVIO_DATA_STRING, "[69,1]", "[71,1]", 0, "Job batch mode / batch count type"},
		{7, DEVIO_DATA_INT, "[72,1]", "[74,1]", 0, "Lock at batch done"},
		{8, DEVIO_DATA_USHORT, "[75,1]", "[77,1]", 0, "Use line control"},
		{9, DEVIO_DATA_USHORT, "[78,1]", "[80,1]", 0, "Repeat job"},
		{10, DEVIO_DATA_USHORT, "[81,1]", "[83,1]", 0, "Tool loosening"},
		{11, DEVIO_DATA_STRING, "[84,1]", "[86,1]", 0, "Reserved for job repair"},
		{12, DEVIO_DATA_USHORT, "[87,2]", "[89,2]", 0, "Number of pset"},
		//données variables N = p12 (number of pset) traitement du P13 dans  Equipment::fcReadMID()
		{13, DEVIO_DATA_USHORT, "[,]", "[,]", 0, "Job List"},
		};
	//MID0035	JOB DATAS
	const MidDataDescriptionList miDdataValuesList35 = {
		{0, "[06,10,10,10,10,10]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,4]", 0, "JOB ID"},
		{2, DEVIO_DATA_USHORT, "[27,1]", "[28,1]", 0, "JOB Batch Status"},
		{3, DEVIO_DATA_USHORT, "[29,1]", "[31,1]", 0, "The Job batch mode"},
		{4, DEVIO_DATA_USHORT, "[32,4]", "[34,4]", 0, "Number of tightening in the Job"},
		{5, DEVIO_DATA_USHORT, "[38,4]", "[40,4]", 0, "JOB Batch counter"},
		{6, DEVIO_DATA_STRING, "[44,19]", "[46,19]", 0, "Time stamp for the Job inf"},
		{7, DEVIO_DATA_USHORT, "[,]", "[67,3]", 0, "Job current step "},
		{8, DEVIO_DATA_USHORT, "[,]", "[72,3]", 0, "Total number of steps in the job"},
		{9, DEVIO_DATA_USHORT, "[,]", "[77,2]", 0, "JOB Step type"},
		{10, DEVIO_DATA_USHORT, "[,]", "[81,2]", 0, "Job tightening status"},
		};
	//MID0041	TOOL DATA
	const MidDataDescriptionList miDdataValuesList41 = {
		{{4,11,14,15,16}, 0, "Datas by rev"},
		{1, DEVIO_DATA_STRING, {{22,14}}, 0, "Tool serial number"},
		{2, DEVIO_DATA_INT, {{38,10}}, 0, "Tool number of tightening"},
		{3, DEVIO_DATA_ULONG, {{50,19}}, 0, "Last calibration date ", true},
		{4, DEVIO_DATA_STRING, {{71,10}}, 0, "Controler serial number"},

		{5, DEVIO_DATA_FLOAT, {{83,6}}, 100, "Tool calibration value"},
		{6, DEVIO_DATA_ULONG, {{91,19}}, 0, "Last service date", true},
		{7, DEVIO_DATA_INT, {{112,10}}, 0, "Tightenings since service"},
		{8, DEVIO_DATA_USHORT, {{124,2}}, 0, "Tool type"},
		{9, DEVIO_DATA_USHORT, {{128,2}}, 0, "Motor size"},
		{10, DEVIO_DATA_USHORT, {{132,3}}, 0, "Open end Data"},
		{11, DEVIO_DATA_STRING, {{137,19}}, 0, "Controler software version"},

		{12, DEVIO_DATA_FLOAT, {{158,6}}, 100, "Tool max torque"},
		{13, DEVIO_DATA_FLOAT, {{166,6}}, 100, "Gear ratio"},
		{14, DEVIO_DATA_FLOAT, {{174,6}}, 100, "Tool Full speed"},

		{15, DEVIO_DATA_USHORT, {{182,2}}, 0, "Primary Tool"},

		{16, DEVIO_DATA_STRING, {{186,12}}, 0, "Tool Model"},

		{17, DEVIO_DATA_USHORT, {{200,4}}, 0, "Tool Number"},
		{18, DEVIO_DATA_STRING, {{206,30}}, 0, "Tool article number"},

		{19, DEVIO_DATA_FLOAT, {{238,6}}, 100, "Rundown min speed"},
		{20, DEVIO_DATA_FLOAT, {{246,6}}, 100, "Downshift max speed"},
		{21, DEVIO_DATA_FLOAT, {{254,6}}, 100, "Downshift min speed"},
	};
	//MID0048 TOOL PAIRING STATUS
	const MidDataDescriptionList miDdataValuesList48 = {
		{0, "[02,02,02,02,02,02]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,2]", 0, "Tool pairing status"},
		{2, DEVIO_DATA_STRING, "[26,19]", "[26,19]", 0, "Status change time stamp"},
		};
	//MID0071 ALARM MESSAGE
	const MidDataDescriptionList miDdataValuesList71 = {
		{0, "[04,05,05,05,05,05]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_STRING, "[22,4]", "[22,5]", 0, "Error code"},
		{2, DEVIO_DATA_USHORT, "[28,1]", "[29,1]", 0, "Controler ready status"},
		{3, DEVIO_DATA_USHORT, "[31,1]", "[32,1]", 0, "Tool ready status"},
		{4, DEVIO_DATA_STRING, "[34,19]", "[35,19]", 0, "Time of the alarm"},
		{5, DEVIO_DATA_STRING, "[,]", "[56,50]", 0, "Alarm text"},
		};
	//MID0076 REMOTE ALARME MESSAGE
	const MidDataDescriptionList miDdataValuesList76 = {
		{0, "[05,05,05,05,05,05]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,1]", "[22,1]", 0, "Alarm status"},
		{2, DEVIO_DATA_STRING, "[25,4]", "[25,4]", 0, "Error Code"},
		{3, DEVIO_DATA_USHORT, "[31,1]", "[31,1]", 0, "Controler ready status"},
		{4, DEVIO_DATA_USHORT, "[34,1]", "[34,1]", 0, "Tool ready status"},
		{5, DEVIO_DATA_STRING, "[37,19]", "[37,19]", 0, "Alarm time"},
		};

	//MID0081 TOOL TIME
	const MidDataDescriptionList miDdataValuesList81 = {
		{0, "[01,01,01,01,01,01]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_STRING, "[20,19]", "[20,19]", 0, "Controler time"},
		};
	//MID0301 TIGHTENING HISTOGRAM DATAS
	const MidDataDescriptionList miDdataValuesList301 = {
		{0, "[14,14,14,14,14,14]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,3]", "[,]", 0, "Parameter Set ID"},
		{2, DEVIO_DATA_USHORT, "[27,2]", "[,]", 0, "Histogram Type"},
		{3, DEVIO_DATA_INT, "[31,6]", "[,]", 0, "Sigma Histogram"},
		{4, DEVIO_DATA_INT, "[39,6]", "[,]", 0, "Mean value histogram X-bar"},
		{5, DEVIO_DATA_INT, "[47,6]", "[,]", 0, "Class range"},
		{6, DEVIO_DATA_USHORT, "[55,4]", "[,]", 0, "Number of tightening in bar 1"},
		{7, DEVIO_DATA_USHORT, "[61,4]", "[,]", 0, "Number of tightening in bar 2"},
		{8, DEVIO_DATA_USHORT, "[67,4]", "[,]", 0, "Number of tightening in bar 3"},
		{9, DEVIO_DATA_USHORT, "[73,4]", "[,]", 0, "Number of tightening in bar 4"},
		{10, DEVIO_DATA_USHORT, "[79,4]", "[,]", 0, "Number of tightening in bar 5"},
		{11, DEVIO_DATA_USHORT, "[85,4]", "[,]", 0, "Number of tightening in bar 6"},
		{12, DEVIO_DATA_USHORT, "[91,4]", "[,]", 0, "Number of tightening in bar 7"},
		{13, DEVIO_DATA_USHORT, "[97,4]", "[,]", 0, "Number of tightening in bar 8"},
		{14, DEVIO_DATA_USHORT, "[103,4]", "[,]", 0, "Number of tightening in bar 9"},
		};
	//MID0501 MOTOR TUNING RESULT
	const MidDataDescriptionList miDdataValuesList501 = {
		{0, "[01,01,01,01,01,01]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,1]", "[,]", 0, "Motor tune status 0=failed 1=success"},
		};
	//MID0901
	const MidDataDescriptionList miDdataValuesList901 = {
		{0, "[00,00,00,00,00,00]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[,]", "[,]", 0, ""},
		};
	//MID7406 (SPEC DESOUTTER) CYCLE RESULT DATA
	const MidDataDescriptionList miDdataValuesList7406 = {
		{0, "[10,10,10,10,10,10]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,2]", 0, "Spindle ID"},
		{2, DEVIO_DATA_USHORT, "[26,3]", "[26,3]", 0, "Pset-Cycle ID"},
		{3, DEVIO_DATA_STRING, "[31,25]", "[31,25]", 0, "VIN Nunmber"},
		{4, DEVIO_DATA_STRING, "[59,19]", "[59,19]", 0, "Tightening time stamp"},
		{5, DEVIO_DATA_STRING, "[80,11]", "[80,11]", 0, "Spindle name"},
		{6, DEVIO_DATA_STRING, "[94,11]", "[94,11]", 0, "Spindle serial number"},
		{7, DEVIO_DATA_INT, "[108,10]", "[108,10]", 0, "Tool total number of tightenings"},
		{8, DEVIO_DATA_USHORT, "[121,10]", "[121,10]", 0, "Tool partial number of tightenings"},
		{9, DEVIO_DATA_USHORT, "[134,3]", "[134,3]", 0, "Batch size of the cycle"},
		{10, DEVIO_DATA_USHORT, "[139,3]", "[139,3]", 0, "Batch count - Number of OK tightenings"},
		};
	//MID7410 (SPEC DESOUTTER) HEADER LAST TIGHTENING CURVE DATA
	const MidDataDescriptionList miDdataValuesList7410 = {
		{0, "[08,08,08,08,08,08]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,2]", 0, "Tool ID"},
		{2, DEVIO_DATA_USHORT, "[26,3]", "[26,3]", 0, "Pset ID"},
		{3, DEVIO_DATA_FLOAT, "[31,14]", "[31,14]", 0, "Time coefficient to be applied to each curve point"},
		{4, DEVIO_DATA_FLOAT, "[47,14]", "[47,14]", 0, "Torque coefficient to be applied to each torque value"},
		{5, DEVIO_DATA_FLOAT, "[63,14]", "[63,14]", 0, "Angle coefficient to be applied to each angle value"},
		{6, DEVIO_DATA_USHORT, "[79,4]", "[79,4]", 0, "Total number of point in curve"},
		{7, DEVIO_DATA_USHORT, "[85,2]", "[85,2]", 0, "Total number of telegrams (MID7410) for this curve"},
		{8, DEVIO_DATA_USHORT, "[89,2]", "[89,2]", 0, "Current curve telegram number"},
		};
	//MID7413 (SPEC DESOUTTER) CYCLE / PSET - PHASE / STEP PARAMETERS DATA
	const MidDataDescriptionList miDdataValuesList7413 = {
		{0, "[37,37,38,38,38,38]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,2]", 0, "Spindle / Tool Number"},
		{2, DEVIO_DATA_USHORT, "[26,3]", "[26,3]", 0, "Cycle / Pset Number"},
		{3, DEVIO_DATA_USHORT, "[31,2]", "[31,2]", 0, "Phase / Step number"},
		{4, DEVIO_DATA_STRING, "[35,2]", "[35,2]", 0, "Phase / Step type"},
		{5, DEVIO_DATA_STRING, "[39,2]", "[39,2]", 0, "Tightening strategy type"},
		{6, DEVIO_DATA_FLOAT, "[43,6]", "[43,6]", 100, "Min. Torque"},
		{7, DEVIO_DATA_FLOAT, "[51,6]", "[51,6]", 100, "Max. Torque"},
		{8, DEVIO_DATA_FLOAT, "[59,6]", "[59,6]", 100, "Safety / Abort torque"},
		{9, DEVIO_DATA_FLOAT, "[67,6]", "[67,6]", 100, "Angle threshold"},
		{10, DEVIO_DATA_FLOAT, "[75,6]", "[75,6]", 100, "Target torque"},
		{11, DEVIO_DATA_USHORT, "[83,6]", "[83,6]", 0, "reserved"},
		{12, DEVIO_DATA_FLOAT, "[91,6]", "[91,6]", 10, "Min. Angle"},
		{13, DEVIO_DATA_FLOAT, "[99,6]", "[99,6]", 10, "Max. Angle"},
		{14, DEVIO_DATA_FLOAT, "[107,6]", "[107,6]", 10, "Safety / Abort angle"},
		{15, DEVIO_DATA_FLOAT, "[115,6]", "[115,6]", 10, "Target Angle"},
		{16, DEVIO_DATA_USHORT, "[123,6]", "[123,6]", 0, "Reserved"},
		{17, DEVIO_DATA_USHORT, "[131,6]", "[131,6]", 0, "Reserved"},
		{18, DEVIO_DATA_USHORT, "[139,6]", "[139,6]", 0, "Reserved"},
		{19, DEVIO_DATA_INT, "[147,6]", "[147,6]", 0, "Interphase time / POst step delay (ms)"},
		{20, DEVIO_DATA_FLOAT, "[155,6]", "[155,6]", 100, "Run Down Speed"},
		{21, DEVIO_DATA_USHORT, "[163,6]", "[163,6]", 0, "Speed / Downshift speed in %"},
		//* Rev 2 only
		{22, DEVIO_DATA_FLOAT, "[171,6]", "[171,6]", 10000, "Target torque rate"},
		{23, DEVIO_DATA_FLOAT, "[179,6]", "[179,6]", 10, "Angle delay"},
		{24, DEVIO_DATA_USHORT, "[187,2]", "[187,2]", 0, "Nbr of torque rate sampples for calculation"},
		{25, DEVIO_DATA_FLOAT, "[191,6]", "[191,6]", 100, "Gradient Torque"},
		{26, DEVIO_DATA_FLOAT, "[199,6]", "[199,6]", 10, "Gradient Angle"},
		//* Rev 2 only
		{27, DEVIO_DATA_USHORT, "[207,4]", "[207,4]", 0, "Curve index start of phase point"},
		{28, DEVIO_DATA_USHORT, "[213,4]", "[213,4]", 0, "Curve index end of phase point"},
		{29, DEVIO_DATA_USHORT, "[219,6]", "[219,6]", 0, "Ergo Stop"},
		{30, DEVIO_DATA_USHORT, "[227,6]", "[227,6]", 0, "Reserved"},
		{31, DEVIO_DATA_USHORT, "[235,6]", "[235,6]", 0, "Enable / Disable Pset"},
		{32, DEVIO_DATA_STRING, "[243,2]", "[243,2]", 0, "Rotation direction"},
		{33, DEVIO_DATA_STRING, "[247,1]", "[247,1]", 0, "Rotation Type"},
		{34, DEVIO_DATA_USHORT, "[250,3]", "[250,3]", 0, "Rotation Time / Angle"},
		{35, DEVIO_DATA_USHORT, "[255,1]", "[255,1]", 0, "Number of rotation"},
		{36, DEVIO_DATA_STRING, "[258,4]", "[258,4]", 0, "Torque Unit"},
		{37, DEVIO_DATA_STRING, "[264,19]", "[264,19]", 0, "Cycle / Pset last modif. date"},
		//REV003
		{38, DEVIO_DATA_STRING, "[285,25]", "[285,25]", 0, "Pset description"},
		};
	//MID7414 (SPEC DESOUTTER) CHANGE CYCLE / PSET - PHASE / STEP PARAMETERS DATA (ECRITURE)
	const MidDataDescriptionList miDdataValuesList7414 = {
		{0, "[35,35,36,36,36,36]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,2]", "[22,2]", 0, "Spindle / Tool Number"},
		{2, DEVIO_DATA_USHORT, "[26,3]", "[26,3]", 0, "Cycle / Pset Number"},
		{3, DEVIO_DATA_USHORT, "[31,2]", "[31,2]", 0, "Phase / Step number"},
		{4, DEVIO_DATA_STRING, "[35,2]", "[35,2]", 0, "Phase / Step type"},
		{5, DEVIO_DATA_STRING, "[39,2]", "[39,2]", 0, "Tightening strategy type"},
		{6, DEVIO_DATA_FLOAT, "[43,6]", "[43,6]", 100, "Min. Torque"},
		{7, DEVIO_DATA_FLOAT, "[51,6]", "[51,6]", 100, "Max. Torque"},
		{8, DEVIO_DATA_FLOAT, "[59,6]", "[59,6]", 100, "Safety / Abort torque"},
		{9, DEVIO_DATA_FLOAT, "[67,6]", "[67,6]", 100, "Angle threshold"},
		{10, DEVIO_DATA_FLOAT, "[75,6]", "[75,6]", 100, "Target torque"},
		{11, DEVIO_DATA_USHORT, "[83,6]", "[83,6]", 0, "reserved"},
		{12, DEVIO_DATA_FLOAT, "[91,6]", "[91,6]", 10, "Min. Angle"},
		{13, DEVIO_DATA_FLOAT, "[99,6]", "[99,6]", 10, "Max. Angle"},
		{14, DEVIO_DATA_FLOAT, "[107,6]", "[107,6]", 10, "Safety / Abort angle"},
		{15, DEVIO_DATA_FLOAT, "[115,6]", "[115,6]", 10, "Target Angle"},
		{16, DEVIO_DATA_USHORT, "[123,6]", "[123,6]", 0, "Reserved"},
		{17, DEVIO_DATA_USHORT, "[131,6]", "[131,6]", 0, "Reserved"},
		{18, DEVIO_DATA_USHORT, "[139,6]", "[139,6]", 0, "Reserved"},
		{19, DEVIO_DATA_INT, "[147,6]", "[147,6]", 0, "Interphase time / POst step delay (ms)"},
		{20, DEVIO_DATA_FLOAT, "[155,6]", "[155,6]", 100, "Run Down Speed"},
		{21, DEVIO_DATA_USHORT, "[163,6]", "[163,6]", 0, "Speed / Downshift speed in %"},
		//* Rev 2 only
		{22, DEVIO_DATA_FLOAT, "[171,6]", "[171,6]", 10000, "Target torque rate"},
		{23, DEVIO_DATA_FLOAT, "[179,6]", "[179,6]", 10, "Angle delay"},
		{24, DEVIO_DATA_USHORT, "[187,2]", "[187,2]", 0, "Nbr of torque rate sampples for calculation"},
		{25, DEVIO_DATA_FLOAT, "[191,6]", "[191,6]", 100, "Gradient Torque"},
		{26, DEVIO_DATA_FLOAT, "[199,6]", "[199,6]", 10, "Gradient Angle"},
		//* Rev 2 only
		{27, DEVIO_DATA_USHORT, "[207,4]", "[207,4]", 0, "Curve index start of phase point"},
		{28, DEVIO_DATA_USHORT, "[213,4]", "[213,4]", 0, "Curve index end of phase point"},
		{29, DEVIO_DATA_USHORT, "[219,6]", "[219,6]", 0, "Ergo Stop"},
		{30, DEVIO_DATA_USHORT, "[227,6]", "[227,6]", 0, "Reserved"},
		{31, DEVIO_DATA_USHORT, "[235,6]", "[235,6]", 0, "Enable / Disable Pset"},
		{32, DEVIO_DATA_STRING, "[243,2]", "[243,2]", 0, "Rotation direction"},
		{33, DEVIO_DATA_STRING, "[247,1]", "[247,1]", 0, "Rotation Type"},
		{34, DEVIO_DATA_USHORT, "[250,3]", "[250,3]", 0, "Rotation Time / Angle"},
		{35, DEVIO_DATA_USHORT, "[255,1]", "[255,1]", 0, "Number of rotation"},
		//REV003
		{36, DEVIO_DATA_STRING, "[258,25]", "[258,25]", 0, "Pset description"},
		};
	//MID7419 (SPEC DESOUTTER) PSET SELECTED WUTHIN TIME FRAME
	const MidDataDescriptionList miDdataValuesList7419 = {
		{0, "[11,11,11,11,11,11]", "", 0, "Datas by rev"},
		{1, DEVIO_DATA_USHORT, "[22,3]", "[22,3]", 0, "Pset ID"},
		{2, DEVIO_DATA_STRING, "[27,19]", "[27,19]", 0, "Time stamp"},
		{3, DEVIO_DATA_STRING, "[48,50]", "[48,50]", 0, "Tool - Controler Name"},
		};
	//MID0061 LAST TIGHTENING RESULT
	const MidDataDescriptionList miDdataValuesList61 = {
		{{23,46,49,52,53,55,57,61,64,74,76}, 0, "Datas by rev"},
		//REV001
		{1, DEVIO_DATA_USHORT, {{22,4}, {22,4}}, 0, "Cell ID"},
		{2, DEVIO_DATA_USHORT, {{28,2}, {28,2}}, 0, "Channel ID"},
		{3, DEVIO_DATA_STRING, {{32,25}, {32,25}}, 0, "Controller Name"},
		{4, DEVIO_DATA_STRING, {{59,25}, {59,25}}, 0, "VIN Number"},
		{5, DEVIO_DATA_USHORT, {{86,2}, {86,4}}, 0, "JOB ID"},
		{6, DEVIO_DATA_USHORT, {{90,3}, {92,3}}, 0, "PSET ID"},
		{0, DEVIO_DATA_USHORT, {{95,4,7}, {108,4,9}}, 0, "Batch Size"},
		{0, DEVIO_DATA_USHORT, {{101,4,8}, {114,4,10}}, 0, "Batch Counter"},
		{0, DEVIO_DATA_USHORT, {{107,1,9}, {120,1,11}}, 0, "Tightening Status"},
		{0, DEVIO_DATA_USHORT, {{110,1,10}, {126,1,13}}, 0, "Torque Status"},
		{0, DEVIO_DATA_USHORT, {{113,1,11}, {129,1,14}}, 0, "Angle Status"},
		{0, DEVIO_DATA_FLOAT,  {{116,6,12}, {159,6,21}}, 100, "Torque Min Limit"},
		{0, DEVIO_DATA_FLOAT,  {{124,6,13}, {167,6,22}}, 100, "Torque Max Limit"},
		{0, DEVIO_DATA_FLOAT,  {{132,6,14}, {175,6,23}}, 100, "Torque Final target"},
		{0, DEVIO_DATA_FLOAT,  {{140,6,15}, {183,6,24}}, 100, "Torque Value"},
		{0, DEVIO_DATA_FLOAT,  {{148,5,16}, {191,5,25}}, 0, "Angle Min Limit"},
		{0, DEVIO_DATA_FLOAT,  {{155,5,17}, {198,5,26}}, 0, "Angle Max Limit"},
		{0, DEVIO_DATA_FLOAT,  {{162,5,18}, {205,5,27}}, 0, "Angle Final target"},
		{0, DEVIO_DATA_FLOAT,  {{169,5,19}, {212,5,28}}, 0, "Angle value"},
		{0, DEVIO_DATA_ULONG,  {{176,19,20}, {345,19,45}}, 0, "Tightening timestamp", true},
		{0, DEVIO_DATA_ULONG,  {{197,19,21}, {366,19,46}}, 0, "Last Pset Update timestamp", true},
		{0, DEVIO_DATA_USHORT, {{218,1,22}, {123,1,12}}, 0, "Batch Status"},
		{0, DEVIO_DATA_INT,    {{221,10,23}, {303,10,41}}, 0, "Tightening ID"},
		//REV002
		{0, DEVIO_DATA_USHORT, {{}, {97,2,7}}, 0, "Tightening Strategy"},
		{0, DEVIO_DATA_USHORT, {{}, {101,2,8}}, 0, "Strategy options"},
		{0, DEVIO_DATA_USHORT, {{}, {132,1,15}}, 0, "Rundown angle status"},
		{0, DEVIO_DATA_USHORT, {{}, {135,1,16}}, 0, "Current Monitoring status"},
		{0, DEVIO_DATA_USHORT, {{}, {138,1,17}}, 0, "Self-tap status"},
		{0, DEVIO_DATA_USHORT, {{}, {141,1,18}}, 0, "Prevail torque monitoring status"},
		{0, DEVIO_DATA_USHORT, {{}, {144,1,19}}, 0, "Prevail torque compensate status"},
		{0, DEVIO_DATA_ULONG,  {{}, {147,10,20}}, 0, "Tightening error status"},
		{0, DEVIO_DATA_FLOAT,  {{}, {219,5,29}}, 0, "Rundown Angle Min"},
		{0, DEVIO_DATA_FLOAT,  {{}, {226,5,30}}, 0, "Rundown Angle Max"},
		{0, DEVIO_DATA_FLOAT,  {{}, {233,5,31}}, 0, "Rundown Angle Value"},
		{0, DEVIO_DATA_FLOAT,  {{}, {240,3,32}}, 0, "Current monitoring Min"},
		{0, DEVIO_DATA_FLOAT,  {{}, {245,3,33}}, 0, "Current monitoring Max"},
		{0, DEVIO_DATA_FLOAT,  {{}, {250,3,34}}, 0, "Current monitoring Value"},
		{0, DEVIO_DATA_FLOAT,  {{}, {255,6,35}}, 100, "Self-tap Min"},
		{0, DEVIO_DATA_FLOAT,  {{}, {263,6,36}}, 100, "Self-tap Max"},
		{0, DEVIO_DATA_FLOAT,  {{}, {271,6,37}}, 100, "Self-tap torque"},
		{0, DEVIO_DATA_FLOAT,  {{}, {279,6,38}}, 100, "Prevail torque monitoring Min"},
		{0, DEVIO_DATA_FLOAT,  {{}, {287,6,39}}, 100, "Prevail torque monitoring Max"},
		{0, DEVIO_DATA_FLOAT,  {{}, {295,6,40}}, 100, "Prevail torque"},
		{0, DEVIO_DATA_USHORT, {{}, {315,5,42}}, 0, "JOB sequence number"},
		{0, DEVIO_DATA_USHORT, {{}, {322,5,43}}, 0, "Sync tightening ID"},
		{0, DEVIO_DATA_STRING, {{}, {329,14,44}}, 0, "Tool Serial Number"},
		//REV003		
		{47, DEVIO_DATA_STRING, {{387,25}}, 0, "Pset Name"},
		{48, DEVIO_DATA_USHORT, {{414,1}}, 0, "Torque value unit"},
		{49, DEVIO_DATA_USHORT, {{417,2}}, 0, "Result type"},
		//REV004		
		{50, DEVIO_DATA_STRING, {{421,25}}, 0, "Identifier result part 2"},
		{51, DEVIO_DATA_STRING, {{448,25}}, 0, "Identifier result part 3"},
		{52, DEVIO_DATA_STRING, {{475,25}}, 0, "Identifier result part 4"},
		//REV005
		{53, DEVIO_DATA_ULONG,	{{502,4}}, 0, "Customer tightening error code"},
		//REV006
		{54, DEVIO_DATA_INT,	{{508,6}}, 0, "Prevail torque compensate value"},
		{55, DEVIO_DATA_ULONG,  {{516,10}}, 0, "Tightening error status 2"},
		//REV007
		{56, DEVIO_DATA_FLOAT,  {{528,7}}, 100, "Compensated angle"},
		{57, DEVIO_DATA_FLOAT,  {{537,7}}, 100, "Final Angle Decimal"},
		//REV008
		{58, DEVIO_DATA_FLOAT,  {{546,6}}, 100, "Start final angle"},
		{59, DEVIO_DATA_USHORT, {{554,1}}, 0, "Post view torque activated"},
		{60, DEVIO_DATA_FLOAT,  {{557,6}}, 100, "Post view torque high"},
		{61, DEVIO_DATA_FLOAT,  {{565,6}}, 100, "Post view torque low"},
		//REV009
		{62, DEVIO_DATA_FLOAT,  {{573,5}}, 100, "Current Monitoring Amp"},
		{63, DEVIO_DATA_FLOAT,  {{580,5}}, 100, "Current Monitoring Amp Min"},
		{64, DEVIO_DATA_FLOAT,  {{587,5}}, 100, "Current Monitoring Amp Max"},
		//REV010
		{65, DEVIO_DATA_FLOAT,  {{594,5}}, 100, "Angle numerator scale factor"},
		{66, DEVIO_DATA_FLOAT,  {{601,5}}, 100, "Angle denominator scale factor"},
		{67, DEVIO_DATA_USHORT, {{608,1}}, 0, "Overall Angle Status"},
		{68, DEVIO_DATA_LONG,   {{611,5}}, 0, "Overall Angle Min"},
		{69, DEVIO_DATA_LONG,   {{618,5}}, 0, "Overall Angle Max"},
		{70, DEVIO_DATA_LONG,   {{625,5}}, 0, "Overall Angle"},
		{71, DEVIO_DATA_FLOAT,  {{632,6}}, 100, "Peak Torque"},
		{72, DEVIO_DATA_FLOAT,  {{640,6}}, 100, "Residual Breakaway Torque"},
		{73, DEVIO_DATA_FLOAT,  {{648,6}}, 100, "Start Rundown angle"},
		{74, DEVIO_DATA_FLOAT,  {{656,6}}, 100, "Rundown angle complete"},
		//REV011
		{75, DEVIO_DATA_FLOAT,  {{664,6}}, 100, "Click torque"},
		{76, DEVIO_DATA_FLOAT,  {{672,6}}, 100, "Click angle"},
	};
	//MID0061 r999 LAST TIGHTENING RESULT
	const MidDataDescriptionList miDdataValuesList61_r999 = {
		{{23,46,49,52,53,55,57,61,64,74}, 0, "Datas by rev"},
		//REV001
		{1, DEVIO_DATA_STRING, {{20,25}}, 0, "VIN Number"},/**/
		{2, DEVIO_DATA_USHORT, {{45,2}}, 0, "JOB ID"},/**/
		{3, DEVIO_DATA_USHORT, {{47,3}}, 0, "PSET ID"},/**/
		{4, DEVIO_DATA_USHORT, {{50,4}}, 0, "Batch Size"},/**/
		{5, DEVIO_DATA_USHORT, {{54,4}}, 0, "Batch Counter"},/**/
		{6, DEVIO_DATA_USHORT, {{58,1}}, 0, "Tightening Status"},/**/
		{7, DEVIO_DATA_USHORT, {{59,1}}, 0, "Batch Status"},/**/
		{8, DEVIO_DATA_USHORT, {{60,1}}, 0, "Torque Status"},/**/
		{9, DEVIO_DATA_USHORT, {{61,1}}, 0, "Angle Status"},/**/
		{10, DEVIO_DATA_FLOAT, {{62,6}}, 100, "Torque Value"},/**/
		{11, DEVIO_DATA_FLOAT, {{68,5}}, 0, "Angle value"},/**/
		{12, DEVIO_DATA_ULONG, {{73,19}}, 0, "Tightening timestamp", true},/**/
		{13, DEVIO_DATA_ULONG, {{92,19}}, 0, "Last Pset Update timestamp", true},/**/
		{14, DEVIO_DATA_INT,   {{111,10}}, 0, "Tightening ID"},/**/
	};
	//MID0065	OLD TIGHTENING RESULT UPLOAD REPLY
	const MidDataDescriptionList miDdataValuesList65 = {
		{{28, 28, 30, 33, 34, 36, 38, 42, 45, 55, 57}, 0, "Datas by rev"},
		//REV 1 & 2
		{1, DEVIO_DATA_ULONG,  {{22,10},  {22,10,1}}, 0, "Tightening Id"},
		{2, DEVIO_DATA_STRING, {{34,25},  {34,25,2}}, 0, "VIN Number"},
		{0, DEVIO_DATA_USHORT, {{},       {61,4,3}}, 0, "Job Id"},
		{0, DEVIO_DATA_USHORT, {{61,3,3}, {67,3,4}}, 0, "Parameter set Id"},
		{0, DEVIO_DATA_USHORT, {{},       {72,2,5}}, 0, "Strategy"},
		{0, DEVIO_DATA_USHORT, {{},       {76,5,6}}, 0, "Strategy options"},
		{0, DEVIO_DATA_USHORT, {{},       {83,4,7}}, 0, "Batch size"},
		{0, DEVIO_DATA_USHORT, {{66,4,4}, {89,4,8}}, 0, "Batch counter"},
		{0, DEVIO_DATA_USHORT, {{72,1,5}, {95,1,9}}, 0, "Tightening Status"},
		{0, DEVIO_DATA_USHORT, {{75,1,6}, {101,1,11}}, 0, "Torque Status"},
		{0, DEVIO_DATA_USHORT, {{78,1,7}, {104,1,12}}, 0, "Angle Status"},
		{0, DEVIO_DATA_USHORT, {{},       {107,1,13}}, 0, "Rundown angle Status"},
		{0, DEVIO_DATA_USHORT, {{},       {110,1,14}}, 0, "Current Status"},
		{0, DEVIO_DATA_USHORT, {{},       {113,1,15}}, 0, "Self-tap Status"},
		{0, DEVIO_DATA_USHORT, {{},       {116,1,16}}, 0, "Prevail Torque monitoring Status"},
		{0, DEVIO_DATA_USHORT, {{},       {119,1,17}}, 0, "Prevail Torque compensate Status"},
		{0, DEVIO_DATA_ULONG,  {{},       {122,10,18}}, 0, "Tightening error Status"},
		{0, DEVIO_DATA_FLOAT,  {{81,6,8}, {134,6,19}}, 100, "Torque"},
		{0, DEVIO_DATA_FLOAT,  {{89,5,9}, {142,5,20}}, 0, "Angle"},
		{0, DEVIO_DATA_FLOAT,  {{},       {149,5,21}}, 0, "Rundown angle"},
		{0, DEVIO_DATA_FLOAT,  {{},       {156,3,22}}, 0, "Current Monitoring Value"},
		{0, DEVIO_DATA_FLOAT,  {{},       {161,6,23}}, 100, "Self-tap torque"},
		{0, DEVIO_DATA_FLOAT,  {{},       {169,6,24}}, 100, "Prevail torque"},
		{0, DEVIO_DATA_USHORT, {{},       {177,5,25}}, 0, "Job sequence number"},
		{0, DEVIO_DATA_USHORT, {{},       {184,5,26}}, 0, "Sync tightening ID"},
		{0, DEVIO_DATA_STRING, {{},       {191,14,27}}, 0, "Tool serial number"},
		{0, DEVIO_DATA_ULONG,  {{96,19,10}, {207,19,28}}, 0, "Time stamp", true},
		{0, DEVIO_DATA_USHORT, {{117,1,11}, {98,1,10}}, 0, "Batch status"},
		// REV 3
		{0, DEVIO_DATA_USHORT, {{228,1,29}}, 0, "Torque values Unit"},
		{0, DEVIO_DATA_USHORT, {{231,2,30}}, 0, "Result type"},
		// REV 4
		{0, DEVIO_DATA_STRING, {{235,25,31}}, 0, "Identifier result part 2"},
		{0, DEVIO_DATA_STRING, {{262,25,32}}, 0, "Identifier result part 3"},
		{0, DEVIO_DATA_STRING, {{289,25,33}}, 0, "Identifier result part 4"},
		// REV 5
		{0, DEVIO_DATA_USHORT, {{316,4,34}}, 0, "Customer tightening error code"},
		// REV 6
		{0, DEVIO_DATA_FLOAT,  {{322,6,35}}, 100, "Prevail Torque compensate value"},
		{0, DEVIO_DATA_ULONG,  {{330,10,36}}, 0, "Tightening error Status 2"},
		// REV 7
		{0, DEVIO_DATA_ULONG,  {{342,10,37}}, 0, "Station Id"},
		{0, DEVIO_DATA_STRING, {{254,25,38}}, 0, "Station Name"},
		// REV 8
		{0, DEVIO_DATA_FLOAT,  {{381,6,39}}, 100, "Start final angle"},
		{0, DEVIO_DATA_USHORT, {{389,1,40}}, 0, "Post view torque activated"},
		{0, DEVIO_DATA_FLOAT,  {{392,6,41}}, 100, "Post view torque high"},
		{0, DEVIO_DATA_FLOAT,  {{400,6,42}}, 100, "Post view torque low"},
		// REV 9
		{0, DEVIO_DATA_FLOAT,  {{408,5,43}}, 100, "Current Monitoring Amp"},
		{0, DEVIO_DATA_FLOAT,  {{415,5,44}}, 100, "Current Monitoring Amp Min"},
		{0, DEVIO_DATA_FLOAT,  {{422,5,45}}, 100, "Current Monitoring Amp Max"},
		// REV 10
		{0, DEVIO_DATA_FLOAT,  {{429,5,46}}, 100, "Angle numerator scale factor"},
		{0, DEVIO_DATA_FLOAT,  {{436,5,47}}, 100, "Angle denominator scale factor"},
		{0, DEVIO_DATA_USHORT, {{443,1,48}}, 0, "Overall Angle Status"},
		{0, DEVIO_DATA_LONG,   {{446,5,49}}, 0, "Overall Angle Min"},
		{0, DEVIO_DATA_LONG,   {{453,5,50}}, 0, "Overall Angle Max"},
		{0, DEVIO_DATA_LONG,   {{460,5,51}}, 0, "Overall Angle"},
		{0, DEVIO_DATA_FLOAT,  {{467,6,52}}, 100, "Peak Torque"},
		{0, DEVIO_DATA_FLOAT,  {{475,6,53}}, 100, "Residual Breakaway Torque"},
		{0, DEVIO_DATA_FLOAT,  {{483,6,54}}, 100, "Start Rundown angle"},
		{0, DEVIO_DATA_FLOAT,  {{491,6,55}}, 100, "Rundown angle complete"},
		// REV 11
		{0, DEVIO_DATA_FLOAT,  {{499,5,56}}, 100, "Click torque"},
		{0, DEVIO_DATA_FLOAT,  {{507,5,57}}, 100, "Click angle"},
	};
	//MID0066	NUMBER OF OFFLINE RESULTS
	const MidDataDescriptionList miDdataValuesList66 = {
		{{{1,1}, {2,2}}, 0, "Datas by rev"},
		//REV 1 & 2
		{1, DEVIO_DATA_USHORT, {{22,2}, {22,3}}, 0, "Number of offline results"},
		{2, DEVIO_DATA_USHORT, {{},     {27,3}}, 0, "Number of offline curves"},
	};
	//MID0067	TIGHTENING RESULT LIST UPLOAD
	const MidDataDescriptionList miDdataValuesList67 = {
		{{{1,1}, {2,2}}, 0, "Datas by rev"},
		//REV 1
		{1, DEVIO_DATA_USHORT, {{20,3}}, 0, "Number of results"},
		{2, DEVIO_DATA_ULONG,  {{23,10}}, 0, "Index", 30, 1},
		{2, DEVIO_DATA_ULONG,  {{33,19}}, 0, "Start time", true, 30, 1},
		{2, DEVIO_DATA_USHORT, {{52,1}}, 0, "Status", 30, 1},
	};
	//MID0704	TOOL DATA STATUS REPLY WITH GENERIC DATA
	const MidDataDescriptionList miDdataValuesList704 = {
		{{{1,1}, {2,2}}, 0, "Datas by rev"},

		{1, DEVIO_DATA_USHORT, {{20, 3}}, 0, "Number of data fields"},
		{2, DEVIO_DATA_ULONG,  {{23, 5}}, 0, "Parameter id"},
		{3, DEVIO_DATA_USHORT, {{28, 3}}, 0, "Length"},
		{4, DEVIO_DATA_BYTE,   {{31, 2}}, 0, "Data type"},
		{5, DEVIO_DATA_USHORT, {{33, 3}}, 0, "Unit"},
		{6, DEVIO_DATA_USHORT, {{36, 4}}, 0, "Step number"},
		{7, DEVIO_DATA_STRING, {{40, 0}}, 0, "Data"},
	};

	//MID7721.000 (SPEC DESOUTTER / SETI-TEC) LAST CYCLE RESULT DATA
	const MidDataDescriptionList miDdataValuesList7721_r000 = {
		{0, "[19,19,19,19,19,19]", "", 0, "Datas by rev"},
		{1,  DEVIO_DATA_STRING, "[22,25]",  "[22,25]", 0, "BOX Name"},
		{2,  DEVIO_DATA_STRING, "[49,10]",  "[49,10]", 0, "BOX serial number"},
		{3,  DEVIO_DATA_STRING, "[61,25]",  "[61,25]", 0, "Motor name"},
		{4,  DEVIO_DATA_STRING, "[88,10]",  "[88,10]", 0, "Motor serial number"},
		{5,  DEVIO_DATA_STRING, "[100,20]", "[100,20]", 0, "Head UID"},
		{6,  DEVIO_DATA_STRING, "[122,25]", "[122,25]", 0, "Head type"},
		{7,  DEVIO_DATA_STRING, "[149,15]", "[149,15]", 0, "Head name"},
		{8,  DEVIO_DATA_ULONG,  "[166,10]", "[166,10]", 0, "Local counter"},
		{9,  DEVIO_DATA_ULONG,  "[178,10]", "[178,10]", 0, "Global counter"},
		{10, DEVIO_DATA_INT,    "[190,1]",  "[190,1]", 0, "Cycle result"},
		{11, DEVIO_DATA_USHORT, "[193,2]",  "[193,2]", 0, "Step result - Step number", 57, 1},
		{12, DEVIO_DATA_ULONG,  "[195,10]", "[195,10]", 0, "Step result - Stop code", 57, 1},
		{13, DEVIO_DATA_FLOAT,  "[205,7]",  "[205,7]", 0, "Step result - Duration", 57, 1},
		{14, DEVIO_DATA_FLOAT,  "[212,7]",  "[212,7]", 0, "Step result - Distance M1", 57, 1},
		{15, DEVIO_DATA_FLOAT,  "[219,7]",  "[219,7]", 0, "Step result - Distance M2", 57, 1},
		{16, DEVIO_DATA_FLOAT,  "[226,6]",  "[226,6]", 0, "Step result - M1 Max amperage", 57, 1},
		{17, DEVIO_DATA_FLOAT,  "[232,6]",  "[232,6]", 0, "Step result - M2 Max amperage", 57, 1},
		{18, DEVIO_DATA_FLOAT,  "[238,6]",  "[238,6]", 0, "Step result - M1 No load amperage", 57, 1},
		{19, DEVIO_DATA_FLOAT,  "[244,6]",  "[244,6]", 0, "Step result - M2 No load amperage", 57, 1},
		};
	//MID7721.001 (SPEC DESOUTTER / SETI-TEC) LAST CYCLE RESULT DATA
	const MidDataDescriptionList miDdataValuesList7721_r001 = {
		{0, "[40,40,40,40,40,40]", "", 0, "Datas by rev"},
		{1,  DEVIO_DATA_STRING, "[22,25]",  "[22,25]", 0, "BOX Name"},
		{2,  DEVIO_DATA_STRING, "[49,10]",  "[49,10]", 0, "BOX serial number"},
		{3,  DEVIO_DATA_STRING, "[61,25]",  "[61,25]", 0, "Motor name"},
		{4,  DEVIO_DATA_STRING, "[88,10]",  "[88,10]", 0, "Motor serial number"},
		{5,  DEVIO_DATA_STRING, "[100,20]", "[100,20]", 0, "Head UID"},
		{6,  DEVIO_DATA_STRING, "[122,25]", "[122,25]", 0, "Head type"},
		{7,  DEVIO_DATA_STRING, "[149,15]", "[149,15]", 0, "Head name"},
		{8,  DEVIO_DATA_ULONG,  "[166,10]", "[166,10]", 0, "Local counter 1"},
		{9,  DEVIO_DATA_ULONG,  "[178,10]", "[178,10]", 0, "Local counter 2"},
		{10, DEVIO_DATA_ULONG,  "[190,10]", "[190,10]", 0, "Global counter"},
		{11, DEVIO_DATA_INT,    "[202,1]",  "[202,1]", 0, "Cycle result"},
		{12, DEVIO_DATA_FLOAT,	"[205,1]",  "[205,1]", 0, "Stack thickness offset"},
		{13, DEVIO_DATA_FLOAT,  "[214,1]",  "[214,1]", 0, "Stack thickness result"},
		{14, DEVIO_DATA_FLOAT,  "[223,8]",  "[223,8]", 0, "Cutting tool distance life time - M1 distance"},
		{15, DEVIO_DATA_FLOAT,  "[233,8]",  "[233,8]", 0, "Cutting tool distance life time - M2 distance"},
		{16, DEVIO_DATA_FLOAT,  "[243,8]",  "[243,8]", 0, "Cutting tool distance life time - M3 distance"},
		{17, DEVIO_DATA_FLOAT,  "[253,8]",  "[253,8]", 0, "Cutting tool distance life time - M4 distance"},
		{18, DEVIO_DATA_FLOAT,  "[263,8]",  "[263,8]", 0, "Cutting tool distance life time - M5 distance"},
		{19, DEVIO_DATA_FLOAT,  "[273,8]",  "[273,8]", 0, "Cutting tool distance life time - Cumulated distance"},
		{20, DEVIO_DATA_USHORT, "[283,2]",  "[283,2]", 0, "Pset steps quantity"},

		{21, DEVIO_DATA_USHORT, "[287,2]",  "[193,2]", 0, "Step result - Step number", 63, 1, 20},
		{22, DEVIO_DATA_ULONG,  "[289,10]", "[195,10]", 0, "Step result - Stop code", 63, 1, 20},
		{23, DEVIO_DATA_FLOAT,  "[299,7]",  "[205,7]", 0, "Step result - Duration", 63, 1, 20},
		{24, DEVIO_DATA_FLOAT,  "[306,7]",  "[212,7]", 0, "Step result - Distance M1", 63, 1, 20},
		{25, DEVIO_DATA_FLOAT,  "[313,7]",  "[219,7]", 0, "Step result - Distance M2", 63, 1, 20},
		{26, DEVIO_DATA_FLOAT,  "[320,6]",  "[226,6]", 0, "Step result - M1 Max amperage", 63, 1, 20},
		{27, DEVIO_DATA_FLOAT,  "[326,6]",  "[232,6]", 0, "Step result - M2 Max amperage", 63, 1, 20},
		{28, DEVIO_DATA_FLOAT,  "[332,6]",  "[238,6]", 0, "Step result - M1 No load amperage", 63, 1, 20},
		{29, DEVIO_DATA_FLOAT,  "[338,6]",  "[244,6]", 0, "Step result - M2 No load amperage", 63, 1, 20},
		{30, DEVIO_DATA_FLOAT,  "[344,6]",  "[244,6]", 0, "Step result - Gap length", 63, 1, 20},

		{31, DEVIO_DATA_USHORT, "[287,4]",  "[287,4]", 0, "Quality result - Step number", 76, 2},
		{32, DEVIO_DATA_FLOAT,  "[291,8]",  "[291,8]", 0, "Quality result - Stop code", 76, 2},
		{33, DEVIO_DATA_FLOAT,  "[299,8]",  "[299,8]", 0, "Quality result - Distance", 76, 2},
		{34, DEVIO_DATA_FLOAT,  "[307,8]",  "[307,8]", 0, "Quality result - Duration", 76, 2},
		{35, DEVIO_DATA_FLOAT,  "[315,8]",  "[315,8]", 0, "Quality result - Torque average", 76, 2},
		{36, DEVIO_DATA_FLOAT,  "[323,8]",  "[323,8]", 0, "Quality result - Torque deviation", 76, 2},
		{37, DEVIO_DATA_FLOAT,  "[331,8]",  "[331,8]", 0, "Quality result - Torque max", 76, 2},
		{38, DEVIO_DATA_FLOAT,  "[339,8]",  "[339,8]", 0, "Quality result - Thrust average", 76, 2},
		{39, DEVIO_DATA_FLOAT,  "[347,8]",  "[347,8]", 0, "Quality result - Thrust deviation", 76, 2},
		{40, DEVIO_DATA_FLOAT,  "[355,8]",  "[355,8]", 0, "Quality result - Thrust max", 76, 2},
		};
	//MID 0004 ERROR CODE TO TEXT
	const MidDataDescriptionList miDErrorCodes = {

		{0, DEVIO_DATA_STRING, "[,]", "[,]", 0, "No Error"},
		{1, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Invalid data"},
		{2, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Parameter set ID not present"},
		{3, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Parameter set can not be set"},
		{4, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Parameter set not running"},
		{5, DEVIO_DATA_STRING, "[,]", "[,]", 0, "not defined"},
		{6, DEVIO_DATA_STRING, "[,]", "[,]", 0, "VIN upload subscription already exists"},
		{7, DEVIO_DATA_STRING, "[,]", "[,]", 0, "VIN upload subscription does not exists"},
		{8, DEVIO_DATA_STRING, "[,]", "[,]", 0, "VIN input source not granted"},
		{9, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Last tightening result subscription already exists"},

		{10, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Last tightening result subscription does not exist"},
		{11, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Alarm subscription already exists"},
		{12, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Alarm subscription does not exist"},
		{13, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Parameter set selection subscription already exists"},
		{14, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Parameter set selection subscription does not exist"},
		{15, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tightening ID requested not found"},
		{16, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Connection rejected protocol busy"},
		{17, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job ID not present"},
		{18, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job info subscription already exists"},
		{19, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job info subscription does not exist"},

		{20, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job can not be set"},
		{21, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job not running"},
		{22, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not possible to execute dynamic Job request"},
		{23, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job batch decrement failed"},
		{24, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not possible to create Pset"},
		{25, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Programming control not granted"},
		{26, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Wrong tool type to Pset download connected"},
		{27, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool is inaccessible"},
		{28, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job abortion is in progress"},
		{29, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},

		{30, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Controller is not a sync Master/station controller"},
		{31, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multi-spindle status subscription already exists"},
		{32, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multi-spindle status subscription does not exist"},
		{33, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multi-spindle result subscription already exists"},
		{34, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multi-spindle result subscription does not exist"},
		{35, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{36, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{37, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{38, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{39, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},

		{40, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job line control info subscription already exists"},
		{41, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Job line control info subscription does not exist"},
		{42, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Identifier input source not granted"},
		{43, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multiple identifiers work order subscription already exists"},
		{44, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Multiple identifiers work order subscription does not exist"},
		{45, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{46, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{47, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{48, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},
		{49, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Not defined"},

		{50, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Status external monitored inputs subscription already exists"},
		{51, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Status external monitored inputs subscription does not exist"},
		{52, DEVIO_DATA_STRING, "[,]", "[,]", 0, "IO device not connected"},
		{53, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Faulty IO device ID"},
		{54, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool Tag ID unknown"},
		{55, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool Tag ID subscription already exists"},
		{56, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool Tag ID subscription does not exist"},
		{57, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool Motor tuning failed"},
		{58, DEVIO_DATA_STRING, "[,]", "[,]", 0, "No alarm present"},
		{59, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Tool currently in use"},

		{60, DEVIO_DATA_STRING, "[,]", "[,]", 0, "No histogram available"},
		{61, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing failed"},
		{62, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing denied"},
		{63, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing or Pairing abortion attempt on wrong tooltype"},
		{64, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing abortion denied"},
		{65, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing abortion failed"},
		{66, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing disconnection failed"},
		{67, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing in progress or already done"},
		{68, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Pairing denied. No Program Control"},
		{69, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Unsupported extra data revision"},

		{70, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Calibration failed"},
		{71, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Subscription already exists"},
		{72, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Subscription does not exists"},
		{73, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Subscribed MID unsupported answer trying to subscribe on a non-existing MID"},
		{74, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Subscribed MID Revision unsupported answer trying to subscribe on unsupported MID Revision"},
		{75, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Requested MID unsupported answer trying to request on a non-existing MID"},
		{76, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Requested MID Revision unsupported response when trying to request unsupported MID Revision"},
		{77, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Requested on specific data not supported response when trying to request data that is not supported"},
		{78, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Subscription on specific data not supported answer trying to subscribe for unsupported data"},
		{79, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Command failed"},

		{80, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Audi emergency status subscription exists"},
		{81, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Audi emergency status subscription does not exist"},
		{82, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Automatic/Manual mode subscribe already exist"},
		{83, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Automatic/Manual mode subscribe does not exist"},
		{84, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The relay function subscription already exists"},
		{85, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The relay function subscription does not exist"},
		{86, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The selector socket info subscription already exist"},
		{87, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The selector socket info subscription does not exist"},
		{88, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The digin info subscription already exist"},
		{89, DEVIO_DATA_STRING, "[,]", "[,]", 0, "The digin info subscription does not exist"},

		{90, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Lock at batch done subscription already exist"},
		{91, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Lock at batch done subscription does not exist"},
		{92, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Open protocol commands disabled"},
		{93, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Open protocol commands disabled subscription already exists"},
		{94, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Open protocol commands disabled subscription does not exist"},
		{95, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Reject request Power MACS is in manual mode"},
		{96, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Reject connection Client already connected"},
		{97, DEVIO_DATA_STRING, "[,]", "[,]", 0, "MID revision unsupported"},
		{98, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Controller internal request timeout"},
		{99, DEVIO_DATA_STRING, "[,]", "[,]", 0, "Unknown MID"},
	};
	
void Equipment::fcBrnData(std::string const& midCode, USHORT &nombreChamps, USHORT RevNum, MidDataDescriptionList &miDdataValuesList)
{
	USHORT midNumber = atoi(midCode.substr(3, 4).c_str());
	switch (midNumber)
	{
	case 0:		miDdataValuesList = miDErrorCodes;				break;
	case 2:		miDdataValuesList = miDdataValuesList02;		break;
	case 4:		miDdataValuesList = miDdataValuesList04;		break;
	case 5:		miDdataValuesList = miDdataValuesList05;		break;
	case 11:	miDdataValuesList = miDdataValuesList11;		break;
	case 13:	miDdataValuesList = miDdataValuesList13;		break;
	case 15:	miDdataValuesList = miDdataValuesList15;		break;
	case 22:	miDdataValuesList = miDdataValuesList22;		break;
	case 31:	miDdataValuesList = miDdataValuesList31;		break;
	case 33:	miDdataValuesList = miDdataValuesList33;		break;
	case 35:	miDdataValuesList = miDdataValuesList35;		break;
	case 41:	miDdataValuesList = miDdataValuesList41;		break;
	case 48:	miDdataValuesList = miDdataValuesList48;		break;
	case 61:
		if (RevNum == 999)
			miDdataValuesList = miDdataValuesList61_r999;
		else if (RevNum != 998)
			miDdataValuesList = miDdataValuesList61;
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnsupported MID version(%s/%d)") % midCode % RevNum;
			nombreChamps = 0;
			return;
		}
		break;
	case 65:	miDdataValuesList = miDdataValuesList65;		break;
	case 66:	miDdataValuesList = miDdataValuesList66;		break;
	case 71:	miDdataValuesList = miDdataValuesList71;		break;
	case 76:	miDdataValuesList = miDdataValuesList76;		break;
	case 81:	miDdataValuesList = miDdataValuesList81;		break;
	case 301:	miDdataValuesList = miDdataValuesList301;		break;
	case 501:	miDdataValuesList = miDdataValuesList501;		break;
	case 901:	miDdataValuesList = miDdataValuesList901;		break;
	case 7406:	miDdataValuesList = miDdataValuesList7406;		break;
	case 7410:	miDdataValuesList = miDdataValuesList7410;		break;
	case 7413:	miDdataValuesList = miDdataValuesList7413;		break;
	case 7414:	miDdataValuesList = miDdataValuesList7414;		break;
	case 7721:
		if (RevNum == 0)
			miDdataValuesList = miDdataValuesList7721_r000;
		else
			miDdataValuesList = miDdataValuesList7721_r001;
		break;
	default:
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nUnsupported MID(%s)") % midCode;
		nombreChamps = 0;
		return;

	}

	if (miDdataValuesList[0].fieldsByRevision.empty() && miDdataValuesList[0].strDsRev[0].length() >= 18)
	{
		//	(0,DEVIO_DATA_USHORT,	"[23,46,49,52,53,55]","",			"Datas by rev")
		//	ligne index 0 des descriptions MID, contient le nombreChamps de données par révision
		//  extraction du nombreChamps de données
		std::string nrev = miDdataValuesList[0].strDsRev[0];
		USHORT pos[7] = { 0, 1, 4, 7, 10, 13, 16 };
		nombreChamps = atoi(nrev.substr(pos[RevNum], 2).c_str());
	}
	else if (miDdataValuesList[0].fieldsByRevision.find(RevNum) != miDdataValuesList[0].fieldsByRevision.end())
	{
		nombreChamps = miDdataValuesList[0].fieldsByRevision[RevNum];
	}
	else
		nombreChamps = 0;
}

} }

