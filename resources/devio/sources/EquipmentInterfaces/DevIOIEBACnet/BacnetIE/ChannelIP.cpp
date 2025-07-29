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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ChannelIP.h"
#include "BACnetIE/Error.h"
#include "BACnetIE/EventChannelIP.h"
#include "BACnetIE/EventTimerChannelIP.h"
#include "BACnetIE/IpLpdu.h"
#include "BACnetIE/PfwPdu.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE
{


//-----------------------------------------------------------------------------
// class ChannelIP

ChannelIP::ChannelIP(const std::string & portForwardIP, const std::string & bindIP)
	: m_portForward(false)
	, m_bindAddress(INADDR_ANY)
	, m_timer(0)
	, m_registeredToPortForward(false)
	, m_stopping(false)
{
	if ( portForwardIP.size() == 6 )
	{
		m_portForward = true;

		m_portForwardAddress	= ( static_cast<unsigned char>( portForwardIP[0] ) << 24 )
								+ ( static_cast<unsigned char>( portForwardIP[1] ) << 16 )
								+ ( static_cast<unsigned char>( portForwardIP[2] ) << 8 )
								+ ( static_cast<unsigned char>( portForwardIP[3] ) );

		m_portForwardPort	= ( static_cast<unsigned char>( portForwardIP[4] ) << 8 )
							+ ( static_cast<unsigned char>( portForwardIP[5] ) );
	}

	if ( bindIP.size() == 4 )
	{
		m_bindAddress	= ( static_cast<unsigned char>( bindIP[0] ) << 24 )
						+ ( static_cast<unsigned char>( bindIP[1] ) << 16 )
						+ ( static_cast<unsigned char>( bindIP[2] ) << 8 )
						+ ( static_cast<unsigned char>( bindIP[3] ) );
	}
}

ChannelIP::~ChannelIP()
{
	stopTimer();
}

void ChannelIP::connect()
{
	m_socket.setBroadcastOption( true );
	m_socket.bind( m_bindAddress, Interface::global().udpPort() );
	m_receiveThread.start(this, &ChannelIP::receiveProcessing);

	if ( m_portForward )
		registerToPortForward();
}

void ChannelIP::disconnect()
{
	m_stopping = true;
	stopTimer();
	m_socket.close();
	m_receiveThread.wait();
	m_stopping = false;
}

void ChannelIP::processEvent(const EventTimerChannelIP & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	if ( !m_registeredToPortForward )
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP: no answer from port forwarder");

	registerToPortForward();
}

void ChannelIP::sendTo(const LayerStackId & layerStackId, const std::string & destination, const std::string & data)
{
	if ( destination.empty() )
	{
		LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): ChannelIP.sendTo(%s)\n%s")
			% layerStackId
			% Address::adrToText( destination )
			% DevIO::kit::dump(data, "   ");

		if ( m_portForward )
		{
			PfwPduForwardedBroadcastLpdu forwardedBroadcastLpdu( data );
			m_socket.sendto( forwardedBroadcastLpdu.pfwPdu(), m_portForwardAddress, m_portForwardPort );
		}
		else
		{
			m_socket.sendto( data, INADDR_BROADCAST, Interface::global().udpPort() );
		}
	}
	else if ( destination.size() == 6 )
	{
		LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): ChannelIP.sendTo(%s)\n%s")
			% layerStackId
			% Address::adrToText( destination )
			% DevIO::kit::dump(data, "   ");

		if ( m_portForward )
		{
			PfwPduForwardedLpdu forwardedLpdu( destination, data );
			m_socket.sendto( forwardedLpdu.pfwPdu(), m_portForwardAddress, m_portForwardPort );
		}
		else
		{
			unsigned long address	= ( static_cast<unsigned char>( destination[0] ) << 24 )
									+ ( static_cast<unsigned char>( destination[1] ) << 16 )
									+ ( static_cast<unsigned char>( destination[2] ) << 8 )
									+ ( static_cast<unsigned char>( destination[3] ) );

			unsigned short port	= ( static_cast<unsigned char>( destination[4] ) << 8 )
								+ ( static_cast<unsigned char>( destination[5] ) );

			m_socket.sendto( data, address, port );
		}
	}
	else
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): ChannelIP.sendTo(%s): destination is invalid\n%s")
			% layerStackId
			% Address::adrToText( destination )
			% DevIO::kit::dump(data, "   ");
	}
}

DWORD ChannelIP::receiveProcessing(LPVOID unused)
{
	std::string data;
	unsigned long address;
	unsigned short port;

	do
	{
		try
		{
			m_socket.recvfrom( data, address, port );

			if ( m_socket.isLocalAddress(address) )
			{
				// Ignorer les packets envoyés par nous-mêmes.
				continue;
			}

			if ( data.length() == 0 )
			{
				// Ignorer les packets non BACnet.
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: non BACnet packet from %s ignored\n%s")
					% addressAndPortToString( address, port )
					% DevIO::kit::dump(data, "   ");
				continue;
			}

			std::string source;
			LayerStackId layerStackId = LayerStackId::Local;

			if ( m_portForward )
			{
				if ( static_cast<unsigned char>(data[0]) != PfwPdu::BvlcType )
				{
					if ( static_cast<unsigned char>(data[0]) != IpLpdu::BvlcType )
					{
						// Ignorer les packets non BACnet.
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: non BACnet packet from %s ignored\n%s")
							% addressAndPortToString( address, port )
							% DevIO::kit::dump(data, "   ");
					}

					continue;
				}

				PduIterator pduIt( data );
				PfwPdu pfwPdu( pduIt );

				if ( pfwPdu.bvlcFunction == PfwPdu::ForwardedLpdu )
				{
					PfwPduForwardedLpdu forwardedLpdu( pfwPdu );

					source = forwardedLpdu.remoteAddress();
					if ( source.length() != 6 )
					{
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: forwarded source from %s is invalid: %s")
							% addressAndPortToString( address, port )
							% Address::adrToText( source );
						continue;
					}
					else
					{
						port	= ( static_cast<unsigned char>( source[4] ) << 8 )
								+ ( static_cast<unsigned char>( source[5] ) );

						if ( Interface::global().layerStackMode() == Interface::NatMode )
						{
							// On ne peut pas utiliser le port d'origine car il peut être variable dû au NAT distant.
							// On utilise le port du NAT local.
							// On se base sur le fait que le NAT distant utilise le même port que le NAT local.
							source[4] = Interface::global().publicIP()[4];
							source[5] = Interface::global().publicIP()[5];

							layerStackId = LayerStackId(source);
						}
					}

					data = forwardedLpdu.lpdu();
					if ( data.length() == 0 )
					{
						// Ignorer les packets non BACnet.
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: non BACnet packet from %s ignored\n%s")
							% Address::adrToText( source )
							% DevIO::kit::dump(data, "   ");
						continue;
					}
				}
				else if ( pfwPdu.bvlcFunction == PfwPdu::RegisterServerAck )
				{
					PfwPduRegisterServerAck registerServerAck( pfwPdu );
					LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelIP.receiveProcessing: server %s successfully registered to port forwarder")
						% Address::adrToText( registerServerAck.serverAddress() );
					m_registeredToPortForward = true;
					continue;
				}
				else if ( pfwPdu.bvlcFunction == PfwPdu::RegisterServerNack )
				{
					PfwPduRegisterServerNack registerServerNack( pfwPdu );
					LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: another server %s is already registered to port forwarder")
						% Address::adrToText( registerServerNack.serverAddress() );
					m_registeredToPortForward = true;
					continue;
				}
				else
				{
					continue;
				}
			}
			else
			{
				source  = static_cast<unsigned char>(address >> 24);
				source += static_cast<unsigned char>(address >> 16 & 0xFF);
				source += static_cast<unsigned char>(address >> 8 & 0xFF);
				source += static_cast<unsigned char>(address & 0xFF);

				if ( Interface::global().layerStackMode() == Interface::DirectMode )
				{
					source += static_cast<unsigned char>(port >> 8 & 0xFF);
					source += static_cast<unsigned char>(port & 0xFF);
				}
				else // Interface::NatMode
				{
					// On ne peut pas utiliser le port d'origine car il peut être variable dû au NAT distant.
					// On utilise le port du NAT local.
					// On se base sur le fait que le NAT distant utilise le même port que le NAT local.
					source += Interface::global().publicIP()[4];
					source += Interface::global().publicIP()[5];
					layerStackId = LayerStackId(source);
				}
			}

			if ( static_cast<unsigned char>(data[0]) != IpLpdu::BvlcType )
			{
				// Ignorer les packets non BACnet.
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: non BACnet packet from %s ignored\n%s")
					% Address::adrToText( source )
					% DevIO::kit::dump(data, "   ");
				continue;
			}

			if ( Interface::global().layerStackMode() == Interface::NatMode )
			{
				if ( data.length() >= 2 && static_cast<unsigned char>(data[1]) == IpLpdu::OriginalBroadcastNpdu )
				{
					// Ignorer les packets broadcast envoyés depuis le réseau local.
					LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: local broadcast from %s ignored\n%s")
						% Address::adrToText( source )
						% DevIO::kit::dump(data, "   ");
					continue;
				}
			}

			Interface::global().eventManager.pushEvent(
				new EventChannelIP(
					layerStackId,
					source,
					port,
					data )
				);
		}
		catch ( ErrorSystem & errorSystem )
		{
			if ( errorSystem.errorCode != WSAEINTR && errorSystem.errorCode != WSAENOTSOCK )
			{
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: %s") % errorSystem;
			}
		}
		catch ( Error & e )
		{
			LoggerDataLinkLayer(DEVIO_SCR_RED, "\n ChannelIP.receiveProcessing: %s") % e;
		}
	}
	while ( !m_stopping );

	return 0;
}

void ChannelIP::startTimer(unsigned long delay)
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelIP: Waiting %d ms")
		% delay;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &ChannelIP::timerTimeout);

	m_timer->start(delay);
}

void ChannelIP::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
}

void ChannelIP::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerChannelIP( event )
		);
}

void ChannelIP::registerToPortForward()
{
	m_registeredToPortForward = false;

	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n ChannelIP: registering to port forwarder");
	PfwPduRegisterServer registerServer(60);
	m_socket.sendto( registerServer.pfwPdu(), m_portForwardAddress, m_portForwardPort );

	startTimer(25000);
}

std::string ChannelIP::addressAndPortToString(unsigned long address, unsigned short port)
{
	std::string text;
	text  = static_cast<unsigned char>(address >> 24);
	text += static_cast<unsigned char>(address >> 16 & 0xFF);
	text += static_cast<unsigned char>(address >> 8 & 0xFF);
	text += static_cast<unsigned char>(address & 0xFF);
	text += static_cast<unsigned char>(port >> 8 & 0xFF);
	text += static_cast<unsigned char>(port & 0xFF);
	return text;
}


} }
