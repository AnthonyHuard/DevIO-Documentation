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
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxEvents.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionQuit.h"
#include "DevIOIEPeraxActionConnect.h"
#include "DevIOIEPeraxActionDisconnect.h"
#include "DevIOIEPeraxActionIncomingCall.h"
#include "DevIOIEPeraxActionReadData.h"
#include "DevIOIEPeraxActionWriteData.h"
#include "DevIOIEPeraxActionReadTime.h"
#include "DevIOIEPeraxActionWriteTime.h"
#include "DevIOIEPeraxActionHistorical.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEvent
//-----------------------------------------------------------------------------
DevIOIEPeraxEvent::DevIOIEPeraxEvent()
{
}

DevIOIEPeraxEvent::~DevIOIEPeraxEvent()
{
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventQuit
//-----------------------------------------------------------------------------
DevIOIEPeraxEventQuit::DevIOIEPeraxEventQuit()
{
}

VOID DevIOIEPeraxEventQuit::process(DevIOIEPeraxEquipments & equipments)
{
	// Pour chaque équipement connecté
	DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while (	equipmentIt != equipments.end() )
	{
		// Commencer une action d'arret de l'interface équipement
		const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).startAction( new DevIOIEPeraxActionQuit() );

		if ( equipmentIt->mustBeDeleted() )
		{
			// Retirer l'équipement de la liste et passer au suivant
			equipmentIt = equipments.erase(equipmentIt);
		}
		else
		{
			// Passer à l'équipement suivant
			++equipmentIt;
		}
	}

	// Positionner l'indicateur de demande d'arret du thread eventProcessing
	equipments.quit();
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventModbus
//-----------------------------------------------------------------------------
DevIOIEPeraxEventModbus::DevIOIEPeraxEventModbus(PDEVIOIEDLLSENDRECEIVE psReceive)
	: m_pModbusEvent( 0 )
{	
	size_t s = sizeof( DEVIOIEDLLSENDRECEIVE );
	if ( psReceive->usPDULen > MODBUS_MAX_BYTES_EXTENDED_PDU )
		s += ( psReceive->usPDULen - MODBUS_MAX_BYTES_EXTENDED_PDU );

	m_pModbusEvent = reinterpret_cast<PDEVIOIEDLLSENDRECEIVE>( new CHAR[s] );

	memcpy( m_pModbusEvent, psReceive, s );
}

DevIOIEPeraxEventModbus::~DevIOIEPeraxEventModbus()
{
	if ( m_pModbusEvent ) delete reinterpret_cast<CHAR *>( m_pModbusEvent );
}

VOID DevIOIEPeraxEventModbus::process(DevIOIEPeraxEquipments & equipments)
{
	if ( m_pModbusEvent->sStatus.usChannel == DEVIO_DISCONNECTION && reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) == 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n unsollicited disconnection from %s", (PSZ)m_pModbusEvent->aucEquipmentCallAddress );

		// Ne pas supprimer l'équipement de la liste pour pouvoir traiter les trames.
		// Attendre la requête venant du serveur.
		//processDisconnection( equipments );
		// Trouver l'équipement
		DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = equipments.find(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress,
			m_pModbusEvent->aucEquipmentCallAddress
			);

		if ( equipmentIt != equipments.end() )
		{
			const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).processEvent( m_pModbusEvent );
		}

		// Déconnexion du canal: on fait suivre au serveur qui procède à la déconnexion de tous les
		// équipements connectés au sens du protocole, sur ce canal
		DevIOReqUnsollicitedCall(	(PSZ)DevIOIEPeraxInterface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
									(PSZ)m_pModbusEvent->aucChannelInterface,
									(PSZ)m_pModbusEvent->aucChannelAddress,
									"",
									(PSZ)m_pModbusEvent->aucEquipmentCallAddress );
	}
	else if ( m_pModbusEvent->aucEquipmentAddress[0] != '\0' && ( reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) & 0x80000000 ) == 0 )
	{
		// C'est un événement propre à un dialogue en cours avec un équipement esclave

		// Trouver l'équipement
		DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = equipments.find(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress,
			m_pModbusEvent->aucEquipmentCallAddress
			);

		if ( equipmentIt == equipments.end() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected modbus event for an unconnected equipment");
			return;
		}

		if (equipmentIt->socket() == 0)
			const_cast<DevIOIEPeraxEquipment&>(*equipmentIt).socket(m_pModbusEvent->ulControlFlag);

		// Event treatment or processing by the equipment	
		//Process of getting response data from device and out put the response data to the screen
		const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).processEvent( m_pModbusEvent );
		//End Process of getting response data from device and out put the response data to the screen	
		
		// remove the equipment from the list
		if ( equipmentIt->mustBeDeleted() ) 
			equipments.erase(equipmentIt);
	}
	else if ( m_pModbusEvent->sStatus.usChannel == DEVIO_INCOMING_CALL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n processIncomingCall(equipments);");
		//Connection
		processIncomingCall(equipments);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unknown modbus event");
	}
}

VOID DevIOIEPeraxEventModbus::processIncomingCall(DevIOIEPeraxEquipments & equipments)
{
	// C'est un événement propre à un dialogue avec un équipement maître

	// Obtenir l'équipement maître pour ce canal
	std::ostringstream	equipmentAddress;
	equipmentAddress << "?incomingCall" << equipments.incomingCallCounter();
	DevIOIEPeraxEquipments::GetEquipmentResult getResult = equipments.get(
		m_pModbusEvent->aucChannelInterface,
		m_pModbusEvent->aucChannelAddress,
		(PUCHAR)equipmentAddress.str().c_str(),
		(PUCHAR) ""
		);

	DevIOIEPeraxEquipments::EquipmentIterator incomingEquipmentIt = getResult.first;
	const_cast<DevIOIEPeraxEquipment&>( *incomingEquipmentIt ).startAction( new DevIOIEPeraxActionIncomingCall() );	

}

VOID DevIOIEPeraxEventModbus::processDisconnection(DevIOIEPeraxEquipments & equipments)
{
	DevIOIEPeraxEquipments::GetEquipmentResult getResult = equipments.get(
		m_pModbusEvent->aucChannelInterface,
		m_pModbusEvent->aucChannelAddress,
		m_pModbusEvent->aucEquipmentAddress,
		m_pModbusEvent->aucEquipmentCallAddress
		);

	DevIOIEPeraxEquipments::EquipmentIterator incomingEquipmentIt = getResult.first;

	const_cast<DevIOIEPeraxEquipment&>( *incomingEquipmentIt ).startAction( new DevIOIEPeraxActionDisconnect(0,0) );

	// Retirer l'équipement de la liste
	if ( incomingEquipmentIt->mustBeDeleted() )
		equipments.erase(incomingEquipmentIt);
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventConnectDisconnect
//-----------------------------------------------------------------------------
DevIOIEPeraxEventConnectDisconnect::DevIOIEPeraxEventConnectDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest(connectRequest)
{
}

VOID DevIOIEPeraxEventConnectDisconnect::clean()
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
}

VOID DevIOIEPeraxEventConnectDisconnect::process(DevIOIEPeraxEquipments & equipments)
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		switch ( m_connectRequest->sIoCtrl.usClass )
		{			
			case DEVIO_CNX:
			{							
				// Obtenir l'équipement
				DevIOIEPeraxEquipments::GetEquipmentResult getResult = equipments.get(
					m_connectRequest->sHeader.aucChannelInterface,
					m_connectRequest->sHeader.aucChannelAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress
					);

				DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = getResult.first;			
				if ( !getResult.second && equipmentIt->incomingConnection() )
				{
					// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
					const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).updateEquipmentAddress(m_connectRequest->sEquipment[usEquipmentIndex].aucAddress);
				}

				const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).setHandle( m_connectRequest->sEquipment[usEquipmentIndex].hHandle );
				// Start a connection
				const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).startAction( new DevIOIEPeraxActionConnect(m_connectRequest, usEquipmentIndex) );			
				break;
			}
 
			case DEVIO_DISCNX:
			{
				// Trouver l'équipement
				DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = equipments.find(
					m_connectRequest->sHeader.aucChannelInterface,
					m_connectRequest->sHeader.aucChannelAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress
					);

				if ( equipmentIt == equipments.end() )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
					m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					break;
				}

				// Commencer une action de déconnexion
				const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ).startAction( new DevIOIEPeraxActionDisconnect(m_connectRequest, usEquipmentIndex) );

				// Retirer l'équipement de la liste
				if ( equipmentIt->mustBeDeleted() ) equipments.erase(equipmentIt);

				break;
			}

			default:
				DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
				m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
		}
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventDataAccess
//-----------------------------------------------------------------------------
VOID DevIOIEPeraxEventDataAccess::process(DevIOIEPeraxEquipments & equipments)
{

/////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////

	// Trouver l'équipement
	DevIOIEPeraxEquipments::EquipmentIterator equipmentIt = findEquipment(equipments);

	if ( equipmentIt == equipments.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		clean();
		return;
	}

	// Start a data access
	startAction( const_cast<DevIOIEPeraxEquipment&>( *equipmentIt ) );

	// 	Remove the equipment list
	if ( equipmentIt->mustBeDeleted() ) equipments.erase(equipmentIt);
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventReadWriteData
//-----------------------------------------------------------------------------
DevIOIEPeraxEventReadWriteData::DevIOIEPeraxEventReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
{
}

VOID DevIOIEPeraxEventReadWriteData::clean()
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_EQUIPMENT_DISCONNECTION;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEventReadWriteData::findEquipment(
	DevIOIEPeraxEquipments & equipments
	)
{
	return equipments.find(
		m_readWriteRequest->sHeader.aucChannelInterface,
		m_readWriteRequest->sHeader.aucChannelAddress,
		m_readWriteRequest->aucEquipmentAddress,
		m_readWriteRequest->aucEquipmentCallAddress
		);
}

VOID DevIOIEPeraxEventReadWriteData::startAction(DevIOIEPeraxEquipment & equipment)
{
	// Commencer une action de lecture ou d'écriture de données
	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:				
			equipment.startAction( new DevIOIEPeraxActionReadData(m_readWriteRequest) );
			break;

		case DEVIO_RID_WRITE:
			equipment.startAction( new DevIOIEPeraxActionWriteData(m_readWriteRequest) );
			break;
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventReadWriteTime
//-----------------------------------------------------------------------------
DevIOIEPeraxEventReadWriteTime::DevIOIEPeraxEventReadWriteTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
{
}

VOID DevIOIEPeraxEventReadWriteTime::clean()
{
	m_timeRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_timeRequest->sTime );
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEventReadWriteTime::findEquipment(
	DevIOIEPeraxEquipments & equipments
	)
{
	return equipments.find(
		m_timeRequest->sHeader.aucChannelInterface,
		m_timeRequest->sHeader.aucChannelAddress,
		m_timeRequest->aucEquipmentAddress,
		m_timeRequest->aucEquipmentCallAddress
		);
}

VOID DevIOIEPeraxEventReadWriteTime::startAction(DevIOIEPeraxEquipment & equipment)
{
	// Commencer une action de lecture ou d'écriture de l'heure équipement
	switch ( m_timeRequest.rid() )
	{
		case DEVIO_RID_READ_DAYTIME:
			equipment.startAction( new DevIOIEPeraxActionReadTime(m_timeRequest) );
			break;

		case DEVIO_RID_WRITE_DAYTIME:
			equipment.startAction( new DevIOIEPeraxActionWriteTime(m_timeRequest) );
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
			m_timeRequest->usState = DEVIO_NOT_SUPPORTED;
			DevIOGetTime( &m_timeRequest->sTime );
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxEventHistorical
//-----------------------------------------------------------------------------
DevIOIEPeraxEventHistorical::DevIOIEPeraxEventHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_historicalRequest(historicalRequest)
{
}

VOID DevIOIEPeraxEventHistorical::clean()
{
	m_historicalRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_historicalRequest->sTime );
}

DevIOIEPeraxEquipments::EquipmentIterator DevIOIEPeraxEventHistorical::findEquipment(
	DevIOIEPeraxEquipments & equipments
	)
{
	return equipments.find(
		m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentCallAddress
		);
}

VOID DevIOIEPeraxEventHistorical::startAction(DevIOIEPeraxEquipment & equipment)
{
	// Commencer une action de lecture d'historique
	equipment.startAction( new DevIOIEPeraxActionHistorical(m_historicalRequest) );
}

