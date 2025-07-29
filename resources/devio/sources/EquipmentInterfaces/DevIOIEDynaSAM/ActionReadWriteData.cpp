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

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#define BOOST_ASSIGN_MAX_PARAMS	10
#include "boost/assign.hpp"
#include "boost/regex.hpp"

namespace DevIO { namespace DynaSAMIE {

	const ActionData::RecordDesc ActionData::torquingRecordDesc = {
		/* [0]   */{0,		DEVIO_DATA_ULONG, "TorquingId"},
		/* [1]   */{1,		DEVIO_DATA_USHORT, "Year"},
		/* [2]   */{2,		DEVIO_DATA_USHORT, "Month"},
		/* [3]   */{3,		DEVIO_DATA_USHORT, "Day"},
		/* [4]   */{4,		DEVIO_DATA_USHORT, "Hours"},
		/* [5]   */{5,		DEVIO_DATA_USHORT, "Minutes"},
		/* [6]   */{6,		DEVIO_DATA_USHORT, "Seconds"},
		/* [7]   */{7,		DEVIO_DATA_USHORT, "Mode"},
		/* [8]   */{8,		DEVIO_DATA_USHORT, "InformationFlag"},
		/* [8/0] */{8,  0,  DEVIO_DATA_BOOL,   "over torque"},
		/* [8/1] */{8,  1,  DEVIO_DATA_BOOL,   "torque computation error A"},
		/* [8/2] */{8,  2,  DEVIO_DATA_BOOL,   "torque computation error B"},
		/* [8/3] */{8,  3,  DEVIO_DATA_BOOL,   "torque computation error C"},
		/* [8/4] */{8,  4,  DEVIO_DATA_BOOL,   "unauthorized torquing"},
		/* [8/5] */{8,  5,  DEVIO_DATA_BOOL,   "exceeded torquing speed"},
		/* [8/6] */{8,  6,  DEVIO_DATA_BOOL,   "exceeded wrench torque limit"},
		/* [8/7] */{8,  7,  DEVIO_DATA_BOOL,   "exceeded wrench angle speed limit"},
		/* [8/15]*/{8,  15, DEVIO_DATA_BOOL,   "unacknowledged state"},
		/* [9]   */{9,		DEVIO_DATA_DOUBLE, "TorqueMax"},
		/* [10]  */{10,		DEVIO_DATA_DOUBLE, "TorqueSetPoint"},
		/* [11]  */{11,		DEVIO_DATA_ULONG,  "TorquingTime"},
		/* [12]  */{12,		DEVIO_DATA_DOUBLE, "AngleSetPoint"},
		/* [13]  */{13,		DEVIO_DATA_DOUBLE, "AngleMax"},
		/* [14]  */{14,		DEVIO_DATA_DOUBLE, "Angle40_100"},
		/* [15]  */{15,		DEVIO_DATA_DOUBLE, "PreloadingSetPoint"},
		/* [16]  */{16,		DEVIO_DATA_DOUBLE, "PreloadingValue"},
	};

	const ActionData::RecordDesc ActionData::checkUpRecordDesc = {
		/* [0]  */{0,  DEVIO_DATA_BOOL, "Measurement torque error"},
		/* [1]  */{1,  DEVIO_DATA_BOOL, "Measurement compensation torque error"},
		/* [2]  */{2,  DEVIO_DATA_BOOL, "Lock sensor error"},
		/* [3]  */{3,  DEVIO_DATA_BOOL, "Serial Number error"},
		/* [4]  */{4,  DEVIO_DATA_BOOL, "Calibration values error"},
		/* [5]  */{5,  DEVIO_DATA_BOOL, "Torque linearity error"},
		/* [6]  */{6,  DEVIO_DATA_BOOL, "K Factor error"},
		/* [7]  */{7,  DEVIO_DATA_BOOL, "Clock error"},
		/* [8]  */{8,  DEVIO_DATA_BOOL, "Battery error"},
		/* [9]  */{9,  DEVIO_DATA_BOOL, "Gyroscope error"},
		/* [10] */{10, DEVIO_DATA_BOOL, "Accelerometer error"},
	};

	const ActionData::RecordDesc ActionData::minMaxRecordDesc = {
		/* [0]  */{0,  DEVIO_DATA_DOUBLE, "Min torque release point"},
		/* [1]  */{1,  DEVIO_DATA_DOUBLE, "Max torque release point" },
	};

	const ActionData::RecordDesc ActionData::sensorStaticValueRecordDesc = {
		/* [0]  */{0,  DEVIO_DATA_USHORT, "Sensor static value state"},
		/* [1]  */{1,  DEVIO_DATA_DOUBLE, "Sensor static value"},
	};

	const ActionData::RecordDesc ActionData::streamingRecordDesc = {
		/* [0]  */{0,  DEVIO_DATA_FLOAT, "Angular velocity"},
		/* [1]  */{1,  DEVIO_DATA_FLOAT, "Angle"},
		/* [2]  */{2,  DEVIO_DATA_FLOAT, "Torque"},
	};
	const ActionData::CommandList ActionData::commandList = {
				{0, false, false, true, DEVIO_DATA_USHORT, "Error", "", "[ER&_v?&_v?&_v]", "", "[ER&_v?&_v?&_v]"},
				{1, true, true, true, DEVIO_DATA_FLOAT, "Current acceleration value", "[aa&_p]", "[AA&_p&_v]"},
				{2, true, true, true, DEVIO_DATA_FLOAT, "Acceleration maximum value", "[ab&_p]", "[AB&_p&_v]"},
				{3, false, true, true, DEVIO_DATA_FLOAT, "Norm maximal value", "[ac]", "[AC&_v]"},
				{4, false, false, true, DEVIO_DATA_BOOL, "Reset maximum parameters", "", "", "[ad]", "[AD&_v]"},
				{5, false, false, true, DEVIO_DATA_FLOAT, "Fall detection threshold value", "[af]", "[AF&_v]", "[ae&_v]", "*"},
				{6, false, false, true, DEVIO_DATA_USHORT, "Battery percentage", "[ba]", "[BA&_v]"},
				{7, false, false, true, DEVIO_DATA_USHORT, "Low battery threshold value", "[bc]", "[BC&_v]", "[bb&_v]", "*"},
				{8, false, false, true, DEVIO_DATA_STRING, "Current time", "[cb]", "[CB&_v&_v&_v]", "%1$02d:%2$02d:%3$02d"},
				{9, false, false, true, DEVIO_DATA_STRING, "Current date", "[cd]", "[CD&_v&_v&_v]", "20%3$02d-%2$02d-%1$02d"},
				{10, false, false, true, DEVIO_DATA_FLOAT, "Angle release point", "[gb]", "[GB&_v]", "[ga&_v]", "[GB&_v]"},
				{11, true, true, true, DEVIO_DATA_FLOAT, "Current angle value", "[gd&_p]", "[GD&_p&_v]", "[gc&_p&_v]", "[GD&_p&_v]"},
				{12, false, false, true, DEVIO_DATA_BOOL, "Reset angle on all axis", "", "", "[ge]", "[GE&_v]"},
				{13, false, true, true, DEVIO_DATA_FLOAT, "Current release angle value", "[gi]", "[GI&_v]", "", "", 0, &Equipment::RecvCurrentValue}, // CURRENT_VALUES
				{14, false, false, true, DEVIO_DATA_USHORT, "Lock sensor state", "[sa]", "[SA&_v]"},
				{15, false, false, true, DEVIO_DATA_ULONG, "Release number", "[pa]", "[PA&_v]"},
				{16, false, false, true, DEVIO_DATA_ULONG, "Release number since the last calibration", "[pb]", "[PB&_v]"},
				{17, true, false, true, DEVIO_DATA_BOOL, "Feature activation state", "[pd&_p]", "[PD&_p&_v]", "[pc&_p&_v]", "[PD&_p&_v]"},
				{18, false, false, true, DEVIO_DATA_STRING, "Wrench serial number", "[pf]", "[PF&_v&_v]", "%1$04dM%2$03d"},
				{19, false, false, true, DEVIO_DATA_STRING, "Software version and subversion", "[ph]", "[PH&_v&_v]", "%1$s.%2$s"},
				{20, false, false, true, DEVIO_DATA_STRING, "Calibration Date", "[pi]", "[PI&_v&_v&_v]", "[pk&_v]", "[PK&_v&_v&_v]", "20%1$02d-%2$02d-%3$02d", "(?:20)?([0-9][0-9])-([0-9][0-9])-([0-9][0-9])", "\\1&\\2&\\3" },
				{21, false, false, true, DEVIO_DATA_BOOL, "Turn off power supply", "", "", "[fa]", ""},
				{22, false, false, true, DEVIO_DATA_ULONG, "Automatic turn off time", "[fc]", "[FC&_v]", "[fb&_v]", "[FC&_v]"},
				{23, false, false, true, DEVIO_DATA_USHORT, "Temperature variation detection threshold value", "[tb]", "[TB&_v]", "[ta&_v]", "*"},
				{24, false, false, true, DEVIO_DATA_FLOAT, "Current temperature", "[tc]", "[TC&_v]"},
				{25, false, true, true, DEVIO_DATA_FLOAT, "Current torque value", "[qa]", "[QA&_v]", "", "", 0, &Equipment::RecvCurrentValue}, // CURRENT_VALUES
				{26, false, false, true, DEVIO_DATA_FLOAT, "Torque release point", "[qc]", "[QC&_v]", "[qb&_v]", "[QC&_v]"},
				{27, false, false, true, DEVIO_DATA_FLOAT, "Torque compensation factor", "[qf]", "[QF&_v]", "[qe&_v]", "[QF&_v]"},
				{28, false, false, true, DEVIO_DATA_FLOAT, "Preloading value for angle modes", "[qh]", "[QH&_v]", "[qg&_v]", "[QH&_v]"},
				{29, false, false, true, DEVIO_DATA_BOOL, "Set zeroing", "", "", "[qm]", "[QN&_v]"},
				{30, false, false, true, DEVIO_DATA_USHORT, "Wrench mode", "[wb]", "[WB&_v]", "[wa&_v]", "[WB&_v]", 0, &Equipment::RecvWrenchMode},
				{31, false, false, true, DEVIO_DATA_USHORT, "Wrench current status", "[wd]", "[WD&_v]", "[wc&_v]", "[WD&_v]"},
				{32, true, false, true, DEVIO_DATA_USHORT, "Malfunction state", "[wh&_p]", "[WH&_p&_v]"},
				{33, true, false, true, DEVIO_DATA_USHORT, "Malfunction alert", "[wg&_p]", "[WG&_p&_v]", "[wf&_p&_v]", "[WG&_p&_v]"},
				{34, false, false, true, DEVIO_DATA_USHORT, "Wrench locking state", "[wi]", "[WI&_v]"},
				{35, false, false, true, DEVIO_DATA_USHORT, "Wrench task flag", "[wj]", "[WJ&_v]"},
				{36, true, false, true, DEVIO_BLOC, "Get torquing parameters", "[ha&_p]", "[HA&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v]", ActionData::torquingRecordDesc, &Equipment::RecvTorquingValues},
				{37, false, false, true, DEVIO_DATA_USHORT, "Acknowledge torquing", "", "", "[hb&_v]", "[HB&_x&_v]"},
				{38, false, false, true, DEVIO_BLOC, "Oldest unconfirmed torquing", "[hc]", "[HC&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v]", ActionData::torquingRecordDesc},
				{39, false, false, true, DEVIO_BLOC, "All unconfirmed torquing", "[hd]", "[HD&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v&_v]", ActionData::torquingRecordDesc},
				{40, false, false, true, DEVIO_DATA_BOOL, "Set current time", "", "", "[ca&_h&_m&_s]", "*"},
				{41, false, false, true, DEVIO_DATA_BOOL, "Set current date", "", "", "[cc&_D&_M&_Y]", "*"},
				{42, false, false, true, DEVIO_DATA_BOOL, "Get oldest unconfirmed torquing", "", "", "[hc]", "*"},
				{43, false, false, true, DEVIO_DATA_BOOL, "Get all unconfirmed torquing", "", "", "[hd]", "*"},
				{44, true, true, true, DEVIO_DATA_ULONG, "Start streaming", "*", "", "[ra&_p&_v]", "[RB&_p&_v]"},
				{45, false, false, false, DEVIO_DATA_BOOL, "Stop streaming", "", "[RC]", "[rc]", "[RC]"},

				// 1.6
				{46, false, false, true, DEVIO_DATA_STRING, "Software full version", "[pj]", "[PJ&_v&_v&_v]", "%1$s.%2$s.%3$s"},
				{47, false, false, true, DEVIO_DATA_BOOL, "Reset release number since last calibration", "", "", "[pl]", "*"},
				{48, false, false, true, DEVIO_DATA_BOOL, "No release mode", "[wm]", "[WM&_v]", "[wl&_v]", "[WM&_v]"},
				{49, false, false, true, DEVIO_DATA_BOOL, "No automatic rearmament mode", "[wo]", "[WO&_v]", "[wn&_v]", "[WO&_v]"},
				{50, false, false, true, DEVIO_DATA_BOOL, "Rearm wrench", "", "", "[wp]", "*"},

				// 1.7
				{51, false, false, true, DEVIO_DATA_BOOL, "Disarm wrench", "", "", "[wq]", "*"},
				{52, false, false, true, DEVIO_DATA_USHORT, "Check up", "[up]", "[UP&_v]", ActionData::checkUpRecordDesc},

				// 1.8
				{53, false, false, true, DEVIO_DATA_USHORT, "Wrench reference", "[pm]", "[PM&_v]"},
				{54, false, false, true, DEVIO_BLOC, "Min and max torque release point", "[pn]", "[PN&_v&_v]", ActionData::minMaxRecordDesc},

				// Config 2.0.0 - v1.8.2
				{55, false, false, true, DEVIO_DATA_USHORT, "Store configuration", "", "", "[@a&_v]", "[@A&_v]", true, "0", "custom_%1%.txt"},
				{56, false, false, true, DEVIO_DATA_STRING, "Configuration", "[@b&_p]", "[@B&_p]", true},
				{57, false, false, true, DEVIO_DATA_USHORT, "Default configuration", "[@d]", "[@D&_v]", "[@c&_v]", "[@D&_v]"},
				{58, false, false, true, DEVIO_DATA_STRING, "Set certificate", "", "", "[@e&_v&_v]", "[@E]", true, "1", "%1%.pem"},
				{59, false, false, true, DEVIO_DATA_BOOL, "Clear certificate", "", "", "[@f]", "[@F&_v]"},
				{60, false, false, true, DEVIO_DATA_USHORT, "Certificate status", "[@g]", "[@G&_v]"},
				{61, false, false, true, DEVIO_DATA_USHORT, "Waiting file data", "", "[@W&_v]", "", "[@W&_v]"},

				// 1.7 {passé inaperçu},
				{62, false, false, true, DEVIO_DATA_FLOAT, "Wrench head length", "[qp]", "[QP&_v]", "[qo&_v]", "[QP&_v]"},

				// 1.9
				{63, false, false, true, DEVIO_DATA_BOOL, "Short click status", "[vb]", "[VB&_v]", "[va&_v]", "[VB&_v]"},
				{64, false, false, true, DEVIO_DATA_BOOL, "Long click status", "[ve]", "[VE&_v]", "[vd&_v]", "[VE&_v]"},
				{65, false, false, true, DEVIO_DATA_BOOL, "Short click", "", "[VC]"},
				{66, false, false, true, DEVIO_DATA_BOOL, "Long click", "", "[VF]"},

				// 2.0.0
				{67, false, false, true, DEVIO_DATA_STRING, "Last verification date", "[pp]", "[PP&_v&_v&_v]", "[po&_v]", "[PP&_v&_v&_v]", "20%1$02d-%2$02d-%3$02d", "(?:20)?([0-9][0-9])-([0-9][0-9])-([0-9][0-9])", "\\1&\\2&\\3" },
				{68, false, false, true, DEVIO_DATA_BOOL, "Reset tightening count since last verif", "", "", "[pq]", "*"},
				{69, false, false, true, DEVIO_DATA_ULONG, "Tightening count since last verif", "[pr]", "[PR&_v]"},
				{70, false, false, true, DEVIO_DATA_ULONG, "Tightening count limit between verif", "[pt]", "[PT&_v]", "[ps&_v]", "[PT&_v]"},
				{71, false, false, true, DEVIO_DATA_ULONG, "Day count between verif", "[pv]", "[PV&_v]", "[pu&_v]", "[PV&_v]"},
				{72, false, false, true, DEVIO_DATA_FLOAT, "Tolerance", "[px]", "[PX&_v]", "[pw&_v]", "[PX&_v]"},
				{73, false, false, true, DEVIO_DATA_BOOL, "Inverse bargraph display", "", "", "[ia]", "*"},

				// 2.1.0
				{74, false, false, true, DEVIO_DATA_USHORT, "Long click duration", "[vj]", "[VJ&_v]", "[vi&_v]", "[VJ&_v]"},

				// 2.3.0
				{75, false, false, true, DEVIO_DATA_ULONG, "Reset Tightening time", "[pz]", "[PZ&_v]", "[py&_v]", "[PZ&_v]"},

				// 2.3.0 Config
				{76, false, false, true, DEVIO_DATA_USHORT, "Wifi retry number", "[@k]", "[@K&_v]", "[@j&_v]", "[@K&_v]"},

				// 3.1.0
				{77, false, false, true, DEVIO_DATA_BOOL, "Test vibrator", "", "", "[ja]", "[JA&_v]"},
				{78, false, false, true, DEVIO_DATA_BOOL, "Test buzzer", "", "", "[ka]", "[KA&_v]"},

				// 3.2.0
				{79, false, true, true, DEVIO_BLOC, "Sensor static value and state", "[ua]", "[UA&_v&_v]", ActionData::sensorStaticValueRecordDesc },
				{80, false, false, true, DEVIO_DATA_USHORT, "Wrench head state", "[lf]", "[LF&_v]"},
				{81, false, false, true, DEVIO_DATA_USHORT, "Corrupted data", "", "[LG&_v]"},
				{82, false, false, true, DEVIO_DATA_FLOAT, "Wrench head length", "[lc]", "[LC&_v]", true, "[LF&0]" },
				{83, false, false, true, DEVIO_DATA_STRING, "Wrench head SAM product number", "[lb]", "[LB&_v]", true, "[LF&0]" },
				{84, false, false, true, DEVIO_DATA_STRING, "Wrench head serial number", "[la]", "[LA&_v]", true, "[LF&0]"},

				// 3.3.0
				{85, false, false, true, DEVIO_DATA_FLOAT, "Current max torque value", "[qq]", "[QQ&_v]"},

				// 3.4.1
				{86, false, false, true, DEVIO_DATA_FLOAT, "Current RSSI level", "[zs]", "[ZS&_v]"},

				{87, true, false, true, DEVIO_DATA_USHORT, "Request torquing parameters", "", "", "[ha&_v]", "*" },

				// nouveau streaming
				{88, false, true, true, DEVIO_BLOC, "Streaming data", "", "[RE&_v&_v&_v]", ActionData::streamingRecordDesc },
				{89, false, true, true, DEVIO_DATA_USHORT, "Streaming max mode", "", "", "[rd&_v]", "[RE&_v]" },

				// Ancien streaming
				{90, true, true, true, DEVIO_DATA_ULONG, "Start streaming", "*", "", "[gf&_p&_v][qi&_p&_v]", "*", &Equipment::SendStartStreaming, &Equipment::RecvStartStreaming},
				{91, false, false, false, DEVIO_DATA_USHORT, "Stop streaming", "", "[QK]", "[ql][gh]", "*", true, "[GH]", 0, &Equipment::RecvStopStreaming},
};

const ActionData::BitMaskCommandList ActionData::bitMaskCommandList = {
	{52},
};

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment )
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

ActionData::ActionData(Equipment & equipment)
	: Action( equipment )
	, m_started( false )
	, m_occurences( 0 )
{
}

USHORT ActionData::parseAddress(bool read, DEVIO_SRV_OBJECT& object, std::string& command, std::string const& writePattern, std::string const& writeFormat, std::string const& param) const
{
	bool one = false;
	size_t pos = std::string::npos;
	while ((pos = command.find("_p", pos + 1)) != std::string::npos && !param.empty())
	{
		command.replace(pos, 2, param);
		one = true;
	}
	if ((one && param.empty()) || (!one && !param.empty()))
		return DEVIO_BAD_CONFIG;

	if (!read)
	{
		pos = std::string::npos;
		while ((pos = command.find("_v", pos + 1)) != std::string::npos)
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
			std::string textValue;
			USHORT status = devioValue >> textValue;

			if (!writePattern.empty() && !writeFormat.empty())
			{
				boost::regex re(writePattern);
				boost::cmatch mr;
				if (boost::regex_match(textValue.c_str(), mr, re))
					textValue = mr.format(writeFormat);
			}

			command.replace(pos, 2, textValue);
		}
		struct tm* lt = 0;
		time_t now;
		if ((pos = command.find("_h")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_hour;
			command.replace(pos, 2, oss.str());
		}
		if ((pos = command.find("_m")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_min;
			command.replace(pos, 2, oss.str());
		}
		if ((pos = command.find("_s")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_sec;
			command.replace(pos, 2, oss.str());
		}
		if ((pos = command.find("_D")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_mday;
			command.replace(pos, 2, oss.str());
		}
		if ((pos = command.find("_M")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_mon + 1;
			command.replace(pos, 2, oss.str());
		}
		if ((pos = command.find("_Y")) != std::string::npos)
		{
			if (lt == 0) { now = time(0); lt = localtime(&now); }
			std::ostringstream oss;
			oss << lt->tm_year - 100;
			command.replace(pos, 2, oss.str());
		}
	}

	return DEVIO_OK;
}

USHORT ActionData::parseAddress(bool read, DEVIO_SRV_OBJECT & object, std::string & command, size_t& descNo) const
{
	boost::regex ra("#([0-9]+)(?:/([0-9]+))?");
	boost::cmatch mr;
	if ( !boost::regex_match( (PSZ)object.aucAddress, mr, ra ) )
		return DEVIO_NO_OK;

	descNo = atoi( mr.str(1).c_str() );
	if (descNo <= 0 || descNo >= commandList.size() || commandList[descNo].description.empty())
		return DEVIO_NO_OK;

	USHORT error = DEVIO_OK;
	if (commandList[descNo].fctSend != 0 && (m_equipment.*commandList[descNo].fctSend)(this, read, object, commandList[descNo], mr.str(2), command, error))
		return error;

	command = read ? commandList[descNo].readCommand : commandList[descNo].writeCommand;
	if (command.empty())
		return DEVIO_NO_OK;

	return parseAddress(read, object, command, commandList[descNo].writePattern, commandList[descNo].writeFormat, mr.str(2));
}

USHORT ActionData::parseAddress(bool read, const std::string& address, std::string & command, size_t& descNo) const
{
	boost::regex ra("#([0-9]+)(?:/([0-9]+))?");
	boost::cmatch mr;
	if ( !boost::regex_match( address.c_str(), mr, ra ) )
		return DEVIO_NO_OK;

	descNo = atoi( mr.str(1).c_str() );
	if (descNo <= 0 || descNo >= commandList.size() || commandList[descNo].description.empty())
		return DEVIO_NO_OK;

	command = read ? commandList[descNo].readCommand : commandList[descNo].writeCommand;
	if (command.empty())
		return DEVIO_NO_OK;

	size_t pos;
	if ((pos = command.find("_p")) != std::string::npos && !mr.str(2).empty())
	{
		command.replace(pos, 2, mr.str(2));
	}
	else if ((pos != std::string::npos && mr.str(2).empty()) || (pos == std::string::npos && !mr.str(2).empty()))
		return DEVIO_BAD_CONFIG;

	if (!read && (pos = command.find("_v")) != std::string::npos)
	{
		return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}

USHORT ActionData::parseResponse(const std::string& respTemplate, const std::string& altRespTemplate, const std::string& response, std::string& parameter, TextValues& textValues)
{
	USHORT ret = parseResponse(respTemplate, response, parameter, textValues);
	if (ret == DEVIO_NO_OK && !altRespTemplate.empty())
	{
		ret = parseResponse(altRespTemplate, response, parameter, textValues);
		if (ret == DEVIO_OK)
			ret = DEVIO_NOT_AVAILABLE;
	}

	return ret;
}

USHORT ActionData::parseResponse(const std::string& respTemplate, const std::string& response, std::string& parameter, TextValues& textValues)
{
	std::string::const_iterator is = response.begin();
	bool underscore = false;
	bool optional = false;
	for (std::string::const_iterator ist = respTemplate.begin(); ist != respTemplate.end(); ++ist)
	{
		if (ist == respTemplate.begin() && *ist == '*')
			return DEVIO_NO_DATA;

		if (is == response.end())
			return DEVIO_NO_OK;
		else if (underscore)
		{
			if (*ist == 'x')
			{
				for (;is != response.end() && *is != '&' && *is != ']'; ++is)
					/*rien*/;
			}
			else if (*ist == 'p')
			{
				for (;is != response.end() && *is != '&' && *is != ']'; ++is)
					parameter += *is;
			}
			else if (*ist == 'v')
			{
				std::string textValue;
				for (;is != response.end() && *is != '&' && *is != ']'; ++is)
					textValue += *is;

				textValues.push_back(textValue);
			}
			else
				return DEVIO_NO_OK;

			underscore = false;
		}
		else if (*ist != '_' && *ist != '?' && *is == *ist)
			++is;
		else if (*ist == '?')
			optional = true;
		else if (*ist == '_')
			underscore = true;
		else if (optional)
		{
			while (ist != respTemplate.end() && *ist != *is)
				++ist;
			optional = false;
			++is;
		}
		else
			return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}

USHORT ActionData::parseResponse(bool read, size_t descNo, const std::string& response, std::string& parameter, TextValues& textValues)
{
	if (descNo == 0 || descNo >= commandList.size() || commandList[descNo].description.empty())
		return DEVIO_BAD_CONFIG;

	std::string respTemplate = read ? commandList[descNo].readResponse : commandList[descNo].writeResponse;
	if (respTemplate.empty())
		return DEVIO_NO_OK;

	return parseResponse(respTemplate, read ? commandList[descNo].altReadResponse : "", response, parameter, textValues);
}

USHORT ActionData::parseResponse(bool read, size_t descNo, const std::string& response, std::string& parameter, std::string& formattedString, TextValues& textValues)
{
	USHORT error = parseResponse(read, descNo, response, parameter, textValues);
	if (error != DEVIO_OK)
		return error;

	std::string formatResponse = commandList[descNo].formatResponse;
	if (formatResponse.empty())
	{
		std::ostringstream oss;
		int i = 0;
		for (TextValues::iterator ti = textValues.begin(); ti != textValues.end(); ++ti)
			oss << "%" << ++i << "s";
		formatResponse = oss.str();
	}

	if (!formatResponse.empty())
	{
		boost::format fmt(formatResponse);
		fmt.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );
		for (TextValues::iterator ti = textValues.begin(); ti != textValues.end(); ++ti)
			fmt % *ti;
		formattedString = fmt.str();
	}

	return DEVIO_OK;
}

USHORT ActionData::parseResponse(bool read, DEVIO_SRV_OBJECT& object, const std::string& response)
{
	boost::regex ra("#([0-9]+)(?:/([0-9]+))?");
	boost::cmatch mr;
	if ( !boost::regex_match( (PSZ)object.aucAddress, mr, ra ) )
		return DEVIO_BAD_CONFIG;

	size_t descNo = atoi( mr.str(1).c_str() );

	std::string formattedString, parameter;
	USHORT error = parseResponse(read, descNo, response, parameter, formattedString, m_textValues);
	if (error != DEVIO_OK)
		return error;

	if (parameter.size() != 0 && (mr.size() != 3 || mr.str(2) != parameter))
		return DEVIO_NO_OK;

	if (commandList[descNo].fctRecv != 0 && (m_equipment.*commandList[descNo].fctRecv)(this, read, object, commandList[descNo], parameter, formattedString, m_textValues, error))
		return error;

	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	USHORT status = devioValue << formattedString;
	object.sTime = DevIOTime::now();
	if (status != DEVIO_OK)
		return status;

	return DEVIO_OK;
}

USHORT ActionData::parseResponse(bool read, DEVIO_SRV_OBJECT& object, const std::string& response, size_t descNo, std::string const& param)
{
	std::string formattedString, parameter;
	USHORT error = parseResponse(read, descNo, response, parameter, formattedString, m_textValues);
	if (error != DEVIO_OK)
		return error;

	if (parameter.size() != 0 && (param.empty() || param != parameter))
		return DEVIO_NO_OK;

	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
	USHORT status = devioValue << formattedString;
	object.sTime = DevIOTime::now();
	if (status != DEVIO_OK)
		return status;

	return DEVIO_OK;
}

USHORT ActionData::searchResponse(Equipment& equipment, const std::string & response, size_t& descNo, std::string& parameter, std::string& formattedString, TextValues& textValues)
{
	for (size_t d = 1; d < commandList.size(); ++d)
	{
		const CommandDesc& cmd = commandList[d];
		USHORT error = parseResponse(true, d, response, parameter, formattedString, textValues);
		if (error == DEVIO_OK)
		{
			if (commandList[d].fctRecv != 0)
			{
				DEVIO_SRV_OBJECT object{ 0 };
				USHORT error;
				(equipment.*commandList[d].fctRecv)(nullptr, true, object, commandList[d], parameter, formattedString, textValues, error);
			}
			descNo = d;
			return DEVIO_OK;
		}
	}

	return DEVIO_NO_OK;
}

Action::Result ActionData::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	m_failureReason = DEVIO_TIMEOUT_RESPONSE;
	return Failed;
}

} }
