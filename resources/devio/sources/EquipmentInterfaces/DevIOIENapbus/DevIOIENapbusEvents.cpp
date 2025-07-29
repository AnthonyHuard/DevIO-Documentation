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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4503 4275 4251 )
#endif

#include "DevIOIENapbusEvents.h"
#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionQuit.h"
#include "DevIOIENapbusActionIncomingCall.h"
#include "DevIOIENapbusActionConnect.h"
#include "DevIOIENapbusActionDisconnect.h"
#include "DevIOIENapbusActionReadData.h"
#include "DevIOIENapbusActionWriteData.h"
#include "DevIOIENapbusActionReadTime.h"
#include "DevIOIENapbusActionWriteTime.h"
#include "DevIOIENapbusActionHistorical.h"
#include "DevIOIENapbusActionReadFile.h"
#include "DevIOIENapbusActionWriteFile.h"
#include "DevIOIENapbusActionDiscovery.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusEvent
//-----------------------------------------------------------------------------
DevIOIENapbusEvent::DevIOIENapbusEvent()
{
}

DevIOIENapbusEvent::~DevIOIENapbusEvent()
{
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventQuit
//-----------------------------------------------------------------------------
DevIOIENapbusEventQuit::DevIOIENapbusEventQuit()
{
}

VOID DevIOIENapbusEventQuit::process(DevIOIENapbusEquipments & equipments)
{
	// Pour chaque équipement connecté
	DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while (	equipmentIt != equipments.end() )
	{
		// Retirer l'équipement de la liste et passer au suivant
		equipmentIt = equipments.erase(equipmentIt);
	}

	// Positionner l'indicateur de demande d'arret du thread eventProcessing
	equipments.quit();
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventModbus
//-----------------------------------------------------------------------------
DevIOIENapbusEventModbus::DevIOIENapbusEventModbus(PDevIOIENapbusSendReceive psReceive)
	: m_pModbusEvent( new DevIOIENapbusSendReceive )
{
	*m_pModbusEvent = *psReceive;
}

DevIOIENapbusEventModbus::~DevIOIENapbusEventModbus()
{
	delete m_pModbusEvent;
}

VOID DevIOIENapbusEventModbus::process(DevIOIENapbusEquipments & equipments)
{
	if ( m_pModbusEvent->aucEquipmentAddress[0] != '\0' )
	{
		// Acquittement d'une requête par le canal

		// Trouver l'équipement
		EquipmentId id( m_pModbusEvent->aucChannelInterface,
						m_pModbusEvent->aucChannelAddress,
						m_pModbusEvent->aucEquipmentAddress,
						m_pModbusEvent->aucEquipmentCallAddress);

		DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.find(id);
	

		if ( equipmentIt == equipments.end() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected modbus event for an unconnected equipment");
			return;
		}

		// Faire traiter l'événement par l'équipement
		equipmentIt->second.processEvent( m_pModbusEvent );

		// Retirer l'équipement de la liste
		if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);
	}
	else
	{
		// Connexion entrante
		processIncomingCall(equipments);
	}
}

VOID DevIOIENapbusEventModbus::processIncomingCall(DevIOIENapbusEquipments & equipments)
{
	// Obtenir l'équipement maître pour ce canal
	EquipmentId id( m_pModbusEvent->aucChannelInterface,
					m_pModbusEvent->aucChannelAddress,
					(PUCHAR) "",
					(PUCHAR) ""
				  );

	DevIOIENapbusEquipments::EquipmentIterator incomingEquipmentIt = equipments.find(id);

	if ( incomingEquipmentIt == equipments.end() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Incoming call canceled on channel %s - %s",
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress );
		return;
	}

	// Faire traiter l'événement par l'équipement
	incomingEquipmentIt->second.processEvent( m_pModbusEvent );

	if ( incomingEquipmentIt->second.incomingConnection() )
	{
		// Réenregistrer l'équipement entrant sous sa nouvelle adresse:

		// Enlever l'équipement entrant enregistré sans adresse de la liste
		DevIOIENapbusEquipment incomingEquipment(incomingEquipmentIt->second);
		equipments.erase(incomingEquipmentIt);

		// Verifier que l'équipement n'est pas déja connecté sur un autre canal
		DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.begin();

		while ( equipmentIt != equipments.end() )
		{
			if ( equipmentIt->second.equipmentAddress() == incomingEquipment.equipmentAddress() )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n Incoming call from an equipment already connected on channel %s - %s",
					equipmentIt->second.channelInterface().c_str(),
					equipmentIt->second.channelAddress().c_str() );

				// Avertir le serveur DevIO de la déconnexion non sollicité de l'équipement
				DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Sending DEVIO_RID_UNSOLLICITED_DISCONNECTION");

				USHORT usErreur = DevIOReqUnsollicitedCall(
					(PSZ) DevIOIENapbusInterface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
					(PSZ) equipmentIt->second.channelInterface().c_str(),
					(PSZ) equipmentIt->second.channelAddress().c_str(),
					(PSZ) equipmentIt->second.equipmentAddress().c_str(),
					"" );
				if ( usErreur != DEVIO_OK )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Error %s in DevIOReqUnsollicitedCall(DEVIO_RID_UNSOLLICITED_DISCONNECTION)",
						DevIOStatus2Text((e_DEVIO_Status) usErreur) );
				}

				// Retirer l'équipement de la liste
				equipments.erase(equipmentIt);

				break;
			}

			++equipmentIt;
		}

		// Ajouter l'équipement entrant sous sa nouvelle adresse
		incomingEquipmentIt = equipments.get(incomingEquipment).first;

		USHORT usErreur = DevIOReqUnsollicitedCall(
			(PSZ) DevIOIENapbusInterface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_CONNECTION, 
			(PSZ) incomingEquipmentIt->second.channelInterface().c_str(),
			(PSZ) incomingEquipmentIt->second.channelAddress().c_str(),
			(PSZ) incomingEquipmentIt->second.equipmentAddress().c_str(),
			""
			);
		if ( usErreur != DEVIO_OK )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION)",
				DevIOStatus2Text((e_DEVIO_Status) usErreur) );
			return;
		}
	}
	else
	{
		// Retirer l'équipement de la liste
		if ( incomingEquipmentIt->second.mustBeDeleted() ) equipments.erase(incomingEquipmentIt);
	}
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventChannel
//-----------------------------------------------------------------------------
DevIOIENapbusEventChannel::DevIOIENapbusEventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data(channelData)
{
}

VOID DevIOIENapbusEventChannel::process(DevIOIENapbusEquipments & equipments)
{
	trace();

	if ( isDisconnection() )
	{
		closeChannel();
		disconnectAllChannelEquipments(equipments);
	}
	else if ( isIncomingCall() )
	{
		closeChannel();
		disconnectAllChannelEquipments(equipments);
		createIncomingCallEquipment(equipments);

		DevIOIENapbusInterface::global().connectedChannels().processEvent(*this);
	}
	else
	{
		DevIOIENapbusInterface::global().connectedChannels().processEvent(*this);
	}
}

bool DevIOIENapbusEventChannel::isOk() const
{
	return data->sStatus.usChannel == DEVIO_OK;
}

bool DevIOIENapbusEventChannel::isIncomingCall() const
{
	return data->sStatus.usChannel == DEVIO_INCOMING_CALL;
}

bool DevIOIENapbusEventChannel::isDisconnection() const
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

bool DevIOIENapbusEventChannel::isError() const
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

const char * DevIOIENapbusEventChannel::statusToText(USHORT status)
{
	switch ( status )
	{
		case DEVIO_OVERRUN_ERROR:		return "DEVIO_OVERRUN_ERROR";
		case DEVIO_PARITY_ERROR:		return "DEVIO_PARITY_ERROR";
		case DEVIO_FRAMING_ERROR:		return "DEVIO_FRAMING_ERROR";
		case DEVIO_INCOMING_CALL:		return "DEVIO_INCOMING_CALL";
		case DEVIO_CONNECTION:			return "DEVIO_CONNECTION";
		case DEVIO_DISCONNECTION:		return "DEVIO_DISCONNECTION";
		case DEVIO_ACCES_DENIED:		return "DEVIO_ACCES_DENIED";
		case DEVIO_NO_CARRIER:			return "DEVIO_NO_CARRIER";
		case DEVIO_LINE_BUSY:			return "DEVIO_LINE_BUSY";
		case DEVIO_NOT_READY:			return "DEVIO_NOT_READY";
		case DEVIO_HARDWARE_FAILURE:	return "DEVIO_HARDWARE_FAILURE";
		default:						return "Unknown";
	}
}

void DevIOIENapbusEventChannel::trace()
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OK:
		{
			DevIOScreenMsg( DEVIO_SCR_BLACK,
				"\n Receiving data from channel %s - %s:\n%s",
				data.source(),
				data->aucChannelAddress,
				DevIOIENapbusChannel::dump( std::string( (PCSTR) data->abyFrame, data->ulNumberOfByte ),
					"   ").c_str() );
			break;
		}
		
		default:
		{
			DevIOScreenMsg( DEVIO_SCR_RED,
				"\n Receiving status from channel %s - %s: %s",
				data.source(),
				data->aucChannelAddress,
				statusToText(data->sStatus.usChannel) );
		}
	}
}

bool DevIOIENapbusEventChannel::closeChannel()
{
	return DevIOIENapbusInterface::global().connectedChannels().erase(
		DevIOIENapbusChannelId(data.source(), data->aucChannelAddress, data->aucEquipmentCallAddress) );
}

void DevIOIENapbusEventChannel::disconnectAllChannelEquipments(DevIOIENapbusEquipments & equipments)
{
	DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.begin();

	while ( equipmentIt != equipments.end() )
	{
		if (equipmentIt->second.channelInterface() == data.source() &&
			equipmentIt->second.channelAddress() == (PCSTR) data->aucChannelAddress)
		{
			if ( !equipmentIt->second.equipmentAddress().empty() )
			{
				// Avertir le serveur DevIO de la déconnexion non sollicité de l'équipement
				DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Sending DEVIO_RID_UNSOLLICITED_DISCONNECTION");

				USHORT usErreur = DevIOReqUnsollicitedCall(
					(PSZ) DevIOIENapbusInterface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
					(PSZ) equipmentIt->second.channelInterface().c_str(),
					(PSZ) equipmentIt->second.channelAddress().c_str(),
					(PSZ) equipmentIt->second.equipmentAddress().c_str(),
					"" );
				if ( usErreur != DEVIO_OK )
				{
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Error %s in DevIOReqUnsollicitedCall(DEVIO_RID_UNSOLLICITED_DISCONNECTION)",
						DevIOStatus2Text((e_DEVIO_Status) usErreur) );
				}
			}

			// Retirer l'équipement de la liste
			equipmentIt = equipments.erase(equipmentIt);
		}
		else
		{
			++equipmentIt;
		}
	}
}

void DevIOIENapbusEventChannel::createIncomingCallEquipment(DevIOIENapbusEquipments & equipments)
{
	EquipmentId id((PUCHAR)data.source(),
		(PUCHAR)data->aucChannelAddress,
		(PUCHAR) "",
		(PUCHAR) ""
		);

	DevIOIENapbusEquipments::EquipmentIterator incomingEquipmentIt = equipments.get(id).first;

	incomingEquipmentIt->second.startAction( new DevIOIENapbusActionIncomingCall() );
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventTimer
//-----------------------------------------------------------------------------
DevIOIENapbusEventTimer::DevIOIENapbusEventTimer(const DevIOIENapbusChannelId & aChannelId, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
	, channelId(aChannelId)
{
}

VOID DevIOIENapbusEventTimer::process(DevIOIENapbusEquipments & equipments)
{
	DevIOIENapbusInterface::global().connectedChannels().processEvent(*this);
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventConnectDisconnect
//-----------------------------------------------------------------------------
DevIOIENapbusEventConnectDisconnect::DevIOIENapbusEventConnectDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest(connectRequest)
{
}

VOID DevIOIENapbusEventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

VOID DevIOIENapbusEventConnectDisconnect::process(DevIOIENapbusEquipments & equipments)
{
	if ( m_connectRequest->usNumberOfEquipment != 1 )
	{
		m_connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( m_connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			// Verifier qu'il n'y a pas de connexion entrante en cours sur le canal
			EquipmentId id(m_connectRequest->sHeader.aucChannelInterface,
				m_connectRequest->sHeader.aucChannelAddress,
				(PUCHAR) "",
				(PUCHAR) ""
				);

			DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.find(id);

			if ( equipmentIt != equipments.end() )
			{
				DevIOScreenMsg( DEVIO_SCR_RED,
					"\n Incoming call pending on channel %s - %s, connection refused",
					equipmentIt->second.channelInterface().c_str(),
					equipmentIt->second.channelAddress().c_str() );
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				return;
			}

			// Verifier que l'équipement n'est pas déja connecté sur un autre canal
			equipmentIt = equipments.begin();

			while ( equipmentIt != equipments.end() )
			{
				if ( equipmentIt->second.equipmentAddress() == (PCSTR) m_connectRequest->sEquipment[0].aucAddress )
				{
					if (equipmentIt->second.channelInterface() != (PCSTR) m_connectRequest->sHeader.aucChannelInterface ||
						equipmentIt->second.channelAddress() != (PCSTR) m_connectRequest->sHeader.aucChannelAddress)
					{
						DevIOScreenMsg( DEVIO_SCR_RED,
							"\n Equipment already connected on channel %s - %s, connection refused",
							equipmentIt->second.channelInterface().c_str(),
							equipmentIt->second.channelAddress().c_str() );
						m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
						return;
					}
				}

				++equipmentIt;
			}

			// Obtenir l'équipement
			EquipmentId id2(m_connectRequest->sHeader.aucChannelInterface,
				m_connectRequest->sHeader.aucChannelAddress,
				m_connectRequest->sEquipment[0].aucAddress,
				m_connectRequest->sEquipment[0].aucEquipmentCallAddress
				);

			equipmentIt = equipments.get(id2).first;

			if ( equipmentIt->second.incomingConnection() )
			{
				// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
				equipmentIt->second.updateEquipmentCallAddress(m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
			}

			// Commencer une action de connexion
			equipmentIt->second.startAction( new DevIOIENapbusActionConnect(equipments, m_connectRequest) );

			// Retirer l'équipement de la liste
			if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);

			break;
		}

		case DEVIO_DISCNX:
		{
			// Trouver l'équipement

			EquipmentId id(m_connectRequest->sHeader.aucChannelInterface,
				m_connectRequest->sHeader.aucChannelAddress,
				m_connectRequest->sEquipment[0].aucAddress,
				m_connectRequest->sEquipment[0].aucEquipmentCallAddress
				);


			DevIOIENapbusEquipments::EquipmentIterator equipmentIt = equipments.find(id);

			if ( equipmentIt == equipments.end() )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				break;
			}

			// Commencer une action de déconnexion
			equipmentIt->second.startAction( new DevIOIENapbusActionDisconnect(m_connectRequest) );

			// Retirer l'équipement de la liste
			if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);

			break;
		}

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventDataAccess
//-----------------------------------------------------------------------------
VOID DevIOIENapbusEventDataAccess::process(DevIOIENapbusEquipments & equipments)
{
	// Trouver l'équipement
	DevIOIENapbusEquipments::EquipmentIterator equipmentIt = findEquipment(equipments);

	if ( equipmentIt == equipments.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		clean();
		return;
	}

	// Commencer une action d'acces aux données
	startAction( equipmentIt->second );

	// Retirer l'équipement de la liste
	if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventReadWriteData
//-----------------------------------------------------------------------------
DevIOIENapbusEventReadWriteData::DevIOIENapbusEventReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
{
}

VOID DevIOIENapbusEventReadWriteData::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEventReadWriteData::findEquipment(
	DevIOIENapbusEquipments & equipments
	)
{
	EquipmentId id(m_readWriteRequest->sHeader.aucChannelInterface,
		m_readWriteRequest->sHeader.aucChannelAddress,
		m_readWriteRequest->aucEquipmentAddress,
		m_readWriteRequest->aucEquipmentCallAddress);


	return equipments.find(id);
}

VOID DevIOIENapbusEventReadWriteData::startAction(DevIOIENapbusEquipment & equipment)
{
	// Commencer une action de lecture ou d'écriture de données
	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:
			equipment.startAction( new DevIOIENapbusActionReadData(m_readWriteRequest) );
			break;

		case DEVIO_RID_WRITE:
			equipment.startAction( new DevIOIENapbusActionWriteData(m_readWriteRequest) );
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
			setState( DEVIO_NOT_SUPPORTED );
	}
}

VOID DevIOIENapbusEventReadWriteData::setState(USHORT usState)
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventReadWriteTime
//-----------------------------------------------------------------------------
DevIOIENapbusEventReadWriteTime::DevIOIENapbusEventReadWriteTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
{
}

VOID DevIOIENapbusEventReadWriteTime::clean()
{
	m_timeRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_timeRequest->sTime );
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEventReadWriteTime::findEquipment(
	DevIOIENapbusEquipments & equipments
	)
{
	EquipmentId id(m_timeRequest->sHeader.aucChannelInterface,
		m_timeRequest->sHeader.aucChannelAddress,
		m_timeRequest->aucEquipmentAddress,
		m_timeRequest->aucEquipmentCallAddress
		);

	return equipments.find(id);
}

VOID DevIOIENapbusEventReadWriteTime::startAction(DevIOIENapbusEquipment & equipment)
{
	// Commencer une action de lecture ou d'écriture de l'heure équipement
	switch ( m_timeRequest.rid() )
	{
		case DEVIO_RID_READ_DAYTIME:
			equipment.startAction( new DevIOIENapbusActionReadTime(m_timeRequest) );
			break;

		case DEVIO_RID_WRITE_DAYTIME:
			equipment.startAction( new DevIOIENapbusActionWriteTime(m_timeRequest) );
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
			m_timeRequest->usState = DEVIO_NOT_SUPPORTED;
			DevIOGetTime( &m_timeRequest->sTime );
	}
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventHistorical
//-----------------------------------------------------------------------------
DevIOIENapbusEventHistorical::DevIOIENapbusEventHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_historicalRequest(historicalRequest)
{
}

VOID DevIOIENapbusEventHistorical::clean()
{
	m_historicalRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_historicalRequest->sTime );
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEventHistorical::findEquipment(
	DevIOIENapbusEquipments & equipments
	)
{
	EquipmentId id(m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentCallAddress
		);


	return equipments.find(id);

}

VOID DevIOIENapbusEventHistorical::startAction(DevIOIENapbusEquipment & equipment)
{
	// Commencer une action de lecture d'historique
	equipment.startAction( new DevIOIENapbusActionHistorical(m_historicalRequest) );
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventReadWriteFile
//-----------------------------------------------------------------------------
DevIOIENapbusEventReadWriteFile::DevIOIENapbusEventReadWriteFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: m_fileRequest(fileRequest)
{
}

VOID DevIOIENapbusEventReadWriteFile::clean()
{
	m_fileRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_fileRequest->sTime );
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEventReadWriteFile::findEquipment(
	DevIOIENapbusEquipments & equipments
	)
{
	EquipmentId id(m_fileRequest->sHeader.aucChannelInterface,
		m_fileRequest->sHeader.aucChannelAddress,
		m_fileRequest->aucEquipmentAddress,
		m_fileRequest->aucEquipmentCallAddress
		);


	return equipments.find(id);
}

VOID DevIOIENapbusEventReadWriteFile::startAction(DevIOIENapbusEquipment & equipment)
{
	// Commencer une action de lecture ou d'écriture de données
	switch ( m_fileRequest->sFile.usIoCtrl )
	{
		case DEVIO_UNLOAD:
			equipment.startAction( new DevIOIENapbusActionReadFile(m_fileRequest) );
			break;

		case DEVIO_LOAD:
			equipment.startAction( new DevIOIENapbusActionWriteFile(m_fileRequest) );
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
			m_fileRequest->usState = DEVIO_NOT_SUPPORTED;
			DevIOGetTime( &m_fileRequest->sTime );
	}
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusEventDiscovery
//-----------------------------------------------------------------------------
DevIOIENapbusEventDiscovery::DevIOIENapbusEventDiscovery(
	DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
	)
	: m_discoveryRequest(discoveryRequest)
{
}

VOID DevIOIENapbusEventDiscovery::clean()
{
	DevIOIENapbusDiscoveredEquipment(m_discoveryRequest).setState(DEVIO_EQUIPMENT_DISCONNECTION);
}

DevIOIENapbusEquipments::EquipmentIterator DevIOIENapbusEventDiscovery::findEquipment(
	DevIOIENapbusEquipments & equipments
	)
{
	EquipmentId id(m_discoveryRequest->sHeader.aucChannelInterface,
		m_discoveryRequest->sHeader.aucChannelAddress,
		m_discoveryRequest->aucEquipmentAddress,
		m_discoveryRequest->aucEquipmentCallAddress
		);


	return equipments.find(id);
}

VOID DevIOIENapbusEventDiscovery::startAction(DevIOIENapbusEquipment & equipment)
{
	// Commencer une action d'auto-découverte
	equipment.startAction( new DevIOIENapbusActionDiscovery(m_discoveryRequest) );
}
