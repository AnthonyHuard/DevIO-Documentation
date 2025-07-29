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

#include "ActionReadHistorical.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_hasBlockF(false)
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

	if ( m_equipment.controlTable().historicalDataLength == 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No historical data available (UI_H)")
			% m_equipment.id;
		m_equipment.setUI_H_done();
		setState( DEVIO_NO_DATA );
		return Failed;
	}

	if (m_equipment.disconnectionWaiting())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Disconnecting")
			% m_equipment.id;
		setState(DEVIO_MAX_ECHANGES);
		return Failed;
	}

	for ( DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ i ];
		LinkKey lkey;
		LinkData ldata;
		ldata.index = (USHORT)i;
		lkey.kind = m_equipment.decodeHistoAddress( (PSZ)object.aucAddress, lkey.number, ldata.block );

		m_linkMap.insert( std::make_pair( lkey, ldata ) );
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	if ( m_equipment.UI_H_done() )
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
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
	if (event.result == Failed)
		m_equipment.wantToStop();

	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			setState( actionGetControlTable->status() );
			return Failed;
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

		m_hasBlockF = m_hasBlockF || actionReadUI_H->hasBlockF();

		if ( event.result == Completed &&
				(m_equipment.controlTable().moreHistoricalDataPresent || (m_equipment.controlTable().unackedAlarmPresent && !m_hasBlockF)) &&
				m_equipment.fullHisto() &&
				!m_equipment.disconnectionWaiting() )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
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
				
				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_REQUEST_DISCONNECTION, 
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
	: ActionReadUI( equipment, (equipment.isLacbus() ? "DJENF":"ABC"), 'H', equipment.controlTable().historicalDataAddress, equipment.controlTable().historicalDataLength )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( historicalHandle )
	, m_linkMap( linkMap )
	, m_hasBlockF(false)
{
}

void ActionReadUI_H::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	USHORT usMaxDay = Interface::global().defaultMaxDay();
	DevIOTime maxAge;
	if (usMaxDay != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Accepting data not older than %s days")
			% m_equipment.id % usMaxDay;
		maxAge = maxAge - DevIODuration(usMaxDay * 3600i64 * 24);
	}

	for ( size_t i = 0; i < blocks.size(); ++i )
	{
		_DEVIO_HISTO_RECORD record;
		memset( &record, 0, sizeof record );

		
		record.usState = record.usFreeState = DEVIO_OK;

		UIParser::Block_AH *ba;
		UIParser::Block_BHS *bb;
		UIParser::Block_EL *be;
		UIParser::Block_DL *bd;
		UIParser::Block_N *bn;

		size_t j;
		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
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
		case 'A':
			ba = static_cast<UIParser::Block_AH*>( block.get() );
			for ( j = 0; j < ba->m_data.size(); ++j )
			{
				UIParser::Block_AH::Data &data = ba->m_data[ j ];

				if (data.time < maxAge)
					continue;

				std::ostringstream address;
				address << ( data.word ? "TM" : "TL" ) << data.number << std::ends;
				address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );

				LinkKey lk( data.word ? Equipment::WORD_INPUT : Equipment::DWORD_INPUT, data.number );
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					object.sValue.ul = record.sValue.ul = data.value;
					record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		case 'F':						// Journal des alarmes Lacbus identique à Sofbus
			m_hasBlockF = true;
			// continuer aux cas suivants
		case 'B':
		case 'C':
			bb = static_cast<UIParser::Block_BHS*>( block.get() );
			for ( j = 0; j < bb->m_data.size(); ++j )
			{
				UIParser::Block_BHS::Data &data = bb->m_data[ j ];

				if (data.time < maxAge)
					continue;

				std::ostringstream address;
				LinkKey lk;	
				LinkMap::const_iterator ii = m_linkMap.end();
				lk.number = bb->number(static_cast<int>(j));
				bool alarm = false;

				if ( bb->hasAlarm() )
				{
					lk.kind = bb->alarmKind();
					ii = m_linkMap.find( lk );
					alarm = ii != m_linkMap.end();
				}
				if ( ii == m_linkMap.end() )
				{
					lk.kind = bb->variableKind();
					ii = m_linkMap.find( lk );
				}

				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					address << bb->variableAddress(static_cast<int>(j), alarm );
					if ( bb->hasNumber(static_cast<int>(j) ) )
						address << bb->number(static_cast<int>(j)) << std::ends;
					else
						address << std::ends;

					address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );
					bb->value(static_cast<int>(j), record.sValue );
					object.sValue = record.sValue;
					record.sTime = data.time;
					record.usRecordType = bb->hasAlarm() ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		case 'J':
			//do nothing
			break;
		case 'E':
			be = static_cast<UIParser::Block_EL*>( block.get() );
			for ( j = 0; j < be->m_data.size(); ++j )
			{
				UIParser::Block_EL::Data &data = be->m_data[ j ];

				if (data.time < maxAge)
					continue;

				std::ostringstream address;
				address << ( data.analog ? 'A' : 'D' ) << ( data.output ? 'O' : 'I' ) << data.number << std::ends;
				address.str().copy( (PSZ)record.aucDataAddress, DEVIO_LEN_ADDRESS );

				LinkKey lk( data.analog ? 
								data.output ? Equipment::ANALOG_OUTPUT : Equipment::ANALOG_INPUT :
								data.output ? Equipment::DIGITAL_OUTPUT : Equipment::DIGITAL_INPUT,
						data.number );
				LinkMap::const_iterator ii = m_linkMap.find( lk );
				if ( ii != m_linkMap.end() )
				{
					DEVIO_SRV_OBJECT &object = m_historicalRequest->sObject[ ii->second.index ];
					object.sTime = data.time;

					if ( data.analog )
						object.sValue.d = record.sValue.d = data.d; 
					else
						object.sValue.b = record.sValue.b = data.b; 
					record.sTime = data.time;
					record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					ii->second.block.copy( (PSZ)record.aucBlocAddress, DEVIO_LEN_ADDRESS );
					record.usObjectType = m_historicalRequest->sObject[ ii->second.index ].usType;

					DevIOSetHistoricalRecord( m_historicalHandle, record );
				}
			}
			break;
		}
	}
}

} }
