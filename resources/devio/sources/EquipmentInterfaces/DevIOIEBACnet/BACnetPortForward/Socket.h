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

#ifndef _bacnetportforward_Socket_h_
#define _bacnetportforward_Socket_h_

#include <winsock2.h> // must be included before windows.h
#include <ServError.h>
#include <string>
#include <vector>

namespace DevIO { namespace BACnetPortForward
{

	class ErrorSystem : public ServNT::ErrorSystem<ErrorSystem> {};

	class WinsockInitializer
	{
		public:
			WinsockInitializer();
			~WinsockInitializer();
	};

	class UdpSocket
	{
		public:
			UdpSocket();
			~UdpSocket();

			void bind(unsigned long address, unsigned short port);
			void recvfrom(std::string & data, unsigned long & address, unsigned short & port);
			void sendto(const std::string & data, unsigned long address, unsigned short port);
			void setBroadcastOption(bool value);
			void shutdown(int how);
			void close();

			bool isLocalAddress(unsigned long address);

			static const size_t receiveBufferSize;

		private:
			void initLocalAddresses();

			SOCKET m_socket;

			typedef std::vector<unsigned long> LocalAddresses;
			LocalAddresses m_localAddresses;
	};

} }

#endif // _bacnetportforward_Socket_h_
