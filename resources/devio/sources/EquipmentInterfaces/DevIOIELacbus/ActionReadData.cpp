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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionReadData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace LacbusIE {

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
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_C" && !m_equipment.isLacbus() )
	{
		m_actionReadUI_C.reset( new ActionReadUI_C( m_equipment, m_readWriteRequest ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_C ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_R" && !m_equipment.isLacbus() )
	{
		m_actionReadUI_R.reset( new ActionReadUI_R( m_equipment, m_readWriteRequest ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_R ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_B" && !m_equipment.isLacbus() )
	{
		for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
		{
			DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
			SummaryKey lkey;
			lkey.kind = m_equipment.decodeSummaryAddress( (PSZ)object.aucAddress, lkey.number );

			m_summaryMap.insert( std::make_pair( lkey, (USHORT)i ) );
		}

		m_actionReadUI_B.reset( new ActionReadUI_B( m_equipment, m_readWriteRequest, m_summaryMap ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_B ) );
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

	if ( m_equipment.controlTable().currentStateLength == 0 )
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

	if ( m_equipment.UI_I_done() )
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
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
	ACTION_READ_UI( UI_C, SET_NOTHING );
	ACTION_READ_UI( UI_R, SET_NOTHING );
	ACTION_READ_UI( ModbusData, SET_NOTHING );

	return StillActive;
}

void ActionReadData::setTCValues()
{
	DevIOTime time = m_equipment.controlTableTime();
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{

#if (_MSC_VER >= 1600)
		SofbusTCIndex::mapped_type &v = _sofbusTCIndex[(PSZ)m_readWriteRequest->sObject[i].aucAddress];

#else
		SofbusTCIndex::referent_type &v = _sofbusTCIndex[(PSZ)m_readWriteRequest->sObject[i].aucAddress];
#endif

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

///////----------------------------------------------------

ActionReadUI_CR::ActionReadUI_CR(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, ModbusSender::Function function)
	: ActionReadModbus( equipment, function )
	, m_readWriteRequest( readWriteRequest )
{
}

///////-----------------------------------------------

ActionReadUI_I::ActionReadUI_I(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const DataMap &dataMap)
: ActionReadUI( equipment,(equipment.isLacbus() ? "DJNB":"LMS"), 'I', equipment.controlTable().currentStateAddress, equipment.controlTable().currentStateLength )
	, m_readWriteRequest( readWriteRequest )
	, m_dataMap( dataMap )
{
}

void ActionReadUI_I::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	DevIOTime now = DevIOTime::now();
	for ( size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::Block_S *bs;
		UIParser::Block_M *bm;
		UIParser::Block_L *bl;
		UIParser::Block_BL *bb;
		UIParser::Block_DL *bd;
		UIParser::Block_N *bn;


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
		case 'D':
			bd = static_cast<UIParser::Block_DL*>( block.get() );
			if (Interface::global().useSerialNumber() && !m_equipment.addressVerified() && (bd->serialNumber[0] != 0 ||	bd->serialNumber[1] != 0 ||
					bd->serialNumber[2] != 0 ||	bd->serialNumber[3] != 0 ||
					bd->serialNumber[4] != 0))
			{
				if (!m_equipment.verifySerialNumber(bd->serialNumber, 5))
				{
					std::string sn = Equipment::formatSerialNumber(bd->serialNumber, 5, true);
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right device called : %s") % m_equipment.id % sn.c_str();
				}
				else
					m_equipment.serialNumber(bd->serialNumber, 5);

				m_equipment.addressVerified(true);
			}
			break;
		case 'N':
			bn = static_cast<UIParser::Block_N*>( block.get() );
			if (Interface::global().useSerialNumber() && !m_equipment.addressVerified())
			{
				if (!m_equipment.verifySerialNumber(bn->m_data.data(), bn->m_data.size()))
				{
					std::string sn = Equipment::formatSerialNumber(bn->m_data.data(), bn->m_data.size(), false);
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right device called : %s") % m_equipment.id % sn.c_str();

					DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
											DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
											(PSZ)m_equipment.id.channelInterface.c_str(),
											(PSZ)m_equipment.id.channelAddress.c_str(),
											(PSZ)m_equipment.id.equipmentAddress.c_str(),
											"" );
				}
				else
					m_equipment.serialNumber(bn->m_data.data(), bn->m_data.size());

				m_equipment.addressVerified(true);
			}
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
		case 'B':
			bb = static_cast<UIParser::Block_BL*>( block.get() );
			for ( j = 0; j < bb->m_data.size(); ++j )
			{
				UIParser::Block_BL::Data &data = bb->m_data[ j ];

				DataKey dk( data.analog ? 
								data.output ? Equipment::ANALOG_OUTPUT : Equipment::ANALOG_INPUT :
								data.output ? Equipment::DIGITAL_OUTPUT : Equipment::DIGITAL_INPUT,
						data.number );
				DataMap::const_iterator ii = m_dataMap.find( dk );
				if ( ii != m_dataMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
					if ( data.analog )
						object.sValue.d = data.value;
					else
						object.sValue.b = data.value == 0.0 ? false : true;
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

void ActionReadUI_B::decodeBlocksABC( Equipment::SummaryVariableKind svk, UIParser::BlockPtr block, DevIOTime time )
{
	UIParser::Block_AB *ba = static_cast<UIParser::Block_AB*>( block.get() );
	for ( size_t j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_AB::Data &d = ba->m_data[ j ];

		SummaryKey dk( svk, d.number );
		SummaryMap::const_iterator ii = m_summaryMap.find( dk );
		if ( ii != m_summaryMap.end() )
		{
			DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
			object.sValue.us = d.value;
			object.sTime = time;
			object.usState = m_status;
		}
	}
}

void ActionReadUI_B::decodeBlocksDEFGIJ( Equipment::SummaryVariableKind svk, UIParser::BlockPtr block, DevIOTime time )
{
	UIParser::Block_DS *bd = static_cast<UIParser::Block_DS*>( block.get() );
	for ( size_t j = 0; j < bd->m_data.size(); ++j )
	{
		UIParser::Block_DS::Data &d = bd->m_data[ j ];

		SummaryKey dk( svk, d.number );
		SummaryMap::const_iterator ii = m_summaryMap.find( dk );
		if ( ii != m_summaryMap.end() )
		{
			DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ ii->second ];
			object.sValue.ul = d.value;
			object.sTime = time;
			object.usState = m_status;
		}
	}
}

void ActionReadUI_B::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	DevIOTime lastTime;
	for ( size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'Z':
			{
			UIParser::Block_ZS *bz = static_cast<UIParser::Block_ZS*>( block.get() );
			if ( i > 0 )
			{
				//TODO: envoyer la requête en non solicité
				DevIOReqSendL(
					(PSZ)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					m_readWriteRequest.data(),
					m_readWriteRequest.length(),
					DEVIO_PRIORITY_MIDLE_HIGHT
					);

				DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_UNSOLLICITED_READ, m_readWriteRequest.data());
			}
 			lastTime = bz->time;
			break;
			}

		case 'A': decodeBlocksABC( Equipment::WORD_INPUT_AVERAGE, block, lastTime ); break;
		case 'B': decodeBlocksABC( Equipment::WORD_INPUT_MIN, block, lastTime ); break;
		case 'C': decodeBlocksABC( Equipment::WORD_INPUT_MAX, block, lastTime ); break;

		case 'D': decodeBlocksDEFGIJ( Equipment::DWORD_INPUT_HOLD, block, lastTime ); break;
		case 'E': decodeBlocksDEFGIJ( Equipment::DWORD_INPUT_ON_PEAK, block, lastTime ); break;
		case 'F': decodeBlocksDEFGIJ( Equipment::DWORD_INPUT_OFF_PEAK, block, lastTime ); break;
		case 'G': decodeBlocksDEFGIJ( Equipment::DWORD_INPUT_STANDARD, block, lastTime ); break;

		case 'I': decodeBlocksDEFGIJ( Equipment::BOOL_INPUT_EVT_COUNT, block, lastTime ); break;
		case 'J': decodeBlocksDEFGIJ( Equipment::BOOL_INPUT_DURATION, block, lastTime ); break;
		}
	}
}


///////----------------------------------------------------

ActionReadUI_C::ActionReadUI_C(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadUI_CR( equipment, readWriteRequest, ModbusSender::READ_COILS )
{
	USHORT minIndex = 0xFFFF, maxIndex = 0;
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		USHORT num;
		Equipment::VariableKind vk = m_equipment.decodeAddress( (PSZ)object.aucAddress, num );
		if ( vk != Equipment::BOOL_OUTPUT )
		{
			m_status = DEVIO_BAD_CONFIG;
			return;
		}
		if ( minIndex > num ) minIndex = num;
		if ( maxIndex < num ) maxIndex = num;
	}
	m_lengthRemaining = maxIndex - minIndex + 1;
	m_address = 1000 + minIndex;
	m_initialAddress = minIndex;
}

std::string ActionReadUI_C::traceName() const
{
	return "reading UI C";
}

void ActionReadUI_C::decodeUI( std::vector<bool> &data )
{
	DevIOTime now = DevIOTime::now();
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		USHORT num;
		Equipment::VariableKind vk = m_equipment.decodeAddress( (PSZ)object.aucAddress, num );

		if ( vk != Equipment::BOOL_OUTPUT || num < m_initialAddress || num >= m_initialAddress + data.size() )
		{
			m_status = DEVIO_BAD_CONFIG;
		}
		else
		{
			object.sValue.b = data[ num - m_initialAddress ];
		}
		object.sTime = now;
		object.usState = m_status;
	}
}

///////----------------------------------------------------

ActionReadUI_R::ActionReadUI_R(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadUI_CR( equipment, readWriteRequest, ModbusSender::READ_REGISTERS )
{
	USHORT minIndex = 0xFFFF, maxIndex = 0;
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		USHORT num;
		Equipment::VariableKind vk = m_equipment.decodeAddress( (PSZ)object.aucAddress, num );
		if ( vk != Equipment::WORD_OUTPUT )
		{
			m_status = DEVIO_BAD_CONFIG;
			return;
		}
		if ( minIndex > num ) minIndex = num;
		if ( maxIndex < num ) maxIndex = num;
	}
	m_lengthRemaining = maxIndex - minIndex + 1;
	m_address = 1000 + minIndex;
	m_initialAddress = minIndex;
}

std::string ActionReadUI_R::traceName() const
{
	return "reading UI R";
}

void ActionReadUI_R::decodeUI( std::vector<USHORT> &data )
{
	DevIOTime now = DevIOTime::now();
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		USHORT num;
		Equipment::VariableKind vk = m_equipment.decodeAddress( (PSZ)object.aucAddress, num );

		if ( vk != Equipment::WORD_OUTPUT || num < m_initialAddress || num >= m_initialAddress + data.size() )
		{
			m_status = DEVIO_BAD_CONFIG;
		}
		else
		{
			object.sValue.us = data[ num - m_initialAddress ];
		}
		object.sTime = now;
		object.usState = m_status;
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
#if (_MSC_VER >= 1600)
	DevIOPDUCommonDecoding(DEVIO_PDU_MOTOROLA_CODING, DEVIO_INPUT, static_cast<USHORT>(data.size()), data.data(), m_readWriteRequest.data());

#else
	DevIOPDUCommonDecoding(DEVIO_PDU_MOTOROLA_CODING, DEVIO_INPUT, static_cast<USHORT>(data.size()), data.begin(), m_readWriteRequest.data());
#endif

}

} }
