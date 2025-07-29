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

#include "ActionWriteData.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool temporized)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_temporized(temporized)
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
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No data")
			% m_equipment.id;
		return Failed;
	}

	if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "UI_C" )
	{
		m_actionWriteUI_C.reset( new ActionWriteUI_C( m_equipment, m_readWriteRequest, m_temporized ) );
		return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C ) );
	}
	else if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ) == "PARAMS" )
	{
		m_actionReadWriteParams.reset( new ActionReadWriteParams( m_equipment, m_readWriteRequest, true ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadWriteParams ) );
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
	if ( m_actionWriteUI_C.get() )
	{
		ActionWriteUI_C::Ptr actionWriteUI_C = m_actionWriteUI_C;
		m_actionWriteUI_C.reset();
		if (!m_temporized)
			setAllDataState( actionWriteUI_C->status() == DEVIO_OK ? DEVIO_OK : DEVIO_ILLEGAL );
		return event.result;
	}
	if ( m_actionReadWriteParams.get() )
	{
		ActionReadWriteParams::Ptr actionReadWriteParams = m_actionReadWriteParams;
		m_actionReadWriteParams.reset();
		//if (!m_temporized)
		//	setAllDataState( /*actionReadWriteParams->status() == DEVIO_OK ?*/ DEVIO_OK /*: DEVIO_ILLEGAL*/ );
		return event.result;
	}
	return StillActive;
}

///----------------------------

ActionWriteUI_C::ActionWriteUI_C(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool temporized)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_status( DEVIO_OK )
	, m_uiSerializer( m_equipment, 'C' )
	, m_temporized(temporized)
	, m_serialized(readWriteRequest->usNumberOfData, false)
{
}

std::string ActionWriteUI_C::traceName() const
{
	return "writing UI C";
}

Action::Result ActionWriteUI_C::start()
{
	UISerializer::Blockr::DataMap rdm;
	std::map<USHORT, std::pair<USHORT,USHORT> > rdme;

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
			if (m_temporized && object.usState != DEVIO_TEMPORIZE)
				continue;
			m_serialized[i] = true;
			m_uiSerializer << UISerializer::Blocka( num, object.sValue.b == FALSE ? false : true, nolock );
			break;
		case Equipment::WORD_OUTPUT:
			if (m_temporized && object.usState != DEVIO_TEMPORIZE)
				continue;
			m_serialized[i] = true;
			m_uiSerializer << UISerializer::BlockbS( num, object.sValue.us, nolock );
			break;
		case Equipment::INTERNAL_COMMAND:
			if (m_temporized && object.usState != DEVIO_TEMPORIZE)
				continue;
			nbInternal += 1;
			processCommand( i, num );
			break;

#define SEVBUS_CONCAT(a, b) a ## b
#define SET_SEVBUS_THRESHOLD_USAGE_P(field) \
			do { \
				if (object.usType == DEVIO_DATA_FLOAT) { \
					if (rdme.find(num) == rdme.end()) {\
						rdme[num].first = (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
						if (!m_temporized || object.usState == DEVIO_TEMPORIZE) \
							rdme[num].second = (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
					} else { \
						rdme[num].first |= (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
						if (!m_temporized || object.usState == DEVIO_TEMPORIZE) \
							rdme[num].second |= (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
					} \
					rdm[num].num = num; \
					rdm[num].field = object.sValue.f; \
					rdm[num].SEVBUS_CONCAT(field, num) = i; \
				} \
			} while(0)
#define SET_SEVBUS_THRESHOLD_USAGE_R(field) \
			do { \
				if (object.usType == DEVIO_DATA_FLOAT) { \
					if (rdme.find(num) == rdme.end()) {\
						rdme[num].first = (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
						if (!m_temporized || object.usState == DEVIO_TEMPORIZE) \
							rdme[num].second = (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
					} else {\
						rdme[num].first |= (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
						if (!m_temporized || object.usState == DEVIO_TEMPORIZE) \
							rdme[num].second |= (1 << (vk - Equipment::SEVBUS_LOW_THRESHOLD)); \
					} \
					rdm[num].num = num; \
					rdm[num].field = object.sValue.f; \
					rdm[num].SEVBUS_CONCAT(field, num) = i; \
				} \
			} while(0)


		case Equipment::SEVBUS_LOW_THRESHOLD:
			SET_SEVBUS_THRESHOLD_USAGE_P(low);
			break;
		case Equipment::SEVBUS_HIGH_THRESHOLD:
			SET_SEVBUS_THRESHOLD_USAGE_P(high);
			break;
		case Equipment::SEVBUS_DELTA_MEMO:
			SET_SEVBUS_THRESHOLD_USAGE_P(delta);
			break;
		case Equipment::SEVBUS_PRE_LOW_THRESHOLD:
			SET_SEVBUS_THRESHOLD_USAGE_R(prelow);
			break;
		case Equipment::SEVBUS_PRE_HIGH_THRESHOLD:
			SET_SEVBUS_THRESHOLD_USAGE_R(prehigh);
			break;
		case Equipment::SEVBUS_GRADIENT:
			SET_SEVBUS_THRESHOLD_USAGE_R(gradient);
			break;
		default:
			m_status = DEVIO_BAD_CONFIG;
			return Failed;
		}
	}
	UISerializer::Blockp::DataMap pdm;
	UISerializer::Blockr::DataMap::iterator ii = rdm.begin();
	while (ii != rdm.end())
	{
		std::map<USHORT, std::pair<USHORT,USHORT> >::iterator ei = rdme.find(ii->first);
		if (ei != rdme.end() && ei->second.first == 63 && (!m_temporized || ei->second.second != 0))
		{
			if ((ei->second.second & 1) == 1) m_serialized[ii->second.lownum] = true;
			if ((ei->second.second & 2) == 2) m_serialized[ii->second.highnum] = true;
			if ((ei->second.second & 4) == 4) m_serialized[ii->second.deltanum] = true;
			if ((ei->second.second & 8) == 8) m_serialized[ii->second.prelownum] = true;
			if ((ei->second.second & 16) == 16) m_serialized[ii->second.prehighnum] = true;
			if ((ei->second.second & 32) == 32) m_serialized[ii->second.gradientnum] = true;
			++ii;
		}
		else
		{
			if (ei != rdme.end() && (ei->second.first & 7) == 7 && (!m_temporized || ei->second.second != 0))
			{
				if ((ei->second.second & 1) == 1) m_serialized[ii->second.lownum] = true;
				if ((ei->second.second & 2) == 2) m_serialized[ii->second.highnum] = true;
				if ((ei->second.second & 4) == 4) m_serialized[ii->second.deltanum] = true;
				pdm.insert(std::make_pair(ii->first, ii->second));
			}
			rdm.erase(ii++);
		}
	}
	if (!pdm.empty())
		m_uiSerializer << UISerializer::Blockp(pdm);
	if (!rdm.empty())
		m_uiSerializer << UISerializer::Blockr(rdm);

	if ( nbInternal == m_readWriteRequest->usNumberOfData )
	{
		m_status = DEVIO_OK;
		return Completed;
	}

	if (!m_uiSerializer.finalize())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No effective data")
			% m_equipment.id;
		m_status = DEVIO_OK;
		return Completed;
	}

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_C::processEvent(const EventEndSubAction & event)
{
	if ( m_actionSendUI.get() )
	{
		ActionSendUI::Ptr actionSendUI = m_actionSendUI;
		m_actionSendUI.reset();
		m_status = actionSendUI->status();

		DevIOTime now = DevIOTime::now();

		for (int i = 0; i < m_serialized.size(); ++i)
		{
			if (m_serialized[i])
			{
				m_readWriteRequest->sObject[i].usState = m_status == DEVIO_OK ? DEVIO_OK : DEVIO_ILLEGAL;
				m_readWriteRequest->sObject[i].sTime = now;
			}
			else
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
		}
	}
	return event.result;
}

void ActionWriteUI_C::processCommand( USHORT i, USHORT num )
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
