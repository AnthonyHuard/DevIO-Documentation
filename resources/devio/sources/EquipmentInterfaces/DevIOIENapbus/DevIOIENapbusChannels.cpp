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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIENapbusChannels.h"
#include "DevIOIENapbusEvents.h"


//-----------------------------------------------------------------------------
// class DevIOIENapbusChannels
//-----------------------------------------------------------------------------

bool DevIOIENapbusChannels::erase(const DevIOIENapbusChannelId & id)
{
	ChannelList::iterator channelIt = m_channels.find(id);
	if ( channelIt == m_channels.end() ) return false;
	m_channels.erase(channelIt);
	return true;
}

void DevIOIENapbusChannels::clean()
{
	m_channels.clear();
}

USHORT DevIOIENapbusChannels::connectDisconnect(USHORT usAction, const DevIOIENapbusChannelId & id)
{
	switch ( usAction )
	{
		case DEVIO_CNX:
		{
			DevIOIENapbusChannelPtr channel = get(id).first->second;

			if ( channel->connectEquipment() )
			{
				return DEVIO_OK;
			}
			else
			{
				return DEVIO_NO_OK;
			}
		}

		case DEVIO_DISCNX:
		{
			ChannelList::iterator channelIt = m_channels.find(id);

			if ( channelIt == m_channels.end() )
			{
				DevIOScreenMsg( DEVIO_SCR_BLACK,
					"\n Channel %s - %s%s%s already closed",
					id.channelInterface.c_str(),
					id.channelAddress.c_str(),
					id.useCallAdd ? " ":"",
					id.useCallAdd ?  id.callAddress.c_str():"");

				return DEVIO_OK;
			}

			if ( channelIt->second->disconnectEquipment() )
			{
				m_channels.erase(channelIt);
			}

			return DEVIO_OK;
		}
	}

	return DEVIO_BAD_PARAMETERS;
}

USHORT DevIOIENapbusChannels::sendRequest(PDevIOIENapbusSendReceive pSend)
{
	DevIOIENapbusChannelId id(pSend->aucChannelInterface, pSend->aucChannelAddress , pSend->aucEquipmentCallAddress);

	// Chercher le canal
	ChannelList::iterator channelIt = m_channels.find(id);
	if ( channelIt == m_channels.end() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Channel %s - %s%s%s is not opened. Can't send frame",
			id.channelInterface.c_str(),
			id.channelAddress.c_str(),
			id.useCallAdd ? " ":"",
			id.useCallAdd ?  id.callAddress.c_str():"");

		return DEVIO_EQUIPMENT_DISCONNECTION;
	}

	return channelIt->second->sendRequest(pSend);
}

void DevIOIENapbusChannels::processEvent(const DevIOIENapbusEventChannel & channelEvent)
{
	DevIOIENapbusChannelId id(channelEvent.data.source(), channelEvent.data->aucChannelAddress, channelEvent.data->aucEquipmentCallAddress);
	DevIOIENapbusChannelPtr channel;

	if ( channelEvent.isIncomingCall() )
	{
		// Obtenir le canal
		channel = get(id).first->second;
	}
	else
	{
		// Chercher le canal
		ChannelList::iterator channelIt = m_channels.find(id);
		if ( channelIt != m_channels.end() )
		{
			channel = channelIt->second;
		}
	}

	if ( channel.get() )
	{
		channel->processEvent(channelEvent);
	}
	else
	{
		DevIOScreenMsg( DEVIO_SCR_RED,
			"\n Ignoring unsolicited data received by channel %s - %s%s%s",
			id.channelInterface.c_str(),
			id.channelAddress.c_str(),
			id.useCallAdd ? " ":"",
			id.useCallAdd ?  id.callAddress.c_str():"");
	}
}

void DevIOIENapbusChannels::processEvent(const DevIOIENapbusEventTimer & timerEvent)
{
	// Chercher le canal
	ChannelList::iterator channelIt = m_channels.find( timerEvent.channelId );
	if ( channelIt != m_channels.end() )
	{
		channelIt->second->processEvent(timerEvent);
	}
}

DevIOIENapbusChannels::GetChannelResult DevIOIENapbusChannels::get(const DevIOIENapbusChannelId & id)
{
	DevIOIENapbusChannels::GetChannelResult result = 
		m_channels.insert( ChannelList::value_type( id, DevIOIENapbusChannelPtr() ) );
		
	if ( result.second )
	{
		// Si le canal n'existe pas, on l'ajoute
		result.first->second.reset( new DevIOIENapbusChannel(id) );
	}
	
	return result;
}
