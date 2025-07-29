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

#ifndef DevIOIENapbusRecordStruct_h
#define DevIOIENapbusRecordStruct_h

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusSendReceive.h"

#include <boost/shared_ptr.hpp>
#include <string>
#include <deque>
#include <ostream>

class DevIOIENapbusEquipment;
class DevIOIENapbusPduValue;

//-----------------------------------------------------------------------------
/// @brief Représente un champ dans la structure d'un enregistrement de fichier structuré
class DevIOIENapbusRecordField
{
	public:
	
		enum DataBitType { TypeNotBit, TypeBBT, TypeBWD };

		USHORT setFieldStruct(
			DevIOIENapbusEquipment & equipment,
			BYTE * & pduFirst,
			BYTE * pduLast,
			LONG dataOffset,
			DataBitType	lastDataBitType,
			USHORT bitIndex
			);

		LONG nextDataOffset() const;
		DataBitType	lastDataBitType() const;
		USHORT nextDataBitIndex() const;

		bool operator==(const std::string & name) const;

		USHORT decodePduField(
			BYTE * pduFirst,
			BYTE * pduLast,
			DevIOIENapbusPduValue & value
			);

		BOOL pduFieldEqualText(
			BYTE * pduFirst,
			BYTE * pduLast,
			const std::string & text
			);

		BYTE storageType() const;
		BYTE logicalType() const;
		const std::string & napbusDataName() const;
		const std::string & logicalDataName() const;

		friend std::ostream & operator<<(std::ostream & os, const DevIOIENapbusRecordField & recordField);

		static const USHORT napbusPduHeaderSize;

	private:
		BYTE		m_napbusDataStorageType;
		BYTE		m_napbusDataLogicalType;
		BYTE		m_napbusDataSize;
		std::string m_napbusDataName;
		LONG		m_napbusDataOffset;
		USHORT		m_napbusDataBitIndex;

		std::string m_logicalDataName;

		typedef boost::shared_ptr<BYTE> PBuffer;
		PBuffer m_devioValueBuffer;
};

//-----------------------------------------------------------------------------
/// @brief Représente la structure d'un enregistrement de fichier structuré
class DevIOIENapbusRecordStruct
{
	private:
		typedef std::deque<DevIOIENapbusRecordField> Fields;

	public:
		typedef Fields::const_iterator const_iterator;

		DevIOIENapbusRecordStruct();

		VOID setOffsetUnitInByte();
		
		USHORT setRecordStruct(
			DevIOIENapbusEquipment & equipment,
			BYTE * pduFirst,
			BYTE * pduLast
			);

		USHORT nextFieldOffset() const;
		BYTE fieldCount() const;
		LONG size() const;

		BOOL findColumnByName(const std::string & name, BYTE & index);

		USHORT decodePduField(
			BYTE * pduFirst,
			BYTE * pduLast,
			BYTE index,
			DevIOIENapbusPduValue & value
			);

		BOOL pduFieldEqualText(
			BYTE * pduFirst,
			BYTE * pduLast,
			BYTE index,
			const std::string & text
			);

		const_iterator begin() const;
		const_iterator end() const;

		friend std::ostream & operator<<(std::ostream & os, const DevIOIENapbusRecordStruct & recordStruct);

	private:
		Fields m_fields;

		enum OffsetUnit { OffsetInByte, OffsetInField };
		OffsetUnit	m_offsetUnit;
		USHORT		m_nextFieldOffset;

		DevIOIENapbusRecordField::DataBitType m_lastDataBitType;
		USHORT		m_nextBitIndex;

		LONG		m_size; ///< Taille d'un enregistrement
};

#endif // DevIOIENapbusRecordStruct_h
