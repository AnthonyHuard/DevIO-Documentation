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

namespace DevIO { namespace SevbusIE {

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

} }
