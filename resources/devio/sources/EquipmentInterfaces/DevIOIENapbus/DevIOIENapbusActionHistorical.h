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

#ifndef DevIOIENapbusActionHistorical_h
#define DevIOIENapbusActionHistorical_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"
#include "DevIOIENapbusHistoricalItem.h"
#include "DevIOIENapbusRecordStruct.h"

#include <memory>

class DevIOIENapbusActionGetData;

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture d'historique
class DevIOIENapbusActionHistorical : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionHistorical(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
			BOOL getOnlyRecordStruct = FALSE
			);
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	protected:
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
		DevIOIENapbusRecordStruct m_recordStruct;

	private:
		enum PreliminaryData { PrelRecordMax, PrelRecordNumber, PrelNextRecordPointer, PrelMax };

		enum SubAction
		{
			SubActionFirstFieldAtOffset0,
			SubActionFirstFieldAtOffset1,
			SubActionRecordStruct,
			SubActionPreliminaryData,
			SubActionRecordNumberSinceDate,
			SubActionRecords,
			SubActionAcknowledge
		};

		VOID readFirstFieldAtOffset(DevIOIENapbusEquipment & equipment, BYTE offset);
		VOID processFirstFieldAtOffset0(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processFirstFieldAtOffset1(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		USHORT determineFirstFieldOffsetUnit(
			BYTE * pduFirst,
			BYTE * pduLast
			);

		VOID readRecordStruct(DevIOIENapbusEquipment & equipment);
		VOID processRecordStruct(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readPreliminaryData(DevIOIENapbusEquipment & equipment);
		VOID processPreliminaryData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID determineRecordToReadNumber(DevIOIENapbusEquipment & equipment);

		BOOL readRecordNumberSinceDate(DevIOIENapbusEquipment & equipment);
		VOID processRecordNumberSinceDate(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readFirstRecords(DevIOIENapbusEquipment & equipment);
		VOID readRecords(DevIOIENapbusEquipment & equipment);
		VOID processRecords(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID acknowledge(DevIOIENapbusEquipment & equipment, LONG firstRecordToAcknowledge, LONG lastRecordToAcknowledge);
		VOID processAcknowledge(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID lastRecord(DevIOIENapbusEquipment & equipment, USHORT usState);

		VOID setReqReadRecord(
			DevIOIENapbusEquipment & equipment,
			DevIOIENapbusSendReceive & sSend,
			LONG firstRecord,
			LONG recordToReadNumber,
			USHORT firstRecordOffset
			);

		USHORT skipAnsRecordHeader(
			const DevIOIENapbusEquipment & equipment,
			BYTE * & pduFirst,
			BYTE * pduLast
			) const;

		VOID dumpRecordStruct(DevIOIENapbusEquipment & equipment);
		
		BOOL setPreliminaryData(
			PreliminaryData preliminaryData,
			int columnNumber,
			int columnType,
			DevIOIENapbusEquipment & equipment
			);

		BYTE fileNumber() const;

		VOID setState(USHORT usState);

		BOOL m_active;

		SubAction m_subAction;

		BOOL m_getOnlyRecordStruct;
		BOOL m_dumpingRecordStruct;
		std::string m_firstFieldDump0;

		DevIOIENapbusHistoricalItems m_historicalItems;

		BOOL m_readAllRecord;
		LONG m_recordToReadNumber;

		typedef std::auto_ptr<DevIOIENapbusActionGetData> PGetDataAction;
		PGetDataAction m_getDataAction;

		LONG m_recordMax;
		LONG m_recordNumber;
		LONG m_nextRecordPointer;

		BOOL		m_lastRecordTimeOk;
		_DEVIO_TIME m_lastRecordTime;
		BOOL		m_lastAcknowledgedRecordTimeOk;
		_DEVIO_TIME m_lastAcknowledgedRecordTime;

		LONG m_nextRecordToRead;

		BOOL m_acknowledgeAlarms;

		static PCSTR m_dumpFileNamePrefix;
		static PCSTR m_dumpFileNameExtension;

		enum
		{
			m_modbusFctReadStructuredFileStd		= 0x47,
			m_modbusFctReadStructuredFileExt		= 0x05,
			m_modbusFctRecordNumberSinceDate		= 0x03,
			m_modbusFctUpdateAlarmsStatus			= 0x10,
			m_napbusReqRecordNumberSinceDateSize	= 7,
			m_napbusAnsRecordNumberSinceDateSize	= 3,
			m_readStructure							= -1
		};
};

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture de structure d'historique (sans requête DevIO)
class DevIOIENapbusActionGetRecordStruct : public DevIOIENapbusActionHistorical
{
	public:
		DevIOIENapbusActionGetRecordStruct(BYTE fileNumber);

		USHORT getState() const;
		const DevIOIENapbusRecordStruct & recordStruct() const;
};

#endif // DevIOIENapbusActionHistorical_h
