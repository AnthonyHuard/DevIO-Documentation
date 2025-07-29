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
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEModbusEvents.h"
#include "DevIOIEModbusInterface.h"
#include "DevIOIEModbusActionQuit.h"
#include "DevIOIEModbusActionConnect.h"
#include "DevIOIEModbusActionDisconnect.h"
#include "DevIOIEModbusActionUnsolicitedDisconnect.h"
#include "DevIOIEModbusActionIncomingCall.h"
#include "DevIOIEModbusActionReadData.h"
#include "DevIOIEModbusActionWriteData.h"
#include "DevIOIEModbusActionHistorical.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusEvent
//-----------------------------------------------------------------------------
DevIOIEModbusEvent::DevIOIEModbusEvent()
{
}

DevIOIEModbusEvent::~DevIOIEModbusEvent()
{
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEventQuit
//-----------------------------------------------------------------------------
DevIOIEModbusEventQuit::DevIOIEModbusEventQuit()
{
}

VOID DevIOIEModbusEventQuit::process(DevIOIEModbusEquipments & equipments)
{
	// Pour chaque équipement connecté
	DevIOIEModbusEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while (	equipmentIt != equipments.end() )
	{
		// Commencer une action d'arret de l'interface équipement
		equipmentIt->second.startAction( new DevIOIEModbusActionQuit() );

		if ( equipmentIt->second.mustBeDeleted() )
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
// class DevIOIEModbusEventTimer
//-----------------------------------------------------------------------------
VOID DevIOIEModbusEventTimer::process(DevIOIEModbusEquipments & equipments)
{
	DevIOIEModbusEquipments::EquipmentIterator eqi;
	for ( eqi = equipments.begin(); eqi != equipments.end(); ++eqi )
	{
		eqi->second.processTimerEvent();
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEventModbus
//-----------------------------------------------------------------------------
DevIOIEModbusEventModbus::DevIOIEModbusEventModbus(PDEVIOIEDLLSENDRECEIVE psReceive)
	: m_pModbusEvent( 0 )
{
	size_t s = sizeof( DEVIOIEDLLSENDRECEIVE );
	if ( psReceive->usPDULen > MODBUS_MAX_BYTES_EXTENDED_PDU )
		s += ( psReceive->usPDULen - MODBUS_MAX_BYTES_EXTENDED_PDU );

	m_pModbusEvent = reinterpret_cast<PDEVIOIEDLLSENDRECEIVE>( new char[s] );

	memcpy( m_pModbusEvent, psReceive, s );
}

DevIOIEModbusEventModbus::~DevIOIEModbusEventModbus()
{
	if ( m_pModbusEvent ) delete reinterpret_cast<char *>( m_pModbusEvent );
}

VOID DevIOIEModbusEventModbus::process(DevIOIEModbusEquipments & equipments)
{
	if ( m_pModbusEvent->sStatus.usChannel == DEVIO_DISCONNECTION && reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) == 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n unsollicited disconnection from %s <%s><%s>",
											(PSZ)m_pModbusEvent->aucEquipmentCallAddress,
											(PSZ)m_pModbusEvent->aucChannelInterface,
											(PSZ)m_pModbusEvent->aucChannelAddress );

		// Ne pas supprimer l'équipement de la liste pour pouvoir traiter les trames.
		// Attendre la requête venant du serveur.
		//processDisconnection( equipments );

		bool processed = false;
		DevIOIEModbusEquipments::EquipmentIterator equipmentIt = equipments.begin();
		while (equipmentIt != equipments.end())
		{
			if (equipmentIt->second.channelInterface() != (PSZ)m_pModbusEvent->aucChannelInterface ||
				equipmentIt->second.channelAddress() != (PSZ)m_pModbusEvent->aucChannelAddress ||
				equipmentIt->second.equipmentCallAddress() != (PSZ)m_pModbusEvent->aucEquipmentCallAddress )
			{
				++equipmentIt;
				continue;
			}

			// Faire traiter l'événement par l'équipement
			equipmentIt->second.startAction( new DevIOIEModbusActionUnsolicitedDisconnect() );

			// Retirer l'équipement de la liste
			DevIOIEModbusEquipments::EquipmentIterator ei = equipmentIt++;
			if ( ei->second.mustBeDeleted() ) equipments.erase(ei);

			processed = true;
		}

		if ( !processed )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected modbus event for an unconnected equipment");
			return;
		}
	}
	else if ( m_pModbusEvent->aucEquipmentAddress[0] != '\0' && ( reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) & 0x80000000 ) == 0 )
	{
		// C'est un événement propre à un dialogue en cours avec un équipement esclave

		// Trouver l'équipement
		DevIOIEModbusEquipments::EquipmentIterator equipmentIt = equipments.find(EquipmentId(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress,
			m_pModbusEvent->aucEquipmentCallAddress)
			);

		if ( equipmentIt == equipments.end() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected modbus event for an unconnected equipment");
			return;
		}

		if (equipmentIt->second.socket() == 0)
			equipmentIt->second.socket(m_pModbusEvent->ulControlFlag);

		// Faire traiter l'événement par l'équipement
		equipmentIt->second.processEvent( m_pModbusEvent );

		// Retirer l'équipement de la liste
		if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);
	}
	else if ( m_pModbusEvent->sStatus.usChannel == DEVIO_OK )
	{
		// Connexion entrante
		if (!DevIOIEModbusInterface::global().doCallback())
		{
			processIncomingCall(equipments);
		}
	}
	else if ( m_pModbusEvent->sStatus.usChannel == DEVIO_INCOMING_CALL )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Incoming call from %s <%s><%s>",
											(PSZ)m_pModbusEvent->aucEquipmentCallAddress,
											(PSZ)m_pModbusEvent->aucChannelInterface,
											(PSZ)m_pModbusEvent->aucChannelAddress );

		std::string callAddress = (PSZ)m_pModbusEvent->aucEquipmentCallAddress;
		if (callAddress.find( "-TCP C " ) == 0)
		{
			callAddress[5] = 'S';
		}
		for (DevIOIEModbusEquipments::EquipmentIterator ii = equipments.begin(); ii != equipments.end(); ++ii)
		{
			if (ii->second.connected() &&
					(ii->second.equipmentCallAddress() == (PSZ)m_pModbusEvent->aucEquipmentCallAddress ||
					ii->second.equipmentCallAddress() == callAddress) )
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Equipment %s <%s><%s> : already connected on <%s><%s>",
													(PSZ)m_pModbusEvent->aucEquipmentCallAddress,
													(PSZ)m_pModbusEvent->aucChannelInterface,
													(PSZ)m_pModbusEvent->aucChannelAddress,
													ii->second.channelInterface().c_str(),
													ii->second.channelAddress().c_str() );
				return;
			}
		}

		DevIOScreenMsg(DEVIO_SCR_BLACK, "\nIncoming call - Call address <%s>", m_pModbusEvent->aucEquipmentCallAddress);

		// Connexion entrante 
		DevIOIEModbusEquipments::GetEquipmentResult getResult = equipments.get(EquipmentId(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			(PUCHAR) "",
			m_pModbusEvent->aucEquipmentCallAddress)
			);

		getResult.first->second.incomingConnection( TRUE );

		if (DevIOIEModbusInterface::global().doCallback())
		{
			DevIOReqUnsollicitedCallback(	(PSZ)DevIOIEModbusInterface::global().serverName().c_str(),
											(PSZ)m_pModbusEvent->aucChannelInterface,
											(PSZ)m_pModbusEvent->aucChannelAddress,
											"",
											(PSZ)m_pModbusEvent->aucEquipmentCallAddress,
											TRUE );
		}
		else
		{
			DevIOReqUnsollicitedCall(	(PSZ)DevIOIEModbusInterface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION, 
										(PSZ)m_pModbusEvent->aucChannelInterface,
										(PSZ)m_pModbusEvent->aucChannelAddress,
										"",
										(PSZ)m_pModbusEvent->aucEquipmentCallAddress );
		}
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Unknown modbus event");
	}
}

VOID DevIOIEModbusEventModbus::processIncomingCall(DevIOIEModbusEquipments & equipments)
{
	// C'est un événement propre à un dialogue avec un équipement maître

	// Obtenir l'équipement maître pour ce canal
	DevIOIEModbusEquipments::GetEquipmentResult getResult = equipments.get(EquipmentId(
		m_pModbusEvent->aucChannelInterface,
		m_pModbusEvent->aucChannelAddress,
		(PUCHAR) "",
		m_pModbusEvent->aucEquipmentCallAddress)
		);

	DevIOIEModbusEquipments::EquipmentIterator incomingEquipmentIt = getResult.first;

	incomingEquipmentIt->second.startAction( new DevIOIEModbusActionIncomingCall(), (ULONG)m_pModbusEvent->pvApplicationId );

	// Faire traiter l'événement par l'équipement
	incomingEquipmentIt->second.processEvent( m_pModbusEvent );

	if ( incomingEquipmentIt->second.incomingConnection() )
	{
		// Réenregistrer l'équipement entrant sous sa nouvelle adresse:

		// Enlever l'équipement entrant enregistré sans adresse de la liste
		DevIOIEModbusEquipment incomingEquipment(incomingEquipmentIt->second);
		equipments.erase(incomingEquipmentIt);

		// Ajouter l'équipement entrant sous sa nouvelle adresse
		getResult = equipments.get(incomingEquipment);

		if ( !getResult.second )
		{
			// Si l'equipement existe déja
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unsolicited connection on an already connected equipment");
		}
	}
	else
	{
		// Retirer l'équipement de la liste
		if ( incomingEquipmentIt->second.mustBeDeleted() ) equipments.erase(incomingEquipmentIt);
	}
}

VOID DevIOIEModbusEventModbus::processDisconnection(DevIOIEModbusEquipments & equipments)
{
	DevIOIEModbusEquipments::GetEquipmentResult getResult = equipments.get(EquipmentId(
		m_pModbusEvent->aucChannelInterface,
		m_pModbusEvent->aucChannelAddress,
		m_pModbusEvent->aucEquipmentAddress,
		m_pModbusEvent->aucEquipmentCallAddress)
		);

	DevIOIEModbusEquipments::EquipmentIterator incomingEquipmentIt = getResult.first;

	incomingEquipmentIt->second.startAction( new DevIOIEModbusActionDisconnect(0,0) );

	// Retirer l'équipement de la liste
	if ( incomingEquipmentIt->second.mustBeDeleted() )
		equipments.erase(incomingEquipmentIt);
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEventConnectDisconnect
//-----------------------------------------------------------------------------
DevIOIEModbusEventConnectDisconnect::DevIOIEModbusEventConnectDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest(connectRequest)
{
}

VOID DevIOIEModbusEventConnectDisconnect::clean()
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
}

VOID DevIOIEModbusEventConnectDisconnect::process(DevIOIEModbusEquipments & equipments)
{
	for ( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		switch ( m_connectRequest->sIoCtrl.usClass )
		{
			case DEVIO_CNX:
			{
				// Obtenir l'équipement
				DevIOIEModbusEquipments::GetEquipmentResult getResult = equipments.get(EquipmentId(
					m_connectRequest->sHeader.aucChannelInterface,
					m_connectRequest->sHeader.aucChannelAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress)
					);

				DevIOIEModbusEquipments::EquipmentIterator equipmentIt = getResult.first;

				if ( !getResult.second && equipmentIt->second.incomingConnection() )
				{
					// Si l'equipement est un équipement entrant en attente, on met à jour sa CallAddress
					equipmentIt->second.updateEquipmentAddress(m_connectRequest->sEquipment[usEquipmentIndex].aucAddress);
				}

				equipmentIt->second.setHandle( m_connectRequest->sEquipment[usEquipmentIndex].hHandle );

				// Commencer une action de connexion
				equipmentIt->second.startAction( new DevIOIEModbusActionConnect(m_connectRequest, usEquipmentIndex) );

				equipmentIt->second.processConnectEvent();

				// Retirer l'équipement de la liste
				if ( equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);

				break;
			}

			case DEVIO_DISCNX:
			{
				// Trouver l'équipement
				DevIOIEModbusEquipments::EquipmentIterator equipmentIt = equipments.find(EquipmentId(
					m_connectRequest->sHeader.aucChannelInterface,
					m_connectRequest->sHeader.aucChannelAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress)
					);

				if ( equipmentIt == equipments.end() )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
					m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
					break;
				}

				// Commencer une action de déconnexion
				equipmentIt->second.startAction( new DevIOIEModbusActionDisconnect(m_connectRequest, usEquipmentIndex) );

				// Retirer l'équipement de la liste
				if ( m_connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED && equipmentIt->second.mustBeDeleted() ) equipments.erase(equipmentIt);

				break;
			}

			default:
				DevIOScreenMsg(DEVIO_SCR_RED, "\n unsupported request");
				m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
		}
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEventDataAccess
//-----------------------------------------------------------------------------
VOID DevIOIEModbusEventDataAccess::process(DevIOIEModbusEquipments & equipments)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nDevIOIEModbusEventDataAccess::process");

	// Trouver l'équipement
	DevIOIEModbusEquipments::EquipmentIterator equipmentIt = findEquipment(equipments);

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
// class DevIOIEModbusEventReadWriteData
//-----------------------------------------------------------------------------
DevIOIEModbusEventReadWriteData::DevIOIEModbusEventReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
{
}

VOID DevIOIEModbusEventReadWriteData::clean()
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	m_readWriteRequest->sHeader.sStatus.usEquipment = DEVIO_MAX_ECHANGES;

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_MAX_ECHANGES;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEventReadWriteData::findEquipment(
	DevIOIEModbusEquipments & equipments
	)
{
	return equipments.find(EquipmentId(
		m_readWriteRequest->sHeader.aucChannelInterface,
		m_readWriteRequest->sHeader.aucChannelAddress,
		m_readWriteRequest->aucEquipmentAddress,
		m_readWriteRequest->aucEquipmentCallAddress)
		);
}

VOID DevIOIEModbusEventReadWriteData::startAction(DevIOIEModbusEquipment & equipment)
{
	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_IE_REQUEST )
	{
		equipment.processEvent( m_readWriteRequest.data() );
	}
	else
	{
		// Commencer une action de lecture ou d'écriture de données
		switch ( m_readWriteRequest.rid() )
		{
			case DEVIO_RID_READ:
				equipment.startAction( new DevIOIEModbusActionReadData(m_readWriteRequest) );
				break;

			case DEVIO_RID_WRITE:
				equipment.startAction( new DevIOIEModbusActionWriteData(m_readWriteRequest) );
				break;
		}
	}
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusEventHistorical
//-----------------------------------------------------------------------------
DevIOIEModbusEventHistorical::DevIOIEModbusEventHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_historicalRequest(historicalRequest)
{
}

VOID DevIOIEModbusEventHistorical::startAction(DevIOIEModbusEquipment & equipment)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nDevIOIEModbusEventHistorical::startAction");
	equipment.startAction( new DevIOIEModbusActionHistorical(m_historicalRequest, DevIOIEModbusInterface::global().ftpTransfer() ) );
}

VOID DevIOIEModbusEventHistorical::clean()
{
}

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEventHistorical::findEquipment(
	DevIOIEModbusEquipments & equipments
	)
{
	return equipments.find(EquipmentId(
		m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentCallAddress)
		);
}

VOID DevIOIEModbusEventHistorical::process(DevIOIEModbusEquipments & equipments)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nDevIOIEModbusEventHistorical::process");
	// Trouver l'équipement
	DevIOIEModbusEquipments::EquipmentIterator equipmentIt = findEquipment(equipments);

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
// class DevIOIEModbusEventFtpTransfer
//-----------------------------------------------------------------------------
DevIOIEModbusEventFtpTransfer::DevIOIEModbusEventFtpTransfer(
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,
			CURLcode result
			)
	: m_historicalRequest(historicalRequest)
	, m_result(result)
{
}

VOID DevIOIEModbusEventFtpTransfer::clean()
{
}

VOID DevIOIEModbusEventFtpTransfer::process(DevIOIEModbusEquipments & equipments)
{
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nDevIOIEModbusEventFtpTransfer::process");
	// Trouver l'équipement
	DevIOIEModbusEquipments::EquipmentIterator equipmentIt = findEquipment(equipments);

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

DevIOIEModbusEquipments::EquipmentIterator DevIOIEModbusEventFtpTransfer::findEquipment(
	DevIOIEModbusEquipments & equipments
	)
{
	return equipments.find(EquipmentId(
		m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentCallAddress)
		);
}

VOID DevIOIEModbusEventFtpTransfer::startAction(DevIOIEModbusEquipment & equipment)
{
	equipment.processFtpTransfer(m_result);
}
