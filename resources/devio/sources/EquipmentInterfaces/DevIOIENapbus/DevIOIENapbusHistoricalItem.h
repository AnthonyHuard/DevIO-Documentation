//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIENapbusHistoricalItem_h
#define DevIOIENapbusHistoricalItem_h

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusSendReceive.h"

#include <vector>
#include <memory>

class DevIOIENapbusEquipment;
class DevIOIENapbusRecordStruct;
class DevIOIENapbusHistoricalItems;

//-----------------------------------------------------------------------------
/// @brief Représente un item d'un historique
class DevIOIENapbusHistoricalItem
{
	public:
		enum AddressMode { NoAddressMode, RowMode, ColumnMode };

		DevIOIENapbusHistoricalItem();

		USHORT init(
			AddressMode addressMode,
			BYTE nameColumnIndex,
			DevIOIENapbusRecordStruct & recordStruct,
			PCSTR historicalRequestParameters,
			const DEVIO_SRV_OBJECT & devioHistoricalItem
			);

		VOID processRecord(
			DevIOIENapbusEquipment & equipment,
			DevIOIENapbusRecordStruct & recordStruct,
			BYTE * pduFirst,
			BYTE * pduLast,
			const DevIOIENapbusHistoricalItems & historicalItems
			);

	private:
		BOOL tokenizeAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);

		AddressMode m_addressMode;
		BYTE m_nameColumnIndex;
		BYTE m_valueColumnIndex;
		std::string m_address;

		typedef std::unique_ptr<BYTE> PBuffer;
		PBuffer m_devioHistoRecordBuffer;
		_PDEVIO_HISTO_RECORD m_devioHistoRecord;
};

//-----------------------------------------------------------------------------
/// @brief Représente les items d'un historique
class DevIOIENapbusHistoricalItems
{
	public:
		DevIOIENapbusHistoricalItems(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
			);

		USHORT init(DevIOIENapbusRecordStruct & recordStruct);
		VOID start(BOOL lastTimeOk, _DEVIO_TIME lastTime);
		VOID stop(USHORT usState);

		LONG processRecords(
			DevIOIENapbusEquipment & equipment,
			DevIOIENapbusRecordStruct & recordStruct,
			BYTE * pduFirst,
			BYTE * pduLast,
			BOOL & latestTimeOk,
			_DEVIO_TIME & latestTime
			);

		VOID processRecord(
			DevIOIENapbusEquipment & equipment,
			DevIOIENapbusRecordStruct & recordStruct,
			BYTE * pduFirst,
			BYTE * pduLast,
			BOOL & latestTimeOk,
			_DEVIO_TIME & latestTime
			);

	private:
		USHORT getRecordTime(
			DevIOIENapbusRecordStruct & recordStruct,
			BYTE * pduFirst,
			BYTE * pduLast,
			_DEVIO_TIME & sTime
			) const;

		typedef std::vector<DevIOIENapbusHistoricalItem> Items;
		Items m_items;

		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
		HANDLE m_historicalHandle;

		BOOL		m_lastTimeOk;
		_DEVIO_TIME m_lastTime;

		BYTE				m_timeColumnIndex;
		BOOL				m_timeColumnIndexOk;
		mutable _DEVIO_TIME	m_time;
		mutable USHORT		m_timeState;
		mutable BOOL		m_timeOk;

	friend class DevIOIENapbusHistoricalItem;
};

#endif // DevIOIENapbusHistoricalItem_h
