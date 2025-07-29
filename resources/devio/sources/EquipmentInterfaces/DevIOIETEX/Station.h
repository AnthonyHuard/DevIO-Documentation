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

#ifndef _texie_Station_h_
#define _texie_Station_h_


#include <windows.h>
#include <string>

namespace DevIO { namespace TexIE {

class ModbusSender;

struct Station {

	std::string model;
	std::string serialNumber;
	USHORT powerMode;
	std::string identifiant;
	std::string firmware;
	ULONG time;
	ULONG settime;
	union {
		struct {
			unsigned short distantCall: 1;
			unsigned short alarmCall: 1;
			unsigned short startOperatorCall: 1;
			unsigned short endOperatorCall: 1;
			unsigned short nackalarmCall: 1;
			unsigned short postalarmCall: 1;
			unsigned short SMSCall: 1;
			unsigned short reservedcallreason: 9;
		};
		USHORT callreason;
	};
	USHORT trouA;
	USHORT trouB;
	USHORT trouC;
	USHORT trouD;
	USHORT trouE;
	USHORT trouF;
	union {
		struct {
			unsigned short powerOff: 1;
			unsigned short hardwareFailure: 1;
			unsigned short upstreamPressureFailure: 1;
			unsigned short downstreamPressureFailure: 1;
			unsigned short errorNominalDriver: 1;
			unsigned short errorRedondancyDriver: 1;
			unsigned short reserveddefaults: 10;
		};
		USHORT defaults;
	};
	union {
		struct {
			unsigned short inhibPowerOff: 1;
			unsigned short inhibHardwareFailure: 1;
			unsigned short inhibUpstreamPressureFailure: 1;
			unsigned short inhibDownstreamPressureFailure: 1;
			unsigned short inhibErrorNominalDriver: 1;
			unsigned short inhibErrorRedondancyDriver: 1;
			unsigned short reservedinhibDefaults: 10;
		};
		USHORT inhibDefaults;
	};
	union {
		struct {
			unsigned short alarmMaxUpstreamPressure: 1;
			unsigned short alarmMinUpstreamPressure: 1;
			unsigned short alarmMaxDownstreamPressure: 1;
			unsigned short alarmMinDownstreamPressure: 1;
			unsigned short alarmDigitalInput1: 1;
			unsigned short alarmDigitalInput2: 1;
			unsigned short alarmDigitalInput3: 1;
			unsigned short alarmDigitalInput4: 1;
			unsigned short alarmDigitalInput5: 1;
			unsigned short alarmDigitalInput6: 1;
			unsigned short alarmDigitalInput7: 1;
			unsigned short alarmDigitalInput8: 1;
			unsigned short alarmDelayOperator: 1;
			unsigned short reservedAlarms: 3;
		};
		USHORT alarms;
	};
	union {
		struct {
			unsigned short ackAlarmMaxUpstreamPressure: 1;
			unsigned short ackAlarmMinUpstreamPressure: 1;
			unsigned short ackAlarmMaxDownstreamPressure: 1;
			unsigned short ackAlarmMinDownstreamPressure: 1;
			unsigned short ackAlarmDigitalInput1: 1;
			unsigned short ackAlarmDigitalInput2: 1;
			unsigned short ackAlarmDigitalInput3: 1;
			unsigned short ackAlarmDigitalInput4: 1;
			unsigned short ackAlarmDigitalInput5: 1;
			unsigned short ackAlarmDigitalInput6: 1;
			unsigned short ackAlarmDigitalInput7: 1;
			unsigned short ackAlarmDigitalInput8: 1;
			unsigned short ackAlarmDelayOperator: 1;
			unsigned short reservedAckAlarms: 3;
		};
		USHORT ackAlarms;
	};
	union {
		struct {
			unsigned short inhibAlarmMaxUpstreamPressure: 1;
			unsigned short inhibAlarmMinUpstreamPressure: 1;
			unsigned short inhibAlarmMaxDownstreamPressure: 1;
			unsigned short inhibAlarmMinDownstreamPressure: 1;
			unsigned short inhibAlarmDigitalInput1: 1;
			unsigned short inhibAlarmDigitalInput2: 1;
			unsigned short inhibAlarmDigitalInput3: 1;
			unsigned short inhibAlarmDigitalInput4: 1;
			unsigned short inhibAlarmDigitalInput5: 1;
			unsigned short inhibAlarmDigitalInput6: 1;
			unsigned short inhibAlarmDigitalInput7: 1;
			unsigned short inhibAlarmDigitalInput8: 1;
			unsigned short inhibAlarmDelayOperator: 1;
			unsigned short reservedInhibAlarms: 3;
		};
		USHORT inhibAlarms;
	};
	USHORT	nbAlarmsAttempts;
	USHORT  delayAlarmsRetry;
	USHORT  delayOperator;
	std::string IdOperator;
	std::string pwdOperator;
	USHORT	autonomy;


	friend ModbusSender &operator>>( ModbusSender &ms, Station &st );
};

struct Communication {

	std::string NominalAddress;
	USHORT Nominalport;
	USHORT NominalNbRetry;
	USHORT NominalDelay;
	std::string SecureAddress;
	USHORT SecurePort;
	USHORT SecureNbRetry;
	USHORT SecureDelay;
	std::string PinCode;
	std::string apn_2G3G;
	std::string user_2G3G;
	std::string pwd_2G3G;
	std::string SMS;
	std::string oneCall;
	USHORT unlock3G;
	USHORT mtuSize;

	friend ModbusSender &operator>>( ModbusSender &ms, Communication &ct );
};

struct PressureParam {

	USHORT aquisitionPeriod;
	USHORT recordPeriod;
	USHORT statisticPeriod;
	USHORT sizeRecordsBeforAl;
	USHORT sizeRecordsAfterAl;
	
	friend ModbusSender &operator>>( ModbusSender &ms, PressureParam &ppt );
};

struct Pressure {

	std::string name;
	USHORT sensorType;
	USHORT way;
	USHORT tempoAlarmMax;
	USHORT valueAlarmMax;
	USHORT tempoAlarmMin;
	USHORT valueAlarmMin;
	USHORT nbRecords;
	USHORT nbStatistics;
	USHORT coefHysteresys;
	USHORT trou9;
	USHORT trouA;
	USHORT trouB;
	USHORT trouC;
	USHORT trouD;
	USHORT trouE;
	USHORT trouF;
	ULONG  time;
	USHORT value;
	ULONG  timeStatic;
	USHORT valueMin;
	USHORT valueMax;
	USHORT valueMean;
	
	friend ModbusSender &operator>>( ModbusSender &ms, Pressure &pt );
};

struct Inputs{

	USHORT aquisitionPeriod;
	USHORT trou1;
	USHORT trou2;
	USHORT trou3;
	USHORT trou4;
	USHORT trou5;
	USHORT trou6;
	USHORT trou7;
	USHORT trou8;
	USHORT trou9;
	USHORT trouA;
	USHORT trouB;
	USHORT trouC;
	USHORT trouD;
	USHORT trouE;
	USHORT trouF;
	ULONG  time;
	union {
		struct {
			unsigned short input1: 1;
			unsigned short input2: 1;
			unsigned short input3: 1;
			unsigned short input4: 1;
			unsigned short input5: 1;
			unsigned short input6: 1;
			unsigned short input7: 1;
			unsigned short input8: 1;
			unsigned short reserved: 8;
		};
		USHORT inputs;
	};
	friend ModbusSender &operator>>( ModbusSender &ms, Inputs &it );
};

struct InputParam{

	std::string name;
	union {
		struct {
			unsigned short active: 1;
			unsigned short poralize: 1;
			unsigned short stateAlarmActive: 1;
			unsigned short reserved: 13;
		};
		USHORT infos;
	};
	USHORT alarmTempo;
	std::string alarmName;

	friend ModbusSender &operator>>( ModbusSender &ms, InputParam &ipt );
};

struct Counting{

	std::string name;
	union {
		struct {
			unsigned short active: 1;
			unsigned short reserved: 15;
		};
		USHORT infos;
	};
	USHORT aquisitionPeriod;
	USHORT nbDownDeglitch;
	USHORT nbUpDeglitch;
	USHORT impulsionDM3;
	USHORT volumeAquisitionPeriod;
	USHORT nbRecords;
	USHORT trou1;
	ULONG  counter;
	ULONG  time;
	ULONG volume;	

	friend ModbusSender &operator>>( ModbusSender &ms, Counting &cpt );
};

} }

#endif
