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

#include "ActionReadHistorical.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
{
}

std::string ActionReadHistorical::traceName() const
{
	std::ostringstream oss;
	oss << "reading historical (" << (void*)const_cast<ActionReadHistorical*>(this)->m_historicalRequest.data() << ")";
	return oss.str();
}

void ActionReadHistorical::clean()
{
	Action::clean();

	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( !getParameters() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad parameter")
			% m_equipment.id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	if (m_equipment.disconnectionWaiting())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Disconnecting")
			% m_equipment.id;
		setState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if ( std::string( (PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment ) == "UI_B" )
	{
		if (!m_equipment.UI_B_done() && m_equipment.controlTable().summaryDataLength == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No historical data available (UI_B)")
				% m_equipment.id;
			m_equipment.setUI_B_done();
			setState( DEVIO_NO_DATA );
			return Failed;
		}
	}
	else if ( !m_equipment.UI_H_done() && m_equipment.controlTable().historicalDataLength == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No historical data available (UI_H)")
			% m_equipment.id;
		m_equipment.setUI_H_done();
		setState( DEVIO_NO_DATA );
		return Failed;
	}

	for ( int i = 0; i < m_historicalRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ i ];
		LinkKey lkey;
		LinkData ldata;
		ldata.index = (USHORT)i;
		lkey.kind = m_equipment.decodeHistoAddress( (PSZ)object.aucAddress, lkey.number, ldata.block );

		m_linkMap.insert( std::make_pair( lkey, ldata ) );
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	if ( std::string( (PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment ) == "UI_B" )
	{
		if ( m_equipment.UI_B_done() || m_equipment.controlTable().summaryDataLength == 0 )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_historicalRequest.data() ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else
		{
			m_actionReadUI_BH.reset( new ActionReadUI_BH( m_equipment, m_historicalRequest, m_historicalHandle, m_linkMap ) );
			return startSubAction( castDevIOSharedPtr( m_actionReadUI_BH ) );
		}
	}
	else if ( m_equipment.UI_H_done() || m_equipment.controlTable().historicalDataLength == 0 )
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_historicalRequest.data() ) );
		return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
	}
	else
	{
		m_actionReadUI_H.reset( new ActionReadUI_H( m_equipment, m_historicalRequest, m_historicalHandle, m_linkMap ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_H ) );
	}
}

Action::Result ActionReadHistorical::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			setState( actionGetControlTable->status() );
			return Failed;
		}
		else if ( std::string( (PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment ) == "UI_B")
		{
			if ( m_equipment.controlTable().summaryDataLength != 0 )
			{
				m_actionReadUI_BH.reset( new ActionReadUI_BH( m_equipment, m_historicalRequest, m_historicalHandle, m_linkMap ) );
				return startSubAction( castDevIOSharedPtr( m_actionReadUI_BH ) );
			}
			else
			{
				setState( DEVIO_OK );
				return Completed;
			}
		}
		else if ( m_equipment.controlTable().historicalDataLength != 0 )
		{
			m_actionReadUI_H.reset( new ActionReadUI_H( m_equipment, m_historicalRequest, m_historicalHandle, m_linkMap ) );
			return startSubAction( castDevIOSharedPtr( m_actionReadUI_H ) );
		}
		else
		{
			setState( DEVIO_OK );
			return Completed;
		}
	}

	if ( m_actionReadUI_H.get() )
	{
		ActionReadUI_H::Ptr actionReadUI_H = m_actionReadUI_H;
		m_actionReadUI_H.reset();
		m_equipment.setUI_H_done( true );
		m_equipment.setStatus( actionReadUI_H->status() );

		if ( event.result == Completed &&
				m_equipment.controlTable().moreHistoricalDataPresent &&
				m_equipment.fullHisto() &&
				!m_equipment.disconnectionWaiting() )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_historicalRequest.data() ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else
		{
			setState( actionReadUI_H->status() );
			if(event.result == Failed)
			{
				// erreur dans le rapatriement de l'UI_H si on envoi par la suite une autre UI,
				// les échantilllons seront considérés comme transmis au PC.
				// Donc il reste une seule chose à faire: Déconnecter l'équipement!
				m_equipment.setConnected(false);
				std::ostringstream address;
				
				address << "-MOD " << m_equipment.controlTable().localStationNr
					<< " -ID1 " << m_equipment.controlTable().id1
					<< " -ID2 " << m_equipment.controlTable().id2;
				
				DevIOLnkDisconnect((PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.equipmentCallAddress().c_str(),
									m_equipment.socket());

				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)address.str().c_str(),
										"" );
			}
			return event.result;
		}
	}

	if ( m_actionReadUI_BH.get() )
	{
		ActionReadUI_BH::Ptr actionReadUI_BH = m_actionReadUI_BH;
		m_actionReadUI_BH.reset();
		m_equipment.setUI_B_done( true );
		m_equipment.setStatus( actionReadUI_BH->status() );

		if ( event.result == Completed &&
				m_equipment.controlTable().moreSummaryDataPresent &&
				m_equipment.fullHisto() &&
				!m_equipment.disconnectionWaiting() )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_historicalRequest.data() ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else
		{
			setState( actionReadUI_BH->status() );
			if(event.result == Failed)
			{
				// erreur dans le rapatriement de l'UI_B si on envoi par la suite une autre UI,
				// les échantilllons seront considérés comme transmis au PC.
				// Donc il reste une seule chose à faire: Déconnecter l'équipement!
				m_equipment.setConnected(false);
				std::ostringstream address;
				
				address << "-MOD " << m_equipment.controlTable().localStationNr
					<< " -ID1 " << m_equipment.controlTable().id1
					<< " -ID2 " << m_equipment.controlTable().id2;
				
				DevIOLnkDisconnect((PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.equipmentCallAddress().c_str(),
									m_equipment.socket());

				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)address.str().c_str(),
										"" );
			}
			return event.result;
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id;
	setState( DEVIO_NO_OK );
	return Failed;
}

bool ActionReadHistorical::getParameters()
{
	return true;
}

bool ActionReadHistorical::getItemParameters(const DEVIO_SRV_OBJECT & historicalItem)
{
	return true;
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}

///----------------------------

ActionReadUI_H::ActionReadUI_H(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap)
	: ActionReadUI( equipment, "ABC", 'H', equipment.controlTable().historicalDataAddress, equipment.controlTable().historicalDataLength )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( historicalHandle )
	, m_linkMap( linkMap )
{
}

ActionReadUI_H::ActionReadUI_H(Equipment & equipment, const char *allowedBlocks, BYTE uiType, USHORT address, USHORT len, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap)
	: ActionReadUI( equipment, allowedBlocks, uiType, address, len )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( historicalHandle )
	, m_linkMap( linkMap )
{
}

void ActionReadUI_H::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	for (size_t i = 0; i < blocks.size(); ++i )
	{
		_DEVIO_HISTO_RECORD record;
		memset( &record, 0, sizeof record );

		
		record.usState = record.usFreeState = DEVIO_OK;

		UIParser::Block_AH *bae;
		UIParser::Block_aH *baa;
		UIParser::Block_CH *bc;
		UIParser::Block_BH *bbe;
		UIParser::Block_EH *bee;


		size_t j;
		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'A':
			bae = static_cast<UIParser::Block_AH*>( block.get() );
			for ( j = 0; j < bae->m_data.size(); ++j )
			{
				UIParser::Block_AH::Data &data = bae->m_data[ j ];

				std::ostringstream address;
				address << "TM" << data.number << std::ends;
				address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );

				LinkKey lk( Equipment::WORD_INPUT, data.number );
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					object.sValue.us = record.sValue.us = data.value;
					record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		case 'a':
		case 'v':
			baa = static_cast<UIParser::Block_aH*>( block.get() );
			for ( j = 0; j < baa->m_data.size(); ++j )
			{
				UIParser::Block_aH::Data &data = baa->m_data[ j ];

				std::ostringstream address;
				address << "TM" << (USHORT)data.number << std::ends;
				address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );

				LinkKey lk( Equipment::WORD_INPUT, data.number );
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					if (object.usType == DEVIO_DATA_FLOAT)
						object.sValue.f = record.sValue.f = data.value;
					else
						object.sValue.us = record.sValue.us = (USHORT)data.value;
					record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		case 'C':
			bc = static_cast<UIParser::Block_CH*>( block.get() );
			for ( j = 0; j < bc->m_data.size(); ++j )
			{
				UIParser::Block_CH::Data &data = bc->m_data[ j ];

				std::ostringstream address;
				LinkKey lk;	
				lk.number = data.number;
				lk.kind = Equipment::BOOL_INPUT;
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					address << "TS" << data.number << std::ends;

					address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );
					record.sValue.b = data.value;
					object.sValue = record.sValue;
					object.sTime = record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE; // ALARMES OU MESURES ?
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		case 'B':
			bbe = static_cast<UIParser::Block_BH*>( block.get() );
			for ( j = 0; j < bbe->m_data.size(); ++j )
			{
				UIParser::Block_BH::Data &data = bbe->m_data[ j ];

				if (data.info != 0 && data.info != 1)
					continue;

				std::ostringstream address;
				LinkKey lk;	
				LinkMap::const_iterator ii = m_linkMap.end();
				lk.number = data.number;

				lk.kind = Equipment::BOOL_ALARM;
				ii = m_linkMap.find( lk );
				bool alarm = ii != m_linkMap.end();

				if ( ii == m_linkMap.end() )
				{
					lk.kind = Equipment::BOOL_INPUT;
					ii = m_linkMap.find( lk );
				}

				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					address << bbe->variableAddress( j, alarm );
					address << data.number << std::ends;

					address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );
					record.sValue.b = data.val;
					object.sValue = record.sValue;
					record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_ALARM;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}

			break;
		case 'E':
			bee = static_cast<UIParser::Block_EH*>( block.get() );
			for ( j = 0; j < bee->m_data.size(); ++j )
			{
				UIParser::Block_EH::Data &data = bee->m_data[ j ];

				std::ostringstream address;
				LinkKey lk;	
				lk.number = data.number;
				lk.kind = Equipment::DWORD_INPUT;
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					address << "TL" << (USHORT)data.number << std::ends;

					address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );
					record.sValue.f = data.value;
					object.sValue = record.sValue;
					object.sTime = record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE; // ALARMES OU MESURES ?
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		}
	}
}

///----------------------------

ActionReadUI_BH::ActionReadUI_BH(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, const LinkMap &linkMap)
	: ActionReadUI_H( equipment, "", 'B', equipment.controlTable().summaryDataAddress, equipment.controlTable().summaryDataLength, historicalRequest, historicalHandle, linkMap )
{
}

void ActionReadUI_BH::decodeBlocks_ab( UIParser::BlockPtr block )
{
	UIParser::Block_aB *ba = static_cast<UIParser::Block_aB*>( block.get() );
	bool hourly = (ba->type() == 'b');
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_aB::Data &d = ba->m_data[ j ];

		if (hourly)
		{
			setRecord(Equipment::WORD_INPUT_AVERAGE_HOURLY, d.number, d.average, d.time);

			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 60 + d.minTimeSec);
			setRecord(Equipment::WORD_INPUT_MIN_HOURLY, d.number, d.minimum, time);

			time = d.time + DevIODuration(d.maxTimePrim * 60 + d.maxTimeSec);
			setRecord(Equipment::WORD_INPUT_MAX_HOURLY, d.number, d.maximum, time);
		}
		else
		{
			setRecord(Equipment::WORD_INPUT_AVERAGE, d.number, d.average, d.time);

			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 3600 + d.minTimeSec * 60);
			setRecord(Equipment::WORD_INPUT_MIN, d.number, d.minimum, time);

			time = d.time + DevIODuration(d.maxTimePrim * 3600 + d.maxTimeSec * 60);
			setRecord(Equipment::WORD_INPUT_MAX, d.number, d.maximum, time);
		}
	}
}

void ActionReadUI_BH::decodeBlocks_AB( UIParser::BlockPtr block )
{
	UIParser::Block_AB *ba = static_cast<UIParser::Block_AB*>( block.get() );
	bool hourly = (ba->type() == 'B');
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_AB::Data &d = ba->m_data[ j ];

		if (hourly)
		{
			setRecord(Equipment::WORD_INPUT_AVERAGE_HOURLY, d.number, d.average, d.time);

			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 60 + d.minTimeSec);
			setRecord(Equipment::WORD_INPUT_MIN_HOURLY, d.number, d.minimum, time);

			time = d.time + DevIODuration(d.maxTimePrim * 60 + d.maxTimeSec);
			setRecord(Equipment::WORD_INPUT_MAX_HOURLY, d.number, d.maximum, time);
		}
		else
		{
			setRecord(Equipment::WORD_INPUT_AVERAGE, d.number, d.average, d.time);

			DevIOTime time = d.time + DevIODuration(d.minTimePrim * 3600 + d.minTimeSec * 60);
			setRecord(Equipment::WORD_INPUT_MIN, d.number, d.minimum, time);

			time = d.time + DevIODuration(d.maxTimePrim * 3600 + d.maxTimeSec * 60);
			setRecord(Equipment::WORD_INPUT_MAX, d.number, d.maximum, time);
		}
	}
}

void ActionReadUI_BH::decodeBlocks_CF( UIParser::BlockPtr block )
{
	UIParser::Block_CB *ba = static_cast<UIParser::Block_CB*>( block.get() );
	bool hourly = (ba->type() == 'F');
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_CB::Data &d = ba->m_data[ j ];

		setRecord(Equipment::DWORD_INPUT_INDEX, d.number, d.index, d.time);
		if (hourly)
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD_HOURLY, d.number, d.daily, d.time);
		}
		else
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD, d.number, d.daily, d.time);
		}
	}
}

void ActionReadUI_BH::decodeBlocks_DG( UIParser::BlockPtr block )
{
	UIParser::Block_D *ba = static_cast<UIParser::Block_D*>( block.get() );
	bool hourly = (ba->type() == 'G');
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_D::Data &d = ba->m_data[ j ];

		setRecord(Equipment::DWORD_INPUT_INDEX, d.number, d.index, d.time);
		if (hourly)
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD_HOURLY, d.number, d.onHours, d.time);
			setRecord(Equipment::DWORD_INPUT_OFF_PEAK_HOURLY, d.number, d.offHours, d.time);
		}
		else
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD, d.number, d.onHours, d.time);
			setRecord(Equipment::DWORD_INPUT_OFF_PEAK, d.number, d.offHours, d.time);
		}
	}
}

void ActionReadUI_BH::decodeBlocks_EH( UIParser::BlockPtr block )
{
	UIParser::Block_EB *ba = static_cast<UIParser::Block_EB*>( block.get() );
	bool hourly = (ba->type() == 'H');
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_EB::Data &d = ba->m_data[ j ];

		setRecord(Equipment::DWORD_INPUT_INDEX, d.number, d.index, d.time);
		if (hourly)
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD_HOURLY, d.number, d.onHours, d.time);
			setRecord(Equipment::DWORD_INPUT_OFF_PEAK_HOURLY, d.number, d.offHours, d.time);
			setRecord(Equipment::DWORD_INPUT_ON_PEAK_HOURLY, d.number, d.peakHours, d.time);
		}
		else
		{
			setRecord(Equipment::DWORD_INPUT_STANDARD, d.number, d.onHours, d.time);
			setRecord(Equipment::DWORD_INPUT_OFF_PEAK, d.number, d.offHours, d.time);
			setRecord(Equipment::DWORD_INPUT_ON_PEAK, d.number, d.peakHours, d.time);
		}
	}
}

void ActionReadUI_BH::decodeBlocks_mno( UIParser::BlockPtr block )
{
	UIParser::Block_mB *ba = static_cast<UIParser::Block_mB*>( block.get() );
	for ( int j = 0; j < ba->m_data.size(); ++j )
	{
		UIParser::Block_mB::Data &d = ba->m_data[ j ];

		if (ba->type() == 'm')
		{
			setRecord(Equipment::FLOAT_ECVAP_HOURLY, d.number, d.avrPress, d.time);
			setRecord(Equipment::FLOAT_ECVAT_HOURLY, d.number, d.avrTemp, d.time);
			setRecord(Equipment::FLOAT_ECVMV_HOURLY, d.number, d.mesuredVol, d.time);
			setRecord(Equipment::FLOAT_ECVBV_HOURLY, d.number, d.baseVol, d.time);
			setRecord(Equipment::FLOAT_ECVMA_HOURLY, d.number, d.mesuredVolAlrm, d.time);
			setRecord(Equipment::FLOAT_ECVBA_HOURLY, d.number, d.baseVolAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVMI_HOURLY, d.number, d.mesuredIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVBI_HOURLY, d.number, d.baseIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVMJ_HOURLY, d.number, d.mesuredIndexAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVBJ_HOURLY, d.number, d.baseIndexAlrm, d.time);
			setRecord(Equipment::WORD_ECVTA_HOURLY, d.number, d.tpsArret, d.time);
		}
		else if (ba->type() == 'n')
		{
			setRecord(Equipment::FLOAT_ECVAP_DAILY, d.number, d.avrPress, d.time);
			setRecord(Equipment::FLOAT_ECVAT_DAILY, d.number, d.avrTemp, d.time);
			setRecord(Equipment::FLOAT_ECVMV_DAILY, d.number, d.mesuredVol, d.time);
			setRecord(Equipment::FLOAT_ECVBV_DAILY, d.number, d.baseVol, d.time);
			setRecord(Equipment::FLOAT_ECVMA_DAILY, d.number, d.mesuredVolAlrm, d.time);
			setRecord(Equipment::FLOAT_ECVBA_DAILY, d.number, d.baseVolAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVMI_DAILY, d.number, d.mesuredIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVBI_DAILY, d.number, d.baseIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVMJ_DAILY, d.number, d.mesuredIndexAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVBJ_DAILY, d.number, d.baseIndexAlrm, d.time);
			setRecord(Equipment::WORD_ECVTA_DAILY, d.number, d.tpsArret, d.time);
		}
		else
		{
			setRecord(Equipment::FLOAT_ECVAP_MONTHLY, d.number, d.avrPress, d.time);
			setRecord(Equipment::FLOAT_ECVAT_MONTHLY, d.number, d.avrTemp, d.time);
			setRecord(Equipment::FLOAT_ECVMV_MONTHLY, d.number, d.mesuredVol, d.time);
			setRecord(Equipment::FLOAT_ECVBV_MONTHLY, d.number, d.baseVol, d.time);
			setRecord(Equipment::FLOAT_ECVMA_MONTHLY, d.number, d.mesuredVolAlrm, d.time);
			setRecord(Equipment::FLOAT_ECVBA_MONTHLY, d.number, d.baseVolAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVMI_MONTHLY, d.number, d.mesuredIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVBI_MONTHLY, d.number, d.baseIndex, d.time);
			setRecord(Equipment::DOUBLE_ECVMJ_MONTHLY, d.number, d.mesuredIndexAlrm, d.time);
			setRecord(Equipment::DOUBLE_ECVBJ_MONTHLY, d.number, d.baseIndexAlrm, d.time);
			setRecord(Equipment::WORD_ECVTA_MONTHLY, d.number, d.tpsArret, d.time);
		}
	}
}

void ActionReadUI_BH::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	for ( int i = 0; i < blocks.size(); ++i )
	{
		_DEVIO_HISTO_RECORD record;
		memset( &record, 0, sizeof record );

		record.usState = record.usFreeState = DEVIO_OK;

		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'a':
		case 'b':
			decodeBlocks_ab( block );
			break;

		case 'A':
		case 'B':
			decodeBlocks_AB( block );
			break;

		case 'C':
		case 'F':
			decodeBlocks_CF( block );
			break;

		case 'D':
		case 'G':
			decodeBlocks_DG( block );
			break;

		case 'E':
		case 'H':
			decodeBlocks_EH( block );
			break;

		case 'm':
		case 'n':
		case 'o':
			decodeBlocks_mno( block );
			break;
		}
	}
}

} }
