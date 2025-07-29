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
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include <winsock2.h> // must be included before windows.h
#include "BACnetPortForward/PortForward.h"
#include "BACnetPortForward/Socket.h"
#include "BACnetPortForward/IpLpdu.h"
#include "BACnetPortForward/PfwPdu.h"
#include <ServError.h>
#include <boost/regex.hpp>

namespace DevIO { namespace BACnetPortForward {

//-----------------------------------------------------------------------------
// class PortForward
//-----------------------------------------------------------------------------
PCSTR PortForward::szVersion = "V1.0";

DevIOParameterDescription PortForward::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamUdpPort,		"-UDP",		DEVIO_PARAMETER_NUMBER( 0xBAC0 ) },
	{ ParamBindIP,		"-BIND",	"" },

	// Dernier paramètre
	{ ParamLast }
};

PortForward::PortForward()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopping( false )
	, m_socket( 0 )
	, m_serverRegistered( false )
{
}

void PortForward::mainServiceThread(int &argc, char **argv)
{
	if ( !parameters[ParamUdpPort].in(argc, argv).getValue(m_udpPort) )
	{
		return;
	}

	unsigned long bindAddress = INADDR_ANY;
	std::string bindIP;
	if ( !parameters[ParamBindIP].in(argc, argv).getValue(bindIP) )
	{
		return;
	}
	else if ( !bindIP.empty() )
	{
		if ( !addressFromIP(bindAddress, bindIP) )
			return;
	}

	try
	{
		WinsockInitializer winsockInitializer;

		std::auto_ptr<UdpSocket> socket( new UdpSocket() );
		socket->setBroadcastOption( true );
		socket->bind( bindAddress, m_udpPort );

		{
			DevIOScopedLock lock(m_mutex);
			m_socket = socket.get();
		}

		NtService::service().state( NtService::Running );

		receiveProcessing();

		{
			DevIOScopedLock lock(m_mutex);
			m_socket = 0;
		}
	}
	catch ( ServNT::Error & )
	{
	}
}

void PortForward::signalMainServiceThread(NtService::SignalReason signalReason)
{
	switch ( signalReason )
	{
		case NtService::Interrupt:
		case NtService::Stop:
		{
			// Indique au serveur de stopper:
			NtService::service().state( NtService::StopPending );

			{
				DevIOScopedLock lock(m_mutex);
				m_stopping = true;
				if ( m_socket != 0 )
					m_socket->close();
			}

			break;
		}
	}
}

void PortForward::receiveProcessing()
{
	std::string data;
	unsigned long address;
	unsigned short port;

	do
	{
		try
		{
			m_socket->recvfrom( data, address, port );

			if ( m_socket->isLocalAddress(address) )
			{
				// Ignorer les packets envoyés par nous-mêmes.
				continue;
			}

			if ( data.length() == 0 )
			{
				// Ignorer les packets non BACnet.
				continue;
			}

			if ( m_serverRegistered )
			{
				if ( DevIOTime::now() > m_registeredServerExpirationTime )
				{
					m_serverRegistered = false;
				}
			}

			if ( static_cast<unsigned char>(data[0]) == PfwPdu::BvlcType )
			{
				PduIterator pduIt( data );
				PfwPdu pfwPdu( pduIt );

				if ( pfwPdu.bvlcFunction == PfwPdu::ForwardedLpdu )
				{
					if ( !m_serverRegistered || address != m_registeredServerAddress || port != m_registeredServerPort )
					{
						// Le serveur n'est pas enregistré.
						continue;
					}

					PfwPduForwardedLpdu forwardedLpdu( pfwPdu );

					unsigned long remoteAddress;
					unsigned short remotePort;
					if ( !addressAndPortFromString(remoteAddress, remotePort, forwardedLpdu.remoteAddress()) )
						continue;

					m_socket->sendto( forwardedLpdu.lpdu(), remoteAddress, remotePort );
				}
				else if ( pfwPdu.bvlcFunction == PfwPdu::ForwardedBroadcastLpdu )
				{
					if ( !m_serverRegistered || address != m_registeredServerAddress || port != m_registeredServerPort )
					{
						// Le serveur n'est pas enregistré.
						continue;
					}

					PfwPduForwardedBroadcastLpdu forwardedBroadcastLpdu( pfwPdu );
					m_socket->sendto( forwardedBroadcastLpdu.lpdu(), INADDR_BROADCAST, m_udpPort );
				}
				else if ( pfwPdu.bvlcFunction == PfwPdu::RegisterServer )
				{
					if ( m_serverRegistered )
					{
						if ( address != m_registeredServerAddress || port != m_registeredServerPort )
						{
							// Un autre serveur est déjà enregistré.
							PfwPduRegisterServerNack registerServerNack( addressAndPortToString(m_registeredServerAddress, m_registeredServerPort) );
							m_socket->sendto( registerServerNack.pfwPdu(), address, port );
							continue;
						}
					}

					PfwPduRegisterServer registerServer( pfwPdu );

					m_serverRegistered = true;
					m_registeredServerAddress = address;
					m_registeredServerPort = port;
					m_registeredServerExpirationTime = DevIOTime::now() + registerServer.timeToLive();

					PfwPduRegisterServerAck registerServerAck( addressAndPortToString(m_registeredServerAddress, m_registeredServerPort) );
					m_socket->sendto( registerServerAck.pfwPdu(), address, port );
				}
			}
			else if ( static_cast<unsigned char>(data[0]) == IpLpdu::BvlcType )
			{
				if ( m_serverRegistered )
				{
					PfwPduForwardedLpdu forwardedLpdu( addressAndPortToString(address, port), data );
					m_socket->sendto( forwardedLpdu.pfwPdu(), m_registeredServerAddress, m_registeredServerPort );
				}
			}
		}
		catch ( ServNT::Error & )
		{
			Sleep(100);
		}
	}
	while ( !m_stopping );
}

bool PortForward::addressFromIP(unsigned long & address, const std::string & ip)
{
	address = 0;

	const boost::regex ipFilter("(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)");

	boost::smatch what;
	if ( !boost::regex_match(ip, what, ipFilter) )
		return false;

	unsigned char octet;
	if ( !ipComponentToOctet(what[1], octet) )
		return false;

	address += octet << 24;

	if ( !ipComponentToOctet(what[2], octet) )
		return false;

	address += octet << 16;

	if ( !ipComponentToOctet(what[3], octet) )
		return false;

	address += octet << 8;

	if ( !ipComponentToOctet(what[4], octet) )
		return false;

	address += octet;

	return true;
}

bool PortForward::ipComponentToOctet(const std::string & asciiNumber, unsigned char & result)
{
	std::stringstream ss;
	ss << asciiNumber;

	unsigned short ipComponent;
	ss >> ipComponent;

	if ( !ss )
		return false;

	if ( ipComponent > 0xFFu )
		return false;

	result = static_cast<unsigned char>(ipComponent);
	return true;
}

std::string PortForward::addressAndPortToString(unsigned long address, unsigned short port)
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

bool PortForward::addressAndPortFromString(unsigned long & address, unsigned short & port, const std::string & text)
{
	if ( text.size() != 6 )
		return false;

	address	= ( static_cast<unsigned char>( text[0] ) << 24 )
			+ ( static_cast<unsigned char>( text[1] ) << 16 )
			+ ( static_cast<unsigned char>( text[2] ) << 8 )
			+ ( static_cast<unsigned char>( text[3] ) );

	port	= ( static_cast<unsigned char>( text[4] ) << 8 )
			+ ( static_cast<unsigned char>( text[5] ) );

	return true;
}

} }
