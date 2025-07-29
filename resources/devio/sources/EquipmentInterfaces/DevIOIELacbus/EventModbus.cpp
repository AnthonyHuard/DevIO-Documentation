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

#pragma warning( disable: 4275 4251 4786 4503 )

#include "EventModbus.h"
#include "ActionIncomingCallSofbus.h"
#include "ActionIncomingCallLacbus.h"
#include "ActionIncomingAlarm.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

EventModbus::EventModbus(PDEVIOIEDLLSENDRECEIVE modbusEvent)
{
	m_pModbusEvent = reinterpret_cast<PDEVIOIEDLLSENDRECEIVE>( new char[sizeof( DEVIOIEDLLSENDRECEIVE )] );

	memcpy( m_pModbusEvent, modbusEvent, sizeof( DEVIOIEDLLSENDRECEIVE ) );
}

EventModbus::~EventModbus()
{
	if ( m_pModbusEvent )
		delete reinterpret_cast<char *>( m_pModbusEvent );
}

void EventModbus::process()
{
	if ( m_pModbusEvent->sStatus.usChannel == DEVIO_DISCONNECTION && reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) == 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK, "\n unsolicited disconnection from %s (%lu)", (PSZ)m_pModbusEvent->aucEquipmentCallAddress, m_pModbusEvent->ulControlFlag );

		EquipmentId equipmentId(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress );

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventModbus for Equipment(%s)")
			% equipmentId;

		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if ( !equipment )
		{
			std::ostringstream oss;
			oss << "?Incoming" << m_pModbusEvent->ulControlFlag;

			equipmentId.equipmentAddress = oss.str();
			equipment = Interface::global().equipments.find( equipmentId );
			if ( !equipment )
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;

				clean();
				return;
			}
		}

		if ( equipment->incomingConnection() )
		{
			equipment->processEvent( *this );
		}

		if (equipment->canSignalDisconnection())
		{
			// Déconnexion du canal: on fait suivre au serveur qui procède à la déconnexion de tous les
			// équipements connectés au sens du protocole, sur ce canal
			DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_DISCONNECTION,
				(PSZ)m_pModbusEvent->aucChannelInterface,
				(PSZ)m_pModbusEvent->aucChannelAddress,
				"",
				(PSZ)m_pModbusEvent->aucEquipmentCallAddress);
		}
	}
	else if ( m_pModbusEvent->sStatus.usChannel == DEVIO_INCOMING_CALL )
	{
		std::ostringstream oss;
		oss << "?Incoming" << m_pModbusEvent->ulControlFlag;
		EquipmentId equipmentId(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress[0] != 0 ?
						m_pModbusEvent->aucEquipmentAddress :
						(PUCHAR)oss.str().c_str() );

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing Incoming Call for Equipment(%s) socket %u")
			% equipmentId % m_pModbusEvent->ulControlFlag;

		EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

		equipment->incomingConnection( TRUE );
		//equipment->setEquipmentParameters( (PUCHAR)"-EQPT S500" );
		equipment->setEquipmentCallAddress( m_pModbusEvent->aucEquipmentCallAddress );

		const Interface::DllEntry &entry = Interface::global().getModbusDll( (PSZ)m_pModbusEvent->aucChannelInterface );
		if ( entry.dll == "TCPIP" )
			equipment->startAction( new ActionIncomingCallLacbus( *equipment, m_pModbusEvent->ulControlFlag ) );
		else
			equipment->startAction( new ActionIncomingCallSofbus( *equipment ) );
	}
	else //if ( m_pModbusEvent->aucEquipmentAddress[0] != '\0' && ( reinterpret_cast<LONG>( m_pModbusEvent->pvApplicationId ) & 0x80000000 ) == 0 )
	{
		USHORT status;
		if((status = m_pModbusEvent->sStatus.usChannel) != DEVIO_OK || (status = m_pModbusEvent->sStatus.usEquipment) == DEVIO_MAX_ECHANGES)
		{
			EquipmentId equipmentId(
				m_pModbusEvent->aucChannelInterface,
				m_pModbusEvent->aucChannelAddress,
				m_pModbusEvent->aucEquipmentAddress );

			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) in error %s" ) % equipmentId % DevIOStatus2Text((e_DEVIO_Status)status);

			EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);
			if (equipment && equipment->connected())
			{
				DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
					DEVIO_RID_REQUEST_DISCONNECTION,
					(PSZ)m_pModbusEvent->aucChannelInterface,
					(PSZ)m_pModbusEvent->aucChannelAddress,
					(PSZ)m_pModbusEvent->aucEquipmentAddress,
					"");
				clean();
			}
		}

		if ( m_pModbusEvent->byModbusFunction == 25 &&
				m_pModbusEvent->byModbusAddress == Interface::global().slaveAddress() &&
				m_pModbusEvent->usPDULen > 2 &&
				m_pModbusEvent->abyPDU[1] == 1 )
		{
			const Interface::DllEntry &entry = Interface::global().getModbusDll( (PSZ)m_pModbusEvent->aucChannelInterface );
			if ( entry.dll != "TCPIP" )
			{
				std::ostringstream oss;
				oss << "?Incoming" << m_pModbusEvent->ulControlFlag;
				EquipmentId equipmentId(
					m_pModbusEvent->aucChannelInterface,
					m_pModbusEvent->aucChannelAddress,
					m_pModbusEvent->aucEquipmentAddress[0] != 0 ?
								m_pModbusEvent->aucEquipmentAddress :
								(PUCHAR)oss.str().c_str() );

				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing Incoming Call for Equipment(%s) socket %u")
					% equipmentId % m_pModbusEvent->ulControlFlag;

				EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

				equipment->incomingConnection( TRUE );
				equipment->setEquipmentCallAddress( m_pModbusEvent->aucEquipmentCallAddress );

				equipment->startAction( new ActionIncomingAlarm( *equipment, m_pModbusEvent->abyPDU[2] ) );
				return;
			}
		}
		else if ( m_pModbusEvent->byModbusFunction == 25 &&
				m_pModbusEvent->byModbusAddress != Interface::global().slaveAddress() )
		{
			if (m_pModbusEvent->usPDULen > 2)
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Inter slave communication from %s to %s - not for us (%s) - ignoring")
					% (unsigned)m_pModbusEvent->abyPDU[2] % (unsigned)m_pModbusEvent->byModbusAddress % (unsigned)Interface::global().slaveAddress();
			else
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Inter slave communication to %s - not for us (%s) - ignoring")
					% (unsigned)m_pModbusEvent->byModbusAddress % (unsigned)Interface::global().slaveAddress();
			return;
		}

		std::ostringstream oss;
		oss << "?Incoming" << m_pModbusEvent->ulControlFlag;
		// C'est un événement propre à un dialogue en cours avec un équipement esclave
		EquipmentId equipmentId(
			m_pModbusEvent->aucChannelInterface,
			m_pModbusEvent->aucChannelAddress,
			m_pModbusEvent->aucEquipmentAddress[0] != 0 ?
						m_pModbusEvent->aucEquipmentAddress :
						(PUCHAR)oss.str().c_str() );

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventModbus for Equipment(%s) socket %u")
			% equipmentId % m_pModbusEvent->ulControlFlag;

		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

		if ( !equipment )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
			clean();
			return;
		}

		if (equipment->socket() == 0)
			equipment->socket(m_pModbusEvent->ulControlFlag);

		// Faire traiter l'événement par l'équipement
		equipment->processEvent( *this );
	}
}

} }
