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

#include "ControlTable.h"
#include "ModbusSender.h"

namespace DevIO { namespace LacbusIE {

ModbusSender &operator>>( ModbusSender &ms, ControlTable &ct )
{
	ms	>> ct.localStationNr
		>> ct.currentStateAddress
		>> ct.currentStateLength
		>> ct.summaryDataAddress
		>> ct.summaryDataLength
		>> ct.historicalDataAddress
		>> ct.historicalDataLength
		>> ct.serviceInfo
		>> ct.configDataAddress
		>> ct.configDataLength
		>> ct.TLnumber
		>> ct.TCnumber
		>> ct.TRnumber
		>> ct.id1
		>> ct.id2
		>> ct.configLengthSofbus;

	return ms;
}

unsigned __int64 ControlTable::serialNumber() const
{
	union {
		unsigned __int64 sn;
		unsigned char d[8];
	} u;
	u.sn = 0;
	u.d[0] = localStationSN_4;
	u.d[1] = localStationSN_3;
	u.d[2] = localStationSN_2;
	u.d[3] = localStationSN_1;
	u.d[4] = localStationSN_0;

	return u.sn;
}


} }
