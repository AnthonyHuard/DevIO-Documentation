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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "ActionDiscoverySofbus.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOIdParameters.h"

namespace DevIO { namespace LacbusIE {


// class ActionDiscoverySofbus

ActionDiscoverySofbus::ActionDiscoverySofbus(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

Equipment & ActionDiscoverySofbus::equipment() const
{
	return m_equipment;
}

std::string ActionDiscoverySofbus::traceName() const
{
	return "discovering SOFBUS equipment";
}

void ActionDiscoverySofbus::clean()
{
	Action::clean();

	m_discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = ( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionDiscoverySofbus::start()
{
	if ( !checkEquipmentConnected() )
	{
		m_discoveredEquipment.setState( DEVIO_EQUIPMENT_DISCONNECTION );
		m_discoveredEquipment.apply( m_discoveryRequest.data() );
		m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	m_blockI.setAddress( "UI_I" );
	m_blockI.sHeaderIO.ulPeriodicity = 1000;
	m_blockH.setAddress( "UI_H" );
	m_blockB.setAddress( "UI_B" ); 
	m_blockC.setAddress( "UI_C" ); m_blockC.setParameters( "-SINGLEWRITE" );
	m_blockC.sHeaderIO.ulPeriodicity = 1000;
	m_blockR.setAddress( "UI_R" );  m_blockR.setParameters( "-SINGLEWRITE" );
	m_blockR.sHeaderIO.ulPeriodicity = 1000;
	m_histo.setAddress( "UI_H" ); m_histo.setName( "Histo" ); m_histo.setParameters( DEVIO_PARAMETER_ALARMS );

	m_hasBlockI = false;
	m_hasBlockH = false;
	m_hasBlockB = false;
	m_hasBlockC = false;
	m_hasBlockR = false;
	m_hasHisto = false;

	if ( m_equipment.UI_P_done() )
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
		return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
	}
	else
	{
		m_actionReadUI_PS.reset( new ActionReadUI_PS( m_equipment, m_discoveryRequest, *this ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadUI_PS ) );
	}
}

Action::Result ActionDiscoverySofbus::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			fail( actionGetControlTable->status() );
			return Failed;
		}
		else if ( m_equipment.controlTable().configLengthSofbus != 0 )
		{
			if ( !m_actionReadUI_PS_standby.get() )
				m_actionReadUI_PS_standby.reset( new ActionReadUI_PS( m_equipment, m_discoveryRequest, *this ) );
			else
				m_actionReadUI_PS_standby->restart();

			m_actionReadUI_PS = m_actionReadUI_PS_standby;
			m_actionReadUI_PS_standby.reset();

			return startSubAction( castDevIOSharedPtr( m_actionReadUI_PS ) );
		}
		else
		{
			if ( m_hasBlockI )
				m_discoveredEquipment.add( m_blockI );

			if ( m_hasBlockH )
				m_discoveredEquipment.add( m_blockH );

			if ( m_hasBlockC )
				m_discoveredEquipment.add( m_blockC );

			if ( m_hasBlockR )
				m_discoveredEquipment.add( m_blockR );

			if ( m_equipment.discoverTC() )
				createTCBlock();

			if ( m_hasHisto )
				m_discoveredEquipment.add( m_histo );

			// Ajout des plannings
			DevIO::kit::DiscoveredFile planningEntity;
			planningEntity.setName("Planning");
			planningEntity.setAddress("PLANNING");
			planningEntity.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			m_discoveredEquipment.add( planningEntity );

			// Fin de l'auto-découverte
			if (m_hasBlockI || m_hasBlockH || m_hasBlockC || m_hasBlockR || m_hasHisto)
				m_discoveredEquipment.setState( DEVIO_OK );
			else
			{
				m_discoveredEquipment.setState( DEVIO_NO_DATA );
				m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_NO_DATA;
			}

			m_discoveredEquipment.apply( m_discoveryRequest.data() );

			return Completed;
		}
	}

	if ( m_actionReadUI_PS.get() )
	{
		ActionReadUI_PS::Ptr actionReadUI_PS = m_actionReadUI_PS;
		m_actionReadUI_PS.reset();
		m_equipment.setUI_P_done( true );
		m_equipment.setStatus( actionReadUI_PS->status() );

		if ( event.result == Completed )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			m_actionReadUI_PS_standby = actionReadUI_PS;
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}

		fail( actionReadUI_PS->status() );
		return event.result;
	}
	fail( DEVIO_NO_OK );
	return Failed;
}

bool ActionDiscoverySofbus::fail(USHORT usState)
{
	if ( usState == DEVIO_OK )
		return false;

	m_discoveredEquipment.setState( usState );
	m_discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = usState;
	return true;
}

void ActionDiscoverySofbus::createTCBlock()
{
	m_blockTC.setAddress( "TC" ); 
	m_blockTC.sHeaderIO.ulPeriodicity = 0;
	m_blockTC.sHeaderIO.usIOType = DEVIO_INPUT;

	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NUM_PL", "NPL", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "Code_ID1", "ID1", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "Code_ID2", "ID2", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }

	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NB_TS", "NBTS", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NB_TM", "NBTM", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NB_TL", "NBTL", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NB_TC", "NBTC", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_NO_FLAG, "NB_TR", "NBTR", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }

	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "Abs_Param", "IS0", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "Cycle_Alarm", "IS1", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "Buffer_Histo", "IS2", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "Cycle_Histo", "IS3", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "UI_Param_Exploit", "IS4", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_blockTC, DEVIO_FLAG_ALARM, "Exist_Alarm_N_Acq", "IS5", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }

	m_discoveredEquipment.add( m_blockTC );
}

///----------------------------
ActionReadUI_P::ActionReadUI_P(Equipment & equipment, const char *allowedBlocks, USHORT address, USHORT len)
	: ActionReadUI( equipment, allowedBlocks, 'P', address, len )
{
}

std::string ActionReadUI_P::makeName( std::string descrip, const std::string &address, bool histo, bool alarm )
{
	std::string suffix = "_" + address;
	if ( alarm )
		suffix += "_A";
	if ( histo )
		suffix += "_H";

	std::string::size_type len = descrip.length();
	while ( len > 1 && descrip[ len - 1 ] == ' ' )
	{
		descrip.erase( --len );
	}

	for(std::string::size_type i = 0 ; i < len; ++i )
	{
		std::string::value_type c = descrip[i];
		if( c == 'é' || c == 'è' || c == 'ê' || c == 'ë' )
		{
			descrip[i] = 'e';
		}
		else if(c == 'à' || c == 'â' || c == 'ä')
		{
			descrip[i] = 'a';
		}
		else if(c == 'ù' || c == 'û' || c == 'ü')
		{
			descrip[i] = 'u';
		}
		else if(c == 'ç')
		{
			descrip[i] = 'c';
		}
		else if(( c >= 'a' && c <= 'z' ) ||
				( c >= 'A' && c <= 'Z' ) ||
				( c >= '0' && c <= '9' ) )
		{
			descrip[i] = c;
		}
		else
		{
			descrip[i] = '_';
		}
	}

	std::string::size_type p;
	while ( ( p = descrip.find( "__" ) ) != std::string::npos )
	{
		descrip.erase( p, 1 );
	}

	if ( descrip.length() + suffix.length() > DEVIO_LEN_OBJECT_NAME )
		descrip.erase( DEVIO_LEN_OBJECT_NAME - suffix.length() );

	descrip += suffix;

	return descrip;
}

void ActionReadUI_P::addDataToBlock( DevIO::kit::DiscoveredBloc &devioBloc, const ULONG infoflags, const std::string &descrip, const std::string &address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d )
{
	DevIO::kit::DiscoveredData devioData = d;
	devioData.setInfoFlags( infoflags );
	devioData.setAddress( address );
	devioData.setType( type );
	devioData.sHeaderIO.usIOType = ioType;
	devioData[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;
	devioBloc.add( devioData );
}



///----------------------------
ActionReadUI_PS::ActionReadUI_PS(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest, ActionDiscoverySofbus &actionDiscoverySofbus)
	: ActionReadUI_P(equipment, "giscmrl", UI_CONFIG_ADDRESS, equipment.controlTable().configLengthSofbus)
	, m_actionDiscoverySofbus( actionDiscoverySofbus )
{
}

void ActionReadUI_PS::restart()
{
	ActionReadUI::restart( UI_CONFIG_ADDRESS, m_equipment.controlTable().configLengthSofbus );
}

void ActionReadUI_PS::addInputData( DevIO::kit::DiscoveredBloc &devioBlocI,
									 DevIO::kit::DiscoveredBloc &devioBlocH,
									 DevIO::kit::DiscoveredHistorical &histo,
									 const std::string &descrip,
									 const std::string &pfx,
									 Equipment::VariableKind vk,
									 USHORT num,
									 e_DEVIO_Objects type,
									 USHORT ioType,
									 DevIO::kit::DiscoveredData &d )
{
	std::ostringstream address;
	address << pfx << num;
	addDataToBlock( devioBlocI, DEVIO_NO_FLAG, descrip, address.str(), type, ioType, d );
	m_actionDiscoverySofbus.m_hasBlockI = true;

	if ( Interface::global().ihdc() )
	{
		addDataToBlock( devioBlocH, DEVIO_FLAG_HISTORICAL, descrip, address.str(), type, ioType, d );
		m_actionDiscoverySofbus.m_hasBlockH = true;

		DevIO::kit::DiscoveredHistoricalLink hlink;
		hlink.setBlocAddress( "UI_H" );
		hlink.setDataAddress( address.str() );
		hlink.setDataLinkAddress( address.str() ); 
		hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL);
	    hlink[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;
		histo.add( hlink );
		m_actionDiscoverySofbus.m_hasHisto = true;

		if ( vk == Equipment::BOOL_INPUT )
		{
			address.str( "" );
			address << "TSAlarm" << num;
			addDataToBlock( devioBlocH, DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM, descrip, address.str(), type, ioType, d );

			hlink = DevIO::kit::DiscoveredHistoricalLink();
			hlink.setBlocAddress( "UI_H" );
			hlink.setDataAddress( address.str() );
			hlink.setDataLinkAddress( address.str() ); 
			hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
			hlink[ DEVIO_ID_PARAMETER_DESCRIPTION] = descrip;
			histo.add( hlink );
		}
	}
	else
	{
		DevIO::kit::DiscoveredHistoricalLink hlink;
		hlink.setBlocAddress( "UI_I" );
		hlink.setDataAddress( address.str() );
		hlink.setDataLinkAddress( address.str() ); 
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		hlink[ DEVIO_ID_PARAMETER_DESCRIPTION] = descrip;
		histo.add( hlink );
		m_actionDiscoverySofbus.m_hasHisto = true;
	}
}

void ActionReadUI_PS::addOutputData( DevIO::kit::DiscoveredBloc &devioBloc, const std::string &descrip, const std::string &pfx, USHORT num, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d )
{
	std::ostringstream address;
	address << pfx << num;
	addDataToBlock( devioBloc, DEVIO_NO_FLAG, descrip, address.str(), type, ioType, d );
}


void ActionReadUI_PS::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	for ( size_t i = 0; i < blocks.size(); ++i )
	{
		UIParser::Block_i *bi;
		UIParser::Block_s *bs;
		UIParser::Block_c *bc;
		UIParser::Block_m *bm;
		UIParser::Block_rS *br;
		UIParser::Block_l *bl;
		size_t j;
		Equipment::VariableKind vk;
		e_DEVIO_Objects type;
		USHORT ioType;

		UIParser::BlockPtr block = blocks[ i ];
		switch ( block->type() )
		{
		case 'g':
			// Nothing to do
			break;
		case 'i':
			bi = static_cast<UIParser::Block_i*>( block.get() );
			m_actionDiscoverySofbus.m_discoveredEquipment[ DEVIO_ID_PARAMETER_DESCRIPTION ] = bi->stationName;
			break;
		case 's':
			bs = static_cast<UIParser::Block_s*>( block.get() );
			for ( j = 0; j < bs->m_data.size(); ++j )
			{
				UIParser::Block_s::Data &data = bs->m_data[ j ];

				DevIO::kit::DiscoveredData d;
				d[ DEVIO_ID_PARAMETER_LOW_STATE ] = data.suffix0;
				d[ DEVIO_ID_PARAMETER_HIGHT_STATE ] = data.suffix1;
				addInputData( m_actionDiscoverySofbus.m_blockI, m_actionDiscoverySofbus.m_blockH, m_actionDiscoverySofbus.m_histo, data.name, "TS", Equipment::BOOL_INPUT, data.number, DEVIO_DATA_BOOL, DEVIO_INPUT, d );
			}
			break;
		case 'c':
			bc = static_cast<UIParser::Block_c*>( block.get() );
			for ( j = 0; j < bc->m_data.size(); ++j )
			{
				UIParser::Block_c::Data &data = bc->m_data[ j ];

				DevIO::kit::DiscoveredData d;
				d[ DEVIO_ID_PARAMETER_LOW_STATE ] = data.suffix0;
				d[ DEVIO_ID_PARAMETER_HIGHT_STATE ] = data.suffix1;
				addOutputData( m_actionDiscoverySofbus.m_blockC, data.name, "TC", data.number, DEVIO_DATA_BOOL, DEVIO_INPUT_OUTPUT, d );
				m_actionDiscoverySofbus.m_hasBlockC = true;
			}
			break;
		case 'm':
			bm = static_cast<UIParser::Block_m*>( block.get() );
			for ( j = 0; j < bm->m_data.size(); ++j )
			{
				UIParser::Block_m::Data &data = bm->m_data[ j ];

				DevIO::kit::DiscoveredData d;
				d[ DEVIO_ID_PARAMETER_UNIT ] = data.unit;
				d[ DEVIO_ID_PARAMETER_MINIMUM_ELEC ] = "0";
				d[ DEVIO_ID_PARAMETER_MAXIMUM_ELEC ] = "65535";
				std::ostringstream os;
				os << data.minValue;
				d[ DEVIO_ID_PARAMETER_MINIMUM_PHYS ] = os.str();
				os.str("");
				os << data.maxValue;
				d[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = os.str();
				addInputData( m_actionDiscoverySofbus.m_blockI, m_actionDiscoverySofbus.m_blockH, m_actionDiscoverySofbus.m_histo, data.name, "TM", Equipment::WORD_INPUT, data.number, DEVIO_DATA_USHORT, DEVIO_INPUT, d );
			}
			break;
		case 'r':
			vk = Equipment::WORD_OUTPUT;
			type = DEVIO_DATA_USHORT;
			ioType = DEVIO_INPUT_OUTPUT;
			br = static_cast<UIParser::Block_rS*>( block.get() );
			for ( j = 0; j < br->m_data.size(); ++j )
			{
				UIParser::Block_rS::Data &data = br->m_data[ j ];

				DevIO::kit::DiscoveredData d;
				d[ DEVIO_ID_PARAMETER_UNIT ] = data.unit;
				d[ DEVIO_ID_PARAMETER_MINIMUM_ELEC ] = "0";
				d[ DEVIO_ID_PARAMETER_MAXIMUM_ELEC ] = "65535";
				std::ostringstream os;
				os << data.minValue;
				d[ DEVIO_ID_PARAMETER_MINIMUM_PHYS ] = os.str();
				os.str("");
				os << data.maxValue;
				d[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = os.str();
				addOutputData( m_actionDiscoverySofbus.m_blockR, data.name, "TR", data.number, DEVIO_DATA_USHORT, DEVIO_INPUT_OUTPUT, d );
				m_actionDiscoverySofbus.m_hasBlockR = true;
			}
			break;
		case 'l':
			bl = static_cast<UIParser::Block_l*>( block.get() );
			for ( j = 0; j < bl->m_data.size(); ++j )
			{
				UIParser::Block_l::Data &data = bl->m_data[ j ];

				DevIO::kit::DiscoveredData d;
				d[ DEVIO_ID_PARAMETER_UNIT ] = data.unit;
				std::ostringstream os;
				os << data.coeff;
				d[ DEVIO_ID_PARAMETER_COEFFICIENT ] = os.str();
				addInputData( m_actionDiscoverySofbus.m_blockI, m_actionDiscoverySofbus.m_blockH, m_actionDiscoverySofbus.m_histo, data.name, "TL", Equipment::DWORD_INPUT, data.number, DEVIO_DATA_ULONG, DEVIO_INPUT, d );
			}
			break;
		}
	}

	m_status = DEVIO_OK;
}

} }
