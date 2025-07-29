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

#include "ActionWriteData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '\0' ||
		m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() ) return Failed;

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_readWriteRequest->usNumberOfData == 0 )
		return Failed;

	if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_C" ||
			std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_R" ||
			( m_equipment.isLacbus() && std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_I") )
	{
		m_actionWriteUI_CR.reset( new ActionWriteUI_CR( m_equipment, m_readWriteRequest ) );
		return startSubAction( castDevIOSharedPtr( m_actionWriteUI_CR ) );
	}
	else
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWriteData::processEvent(const EventEndSubAction & event)
{

	if ( m_actionWriteUI_CR.get() )
	{
		ActionWriteUI_CR::Ptr actionWriteUI_CR = m_actionWriteUI_CR;
		m_actionWriteUI_CR.reset();
		setAllDataState( actionWriteUI_CR->status() );
		return event.result;
	}

	return StillActive;
}

///----------------------------

ActionWriteUI_CR::ActionWriteUI_CR(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_status( DEVIO_OK )
	, m_uiSerializer( m_equipment, 'C' )
{
}

std::string ActionWriteUI_CR::traceName() const
{
	return "writing UI C";
}

Action::Result ActionWriteUI_CR::start()
{

	USHORT nbInternal = 0;
	for ( int i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		DEVIO_SRV_OBJECT &object = m_readWriteRequest->sObject[ i ];
		USHORT num;
		Equipment::VariableKind vk = m_equipment.decodeAddress( (PSZ)object.aucAddress, num );

		bool nolock = m_equipment.nolock() ||
						Interface::global().parameters[Interface::ParamIeNoLock].in((PSZ)object.aucParameters).isSet();

		switch ( vk )
		{
		case Equipment::BOOL_OUTPUT:
			m_uiSerializer << UISerializer::Blocka( num, object.sValue.b == FALSE ? false : true, nolock );
			break;
		case Equipment::WORD_OUTPUT:
			m_uiSerializer << UISerializer::BlockbS( num, object.sValue.us, nolock );
			break;
		case Equipment::DIGITAL_OUTPUT:
			m_uiSerializer << UISerializer::Blockf( num, object.sValue.b == FALSE ? false : true, nolock ? Equipment::VALUE_NO_LOCK : Equipment::LOCK_AND_VALUE );
			break;
		case Equipment::ANALOG_INPUT:	//on peut écrire dans un compteur (adresse AI en lacbus) 
			m_uiSerializer << UISerializer::Blockf( num, object.sValue.d, Equipment::VALUE_NO_LOCK );
			break;
		case Equipment::ANALOG_OUTPUT:
			m_uiSerializer << UISerializer::Blockf( num, object.sValue.d, nolock ? Equipment::VALUE_NO_LOCK : Equipment::LOCK_AND_VALUE );
			break;
		case Equipment::INTERNAL_COMMAND:
			nbInternal += 1;
			processCommand( i, num );
			break;
		default:
			m_status = DEVIO_BAD_CONFIG;
			return Failed;
		}
	}

	if ( nbInternal == m_readWriteRequest->usNumberOfData )
	{
		m_status = DEVIO_OK;
		return Completed;
	}

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_CR::processEvent(const EventEndSubAction & event)
{
	if ( m_actionSendUI.get() )
	{
		ActionSendUI::Ptr actionSendUI = m_actionSendUI;
		m_actionSendUI.reset();
		m_status = actionSendUI->status();
	}
	return event.result;
}

void ActionWriteUI_CR::processCommand( USHORT i, USHORT num )
{
/*
#define SOFBUSPL_ADRESSE_COMMANDE_INTERNE_ACQUIT_ALARME		9999
#define SOFBUSPL_ADRESSE_COMMANDE_INTERNE_MISE_A_HEURE		9998
#define SOFBUSPL_ADRESSE_COMMANDE_INTERNE_HISTO_FULL		9997
#define SOFBUSPL_ADRESSE_COMMANDE_INTERNE_NUM_PC			9996
*/
	switch ( num )
	{
	case 9999:
		m_equipment.setAckAlarms( m_readWriteRequest->sObject[ i ].sValue.b == FALSE ? false : true );
		break;
	case 9998:
		m_equipment.setUpdateTime( m_readWriteRequest->sObject[ i ].sValue.b == FALSE ? false : true );
		break;
	case 9997:
		m_equipment.setFullHisto( m_readWriteRequest->sObject[ i ].sValue.b == FALSE ? false : true );
		break;
	case 9996:
		m_equipment.setCentralStation( m_readWriteRequest->sObject[ i ].sValue.us );
		break;
	default:
		break;
	}
}


} }
