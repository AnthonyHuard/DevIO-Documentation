//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "Interface.h"
#include "Equipment.h"
#include "ActionReadWriteData.h"

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#define BOOST_ASSIGN_MAX_PARAMS	10
#include "boost/assign.hpp"
#include "boost/regex.hpp"
#include <intsafe.h>
#include <boost/numeric/conversion/cast.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/lexical_cast.hpp>

namespace DevIO { namespace HSTechnikIE {
	// Error notifications
	const ActionHSTechnik::NotificationsDescMap ActionHSTechnik::ErrorNotification = {
		{ 0x0000000000000001, {0, "Insufficient voltage U0"}},
		{ 0x0000000000000002, {1, "Insufficient voltage U1"}},
		{ 0x0000000000000004, {2, "Insufficient voltage U2"}},
		{ 0x0000000000000008, {3, "Insufficient voltage U3"}},
		{ 0x0000000000000010, {4, "Insufficient voltage U4"}},
		{ 0x0000000000000020, {5, "Insufficient voltage U5"}},
		{ 0x0000000000000040, {6, "Redundant angular deviation too large"}},
		{ 0x0000000000000080, {7, "Insufficient voltage U7"}},
		{ 0x0000000000000100, {8, "Excessive current"}},
		{ 0x0000000000000200, {9, "Excessive force"}},
		{ 0x0000000000000400, {10,"USB mode"}},
		{ 0x0000000000000800, {11,"WLAN error"}},
		{ 0x0000000000001000, {12,"SD card error"}},
		{ 0x0000000000002000, {13,"FET excessive temperature"}},
		{ 0x0000000000004000, {14,"Motor excessive temperature"}},
		{ 0x0000000000008000, {15,"Error angle encoder"}},
		{ 0x0000000000010000, {16,"Error clutch"}},
		{ 0x0000000000020000, {17,"Error tare"}},
		{ 0x0000000000040000, {18,"Error “Current Table”"}},
		{ 0x0000000000080000, {19,"0"}},
		{ 0x0000000000100000, {20,"0"}},
		{ 0x0000000000200000, {21,"VCC excessive voltage"}},
		{ 0x0000000000400000, {22,"VCC insufficient voltage"}},
		{ 0x0000000000800000, {23,"Excessive internal temperature"}},
		{ 0x0000000001000000, {24,"Motor stopped"}},
		{ 0x0000000002000000, {25,"Spool full"}},
		{ 0x0000000004000000, {26,"Spool error"}},
		{ 0x0000000008000000, {27,"No data from the digital sensor"}},
		{ 0x0000000010000000, {28,"CRC error in the program step"}},
		{ 0x0000000020000000, {29,"Error program step does not exist"}},
		{ 0x0000000040000000, {30,"User flash error"}},
		{ 0x0000000080000000, {31,"Program sequence error"}},
		{ 0x0000000100000000, {32,"Torque sensor error : no data to 50ms"}},
		{ 0x0000000200000000, {33,"Torque sensor error : CRC error in sensor telegram"}},
		{ 0x0000000400000000, {34,"Torque sensor error : Module status not OK"}},
		{ 0x0000000800000000, {35,"Torque sensor error : Rotor status not OK"}},
		{ 0x0000001000000000, {36,"Torque sensor error : Angle encoder not OK"}},
		{ 0x0000002000000000, {37,"Torque sensor error : Hall sensor not OK"}},
		{ 0x0000004000000000, {38,"Torque sensor error : Torque value not OK"}},
		{ 0x0000008000000000, {39,"Torque sensor error : Quantity of data in the sensor telegram incorrect"}},
		{ 0x0000010000000000, {40,"Torque sensor error : I2C return value not OK"}},
		{ 0x0000020000000000, {41,"Torque sensor error : Bus arbitration error"}},
		{ 0x0000040000000000, {42,"Torque sensor error : no response from sensor"}},
	};
	// Message notifications 
	const ActionHSTechnik::NotificationsDescMap ActionHSTechnik::MessageNotifications = {
		{ 0x0000000000000001, {0, "WLAN OK"}},
		{ 0x0000000000000002, {1, "Change SD card(not set)"}},
		{ 0x0000000000000004, {2, "WLAN reconnect"}},
		{ 0x0000000000000008, {3, "Start - up phase"}},
		{ 0x0000000000000010, {4, "Calibrate service / MFU"}},
		{ 0x0000000000000020, {5, "Service counter 1"}},
		{ 0x0000000000000040, {6, "Service counter 2"}},
		{ 0x0000000000000080, {7, "Restart RF868 - modul in case of timeout on the RF868 - modul"}},
		{ 0x0000000000000100, {8, "Restart RF868 - Modul in case of repeated transmission errors"}},
		{ 0x0000000000000200, {9, "Reconfiguration RF868 - modul"}},
		{ 0x0000000000000400, {10,"Clean box(Riveter)"}},
		{ 0x0000000000000800, {11,"Clean jaws(Riveter)"}},
		{ 0x0000000000001000, {12,"Service"}},
		{ 0x0000000000002000, {13,"Service block"}},
		{ 0x0000000000004000, {14,"Quit of the last screw"}},
		{ 0x0000000000008000, {15,"Quit of the last correction attemp"}},
		{ 0x0000000000010000, {16,"Motor state(RivBee only, rotate, stop)"}},
	};
	// Command notifications
	const ActionHSTechnik::NotificationsDescMap ActionHSTechnik::CommandNotifications = {
		{ 0x0000000000000001, {0, "Disable by user(program aborted by user)"}},
	};
	// Status notifications 
	const ActionHSTechnik::NotificationsDescMap ActionHSTechnik::StatusNotifications = {
		{0x00000001, {0, "Trigger released"}},
		{0x00000002, {1, "0"}},
		{0x00000004, {2, "Direction"}},
		{0x00000008, {3, "OK LED"}},
		{0x00000010, {4, "OK LED blinking"}},
		{0x00000020, {5, "NOK LED"}},
		{0x00000040, {6, "NOK LED blinking"}},
		{0x00000080, {7, "0"}},
		{0x00000100, {8, "0"}},
		{0x00000200, {9, "0"}},
		{0x00000400, {10,"0"}},
		{0x00000800, {11,"Lamp"}},
		{0x00001000, {12,"(Reserved)CTRL"}},
		{0x00002000, {13,"(Reserved)CAL"}},
		{0x00004000, {14,"Screwdriver status : ready"}},
		{0x00008000, {15,"Direction LED"}},
		{0x00010000, {16,"Direction LED blinking"}},
		{0x00020000, {17,"SPOOL maximum repetitions"}},
		{0x00040000, {18,"BEEP"}},
		{0x00080000, {19,"Display button center"}},
		{0x00100000, {20,"Display button right"}},
		{0x00200000, {21,"Display button left"}},
		{0x00400000, {22,"Vibration motor"}},
		{0x00800000, {23,"0"}},
		{0x01000000, {24,"Telegram version TG1 / TG2 / TG3 / TGx *"}},
		{0x02000000, {25,"Telegram version TG1 / TG2 / TG3 / TGx *"}},
		{0x04000000, {26,"Telegram version TG1 / TG2 / TG3 / TGx *"}},
	};
	// Graph/ curve to follow TG2
	const ActionHSTechnik::ErrorDescMap ActionHSTechnik::CurveTG2 = {
		{0x0001, {0, "Graph/ curve to follow"}},
		{0x0002, {1, "Reserve "}},
		{0x0004, {2, "Reserve "}},
		{0x0008, {3, "Reserve "}},
		{0x0010, {4, "Reserve "}},
		{0x0020, {5, "Reserve"}},
		{0x0040, {6, "Reserve"}},
		{0x0080, {7, "Reserve"}},
		{0x0100, {8, "Leading measurand Sensor"}},
		{0x0200, {9, "Leading measurand DMS"}},
		{0x0400, {10,"Leading measurand MDI"}},
		{0x0800, {11,"Leading measurand clutch"}},
		{0x1000, {12,"Reserve"}},
		{0x2000, {13,"Reserve"}},
		{0x4000, {14,"Reserve"}},
		{0x8000, {15,"Reserve"}},
	};
	// Curve error (NIO reason for curve evaluation) 
	const ActionHSTechnik::ErrorDescMap ActionHSTechnik::CurveErrorDesc = {
		{0x00000001, {0, "Curve1 Value out of evaluation range"}},
		{0x00000002, {1, "Curve1 minimum threshold torque/force exceeded"}},
		{0x00000004, {2, "Curve1 maximum threshold torque/force exceeded"}},
		{0x00000008, {3, "Curve1 minimum threshold angle/stroke exceeded"}},
		{0x00000010, {4, "Curve1 maximum threshold angle/stroke exceeded"}},
		{0x00000020, {5, "Reserve"}},
		{0x00000040, {6, "Reserve"}},
		{0x00000080, {7, "Reserve"}},
		{0x00000100, {8, "Curve2 Value out of evaluation range"}},
		{0x00000200, {9, "Curve2 minimum threshold torque/force exceeded"}},
		{0x00000400, {10,"Curve2 maximum threshold torque/force exceeded"}},
		{0x00000800, {11,"Curve2 minimum threshold angle/stroke exceeded"}},
		{0x00001000, {12,"Curve2 maximum threshold angle/stroke exceeded"}},
		{0x00002000, {13,"Reserve"}},
		{0x00004000, {14,"Reserve"}},
		{0x00008000, {15,"Reserve"}},
		{0x00010000, {16,"Reserve"}},
		{0x00020000, {17,"Reserve"}},
		{0x00040000, {18,"Reserve"}},
		{0x00080000, {19,"Reserve"}},
		{0x00100000, {20,"Reserve"}},
		{0x00200000, {21,"Reserve"}},
		{0x00400000, {22,"Reserve"}},
		{0x00800000, {23,"Reserve"}},
		{0x01000000, {24,"Reserve"}},
		{0x02000000, {25,"Reserve"}},
		{0x04000000, {26,"Reserve"}},
		{0x08000000, {27,"Reserve"}},
		{0x10000000, {28,"Reserve"}},
		{0x20000000, {29,"Reserve"}},
		{0x40000000, {30,"Reserve"}},
		{0x80000000, {31,"Reserve"}},
	};
	// Shut-off reason (Why did the screwdriver stop) 
	const ActionHSTechnik::ErrorDescMap ActionHSTechnik::shutOffDesc = {
		{0x00000001, {0, "Start button released"}},
		{0x00000002, {1, "Torque nominal value reached"}},
		{0x00000004, {2, "Torque maximum threshold exceeded"}},
		{0x00000008, {3, "Torque minimum threshold not reached"}},
		{0x00000010, {4, "Gradient nominal value reached"}},
		{0x00000020, {5, "Current nominal value reached"}},
		{0x00000040, {6, "Current maximum threshold exceeded"}},
		{0x00000080, {7, "Time nominal value reached"}},
		{0x00000100, {8, "Time maximum threshold exceeded"}},
		{0x00000200, {9, "Step angle nominal value reached"}},
		{0x00000400, {10,"Step angle maximum threshold exceeded"}},
		{0x00000800, {11,"Tension maximum allowable value not reached"}},
		{0x00001000, {12,"Disable from the controls"}},
		{0x00002000, {13,"Current torque conversion exceeded"}},
		{0x00004000, {14,"Current torque conversion not reached"}},
		{0x00008000, {15,"Total angle exceeded"}},
		{0x00010000, {16,"Current maximum  allowable value exceeded"}},
		{0x00020000, {17,"Force maximum  allowable value exceeded"}},
		{0x00040000, {18,"VCC Max maximum allowable value exceeded"}},
		{0x00080000, {19,"System error(torque or angle value not plausible)"}},
		{0x00100000, {20,"Temperature maximum allowable value exceeded"}},
		{0x00200000, {21,"Torque coupling"}},
		{0x00400000, {22,"Angular redundancy check"}},
		{0x00800000, {23,"0"}},
		{0x01000000, {24,"0"}},
		{0x02000000, {25,"Step not active"}},
		{0x04000000, {26,"Step not configured"}},
		{0x08000000, {27,"CRC error when loading program"}},
		{0x10000000, {28,"Program does not exist"}},
		{0x20000000, {29,"Sequence does not exist"}},
		{0x40000000, {30,"Reserve"}},
		{0x80000000, {31,"Reserve"}},
	};
	// Step error (Why was the step evaluated as NOK) 
	const ActionHSTechnik::ErrorDescMap ActionHSTechnik::stepErrorDesc = {
		{0x00000001, {0, "Start button released"}},
		{0x00000002, {1, "Torque exceeded"}},
		{0x00000004, {2, "Torque not reached"}},
		{0x00000008, {3, "Gradient exceeded"}},
		{0x00000010, {4, "Gradient not reached"}},
		{0x00000020, {5, "Current exceeded"}},
		{0x00000040, {6, "Current not reached"}},
		{0x00000080, {7, "Time exceeded"}},
		{0x00000100, {8, "Time not reached"}},
		{0x00000200, {9, "Step angle exceeded"}},
		{0x00000400, {10,"Step angle not reached"}},
		{0x00000800, {11,"0"}},
		{0x00001000, {12,"Torque minimum threshold"}},
		{0x00002000, {13,"Torque maximum threshold"}},
		{0x00004000, {14,"Current maximum threshold"}},
		{0x00008000, {15,"Time maximum threshold"}},
		{0x00010000, {16,"Angle max.threshold"}},
		{0x00020000, {17,"Disable from the controls"}},
		{0x00040000, {18,"Total time exceeded"}},
		{0x00080000, {19,"Current torque conversion exceeded"}},
		{0x00100000, {20,"Current torque conversion not reached"}},
		{0x00200000, {21,"Total angle exceeded"}},
		{0x00400000, {22,"Total angle not reached"}},
		{0x00800000, {23,"Current maximum allowable value exceeded"}},
		{0x01000000, {24,"Torque maximum allowable value exceeded"}},
		{0x02000000, {25,"System error(missing programs and steps)"}},
		{0x04000000, {26,"Double Hit(Rehit)"}},
		{0x08000000, {27,"0"}},
		{0x10000000, {28,"0"}},
		{0x20000000, {29,"0"}},
		{0x40000000, {30,"OK was not confirmed by the user in time"}},
		{0x80000000, {31,"Reserve"}},
	};

	// Scan code telegram
	//<RSCN;01;00000001;HST01;UN;0;0;0;0;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::scanCodeDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Barcode"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Type"},
		/* [6]   */{6,		DEVIO_DATA_BYTE,	"Reserve 1"},
		/* [7]   */{7,		DEVIO_DATA_BYTE,	"Reserve 2"},
		/* [8]   */{8,		DEVIO_DATA_BYTE,	"Reserve 3"},
		/* [9]   */{9,		DEVIO_DATA_BYTE,	"Reserve 4"},
		/* [10]   */{10,	DEVIO_DATA_BYTE,	"Reserve 5"},
		/* [11]   *///{11,	DEVIO_DATA_STRING, "CRC"},
	};

	// Results telegrams
	// <RSIO;01;00000001;1;1;0000;HST01;23;3;2;23;1;1;3;0;3;EA;OK;AD + W; 300;300;300;300;200;320;280;1000;0;720;2560;720;800;600;1000;854;1500;0;500;2000;0;50;4;0;0;200;0;1;0;0;0;0;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::lastTighteningDescTG1 = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_USHORT,	"Program number"},
		/* [5]   */{5,true,	DEVIO_DATA_INT,		"Total result"},
		/* [6]   */{6,		DEVIO_DATA_STRING,	"VIN"},
		/* [7]   */{7,		DEVIO_DATA_ULONG,	"Maintenance counter"},
		/* [8]   */{8,		DEVIO_DATA_ULONG,	"NOMINAL screws"},
		/* [9]   */{9,		DEVIO_DATA_ULONG,	"ACTUAL screws"},
		/* [10]   */{10,	DEVIO_DATA_ULONG,	"Total screws"},
		/* [11]   */{11,	DEVIO_DATA_USHORT,	"Graph/curve TG to follow TG1"},
		/* [13]   */{12,	DEVIO_DATA_ULONG,	"Qty. Data in the spool"},
		/* [13]   */{13,	DEVIO_DATA_INT,		"Conversion factor"},
		/* [14]   */{14,	DEVIO_DATA_BYTE,	"Number of steps"},
		// Start loop for steps 
		/* [15]   */{15,	DEVIO_DATA_UINT,	"Step number"},
		/* [16]   */{16,	DEVIO_DATA_STRING,	"Step ID"},
		/* [17]   */{17,	DEVIO_DATA_STRING,	"Step Result"},
		/* [18]   */{18,	DEVIO_DATA_STRING,	"Step Name"},
		/* [19]   */{19,	DEVIO_DATA_FLOAT,	"ACTUAL torque value", 100, true}, // 320 (3.20 [Nm])
		/* [20]   */{20,	DEVIO_DATA_FLOAT,	"ABS MAX value", 100, true},
		/* [21]   */{21,	DEVIO_DATA_FLOAT,	"Current as torque", 100, true},
		/* [22]   */{22,	DEVIO_DATA_FLOAT,	"NOMINAL torque value", 100, true},
		/* [23]   */{23,	DEVIO_DATA_FLOAT,	"Torque threshold", 100, true},
		/* [24]   */{24,	DEVIO_DATA_FLOAT,	"Torque max. select", 100, true},
		/* [25]   */{25,	DEVIO_DATA_FLOAT,	"Torque min. select", 100, true},
		/* [26]   */{26,	DEVIO_DATA_FLOAT,	"Torque limit max", 100, true},
		/* [27]   */{27,	DEVIO_DATA_FLOAT,	"Torque limit min", 100, true},
		/* [28]   */{28,	DEVIO_DATA_ULONG,	"ACTUAL angle value"},
		/* [29]   */{29,	DEVIO_DATA_ULONG,	"Total angle value"},
		/* [30]   */{30,	DEVIO_DATA_UINT,	"NOMINAL angle value"},
		/* [31]   */{31,	DEVIO_DATA_UINT,	"Angle max. select"},
		/* [32]   */{32,	DEVIO_DATA_UINT,	"Angle min. select"},
		/* [33]   */{33,	DEVIO_DATA_UINT,	"Angle limit max"},
		/* [34]   */{34,	DEVIO_DATA_FLOAT,	"ACTUAL current", 100}, // 854 (8.54 [A])
		/* [35]   */{35,	DEVIO_DATA_FLOAT,	"Current max. select", 100},
		/* [36]   */{36,	DEVIO_DATA_FLOAT,	"Current min. select", 100},
		/* [37]   */{37,	DEVIO_DATA_FLOAT,	"ACTUAL time", 1000}, // 500 (0.500 [s]) 
		/* [38]   */{38,	DEVIO_DATA_FLOAT,	"Time max. select", 1000},
		/* [39]   */{39,	DEVIO_DATA_FLOAT,	"Time min. select", 1000},
		/* [40]   */{40,	DEVIO_DATA_UINT,	"Nominal RPM"},
		/* [41]   */{41,	DEVIO_DATA_UINT,	"Field of nine"},
		/* [42]   */{42,	DEVIO_DATA_BYTE,	"Direction"},
		/* [43]   */{43,	DEVIO_DATA_BYTE,	"Step speed"},
		/* [44]   */{44,	DEVIO_DATA_FLOAT,	"Prevailing torque", 100, true},
		/* [45]   */{45,	DEVIO_DATA_UINT,	"Step error"},
		/* [46]   */{46,	DEVIO_DATA_UINT,	"Reason for shut-off"},
		// End loop for TG 1 (no datetime in TG1)
		/* [47]   */{47,	DEVIO_DATA_STRING,	"Date"},
		/* [48]   */{48,	DEVIO_DATA_STRING,	"Time"},
		/* [49]   *///{49,	DEVIO_DATA_STRING, "CRC"},
	};

	const ActionHSTechnik::RecordDesc ActionHSTechnik::lastTighteningDescTG2 = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_USHORT,	"Program number"},
		/* [5]   */{5,true,	DEVIO_DATA_INT,		"Total result"},
		/* [6]   */{6,		DEVIO_DATA_STRING,	"VIN"},
		/* [7]   */{7,		DEVIO_DATA_ULONG,	"Maintenance counter"},
		/* [8]   */{8,		DEVIO_DATA_ULONG,	"NOMINAL screws"},
		/* [9]   */{9,		DEVIO_DATA_ULONG,	"ACTUAL screws"},
		/* [10]  */{10,		DEVIO_DATA_ULONG,	"Total screws"},
		/* [11]  */{11,		DEVIO_DATA_USHORT,	"Graph/curve TG to follow TG2"},
		/* [12]  */{12,		DEVIO_DATA_ULONG,	"Qty. Data in the spool"},

		// Conversion factor
		// Step1: ACTUAL torque value = 200/100 = 2Nm
		// Step2: ACTUAL torque value in Nm: 2Nm/1000 = 0,002*1000 = 2Nm
		//		  ACTUAL torque value in lbf - in: 2Nm/1000 = 0,002*8851 = 17,702 lbf - in
		/* [13]   */{13,	DEVIO_DATA_INT,		"Conversion factor"},

		/* [14]   */{14,	DEVIO_DATA_BYTE,	"Number of steps"},
		// Start loop for steps 
		/* [15]   */{15,	DEVIO_DATA_UINT,	"Step number"},
		/* [16]   */{16,	DEVIO_DATA_STRING,	"Step ID"},
		/* [17]   */{17,	DEVIO_DATA_STRING,	"Step Result"},
		/* [18]   */{18,	DEVIO_DATA_STRING,	"Step Name"},
		/* [19]   */{19,	DEVIO_DATA_FLOAT,	"ACTUAL torque value", 100, true}, // 320 (3.20 [Nm])
		/* [20]   */{20,	DEVIO_DATA_FLOAT,	"ABS MAX value", 100, true},
		/* [21]   */{21,	DEVIO_DATA_FLOAT,	"Current as torque", 100, true},
		/* [22]   */{22,	DEVIO_DATA_FLOAT,	"NOMINAL torque value", 100, true},
		/* [23]   */{23,	DEVIO_DATA_FLOAT,	"Torque threshold", 100, true},
		/* [24]   */{24,	DEVIO_DATA_FLOAT,	"Torque max. select", 100, true},
		/* [25]   */{25,	DEVIO_DATA_FLOAT,	"Torque min. select", 100, true},
		/* [26]   */{26,	DEVIO_DATA_FLOAT,	"Torque limit max", 100, true},
		/* [27]   */{27,	DEVIO_DATA_FLOAT,	"Torque limit min", 100, true},
		/* [28]   */{28,	DEVIO_DATA_ULONG,	"ACTUAL angle value"},
		/* [29]   */{29,	DEVIO_DATA_ULONG,	"Total angle value"},
		/* [30]   */{30,	DEVIO_DATA_UINT,	"NOMINAL angle value"},
		/* [31]   */{31,	DEVIO_DATA_UINT,	"Angle max. select"},
		/* [32]   */{32,	DEVIO_DATA_UINT,	"Angle min. select"},
		/* [33]   */{33,	DEVIO_DATA_UINT,	"Angle limit max"},
		/* [34]   */{34,	DEVIO_DATA_FLOAT,	"ACTUAL current", 100}, // 854 (8.54 [A])
		/* [35]   */{35,	DEVIO_DATA_FLOAT,	"Current max. select", 100},
		/* [36]   */{36,	DEVIO_DATA_FLOAT,	"Current min. select", 100},
		/* [37]   */{37,	DEVIO_DATA_FLOAT,	"ACTUAL time", 1000}, // 500 (0.500 [s]) 
		/* [38]   */{38,	DEVIO_DATA_FLOAT,	"Time max. select", 1000},
		/* [39]   */{39,	DEVIO_DATA_FLOAT,	"Time min. select", 1000},
		/* [40]   */{40,	DEVIO_DATA_UINT,	"Nominal RPM"},
		/* [41]   */{41,	DEVIO_DATA_UINT,	"Field of nine"},
		/* [42]   */{42,	DEVIO_DATA_BYTE,	"Direction"},
		/* [43]   */{43,	DEVIO_DATA_BYTE,	"Step speed"},
		/* [44]   */{44,	DEVIO_DATA_FLOAT,	"Prevailing torque", 100, true},
		/* [45]   */{45,	DEVIO_DATA_UINT,	"Step error"},
		/* [46]   */{46,	DEVIO_DATA_UINT,	"Reason for shut-off"},
		// End loop for TG 1
		/* [47]   */{47,		DEVIO_DATA_UINT, "Curve error"},
		/* [48]   */{48,		DEVIO_DATA_UINT, "Sampling rate image (graphic data) of the step"},
		/* [49]   */{49,true,	DEVIO_DATA_UINT, "Reserve"},
		/* [50]   */{50,true,	DEVIO_DATA_UINT, "Reserve"},
		/* [51]   */{51,true,	DEVIO_DATA_UINT, "Reserve"},
		// End loop for TG2
		/* [52]   */{52,		DEVIO_DATA_STRING,	"Date"},
		/* [53]   */{53,		DEVIO_DATA_STRING,	"Time"},
		/* [54]   *///{54,	DEVIO_DATA_STRING, "CRC"},
	};

	const ActionHSTechnik::RecordDesc ActionHSTechnik::lastTighteningDescRJIOTG2 = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_USHORT,	"Program number"},
		/* [5]   */{5,true,	DEVIO_DATA_INT,		"Total result"},
		/* [6]   */{6,		DEVIO_DATA_STRING,	"VIN"},
		/* [7]   */{7,		DEVIO_DATA_ULONG,	"Maintenance counter"},
		/* [8]   */{8,		DEVIO_DATA_ULONG,	"NOMINAL screws"},
		/* [9]   */{9,		DEVIO_DATA_ULONG,	"ACTUAL screws"},
		/* [10]  */{10,		DEVIO_DATA_ULONG,	"Total screws"},
		/* [11]  */{11,		DEVIO_DATA_USHORT,	"Graph/curve TG to follow TG2"},
		/* [12]  */{12,		DEVIO_DATA_ULONG,	"Qty. Data in the spool"},

		// Conversion factor
		// Step1: ACTUAL torque value = 200/100 = 2Nm
		// Step2: ACTUAL torque value in Nm: 2Nm/1000 = 0,002*1000 = 2Nm
		//		  ACTUAL torque value in lbf - in: 2Nm/1000 = 0,002*8851 = 17,702 lbf - in
		/* [13]   */{13,	DEVIO_DATA_INT,		"Conversion factor"},

		/* [14]   */{14,	DEVIO_DATA_BYTE,	"Number of steps"},
		// Start loop for steps 
		/* [15]   */{15,	DEVIO_DATA_UINT,	"Step number"},
		/* [16]   */{16,	DEVIO_DATA_STRING,	"Step ID"},
		/* [17]   */{17,	DEVIO_DATA_STRING,	"Step Result"},
		/* [18]   */{18,	DEVIO_DATA_STRING,	"Step Name"},
		/* [19]   */{19,	DEVIO_DATA_FLOAT,	"ACTUAL torque value", 100}, // 320 (3.20 [Nm])
		/* [20]   */{20,	DEVIO_DATA_FLOAT,	"ABS MAX value", 100},
		/* [21]   */{21,	DEVIO_DATA_FLOAT,	"Current as torque", 100},
		/* [22]   */{22,	DEVIO_DATA_FLOAT,	"NOMINAL torque value", 100},
		/* [23]   */{23,	DEVIO_DATA_FLOAT,	"Torque threshold", 100},
		/* [24]   */{24,	DEVIO_DATA_FLOAT,	"Torque max. select", 100},
		/* [25]   */{25,	DEVIO_DATA_FLOAT,	"Torque min. select", 100},
		/* [26]   */{26,	DEVIO_DATA_FLOAT,	"Torque limit max", 100},
		/* [27]   */{27,	DEVIO_DATA_FLOAT,	"Torque limit min", 100},
		/* [28]   */{28,	DEVIO_DATA_ULONG,	"ACTUAL angle value"},
		/* [29]   */{29,	DEVIO_DATA_ULONG,	"Total angle value"},
		/* [30]   */{30,	DEVIO_DATA_UINT,	"NOMINAL angle value"},
		/* [31]   */{31,	DEVIO_DATA_UINT,	"Angle max. select"},
		/* [32]   */{32,	DEVIO_DATA_UINT,	"Angle min. select"},
		/* [33]   */{33,	DEVIO_DATA_UINT,	"Angle limit max"},
		/* [34]   */{34,	DEVIO_DATA_FLOAT,	"ACTUAL current", 100}, // 854 (8.54 [A])
		/* [35]   */{35,	DEVIO_DATA_FLOAT,	"Current max. select", 100},
		/* [36]   */{36,	DEVIO_DATA_FLOAT,	"Current min. select", 100},
		/* [37]   */{37,	DEVIO_DATA_FLOAT,	"ACTUAL time", 1000}, // 500 (0.500 [s]) 
		/* [38]   */{38,	DEVIO_DATA_FLOAT,	"Time max. select", 1000},
		/* [39]   */{39,	DEVIO_DATA_FLOAT,	"Time min. select", 1000},
		/* [40]   */{40,	DEVIO_DATA_UINT,	"Nominal RPM"},
		/* [41]   */{41,	DEVIO_DATA_UINT,	"Field of nine"},
		/* [42]   */{42,	DEVIO_DATA_BYTE,	"Direction"},
		/* [43]   */{43,	DEVIO_DATA_BYTE,	"Step speed"},
		/* [44]   */{44,	DEVIO_DATA_FLOAT,	"Prevailing torque", 100},
		/* [45]   */{45,	DEVIO_DATA_UINT,	"Step error"},
		/* [46]   */{46,	DEVIO_DATA_UINT,	"Reason for shut-off"},
		// End loop for TG 1
		/* [47]   */{47,		DEVIO_DATA_UINT, "Curve error"},
		/* [48]   */{48,		DEVIO_DATA_UINT, "Sampling rate image (graphic data) of the step"},
		/* [49]   */{49,true,	DEVIO_DATA_UINT, "Reserve"},
		/* [50]   */{50,true,	DEVIO_DATA_UINT, "Reserve"},
		/* [51]   */{51,true,	DEVIO_DATA_UINT, "Reserve"},
		// End loop for TG2,
		// [52]   */// Graph
		/* [53]   *///{53,	DEVIO_DATA_STRING, "CRC"},
	};

	// // Results telegrams (short version for 868MHz)
	// <RSIO;5;00000001;1;1;HST01;300;720;3;2;23;1233394331;1;0;0;2;0;0;0;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::shortResultDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_UINT,	"Program number"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"VIN"},
		/* [6]   */{6,		DEVIO_DATA_ULONG,	"ACTUAL torque value"},
		/* [7]   */{7,		DEVIO_DATA_ULONG,	"ACTUAL angle value"},
		/* [8]   */{8,		DEVIO_DATA_USHORT,	"NOMINAL screws"},
		/* [9]   */{9,		DEVIO_DATA_USHORT,	"ACTUAL screws"},
		/* [10]   */{10,	DEVIO_DATA_ULONG,	"Cont. Screw no"},
		/* [11]   */{11,	DEVIO_DATA_USHORT,	"Qty. Data in the spool"},
		/* [12]   */{12,	DEVIO_DATA_UINT,	"Step error"},
		/* [13]   */{13,	DEVIO_DATA_UINT,	"Reason for shut-off"},
		/* [14]   */{14,	DEVIO_DATA_BYTE,	"Number of steps"},
		/* [15]   */{15,	DEVIO_DATA_UINT,	"Reserve"},
		/* [16]   */{16,	DEVIO_DATA_UINT,	"Reserve"},
		/* [17]   */{17,	DEVIO_DATA_UINT,	"Reserve"},
		/* [18]   */{18,	DEVIO_DATA_UINT,	"Reserve"},
		/* [19]   *///{19,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegram graph/curv (File does not exist)
	// <RGRA;01;00000001;1;NF;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::graphCurveDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Path"},
		/* [6]   */{6,		DEVIO_DATA_UINT,	"Graph/curve number"},
		/* [7]   *///{7,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegram graph/curv (File exists)
	const ActionHSTechnik::RecordDesc ActionHSTechnik::graphCurveFileDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_ULONG,	"Total screws"},
		/* [6]   */{6,		DEVIO_DATA_UINT,	"Program number"},
		/* [7]   */{7,		DEVIO_DATA_UINT,	"Recording rate"},
		/* [8]   */{8,		DEVIO_DATA_UINT,	"Division factor"},
		/* [9]   */{9,		DEVIO_DATA_UINT,	"Start indicator"},
		/* [10]  */{10,		DEVIO_DATA_UINT,	"Qty. Columns"},
		/* [11]  */{11,		DEVIO_DATA_UINT,	"Qty. Steps"},
		// Start Step (can be repeated)
		// "Step number"
		// "Step start indicator"
		// "ACTUAL torque"
		// "ACTUAL angle"
		// "Total angle"
		// "ACTUAL time"
		// "ACTUAL current" 100 (->1.00 [A])
		// "Threshold torque" 300 (->3.00 [Nm]) (measured value)
		// "Threshold torque indicator"
		// End Step
		/* [12]  */{12,		DEVIO_DATA_ULONG,	"Quantity of graph/curve data"},
		/* [13]  */{13,		DEVIO_DATA_ULONG,	"Division factor2"},
		/* [14]  */{14,		DEVIO_DATA_ULONG,	"Values per property"},
		/* [15]  */{15,		DEVIO_DATA_ULONG,	"Start indicator2"},
	};
	// Telegram error notification/message (count of telegrams in spool - Exception  „message telegram at reconnect)
	// <RMSG;01;00000001;1;0;1;0;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::errorDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_USHORT,	"Type"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Message"},
		/* [6]   */{6,		DEVIO_DATA_STRING,	"Status"},
		/* [7]   */{7,		DEVIO_DATA_UINT,	"Pending results"}, // Update of RMSG
		/* [8]   */{8,		DEVIO_DATA_UINT,	"Count of telegrams in spool"},
	};

	// Telegram Response enable/disable
	// <ASEN;01;00000001;1;OK;CCCC;[CR][LF]>
	// <SERR;01;00000001;1;A0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::acknowledgeDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   *///{5,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegrams diagnosis (normal diagnosis)
	// <ARAL;01;00000001;1;OK;DIAGN;0;…;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::normalDiagnosisDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Structure"},
		/* [6]   */{6,		DEVIO_DATA_FLOAT,	"Battery voltage", 100}, // 100 (1.00 [V])
		/* [7]   */{7,		DEVIO_DATA_FLOAT,	"Current", 100},// 200 (0.00 [A]) 
		/* [8]   */{8,		DEVIO_DATA_FLOAT,	"Torque", 100}, // 500 (5.00 [Nm])
		/* [9]   */{9,		DEVIO_DATA_SHORT,	"Torque in digits"},
		/* [10]   */{10,	DEVIO_DATA_FLOAT,	"CPU temperature in °C * 10", 10},
		/* [11]   */{11,	DEVIO_DATA_FLOAT,	"FET temperature in°C*10", 10},
		/* [12]   */{12,	DEVIO_DATA_FLOAT,	"Internal processor temperature in °C * 10", 10},
		/* [13]   */{13,	DEVIO_DATA_FLOAT,	"VCC external in volt*100", 100},
		/* [14]   */{14,	DEVIO_DATA_FLOAT,	"VCC * 1/10 in volt*100", 10},
		/* [15]   */{15,	DEVIO_DATA_SHORT,	"Measured offset"},
		/* [16]   */{16,	DEVIO_DATA_SHORT,	"Current offset"},
		/* [17]   */{17,	DEVIO_DATA_SHORT,	"Reference voltage"},
		/* [18]   */{18,	DEVIO_DATA_SHORT,	"WiA"},
		/* [19]   */{19,	DEVIO_DATA_SHORT,	"WiB "},
		/* [20]   */{20,	DEVIO_DATA_INT,		"Total angle"},
		/* [21]   */{21,	DEVIO_DATA_SHORT,	"Trigger"},
		/* [22]   */{22,	DEVIO_DATA_SHORT,	"Button"},
		/* [23]   */{23,	DEVIO_DATA_SHORT,	"Rotational direction"},
		/* [24]   */{24,	DEVIO_DATA_USHORT,	"Status LED OK"},
		/* [25]   */{25,	DEVIO_DATA_USHORT,	"Status LED NOK"},
		/* [26]   */{26,	DEVIO_DATA_USHORT,	"Status LED BTB"},
		/* [27]   */{27,	DEVIO_DATA_USHORT,	"Status LED BLUE"},
		/* [28]   */{28,	DEVIO_DATA_SHORT,	"Speaker"},
		/* [29]   */{29,	DEVIO_DATA_USHORT,	"Status CRTL LEDs"},
		/* [30]   */{30,	DEVIO_DATA_SHORT,	"Calibration signal"},
		/* [31]   */{31,	DEVIO_DATA_SHORT,	"Torque offset"},
		/* [32]   */{32,	DEVIO_DATA_STRING,	"Error notification status"},
		/* [33]   */{33,	DEVIO_DATA_STRING,	"Status notification status"},
		/* [34]   */{34,	DEVIO_DATA_USHORT,	"Hall A"},
		/* [35]   */{35,	DEVIO_DATA_USHORT,	"Hall B"},
		/* [36]   */{36,	DEVIO_DATA_USHORT,	"Hall C"},
		/* [37]   */{37,	DEVIO_DATA_USHORT,	"Ready"},
		/* [38]   */{38,	DEVIO_DATA_USHORT,	"Lamp"},
		/* [39]   */{39,	DEVIO_DATA_USHORT,	"Signal CTRL Res 1"},
		/* [40]   */{40,	DEVIO_DATA_USHORT,	"Signal CTRL Res 2"},
		/* [41]   */{41,	DEVIO_DATA_USHORT,	"Date and time"},
		/* [42]   */{42,	DEVIO_DATA_USHORT,	"Enable"},
		/* [43]   */{43,	DEVIO_DATA_USHORT,	"Disable"},
		/* [44]   */{44,	DEVIO_DATA_USHORT,	"Disable Direct"},
		/* [45]   */{45,	DEVIO_DATA_USHORT,	"Cyclical MD test configured"},
		/* [46]   */{46,	DEVIO_DATA_FLOAT,	"Internal temperature", 100},
		/* [47]   */{47,	DEVIO_DATA_FLOAT,	"FET temperature", 100},
		/* [48]   */{48,	DEVIO_DATA_FLOAT,	"Motor temperature", 100},
		/* [49]   */{49,	DEVIO_DATA_USHORT,	"Process step"},
		/* [50]   */{50,	DEVIO_DATA_USHORT,	"Spool step"},
		/* [51]   */{51,	DEVIO_DATA_USHORT,	"Spool write pointer"},
		/* [52]   */{52,	DEVIO_DATA_USHORT,	"Spool read pointer"},
		/* [53]   */{53,	DEVIO_DATA_UINT,	"Total number of screw connections"},
		/* [54]   */{54,	DEVIO_DATA_USHORT,	"VCC internal"},
		/* [55]   */{55,	DEVIO_DATA_USHORT,	"End Speed"},
		/* [56]   */{56,	DEVIO_DATA_USHORT,	"Current speed"},
		/* [57]   */{57,	DEVIO_DATA_USHORT,	"Actual speed in digits"},
		/* [58]   */{58,	DEVIO_DATA_USHORT,	"Nominal speed"},
		/* [59]   *///{59,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegrams diagnosis (time diagnosis)
	// ARAL;01;00000001;1;OK;DIAGZ;0;…;0;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::timeDiagnosisDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Structure"},
		/* [6]   */{6,		DEVIO_DATA_INT,		"Time settings 1"},
		/* [7]   */{7,		DEVIO_DATA_INT,		"Time settings 2"},
		/* [8]   */{8,		DEVIO_DATA_INT,		"Time programs 1"},
		/* [9]   */{9,		DEVIO_DATA_INT,		"Time programs 2"},
		/* [10]   */{10,	DEVIO_DATA_INT,		"Time Barcode 1"},
		/* [11]   */{11,	DEVIO_DATA_INT,		"Time Barcode 2"},
		/* [12]   */{12,	DEVIO_DATA_INT,		"Time sequence 1"},
		/* [13]   */{13,	DEVIO_DATA_INT,		"Time sequence 2"},
		/* [14]   */{14,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [15]   */{15,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [16]   */{16,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [17]   */{17,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [18]   */{18,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [19]   */{19,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [20]   */{20,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [21]   */{21,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [22]   */{22,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [23]   */{23,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [24]   */{24,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [25]   */{25,	DEVIO_DATA_INT,		"Reserve 1"},
		/* [26]   *///{26,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegrams diagnosis (tool version)
	// < ARAL;01;00000001;00;OK;VERSN;PROG3;N-CTA90W ;2.0.3.4;0:0;0;CCCC; [CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::toolVersionDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_STRING,	"Structure"},
		/* [6]   */{6,		DEVIO_DATA_STRING,	"Tool type"},
		/* [7]   */{7,		DEVIO_DATA_STRING,	"Tool model"},
		/* [8]   */{8,		DEVIO_DATA_STRING,	"Firmware version"},
		/* [9]   */{9,		DEVIO_DATA_STRING,  "Angle resolution / Working range"},
		/* [10]  */{10,		DEVIO_DATA_STRING,  "Reserve2"},
		/* [11]   *///{11,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegrams scan code display
	// <ASDI;01;00000001;1;OK;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::scanCodeDisplayDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_STRING,	"Result"},
		/* [5]   */{5,		DEVIO_DATA_UINT,	"Reserve 1"},
		/* [6]   */{6,		DEVIO_DATA_UINT,	"Reserve 2"},
		/* [7]   */{7,		DEVIO_DATA_UINT,	"Reserve 3"},
		/* [8]   *///{8,	DEVIO_DATA_STRING, "CRC"},
	};

	// Telegrams “Life”
	// <LIFE;02;00000001;01;80000000;00000029;CCCC;[CR][LF]>
	const ActionHSTechnik::RecordDesc ActionHSTechnik::lifeDesc = {
		/* [0]   */{0,		DEVIO_DATA_STRING,	"ID"},
		/* [1]   */{1,		DEVIO_DATA_USHORT,	"Version"},
		/* [2]   */{2,		DEVIO_DATA_ULONG,	"Tool number"},
		/* [3]   */{3,		DEVIO_DATA_UINT,	"Telegram number"},
		/* [4]   */{4,		DEVIO_DATA_ULONG,	"Scan code number"},
		/* [5]   */{5, true,DEVIO_DATA_ULONG,	"Show Direc"},
		/* [6]   *///{6,	DEVIO_DATA_STRING, "CRC"},
	};

	const ActionHSTechnik::CommandList ActionHSTechnik::commandList = {
		// Telegram enable (Enable device)
		// <RSEN;01;00000001;1;1;0;3;HST01;3;2;5000;0;0;0;0;CCCC; [CR][LF]> -> <ASEN;01;00000001;1;OK;CCCC;[CR][LF]>
		{"RSEN", { false, DEVIO_BLOC, "ASEN", "Enable device", ActionHSTechnik::acknowledgeDesc, "ACK"}},
		// Telegram enable (Disable device)
		// <RSDI;01;00000001;1;1;1;CCCC;[CR][LF]> -> <ASDI;01;00000001;1;OK;CCCC;[CR][LF]>
		{"RSDI", { false, DEVIO_DATA_USHORT, "ASDI", "Disable device", ActionHSTechnik::acknowledgeDesc, "ACK"}},

		// Telegrams diagnosis (Read out normal diagnosis)
		// <RRAL;01;00000001;0;DIAGN;0;0;0;0;CCCC;[CR][LF]> -> <ARAL;01;00000001;1;OK;DIAGN;0;…;0;CCCC;[CR][LF]>
		{"RRAL/DIAGN", { false, DEVIO_BLOC, "ARAL", "Read out normal diagnosis", ActionHSTechnik::normalDiagnosisDesc, "ARAL/DIAGN"}},
		// Telegrams diagnosis (Read out time diagnosis)
		// <RRAL;01;00000001;0;DIAGZ;0;0;0;0;CCCC;[CR][LF]> -> <ARAL;01;00000001;1;OK;DIAGZ;0;…;0;CCCC;[CR][LF]>
		{"RRAL/DIAGZ", { false, DEVIO_BLOC, "ARAL", "Read out time diagnosis", ActionHSTechnik::timeDiagnosisDesc, "ARAL/DIAGZ"}},
		// Telegrams diagnosis (Read out tool version)
		// <RRAL;01;00000001;0;VERSN;0;0;0;0;CCCC;[CR][LF]> -> < ARAL;01;00000001;00;OK;VERSN;PROG3;N-CTA90W ;2.0.3.4;0:0;0;CCCC; [CR][LF]>
		{"RRAL/VERSN", { false, DEVIO_BLOC, "ARAL", "Read out tool version", ActionHSTechnik::toolVersionDesc, "ARAL/VERSN"}},
		// Telegrams scan code display (Scan code display)
		// <RDSC;01;00000001;0;0;0;CCCC;[CR][LF]> -> <ASDI;01;00000001;1;OK;CCCC;[CR][LF]>
		{"RDSC", { false, DEVIO_BLOC, "ADSC", "Scan code display", ActionHSTechnik::acknowledgeDesc, "ACK"}},

		{"RSCN", { false, DEVIO_BLOC, "ASCN", "Scan code", ActionHSTechnik::scanCodeDesc}},
		{"RSIO", { false, DEVIO_BLOC, "ASIO"," Result (TG1/TG2) - Single result IO", ActionHSTechnik::lastTighteningDescTG1, "LAST"}},
		{"RSNO", { false, DEVIO_BLOC, "ASNO"," Result (TG1/TG2) - Single result NIO", ActionHSTechnik::lastTighteningDescTG1, "LAST"}},
		{"RSAO", { false, DEVIO_BLOC, "ASAO"," Result (TG1/TG2) - Total result IO", ActionHSTechnik::lastTighteningDescTG1, "LAST"}},
		{"RSZO", { false, DEVIO_BLOC, "ASZO"," Result (TG1/TG2) - Total result NIO", ActionHSTechnik::lastTighteningDescTG1, "LAST"}},
		{"RSIO", { false, DEVIO_BLOC, "ASIO", "Result (short version for 868MHz) - Single result IO", ActionHSTechnik::shortResultDesc}},
		{"RSNO", { false, DEVIO_BLOC, "ASNO", "Result (short version for 868MHz) - Single result NIO", ActionHSTechnik::shortResultDesc}},
		{"RGRA", { false, DEVIO_BLOC, "AGRA", "graph/curve OK result", ActionHSTechnik::graphCurveDesc}},
		{"RMSG", { false, DEVIO_BLOC, "AMSG", "Telegrams error notification/message", ActionHSTechnik::errorDesc}},
		{"LIFE", { false, DEVIO_BLOC, "", "LIFE telegram", ActionHSTechnik::lifeDesc}},
		{"RJIO", { false, DEVIO_BLOC, "AJIO"," Result TG2 with graph", ActionHSTechnik::lastTighteningDescRJIOTG2, "LAST"}}, // Result with graph data

		{"SERR", { false, DEVIO_BLOC, "", "TOOL Response", ActionHSTechnik::acknowledgeDesc, "ACK"}},
	};

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionHSTechnik( equipment )
	, m_readWriteRequest( readWriteRequest )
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

ActionHSTechnik::ActionHSTechnik(Equipment& equipment)
	: Action(equipment)
{
}

std::string lrZeropadd(const std::string& strValue, USHORT lng, bool RL)
{
	std::ostringstream oss;
	if (!RL || strValue.size() < lng)
	{
		if (RL)
			oss << std::setfill('0') << std::setw(lng) << strValue;
		else
			oss << std::setfill('0') << std::setw(lng) << strValue.size();
	}
	else
		return strValue;

	return oss.str();
}

USHORT ActionHSTechnik::parseAddress(bool read, DEVIO_SRV_OBJECT& object, std::string& command, std::string& telegramId, USHORT& telegramNumber, std::string& description) const
{
	boost::regex ra("#([A-Z]+)(\\/([A-Za-z0-9]+))?");
	boost::cmatch mr;
	if (!boost::regex_match((PSZ)object.aucAddress, mr, ra))
		return DEVIO_NO_OK;

	telegramId = mr.str(1).c_str();
	std::string parameter = mr.str(3);

	std::ostringstream oss;
	oss << telegramId;
	if (!parameter.empty() && telegramId != "RSEN")
		oss << "/" << parameter;

	auto it = commandList.find(oss.str());
	if (it == commandList.end())
		return DEVIO_NO_OK;

	if(it->second.recordDescription.empty())
		return DEVIO_NO_OK;

	std::string dataParameters((PSZ)object.aucParameters);
	telegramNumber = m_equipment.sendTelegramNumber()++;
	description = it->second.description;

	command = telegramId; // ID
	command += ";" + lrZeropadd(boost::lexical_cast<std::string>(m_equipment.version()), 2, true); // Version 
	command += ";" + m_equipment.id.equipmentAddress; // Tool number 
	command += ";" + boost::lexical_cast<std::string>(telegramNumber); // Telegram number 
	
	if (telegramId == "RSEN") // Enable device
	{
		std::string programNumber;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		USHORT e = devioValue >> programNumber;
		if (e != DEVIO_OK) return Failed;

		std::vector<std::string> param;
		param.reserve(dataParameters.size());
		boost::split(param, dataParameters, boost::is_any_of(" "), boost::token_compress_off);
		if (param.size() < 6) return Failed;

		command += ";" + programNumber; // Program number
		command += ";0";// Table position(fixed ZERO)
		command += ";" + param[0];// Number of screws
		command += ";" + (param.size() == 7 ? param[6] : "");// VIN
		command += ";" + param[1];// Errors per screw
		command += ";" + param[2];// Reverse mode
		command += ";" + param[3];// Total time
		command += ";" + param[4];// Send graph/curve
		command += ";0";// Number of reverse cycles (not yet implemented) 
		command += ";" + param[5];// Send individual steps
		command += ";0"; // Reserve
	}
	else if (strcmp(telegramId.c_str(), "RSDI") == 0) // Disable device
	{
		std::string programNumber;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		USHORT e = devioValue >> programNumber;
		if (e != DEVIO_OK) return Failed;

		command += ";" + programNumber; // Program number
		command += ";" + dataParameters; // Cancellation type 
	}
	else if (telegramId == "RRAL" && parameter == "DIAGN") // Read out normal diagnosis
	{
		std::string programNumber;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		USHORT e = devioValue >> programNumber;
		if (e != DEVIO_OK) return Failed;

		command += ";DIAGN";
		command += ";" + programNumber; // Program number
		command += ";" + dataParameters; // Step number
		command += ";0;0"; // Reserve
	}
	else if (telegramId == "RRAL" && parameter == "DIAGZ") // Read out time diagnosis
	{
		std::string programNumber;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		USHORT e = devioValue >> programNumber;
		if (e != DEVIO_OK) return Failed;

		command += ";DIAGZ";
		command += ";" + programNumber; // Program number
		command += ";" + dataParameters; // Step number
		command += ";0;0"; // Reserve
	}
	else if (telegramId == "RRAL" && parameter == "VERSN") // Read out tool version
	{
		command += ";VERSN";
		command += ";0"; // Program number
		command += ";0"; // Step number
		command += ";0;0"; // Reserve
	}
	else if (telegramId == "RDSC") // Scan code display
	{
		std::string scanCodeNumber;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		USHORT e = devioValue >> scanCodeNumber;
		if (e != DEVIO_OK) return Failed;

		command += ";" + scanCodeNumber; // Scan code number
		command += ";" + dataParameters; // Show Direct
	}
	else
		return DEVIO_BAD_CONFIG;

	if (Interface::global().noCRC())
		command += ";CCCC"; // CRC not be evaluated
	else
	{
		command += ";";
		command += m_equipment.crc16(reinterpret_cast<unsigned char*>(const_cast<char*>(command.c_str())), boost::lexical_cast<unsigned int>(command.size()));
	}
	return DEVIO_OK;
}

USHORT ActionHSTechnik::parseAddress(bool read, const std::string& address, std::string& command, std::string& telegramId, USHORT& telegramNumber, std::string& description) const
{
	boost::regex ra("#([A-Z]+)(\\/([A-Za-z0-9]+))?");
	boost::cmatch mr;
	if (!boost::regex_match(address.c_str(), mr, ra))
		return DEVIO_NO_OK;

	telegramId = mr.str(1).c_str();
	std::string parameter = mr.str(3);

	std::ostringstream oss;
	oss << telegramId;
	if (!parameter.empty() && strcmp(telegramId.c_str(), "RSEN") != 0) oss << "/" << parameter;

	auto it = commandList.find(oss.str());
	if (it == commandList.end())
		return DEVIO_NO_OK;

	if (it->second.recordDescription.empty())
		return DEVIO_NO_OK;

	telegramNumber = m_equipment.sendTelegramNumber()++;
	description = it->second.description;
	
	command = telegramId; // ID
	command += ";" + lrZeropadd(boost::lexical_cast<std::string>(m_equipment.version()), 2, true); // Version 
	command += ";" + m_equipment.id.equipmentAddress; // Tool number 
	command += ";" + boost::lexical_cast<std::string>(telegramNumber); // Telegram number 
	return DEVIO_OK;
}

USHORT ActionHSTechnik::parseResponse(bool read, DEVIO_SRV_OBJECT& object, const std::string& response, USHORT telegramNumber)
{
	boost::regex ra("#([A-Z]+)(\\/([A-Za-z0-9]+))?");
	boost::cmatch mr;
	if (!boost::regex_match((PSZ)object.aucAddress, mr, ra))
		return DEVIO_BAD_CONFIG;

	std::string telegramId = mr.str(1).c_str();
	std::string parameter = mr.str(3);

	std::ostringstream oss;
	oss << telegramId;
	if (!parameter.empty() && strcmp(telegramId.c_str(), "RSEN") != 0) oss << "/" << parameter;

	auto it = commandList.find(oss.str());
	if ( it == commandList.end())
		return DEVIO_BAD_CONFIG;

	if (!readTelegram(this, it->second, parameter, response, telegramNumber))
		return DEVIO_NO_OK;

	return DEVIO_OK;
}

USHORT ActionHSTechnik::parseResponse(bool read, const std::string& address, const std::string& response, USHORT telegramNumber)
{
	boost::regex ra("#([A-Z]+)(\\/([A-Za-z0-9]+))?");
	boost::cmatch mr;
	if (!boost::regex_match(address.c_str(), mr, ra))
		return DEVIO_BAD_CONFIG;

	std::string telegramId = mr.str(1).c_str();
	std::string parameter = mr.str(3);

	std::ostringstream oss;
	oss << telegramId;
	if (!parameter.empty() && telegramId != "RSEN")
		oss << "/" << parameter;

	auto it = commandList.find(oss.str());
	if (it == commandList.end())
		return DEVIO_BAD_CONFIG;

	if (!readTelegram(this, it->second, parameter, response, telegramNumber))
		return DEVIO_NO_OK;

	return DEVIO_OK;
}

bool ActionHSTechnik::readTelegram(ActionHSTechnik* action, ActionHSTechnik::CommandDesc const& cd, std::string const& parameter, const std::string& response, USHORT telegramNumber)
{
	std::vector<std::string> dataPoints;
	dataPoints.reserve(dataPoints.size());
	boost::split(dataPoints, response, boost::is_any_of(";"), boost::token_compress_off);

	size_t dataNumber = dataPoints.size() - 2; // ignore CRC & Terminator
	if (dataNumber < TELEGRAM_NUMBER + 1) return false;

	USHORT tg = boost::lexical_cast<USHORT>(dataPoints[TELEGRAM_NUMBER]);
	if (telegramNumber != tg)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Incorrect telegram number: %d, requested: %d") 
			% m_equipment.id % tg % telegramNumber;
		m_equipment.sendResponse("SERR", telegramNumber, "A2"); // Incorrect telegram number
		return false;
	}

	ULONG usLen = boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + (dataNumber - 1) * sizeof(DEVIO_SRV_OBJECT));
	for (ActionHSTechnik::RecordDesc::const_iterator ii = cd.recordDescription.begin(); ii != cd.recordDescription.end(); ++ii)
	{
		const ActionHSTechnik::RecordFieldDesc& desc = *ii;
		if (desc.index > dataNumber - 1) break;
		if (desc.type == DEVIO_DATA_STRING) usLen += boost::numeric_cast<ULONG>(sizeof(USHORT) * dataPoints[desc.index].size());
	}

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);
	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (dataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = m_equipment.handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(dataNumber);
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipment.id.equipmentAddress.c_str());

	std::ostringstream oss;
	oss << "#" << (cd.blocAddress.empty() ? cd.responseId : cd.blocAddress);
	if (cd.hasParameter) oss << "/" << parameter;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

	DevIOTime now = DevIOTime::now();
	int i = 0;
	for (ActionHSTechnik::RecordDesc::const_iterator ii = cd.recordDescription.begin(); ii != cd.recordDescription.end(); ++ii, ++i)
	{
		const ActionHSTechnik::RecordFieldDesc& desc = *ii;
		if (desc.index > dataNumber - 1) break;

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		std::string dataPoint = dataPoints[desc.index];
		oss.str("");
		oss << "[" << std::dec << desc.index;
		oss << "]";
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = desc.type;
		object.hHandle = DEVIO_NO_HANDLE;
		if (object.usType == DEVIO_DATA_STRING)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * dataPoint.size());
			object.sValue.sBuffer.pvData = pvData;
			pvData += object.sValue.sBuffer.usLengthMax;
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		if (desc.bit == -1)
		{
			if (desc.bHex)
			{
				int field;
				std::istringstream iss(dataPoint);
				iss >> std::hex >> field;
				object.usState = devioValue << (desc.coef > 0 ? ((float)field/ (float)desc.coef) : field);
			}
			else if (desc.coef)
			{
				int field = 0;
				boost::regex numeric("[0-9]+");
				if (dataPoint != "" && boost::regex_match(dataPoint, numeric))
					field = atoi(dataPoint.c_str());

				object.usState = devioValue << (float)field/ (float)desc.coef;
			}
			else
				object.usState = devioValue << dataPoint;
		}
		else
		{
			DevIO::kit::AutoValue receivedValue(static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG));
			USHORT state = receivedValue << dataPoint;
			if (state == DEVIO_OK)
			{
				ULONG bitField;
				receivedValue >> bitField;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << ((bitField & (1 << desc.bit)) == 0 ? false : true);
			}
			else
				object.usState = DEVIO_NO_OK;
		}
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		usLen,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	return true;
}

Action::Result ActionHSTechnik::processEvent(const EventTimerEquipment& evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	m_failureReason = DEVIO_TIMEOUT_RESPONSE;
	return Failed;
}
}}
