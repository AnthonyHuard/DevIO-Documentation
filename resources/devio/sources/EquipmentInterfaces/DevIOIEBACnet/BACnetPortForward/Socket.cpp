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

#include "BACnetPortForward/Socket.h"
#include <Ws2tcpip.h>


//-----------------------------------------------------------------------------
// fonctions globales

std::ostream & operator<<(std::ostream & os, const sockaddr_in & address)
{
	os	<< std::dec
		<< static_cast<unsigned int>( address.sin_addr.S_un.S_un_b.s_b1 )
		<< "."
		<< static_cast<unsigned int>( address.sin_addr.S_un.S_un_b.s_b2 )
		<< "."
		<< static_cast<unsigned int>( address.sin_addr.S_un.S_un_b.s_b3 )
		<< "."
		<< static_cast<unsigned int>( address.sin_addr.S_un.S_un_b.s_b4 )
		<< ":0x"
		<< std::hex << std::noshowbase << std::uppercase
		<< ntohs( address.sin_port );
	return os;
}


namespace DevIO { namespace BACnetPortForward
{


//-----------------------------------------------------------------------------
// class AutoAddrInfo
class AutoAddrInfo
{
	public:
		AutoAddrInfo()
			: m_addrinfo(0)
		{
		}

		~AutoAddrInfo()
		{
			if ( m_addrinfo )
				freeaddrinfo( m_addrinfo );
		}

		const addrinfo * get() const
		{
			return m_addrinfo;
		}

		addrinfo * * put()
		{
			if ( m_addrinfo )
			{
				freeaddrinfo( m_addrinfo );
				m_addrinfo = 0;
			}

			return & m_addrinfo;
		}

	private:
		addrinfo * m_addrinfo;
};


//-----------------------------------------------------------------------------
// class WinsockInitializer
WinsockInitializer::WinsockInitializer()
{
	WSADATA wsaData;
	int error = WSAStartup( 0x101, &wsaData );
	if ( error != 0 )
	{
		throw ErrorSystem::create( error, "WSAStartup( 0x101 )" );
	}
}

WinsockInitializer::~WinsockInitializer()
{
	WSACleanup();
}


//-----------------------------------------------------------------------------
// class UdpSocket

const size_t UdpSocket::receiveBufferSize = 2048;

UdpSocket::UdpSocket()
{
	initLocalAddresses();

	m_socket = socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP );
	if ( m_socket == INVALID_SOCKET )
	{
		throw ErrorSystem::create( WSAGetLastError(), "socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP )" );
	}
}

UdpSocket::~UdpSocket()
{
	closesocket( m_socket );
}

void UdpSocket::bind(unsigned long address, unsigned short port)
{
	sockaddr_in fullAddress;
	fullAddress.sin_family = AF_INET;
	fullAddress.sin_addr.s_addr = htonl( address );
	fullAddress.sin_port = htons( port );

	if ( ::bind( m_socket, reinterpret_cast<sockaddr *>( &fullAddress ), sizeof(fullAddress) ) == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "bind( %s )" ) % fullAddress;
	}
}

void UdpSocket::recvfrom(std::string & data, unsigned long & address, unsigned short & port)
{
	char buffer[ receiveBufferSize ];
	sockaddr_in fullAddress;
	int fullAddressLength = sizeof( fullAddress );

	int nbBytes = ::recvfrom( m_socket, buffer, receiveBufferSize, 0, reinterpret_cast<sockaddr *>( &fullAddress ), &fullAddressLength );

	if ( nbBytes == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "recvfrom()" );
	}

	data.assign( buffer, nbBytes );
	address = ntohl( fullAddress.sin_addr.s_addr );
	port = ntohs( fullAddress.sin_port );
}

void UdpSocket::sendto(const std::string & data, unsigned long address, unsigned short port)
{
	sockaddr_in fullAddress;
	fullAddress.sin_family = AF_INET;
	fullAddress.sin_addr.s_addr = htonl( address );
	fullAddress.sin_port = htons( port );

	int nbBytes = ::sendto( m_socket, data.data(), data.size(), 0, reinterpret_cast<sockaddr *>( &fullAddress ), sizeof(fullAddress) );

	if ( nbBytes == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "sendto( %s )" ) % fullAddress;
	}
}

void UdpSocket::setBroadcastOption(bool value)
{
	BOOL broadcastOption = value;
	if ( setsockopt( m_socket, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<char *>( &broadcastOption ), sizeof(broadcastOption) ) == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "setsockopt( SO_BROADCAST, %d )" ) % value;
	}
}

void UdpSocket::shutdown(int how)
{
	if ( ::shutdown( m_socket, how ) == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "shutdown( %d )" ) % how;
	}
}

void UdpSocket::close()
{
	if ( closesocket( m_socket ) == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "closesocket()" );
	}
}

bool UdpSocket::isLocalAddress(unsigned long address)
{
	return std::find(m_localAddresses.begin(), m_localAddresses.end(), address) != m_localAddresses.end();
}

void UdpSocket::initLocalAddresses()
{
	char hostname[256];

	if ( gethostname(hostname, 256) == SOCKET_ERROR )
	{
		throw ErrorSystem::create( WSAGetLastError(), "gethostname()" );
	}

	addrinfo hints;
	memset(&hints, 0, sizeof(hints));
	hints.ai_family = PF_INET;
	hints.ai_socktype = SOCK_DGRAM;
	hints.ai_protocol = IPPROTO_UDP;

	AutoAddrInfo firstAddrInfo;

	if ( getaddrinfo(hostname, 0, &hints, firstAddrInfo.put()) != 0 )
	{
		throw ErrorSystem::create( WSAGetLastError(), "getaddrinfo( %s )" ) % hostname;
	}

	const addrinfo * addrInfo = firstAddrInfo.get();
	while ( addrInfo )
	{
		if ( addrInfo->ai_addr->sa_family == AF_INET )
		{
			const sockaddr_in & fullAddress = reinterpret_cast<const sockaddr_in &>(*addrInfo->ai_addr);
			unsigned long localAddress = ntohl( fullAddress.sin_addr.s_addr );
			m_localAddresses.push_back( localAddress );
		}

		addrInfo = addrInfo->ai_next;
	}
}


} }
