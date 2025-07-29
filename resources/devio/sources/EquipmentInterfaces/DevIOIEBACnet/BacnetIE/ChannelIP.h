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

#ifndef _bacnetie_ChannelIP_h_
#define _bacnetie_ChannelIP_h_

#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/Socket.h"
#include "DevIoKitTime.h"
#include "DevIOKitThreads.h"

namespace DevIO { namespace BACnetIE
{

	class EventTimerChannelIP;

	class ChannelIP
	{
		public:
			ChannelIP(const std::string & portForwardIP, const std::string & bindIP);
			~ChannelIP();

			void connect();
			void disconnect();

			void processEvent(const EventTimerChannelIP & event);

			void sendTo(const LayerStackId & layerStackId, const std::string & destination, const std::string & data);

		private:
			DWORD receiveProcessing(LPVOID unused);
			void startTimer(unsigned long delay);
			void stopTimer();
			void timerTimeout(const DevIOTimerEvent & event);
			void registerToPortForward();
			static std::string addressAndPortToString(unsigned long address, unsigned short port);

			bool m_portForward;
			unsigned long m_portForwardAddress;
			unsigned short m_portForwardPort;
			unsigned long m_bindAddress;

			WinsockInitializer m_winsockInitializer;
			UdpSocket m_socket;
			DevIOTimer * m_timer;
			bool m_registeredToPortForward;

			DevIO::kit::Thread m_receiveThread;
			volatile bool m_stopping;
	};

} }

#endif // _bacnetie_ChannelIP_h_
