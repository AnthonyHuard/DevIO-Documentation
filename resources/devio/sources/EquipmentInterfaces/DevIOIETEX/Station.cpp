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

#include "Station.h"
#include "ModbusSender.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {

ModbusSender &operator>>( ModbusSender &ms, Station &st )
{	
	st.model.resize( STRING31+1  );
	st.serialNumber.resize( STRING31+1 );
	st.identifiant.resize( STRING31+1 );
	st.firmware.resize( STRING7+1 );
	st.IdOperator.resize( STRING15+1 );
	st.pwdOperator.resize( STRING15+1 );

	ms	>> st.model
		>> st.serialNumber
		>> st.powerMode
		>> st.identifiant
		>> st.firmware
		>> st.time
		>> st.settime
		>> st.callreason
		>> st.trouA
		>> st.trouB
		>> st.trouC
		>> st.trouD
		>> st.trouE
		>> st.trouF
		>> st.defaults
		>> st.inhibDefaults
		>> st.alarms
		>> st.ackAlarms
		>> st.inhibAlarms
		>> st.nbAlarmsAttempts
		>> st.delayAlarmsRetry
		>> st.delayOperator
		>> st.IdOperator
		>> st.pwdOperator
		>> st.autonomy;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, Communication &cmt )
{	
	cmt.NominalAddress.resize( STRING61+1  );
	cmt.SecureAddress.resize( STRING61+1  );
	cmt.PinCode.resize( STRING15+1  );
	cmt.apn_2G3G.resize( STRING31+1  );
	cmt.user_2G3G.resize( STRING15+1  );
	cmt.pwd_2G3G.resize( STRING15+1  );
	cmt.SMS.resize( STRING15+1  );
	cmt.oneCall.resize( STRING15+1  );

	ms	>> cmt.NominalAddress
		>> cmt.Nominalport
		>> cmt.NominalNbRetry
		>> cmt.NominalDelay
		>> cmt.SecureAddress
		>> cmt.SecurePort
		>> cmt.SecureNbRetry
		>> cmt.SecureDelay
		>> cmt.PinCode
		>> cmt.apn_2G3G
		>> cmt.user_2G3G
		>> cmt.pwd_2G3G
		>> cmt.SMS
		>> cmt.oneCall
		>> cmt.unlock3G
		>> cmt.mtuSize;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, PressureParam &ppt )
{	
	
	ms	>> ppt.aquisitionPeriod
		>> ppt.recordPeriod
		>> ppt.statisticPeriod
		>> ppt.sizeRecordsBeforAl
		>> ppt.sizeRecordsAfterAl;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, Pressure &pt )
{	
	pt.name.resize( STRING31+1  );

	ms	>> pt.name
		>> pt.sensorType
		>> pt.way
		>> pt.tempoAlarmMax
		>> pt.valueAlarmMax
		>> pt.tempoAlarmMin
		>> pt.valueAlarmMin
		>> pt.nbRecords
		>> pt.nbStatistics
		>> pt.coefHysteresys
		>> pt.trou9
		>> pt.trouA
		>> pt.trouB
		>> pt.trouC
		>> pt.trouD
		>> pt.trouE
		>> pt.trouF
		>> pt.time
		>> pt.value
		>> pt.timeStatic
		>> pt.valueMin
		>> pt.valueMax
		>> pt.valueMean;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, Inputs &it )
{	
	ms	>> it.aquisitionPeriod
		>> it.trou1
		>> it.trou2
		>> it.trou3
		>> it.trou4
		>> it.trou5
		>> it.trou6
		>> it.trou7
		>> it.trou8
		>> it.trou9
		>> it.trouA
		>> it.trouB
		>> it.trouC
		>> it.trouD
		>> it.trouE
		>> it.trouF
		>> it.time
		>> it.inputs;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, InputParam &ipt )
{	
	ipt.name.resize( STRING31+1  );
	ipt.alarmName.resize( STRING31+1  );

	ms	>> ipt.name
		>> ipt.infos
		>> ipt.alarmTempo
		>> ipt.alarmName;

	return ms;
}

ModbusSender &operator>>( ModbusSender &ms, Counting &cpt )
{	
	cpt.name.resize( STRING31+1  );

	ms	>> cpt.name
		>> cpt.infos
		>> cpt.aquisitionPeriod
		>> cpt.nbDownDeglitch
		>> cpt.nbUpDeglitch
		>> cpt.impulsionDM3
		>> cpt.volumeAquisitionPeriod
		>> cpt.nbRecords
		>> cpt.trou1
		>> cpt.counter
		>> cpt.time
		>> cpt.volume;

	return ms;
}

} }
