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
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "ActionReadData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace SevbusIE {

ActionReadData::SofbusTCDescription sofbusTCDescription[] = {
	{ "NPL", 0, 0xFFFF },
	{ "IS0", 14, 0x0001 },
	{ "IS1", 14, 0x0002 },
	{ "IS2", 14, 0x0004 },
	{ "IS3", 14, 0x0008 },
	{ "IS4", 14, 0x0010 },
	{ "IS5", 14, 0x0020 },
	{ "NBTS", 16, 0xFFFF },
	{ "NBTM", 18, 0xFFFF },
	{ "NBTL", 20, 0xFFFF },
	{ "NBTC", 22, 0xFFFF },
	{ "NBTR", 24, 0xFFFF },
	{ "ID1", 26, 0xFFFF },
	{ "ID2", 28, 0xFFFF },
	{ 0, 0, 0 }
};

ActionReadData::SofbusTCIndex ActionReadData::_sofbusTCIndex( sofbusTCDescription );

ActionReadData::SofbusTCIndex::SofbusTCIndex( const SofbusTCDescription *d )
{
	while ( d->address != 0 )
	{
		(*this)[ d->address ] = std::make_pair( d->pos, d->mask );
		++d;
	}
}

// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	std::ostringstream oss;
	oss << "reading data (" << (void*)const_cast<ActionReadData*>(this)->m_readWriteRequest.data() << ")";
	return oss.str();
}

Action::Result ActionReadData::startDataAction()
{
	if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_I" )
	{
		if ( m_equipment.controlTable().currentStateLength == 0 )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No current state available (UI_I)")
				% m_equipment.id;
			setAllDataState( DEVIO_BAD_CONFIG );
			return Failed;
		}

		for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
		{
			DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
			DataKey lkey;
			lkey.kind = m_equipment.decodeAddress( (PSZ)object.aucAddress, lkey.number );

			m_dataMap.insert( std::make_pair( lkey, (USHORT)i ) );
		}
		setAllDataState( DEVIO_NO_BD_REFRESH );
		m_actionReadUI_I.reset( new ActionReadUI_I( m_equipment, m_readWriteRequest, m_dataMap ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_I ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ).find( "W" ) == 0 )
	{
		m_actionReadModbusData.reset( new ActionReadModbusData( m_equipment, m_readWriteRequest, ModbusSender::READ_REGISTERS ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadModbusData ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ).find( "B" ) == 0 )
	{
		m_actionReadModbusData.reset( new ActionReadModbusData( m_equipment, m_readWriteRequest, ModbusSender::READ_COILS ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadModbusData ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "TC" )
	{
		setTCValues();
		return Completed;
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_C" )
	{
		m_actionWriteData.reset( new ActionWriteData( m_equipment, m_readWriteRequest, true ) );
		return startSubAction( castDevIOSharedPtr( m_actionWriteData ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "PARAMS" )
	{
		m_actionReadWriteParams.reset( new ActionReadWriteParams( m_equipment, m_readWriteRequest, false ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadWriteParams ) );
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad bloc address")
			% m_equipment.id;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() ) return Failed;

	if ( !m_equipment.UI_I_done() && m_equipment.controlTable().currentStateLength == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No current state available (UI_I)")
			% m_equipment.id;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	if (m_equipment.disconnectionWaiting())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Disconnecting")
			% m_equipment.id;
		setAllDataState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if ( m_equipment.UI_I_done() || m_equipment.controlTable().currentStateLength == 0 )
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_readWriteRequest.data() ) );
		return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
	}
	else
	{
		return startDataAction();
	}
}

Action::Result ActionReadData::processEvent(const EventEndSubAction & event)
{
	if ( event.result == Failed )
		m_equipment.wantToStop();

	if ( m_actionWriteData.get() )
	{
		ActionWriteData::Ptr actionWriteData = m_actionWriteData;
		m_actionWriteData.reset();
		return event.result;
	}

	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			setAllDataState( actionGetControlTable->status() );
			return Failed;
		}
		else
		{
			return startDataAction();
		}
	}

	if ( m_actionReadWriteParams.get() )
	{
		ActionReadWriteParams::Ptr actionReadWriteParams = m_actionReadWriteParams;
		m_actionReadWriteParams.reset();
		//setAllDataState( /*actionReadWriteParams->status() == DEVIO_OK ?*/ DEVIO_OK /*: DEVIO_ILLEGAL*/ );
		return event.result;
	}

#define SET_UI_I_DONE( ui ) m_equipment.setUI_I_done( true ); m_equipment.setStatus( actionRead ## ui->status() )
#define SET_UI_B_DONE( ui ) m_equipment.setUI_B_done( true ); m_equipment.setStatus( actionRead ## ui->status() )
#define SET_NOTHING( ui )

#define ACTION_READ_UI( ui, s ) \
	if ( m_actionRead ## ui.get() ) \
	{ \
		ActionRead ## ui::Ptr actionRead ## ui = m_actionRead ## ui; \
		m_actionRead ## ui.reset(); \
		s( ui ); \
		if( actionRead ## ui->status() != DEVIO_OK ) { \
			setAllDataState( actionRead ## ui->status() ); \
		} \
		return event.result; \
	}

	ACTION_READ_UI( UI_I, SET_UI_I_DONE );
	ACTION_READ_UI( UI_B, SET_UI_B_DONE );
	ACTION_READ_UI( ModbusData, SET_NOTHING );

	return StillActive;
}

void ActionReadData::setTCValues()
{
	DevIOTime time = m_equipment.controlTableTime();
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		SofbusTCIndex::mapped_type &v = _sofbusTCIndex[ (PSZ)m_readWriteRequest->sObject[ i ].aucAddress ];
		if ( v.second == 0 )
		{
			m_readWriteRequest->sObject[ i ].sValue.us = *(PUSHORT)(&((PUCHAR)&m_equipment.controlTable())[ v.first ]);
		}
		else
		{
			m_readWriteRequest->sObject[ i ].sValue.b = *(PUSHORT)(&((PUCHAR)&m_equipment.controlTable())[ v.first ]) & v.second ? TRUE : FALSE;
		}
		m_readWriteRequest->sObject[ i ].sTime = time;
		m_readWriteRequest->sObject[ i ].usState = DEVIO_OK;
	}
}

///////-----------------------------------------------

ActionReadUI_I::ActionReadUI_I(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const DataMap &dataMap)
: ActionReadUI( equipment, "", 'I', equipment.controlTable().currentStateAddress, equipment.controlTable().currentStateLength )
	, m_readWriteRequest( readWriteRequest )
	, m_dataMap( dataMap )
{
}

void ActionReadUI_I::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	DevIOTime now = DevIOTime::now();
	for (size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::Block_S *bs;
		UIParser::Block_M *bm;
		UIParser::Block_L *bl;
		UIParser::Block_N *bn;
		UIParser::Block_I *bi;
		UIParser::Block_m *bmm;


		size_t j;
		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'M':
			bm = static_cast<UIParser::Block_M*>( block.get() );
			for ( j = 0; j < bm->m_data.size(); ++j )
			{
				DataKey dk( Equipment::WORD_INPUT, static_cast<USHORT>(j + 1) );
				DataMap::const_iterator ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.us = bm->m_data[ j ];
					object.sTime = now;
					object.usState = m_status;
				}
			}
			break;
		case 'N':
			bn = static_cast<UIParser::Block_N*>( block.get() );
			break;
		case 'L':
			bl = static_cast<UIParser::Block_L*>( block.get() );
			for ( j = 0; j < bl->m_data.size(); ++j )
			{
				DataKey dk( Equipment::DWORD_INPUT, static_cast<USHORT>(j + 1) );
				DataMap::const_iterator ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.ul = bl->m_data[ j ];
					object.sTime = now;
					object.usState = m_status;
				}
			}
			break;
		case 'S':
			bs = static_cast<UIParser::Block_S*>( block.get() );
			for ( j = 0; j < bs->m_data.size(); ++j )
			{
				DataKey dk( Equipment::BOOL_INPUT, static_cast<USHORT>(j + 1) );
				DataMap::const_iterator ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.b = bs->m_data[ j ];
					object.sTime = now;
					object.usState = m_status;
				}
			}
			break;
		case 'I': // Volumes Sevbus
			bi = static_cast<UIParser::Block_I*>( block.get() );
			for ( j = 0; j < bi->m_data.size(); ++j )
			{
				DataKey dk( Equipment::SEVBUS_VOL_HOURLY_CURRENT, static_cast<USHORT>(j + 1) );
				DataMap::const_iterator ii;
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volHorCur;
					object.sTime = now;
					object.usState = m_status;
				}

				dk = DataKey( Equipment::SEVBUS_VOL_DAILY_CURRENT, static_cast<USHORT>(j + 1) );
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volJouCur;
					object.sTime = now;
					object.usState = m_status;
				}

				dk = DataKey( Equipment::SEVBUS_VOL_MONTHLY_CURRENT, static_cast<USHORT>(j + 1) );
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volMenCur;
					object.sTime = now;
					object.usState = m_status;
				}

				dk = DataKey( Equipment::SEVBUS_VOL_HOURLY_PREV, static_cast<USHORT>(j + 1) );
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volHorPrec;
					object.sTime = now;
					object.usState = m_status;
				}

				dk = DataKey( Equipment::SEVBUS_VOL_DAILY_PREV, static_cast<USHORT>(j + 1) );
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volJouPrec;
					object.sTime = now;
					object.usState = m_status;
				}

				dk = DataKey( Equipment::SEVBUS_VOL_MONTHLY_PREV, static_cast<USHORT>(j + 1) );
				ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					object.sValue.f = bi->m_data[ j ].volMenPrec;
					object.sTime = now;
					object.usState = m_status;
				}
			}
			break;
		case 'm': // TM Sevbus
			bmm = static_cast<UIParser::Block_m*>( block.get() );
			for ( j = 0; j < bmm->m_data.size(); ++j )
			{
				DataKey dk( Equipment::WORD_INPUT, static_cast<USHORT>(j + 1) );
				DataMap::const_iterator ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					if (object.usType == DEVIO_DATA_FLOAT)
						object.sValue.f = bmm->m_data[ j ];
					else
						object.sValue.us = (USHORT)bmm->m_data[ j ];
					object.sTime = now;
					object.usState = m_status;
				}
			}
			break;
		case 'J':
			// Rien
			break;
		}
		
		
	}
}

///////-----------------------------------------------

ActionReadUI_B::ActionReadUI_B(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const SummaryMap &summaryMap)
	: ActionReadUI( equipment, "ZABCDEFGNIJ", 'B', equipment.controlTable().summaryDataAddress, equipment.controlTable().summaryDataLength )
	, m_readWriteRequest( readWriteRequest )
	, m_summaryMap( summaryMap )
{
}

void ActionReadUI_B::decodeBlocks_ab( UIParser::BlockPtr block )
{
	UIParser::Block_aB *ba = static_cast<UIParser::Block_aB*>( block.get() );
	bool hourly = (ba->type() == 'b');
	for ( size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_aB::Data &d = ba->m_data[ j ];

#define SUMMARY_DATA(type,field,time) \
		do { \
			SummaryKey dk( type, d.number ); \
			SummaryMap::const_iterator ii = m_summaryMap.find( dk ); \
			if ( ii != m_summaryMap.end() ) { \
				DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ]; \
				object.sValue.f = d.field; \
				object.sTime = time; \
				object.usState = m_status; \
			} \
		} while (false)

		if (hourly)
		{
			SUMMARY_DATA(Equipment::WORD_INPUT_AVERAGE_HOURLY, average, d.time);
			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 60 + d.minTimeSec);
			SUMMARY_DATA(Equipment::WORD_INPUT_MIN_HOURLY, minimum, time);
			time = d.time + DevIODuration(d.maxTimePrim * 60 + d.maxTimeSec);
			SUMMARY_DATA(Equipment::WORD_INPUT_MAX_HOURLY, maximum, time);
		}
		else
		{
			SUMMARY_DATA(Equipment::WORD_INPUT_AVERAGE, average, d.time);
			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 3600 + d.minTimeSec * 60);
			SUMMARY_DATA(Equipment::WORD_INPUT_MIN, minimum, time);
			time = d.time + DevIODuration(d.maxTimePrim * 3600 + d.maxTimeSec * 60);
			SUMMARY_DATA(Equipment::WORD_INPUT_MAX, maximum, time);
		}

#undef SUMMARY_DATA
	}
}

void ActionReadUI_B::decodeBlocks_AB( UIParser::BlockPtr block )
{
	UIParser::Block_AB *ba = static_cast<UIParser::Block_AB*>( block.get() );
	bool hourly = (ba->type() == 'B');
	for (size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_AB::Data &d = ba->m_data[ j ];

#define SUMMARY_DATA(type,field,time) \
		do { \
			SummaryKey dk( type, d.number ); \
			SummaryMap::const_iterator ii = m_summaryMap.find( dk ); \
			if ( ii != m_summaryMap.end() ) { \
				DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ]; \
				object.sValue.us = d.field; \
				object.sTime = time; \
				object.usState = m_status; \
			} \
		} while (false)

		if (hourly)
		{
			SUMMARY_DATA(Equipment::WORD_INPUT_AVERAGE_HOURLY, average, d.time);
			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 60 + d.minTimeSec);
			SUMMARY_DATA(Equipment::WORD_INPUT_MIN_HOURLY, minimum, time);
			time = d.time + DevIODuration(d.maxTimePrim * 60 + d.maxTimeSec);
			SUMMARY_DATA(Equipment::WORD_INPUT_MAX_HOURLY, maximum, time);
		}
		else
		{
			SUMMARY_DATA(Equipment::WORD_INPUT_AVERAGE, average, d.time);
			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 3600 + d.minTimeSec * 60);
			SUMMARY_DATA(Equipment::WORD_INPUT_MIN, minimum, time);
			time = d.time + DevIODuration(d.maxTimePrim * 3600 + d.maxTimeSec * 60);
			SUMMARY_DATA(Equipment::WORD_INPUT_MAX, maximum, time);
		}

#undef SUMMARY_DATA
	}
}

#define SUMMARY_DATA(type,field,time) \
		do { \
			SummaryKey dk( type, d.number ); \
			SummaryMap::const_iterator ii = m_summaryMap.find( dk ); \
			if ( ii != m_summaryMap.end() ) { \
				DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ]; \
				object.sValue.ul = d.field; \
				object.sTime = time; \
				object.usState = m_status; \
			} \
		} while (false)

void ActionReadUI_B::decodeBlocks_CF( UIParser::BlockPtr block )
{
	UIParser::Block_CB *ba = static_cast<UIParser::Block_CB*>( block.get() );
	bool hourly = (ba->type() == 'F');
	for (size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_CB::Data &d = ba->m_data[ j ];

		SUMMARY_DATA(Equipment::DWORD_INPUT_INDEX, index, d.time);
		if (hourly)
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD_HOURLY, daily, d.time);
		}
		else
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD, daily, d.time);
		}
	}
}

void ActionReadUI_B::decodeBlocks_DG( UIParser::BlockPtr block )
{
	UIParser::Block_D *ba = static_cast<UIParser::Block_D*>( block.get() );
	bool hourly = (ba->type() == 'G');
	for (size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_D::Data &d = ba->m_data[ j ];

		SUMMARY_DATA(Equipment::DWORD_INPUT_INDEX, index, d.time);
		if (hourly)
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD_HOURLY, onHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_OFF_PEAK_HOURLY, offHours, d.time);
		}
		else
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD, onHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_OFF_PEAK, offHours, d.time);
		}
	}
}

void ActionReadUI_B::decodeBlocks_EH( UIParser::BlockPtr block )
{
	UIParser::Block_EB *ba = static_cast<UIParser::Block_EB*>( block.get() );
	bool hourly = (ba->type() == 'H');
	for (size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_EB::Data &d = ba->m_data[ j ];

		SUMMARY_DATA(Equipment::DWORD_INPUT_INDEX, index, d.time);
		if (hourly)
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD_HOURLY, onHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_OFF_PEAK_HOURLY, offHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_ON_PEAK_HOURLY, peakHours, d.time);
		}
		else
		{
			SUMMARY_DATA(Equipment::DWORD_INPUT_STANDARD, onHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_OFF_PEAK, offHours, d.time);
			SUMMARY_DATA(Equipment::DWORD_INPUT_ON_PEAK, peakHours, d.time);
		}
	}
}

#undef SUMMARY_DATA

void ActionReadUI_B::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	DevIOTime lastTime;
	for (size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'A':
			decodeBlocks_AB( block );
			break;
		case 'B':
			decodeBlocks_AB( block );
			break;
		case 'C':
			decodeBlocks_CF( block );
			break;

		case 'D':
			decodeBlocks_DG( block );
			break;
		case 'E':
			decodeBlocks_EH( block );
			break;
		case 'F':
			decodeBlocks_CF( block );
			break;
		case 'G':
			decodeBlocks_DG( block );
			break;
		case 'H':
			decodeBlocks_EH( block );
			break;
		case 'a':
		case 'b': decodeBlocks_ab( block ); break;
		}
	}
}

//----------
ActionReadModbusData::ActionReadModbusData( Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, ModbusSender::Function function )
	: ActionReadModbus( equipment, function )
	, m_readWriteRequest( readWriteRequest )
{
	m_address = atoi( (PSZ)m_readWriteRequest->aucBlocAddress + 1 );
	USHORT len = 0;
	DevIOPDUGetSizePDUInByte( MODBUS_MAX_BYTES_PDU, m_readWriteRequest.data(), &len );
	m_lengthRemaining = len;
	if ( function == ModbusSender::READ_COILS )
		m_lengthRemaining *= 8;
	else if ( ( m_lengthRemaining & 1 ) == 0 )
		m_lengthRemaining /= 2;
	else
		m_status = DEVIO_BAD_CONFIG;
}

std::string ActionReadModbusData::traceName() const
{
	return std::string( "reading Modbus " ) + ( m_function == ModbusSender::READ_COILS ? "bits" : "words" );
}

void ActionReadModbusData::decodeUI( std::vector<BYTE> &data )
{
	DevIOPDUCommonDecoding( DEVIO_PDU_MOTOROLA_CODING, DEVIO_INPUT, static_cast<USHORT>(data.size()), data.data(), m_readWriteRequest.data() );
}

} }
