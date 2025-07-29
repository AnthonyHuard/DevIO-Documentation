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

#ifndef _lacbusie_ControlTable_h_
#define _lacbusie_ControlTable_h_

#include <windows.h>

namespace DevIO { namespace LacbusIE {

class ModbusSender;

struct ControlTable {
	USHORT localStationNr;
	USHORT currentStateAddress;
	USHORT currentStateLength;
	USHORT summaryDataAddress;
	USHORT summaryDataLength;
	USHORT historicalDataAddress;
	USHORT historicalDataLength;
	union {
		struct {
			unsigned short noConfig: 1;
			unsigned short callOnAlarmPending: 1;
			unsigned short historicalDataBufferFull: 1;
			unsigned short moreHistoricalDataPresent: 1;
			unsigned short moreSummaryDataPresent: 1;
			unsigned short unackedAlarmPresent: 1;
			unsigned short reserved1: 1;
			unsigned short moreConfigPresent: 1;
			unsigned short protocolSupported: 1;
			unsigned short reserved2: 7;
		};
		USHORT serviceInfo;
	};
	union {
		struct {
			USHORT configDataAddress;
			USHORT configDataLength;
			BYTE   localStationSN_1; // Inversions lors de la lecture par mots
			BYTE   localStationSN_0;
			BYTE   localStationSN_3;
			BYTE   localStationSN_2;
			BYTE   reserved3;
			BYTE   localStationSN_4;
		};
		struct {
			USHORT TSnumber;
			USHORT TMnumber;
			USHORT TLnumber;
			USHORT TCnumber;
			USHORT TRnumber;
		};
	};
	USHORT id1;
	USHORT id2;
	union {
		USHORT configLengthSofbus;
		struct {
			BYTE versionLacbus;
			BYTE reserved4;
		};
	};

	unsigned __int64 serialNumber() const;

	friend ModbusSender &operator>>( ModbusSender &ms, ControlTable &ct );
};

} }

#endif
