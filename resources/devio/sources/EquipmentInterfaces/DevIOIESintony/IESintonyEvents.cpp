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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyEvents.h"
#include "IESintonyEquipments.h"
#include "IESintonyInterface.h"
#include "IESintonyActionConnect.h"
#include "IESintonyActionDisconnect.h"
#include "IESintonyActionReadData.h"
#include "IESintonyActionWriteData.h"

//-----------------------------------------------------------------------------
// class IESintonyEventQuit
//-----------------------------------------------------------------------------
void IESintonyEventQuit::process(IESintonyEquipments & equipments)
{
	// Pour chaque équipement connecté
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while (	equipmentIt != equipments.end() )
	{
		// Retirer l'équipement de la liste et passer au suivant
		equipmentIt = equipments.erase(equipmentIt);
	}
	
	IESintonyInterface::global().eventManager().quit();
}

//-----------------------------------------------------------------------------
// class IESintonyEventChannel
//-----------------------------------------------------------------------------
IESintonyEventChannel::IESintonyEventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data(channelData)
{
}

bool IESintonyEventChannel::isDisconnection() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_DISCONNECTION:
		case DEVIO_ACCES_DENIED:
		case DEVIO_NO_CARRIER:
		case DEVIO_LINE_BUSY:
		case DEVIO_NOT_READY:
		case DEVIO_HARDWARE_FAILURE:
			return true;
	}
	
	return false;
}

bool IESintonyEventChannel::isError() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OVERRUN_ERROR:
		case DEVIO_PARITY_ERROR:
		case DEVIO_FRAMING_ERROR:
			return true;
	}
	
	return false;
}

bool IESintonyEventChannel::isOk() const
{
	return data->sStatus.usChannel == DEVIO_OK;
}

void IESintonyEventChannel::process(IESintonyEquipments & equipments)
{
	trace();
	
	// Trouver l'équipement
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.find( IESintonyEquipmentId(
		(const PUCHAR) data.source(),
		data->aucChannelAddress,
		data->aucEquipmentCallAddress ) );
		
	if ( equipmentIt == equipments.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Unexpected channel event");
		return;
	}
	
	DevIOScreenMsg( DEVIO_SCR_BLACK,
		"\n Received from equipment <%s>",
		equipmentIt->second->equipmentAddress().c_str() );
			
	// Faire traiter l'événement par l'équipement
	equipmentIt->second->processEvent(*this);
	
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase(equipmentIt);
}

void IESintonyEventChannel::trace()
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OK:
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK,
				"\n Receiving data from channel <%s>:\n%s",
				data->aucChannelAddress,
				IESintonyFrame::dump( std::string( (PCSTR) data->abyFrame, data->ulNumberOfByte ),
					"   ").c_str() );
			break;
		}
		
		default:
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Receiving status from channel <%s>:\n%s",
				data->aucChannelAddress,
				channelStatusToText(data->sStatus.usChannel) );
		}
	}
}

const char * IESintonyEventChannel::channelStatusToText(USHORT channelStatus)
{
	switch ( channelStatus )
	{
		case DEVIO_OVERRUN_ERROR:		return "OVERRUN_ERROR";
		case DEVIO_PARITY_ERROR:		return "PARITY_ERROR";
		case DEVIO_FRAMING_ERROR:		return "FRAMING_ERROR";
		case DEVIO_INCOMING_CALL:		return "INCOMING_CALL";
		case DEVIO_CONNECTION:			return "CONNECTION";
		case DEVIO_DISCONNECTION:		return "DISCONNECTION";
		case DEVIO_ACCES_DENIED:		return "ACCES_DENIED";
		case DEVIO_NO_CARRIER:			return "NO_CARRIER";
		case DEVIO_LINE_BUSY:			return "LINE_BUSY";
		case DEVIO_NOT_READY:			return "NOT_READY";
		case DEVIO_HARDWARE_FAILURE:	return "HARDWARE_FAILURE";
		default:						return "Unknown";
	}
}

//-----------------------------------------------------------------------------
// class IESintonyEventTimer
//-----------------------------------------------------------------------------
IESintonyEventTimer::IESintonyEventTimer(IESintonyEquipmentId aEquipmentId, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
	, equipmentId(aEquipmentId)
{
}

void IESintonyEventTimer::process(IESintonyEquipments & equipments)
{
	// Trouver l'équipement
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.find(equipmentId);
	if ( equipmentIt == equipments.end() ) return;
	
	// Faire traiter l'événement par l'équipement
	equipmentIt->second->processEvent(*this);
	
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase(equipmentIt);
}

//-----------------------------------------------------------------------------
// class IESintonyEventConnectDisconnect
//-----------------------------------------------------------------------------
IESintonyEventConnectDisconnect::IESintonyEventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_connectRequest(connectRequest)
{
}

void IESintonyEventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

//-----------------------------------------------------------------------------
// class IESintonyEventConnect
//-----------------------------------------------------------------------------
IESintonyEventConnect::IESintonyEventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: IESintonyEventConnectDisconnect(connectRequest)
{
}

void IESintonyEventConnect::process(IESintonyEquipments & equipments)
{
	// Obtenir l'équipement
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.get( IESintonyEquipmentId(
		m_connectRequest->sHeader.aucChannelInterface,
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress ) ).first;
	
	if (!equipmentIt->second->equipmentAddress().empty() &&
		equipmentIt->second->equipmentAddress() != (PCSTR) m_connectRequest->sEquipment[0].aucAddress)
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Channel already used by equipment %s",
			equipmentIt->second->equipmentAddress().c_str() );
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}
	
	equipmentIt->second->startAction( new IESintonyActionConnect(m_connectRequest) );
	
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase(equipmentIt);
}

//-----------------------------------------------------------------------------
// class IESintonyEventDisconnect
//-----------------------------------------------------------------------------
IESintonyEventDisconnect::IESintonyEventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: IESintonyEventConnectDisconnect(connectRequest)
{
}

void IESintonyEventDisconnect::process(IESintonyEquipments & equipments)
{
	// Trouver l'équipement
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.find( IESintonyEquipmentId(
		m_connectRequest->sHeader.aucChannelInterface,
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress ) );
	
	if (equipmentIt == equipments.end() ||
		equipmentIt->second->equipmentAddress() != (PCSTR) m_connectRequest->sEquipment[0].aucAddress)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}
	
	equipmentIt->second->startAction( new IESintonyActionDisconnect(m_connectRequest) );
	
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase(equipmentIt);
}

//-----------------------------------------------------------------------------
// class IESintonyEventReadWriteData
//-----------------------------------------------------------------------------
IESintonyEventReadWriteData::IESintonyEventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: m_readWriteRequest(readWriteRequest)
{
}

void IESintonyEventReadWriteData::process(IESintonyEquipments & equipments)
{
	// Trouver l'équipement
	IESintonyEquipments::EquipmentIterator equipmentIt = equipments.find( IESintonyEquipmentId(
		m_readWriteRequest->sHeader.aucChannelInterface,
		m_readWriteRequest->sHeader.aucChannelAddress,
		m_readWriteRequest->aucEquipmentCallAddress ) );
	
	if (equipmentIt == equipments.end() ||
		equipmentIt->second->equipmentAddress() != (PCSTR) m_readWriteRequest->aucEquipmentAddress)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		clean();
		return;
	}
	
	startAction( *equipmentIt->second.get() );
	
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase(equipmentIt);
}

void IESintonyEventReadWriteData::clean()
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

//-----------------------------------------------------------------------------
// class IESintonyEventReadData
//-----------------------------------------------------------------------------
IESintonyEventReadData::IESintonyEventReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: IESintonyEventReadWriteData(readWriteRequest)
{
}

void IESintonyEventReadData::startAction(IESintonyEquipment & equipment)
{
	equipment.startAction( new IESintonyActionReadData(m_readWriteRequest) );
}

//-----------------------------------------------------------------------------
// class IESintonyEventWriteData
//-----------------------------------------------------------------------------
IESintonyEventWriteData::IESintonyEventWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: IESintonyEventReadWriteData(readWriteRequest)
{
}

void IESintonyEventWriteData::startAction(IESintonyEquipment & equipment)
{
	equipment.startAction( new IESintonyActionWriteData(m_readWriteRequest) );
}
