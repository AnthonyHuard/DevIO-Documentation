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

#include "ActionDiscoveryLacbus.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOIdParameters.h"

namespace DevIO { namespace LacbusIE {


// class ActionDiscoveryLacbus

ActionDiscoveryLacbus::ActionDiscoveryLacbus(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
{
}

Equipment & ActionDiscoveryLacbus::equipment() const
{
	return m_equipment;
}

std::string ActionDiscoveryLacbus::traceName() const
{
	return "discovering LACBUS equipment";
}

void ActionDiscoveryLacbus::clean()
{
	Action::clean();

	m_discoveryData.discoveredEquipment.setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
	m_discoveryData.discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = ( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionDiscoveryLacbus::start()
{
	if ( !checkEquipmentConnected() )
	{
		m_discoveryData.discoveredEquipment.setState( DEVIO_EQUIPMENT_DISCONNECTION );
		m_discoveryData.discoveredEquipment.apply( m_discoveryRequest.data() );
		m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION ;
		return Failed;
	}

	m_discoveryData.blockI.setAddress( "UI_I" ); m_discoveryData.blockI.setParameters( "-SINGLEWRITE" );
	m_discoveryData.blockI.sHeaderIO.ulPeriodicity = 1000;
	m_discoveryData.blockI.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	m_discoveryData.blockH.setAddress( "UI_H" ); 
	m_discoveryData.histo.setAddress( "UI_H" ); m_discoveryData.histo.setName( "Histo" ); m_discoveryData.histo.setParameters( DEVIO_PARAMETER_ALARMS );

	m_discoveryData.hasBlockI = false;
	m_discoveryData.hasBlockH = false;
	m_discoveryData.hasHisto = false;

	m_actionWriteUI_C_blockA.reset( new ActionWriteUI_C_blockA( m_equipment, true) );
	return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_blockA ) );
}

void ActionDiscoveryLacbus::finalize(USHORT usState)
{
	if ( m_discoveryData.hasBlockI )
		m_discoveryData.discoveredEquipment.add( m_discoveryData.blockI );

	if ( m_discoveryData.hasBlockH )
		m_discoveryData.discoveredEquipment.add( m_discoveryData.blockH );

	if ( m_equipment.discoverTC() )
		createTCBlock();


	if ( m_discoveryData.hasHisto )
		m_discoveryData.discoveredEquipment.add( m_discoveryData.histo );

	// Ajout des plannings
	DevIO::kit::DiscoveredFile planningEntity;
	planningEntity.setName("Planning");
	planningEntity.setAddress("PLANNING");
	planningEntity.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	m_discoveryData.discoveredEquipment.add( planningEntity );

	// Ajout des badges
	DevIO::kit::DiscoveredFile badgesEntity;
	badgesEntity.setName("Badges");
	badgesEntity.setAddress("BADGES");
	badgesEntity.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	m_discoveryData.discoveredEquipment.add( badgesEntity );

	// Fin de l'auto-découverte
	m_discoveryData.discoveredEquipment.setState( usState );
	m_discoveryData.discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = usState;

}

Action::Result ActionDiscoveryLacbus::processEvent(const EventEndSubAction & event)
{

	if ( m_actionWriteUI_C_blockA.get())
	{
		ActionWriteUI_C_blockA::Ptr actionWriteUI_C_Block_A = m_actionWriteUI_C_blockA;
		m_actionWriteUI_C_blockA.reset();

		if ( event.result == Completed )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		fail( actionWriteUI_C_Block_A->status() );
		return Failed;
	}
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			fail( actionGetControlTable->status() );
			return Failed;
		}
		else if ( m_equipment.controlTable().configDataLength )
		{
			if ( !m_ActionReadUI_PL_standby.get() )
				m_ActionReadUI_PL_standby.reset( new ActionReadUI_PL( m_equipment, m_discoveryData ) );
			else
				m_ActionReadUI_PL_standby->restart();

			m_ActionReadUI_PL = m_ActionReadUI_PL_standby;
			m_ActionReadUI_PL_standby.reset();

			return startSubAction( castDevIOSharedPtr( m_ActionReadUI_PL ) );
		}
		else
		{
			finalize(DEVIO_NO_DATA); //on ne doit pas finir par la lecture de la table de controle 
			return Completed;
		}
	}

	if ( m_ActionReadUI_PL.get() )
	{
		ActionReadUI_PL::Ptr actionReadUI_PL = m_ActionReadUI_PL;
		m_ActionReadUI_PL.reset();
		m_equipment.setStatus( actionReadUI_PL->status() );

		if ( event.result == Completed && m_equipment.controlTable().moreConfigPresent )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			m_ActionReadUI_PL_standby = actionReadUI_PL;
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else if(event.result == Completed)
		{
			finalize(DEVIO_OK);
		}
		else
		{
			fail( actionReadUI_PL->status() );
		}

		return event.result;
	}
	fail( DEVIO_NO_OK );
	return Failed;
}

bool ActionDiscoveryLacbus::fail(USHORT usState)
{
	if ( usState == DEVIO_OK )
		return false;

	m_discoveryData.discoveredEquipment.setState( usState );
	m_discoveryData.discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = usState;
	return true;
}

void ActionDiscoveryLacbus::createTCBlock()
{
	m_discoveryData.blockTC.setAddress( "TC" ); 
	m_discoveryData.blockTC.sHeaderIO.ulPeriodicity = 0;
	m_discoveryData.blockTC.sHeaderIO.usIOType = DEVIO_INPUT;

	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_NO_FLAG, "NUM_PL", "NPL", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_NO_FLAG, "Code_ID1", "ID1", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_NO_FLAG, "Code_ID2", "ID2", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "Abs_Param", "IS0", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "Cycle_Alarm", "IS1", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "Buffer_Histo", "IS2", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "Cycle_Histo", "IS3", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "UI_Param_Exploit", "IS4", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "Exist_Alarm_N_Acq", "IS5", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "UI_Param_Config", "IS7", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_FLAG_ALARM, "P_LACBUS", "IS8", DEVIO_DATA_BOOL, DEVIO_INPUT, d ); }
	{	DevIO::kit::DiscoveredData d;
		d.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		d.sElectricalValue.sBuffer.usLengthMax = 24;
		ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_NO_FLAG, "N_Serie_PL", "SNPL", DEVIO_DATA_STRING, DEVIO_INPUT, d );
	}
	{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockTC, DEVIO_NO_FLAG, "Version_Protocole", "VPL", DEVIO_DATA_UCHAR, DEVIO_INPUT, d ); }

	m_discoveryData.discoveredEquipment.add( m_discoveryData.blockTC );

	if ( m_equipment.isLS() )
	{
		m_discoveryData.blockInfoPL.setAddress( "Infos_PL" ); 
		m_discoveryData.blockInfoPL.sHeaderIO.ulPeriodicity = 0;
		m_discoveryData.blockInfoPL.sHeaderIO.usIOType = DEVIO_INPUT;

		{ DevIO::kit::DiscoveredData d; ActionReadUI_P::addDataToBlock( m_discoveryData.blockInfoPL, DEVIO_FLAG_ALARM, "Parametre_Pile", "INFO0", DEVIO_DATA_USHORT, DEVIO_INPUT, d ); }

		m_discoveryData.discoveredEquipment.add( m_discoveryData.blockInfoPL );
	}
}

///----------------------------

ActionReadUI_PL::ActionReadUI_PL(Equipment & equipment, DiscoveryData &discoveryData)
	: ActionReadUI_P( equipment, "ZGDJIQqRN", equipment.controlTable().configDataAddress, equipment.controlTable().configDataLength )
	, m_DiscoveryData( discoveryData )
{
}

void ActionReadUI_PL::restart()
{
	ActionReadUI::restart( m_equipment.controlTable().configDataAddress, m_equipment.controlTable().configDataLength );
}

void ActionReadUI_PL::addData( const std::string &descrip,
							   Equipment::VariableKind vk,
							   USHORT num,
							   DevIO::kit::DiscoveredData &d, bool archive, bool allowedWriting )
{
	std::string pfx;
	e_DEVIO_Objects type;
	USHORT ioType;
	
	switch(vk)
	{
		case Equipment::DIGITAL_INPUT:
			pfx.assign("DI");
			type = DEVIO_DATA_BOOL;
			ioType = DEVIO_INPUT;
			break;
		case Equipment::DIGITAL_OUTPUT:
			pfx.assign("DO");
			type = DEVIO_DATA_BOOL;
			ioType = DEVIO_INPUT_OUTPUT;
			break;
		case Equipment::ANALOG_INPUT:
			pfx.assign("AI");
			type = DEVIO_DATA_DOUBLE;
			ioType = allowedWriting ? DEVIO_INPUT_OUTPUT : DEVIO_INPUT;
			break;
		case Equipment::ANALOG_OUTPUT:
			pfx.assign("AO");
			type = DEVIO_DATA_DOUBLE;
			ioType = DEVIO_INPUT_OUTPUT;
			break;

	}		
	std::ostringstream address;
	address << pfx << num ;
	addDataToBlock( m_DiscoveryData.blockI, DEVIO_NO_FLAG, descrip, address.str(), type, ioType, d );
	m_DiscoveryData.hasBlockI = true;

	if(vk == Equipment::DIGITAL_INPUT) //on peut avoir une alarme pour cet entrée!
	{
		if ( Interface::global().ihdc() )
		{	
			std::ostringstream addressAlarm;
			addressAlarm << "DIAlarm" << num;
			addDataToBlock( m_DiscoveryData.blockH, DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM, descrip, addressAlarm.str(), type, DEVIO_INPUT, d );
			m_DiscoveryData.hasBlockH = true;

			DevIO::kit::DiscoveredHistoricalLink hlink;
			hlink = DevIO::kit::DiscoveredHistoricalLink();
			hlink.setBlocAddress( "UI_H" );
			hlink.setDataAddress( addressAlarm.str() );
			hlink.setDataLinkAddress( addressAlarm.str() );
			hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM);
			hlink[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;

			m_DiscoveryData.histo.add( hlink );
			m_DiscoveryData.hasHisto = true;
		}
		else
		{
			DevIO::kit::DiscoveredHistoricalLink hlink;
			hlink.setBlocAddress( "UI_I" );
			hlink.setDataAddress( address.str() );
			hlink.setDataLinkAddress( address.str() );
			hlink.setInfoFlags(DEVIO_NO_FLAG);
			hlink[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;
			m_DiscoveryData.histo.add( hlink );
			m_DiscoveryData.hasHisto = true;

		}
	}
	if ( archive ) //on a un historique
	{
		if ( Interface::global().ihdc() )
		{
			addDataToBlock( m_DiscoveryData.blockH, DEVIO_FLAG_HISTORICAL, descrip, address.str(), type, DEVIO_INPUT, d );
			m_DiscoveryData.hasBlockH = true;

			DevIO::kit::DiscoveredHistoricalLink hlink;
			hlink.setBlocAddress( "UI_H" );
			hlink.setDataAddress( address.str() );
			hlink.setDataLinkAddress( address.str() );
			hlink.setInfoFlags(DEVIO_FLAG_HISTORICAL);
			hlink[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;
			m_DiscoveryData.histo.add( hlink );
			m_DiscoveryData.hasHisto = true;
		}
		else if ( vk != Equipment::DIGITAL_INPUT )
		{
			DevIO::kit::DiscoveredHistoricalLink hlink;
			hlink.setBlocAddress( "UI_I" );
			hlink.setDataAddress( address.str() );
			hlink.setDataLinkAddress( address.str() );
			hlink.setInfoFlags(DEVIO_NO_FLAG);
			hlink[ DEVIO_ID_PARAMETER_DESCRIPTION ] = descrip;
			m_DiscoveryData.histo.add( hlink );
			m_DiscoveryData.hasHisto = true;
		}
	}
}

void ActionReadUI_PL::decodeUI( UIParser::Header &header, UIParser::BlockList &blocks )
{
	for ( size_t i = 0; i < blocks.size(); ++i )
	{		
		UIParser::Block_IL *bi;
		UIParser::Block_Q *bq;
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
			case 'Z':
				// Nothing to do
			break;
			case 'G':
				// Nothing to do
			break;
			case 'J':
				// Nothing to do
			break;
			case 'I':
				bi = static_cast<UIParser::Block_IL*>( block.get() );
				m_DiscoveryData.discoveredEquipment[ DEVIO_ID_PARAMETER_DESCRIPTION ] = bi->stationName;
				m_DiscoveryData.discoveredEquipment[ DEVIO_ID_PARAMETER_SOFTWARE_VERSION ] = bi->text;
			break;
			case 'q':
			case 'Q':
				bq = static_cast<UIParser::Block_Q*>( block.get() );
				for ( j = 0; j < bq->m_data.size(); ++j )
				{
					UIParser::Block_Q::Data &data = bq->m_data[ j ];
					Equipment::VariableKind vk = data.analog ? 
									data.output ? Equipment::ANALOG_OUTPUT : Equipment::ANALOG_INPUT :
									data.output ? Equipment::DIGITAL_OUTPUT : Equipment::DIGITAL_INPUT;
					DevIO::kit::DiscoveredData d;
					switch(vk)
					{
						case Equipment::DIGITAL_INPUT:
						case Equipment::DIGITAL_OUTPUT:
							d[ DEVIO_ID_PARAMETER_LOW_STATE ] = data.downState;
							d[ DEVIO_ID_PARAMETER_HIGHT_STATE ] = data.upState;
						break;
						case Equipment::ANALOG_OUTPUT:
							{
							std::ostringstream os;
							os << data.minValue;
							d[ DEVIO_ID_PARAMETER_MINIMUM_PHYS ] = os.str();
							os.str("");
							os << data.maxValue;
							d[ DEVIO_ID_PARAMETER_MAXIMUM_PHYS ] = os.str();
							}
						case  Equipment::ANALOG_INPUT:
							d[ DEVIO_ID_PARAMETER_UNIT ] = data.unit;
						break;
					}
					addData( data.name, vk, data.number, d, data.archive, data.allowedWriting);

					if ( data.associedExploitParam == 1 )
						m_DiscoveryData.weeklyPeriodNames[ data.number ] = data.name;
					if ( data.associedExploitParam == 2 )
						m_DiscoveryData.universalPeriodNames[ data.number ] = data.name;
				}
			break;
			case 'R':
				// Nothing to do
			break;

		}
		
	}

	m_status = DEVIO_OK;
}

} }
