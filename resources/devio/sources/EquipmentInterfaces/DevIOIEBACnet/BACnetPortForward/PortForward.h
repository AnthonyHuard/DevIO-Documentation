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

#ifndef _bacnetportforward_portforward_h_
#define _bacnetportforward_portforward_h_

#include "ntservice.h"
#include "DevIOKitParameter.h"
#include "DevIoKitMutex.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetPortForward {

	class UdpSocket;

	class PortForward
	{
		public:
			PortForward();

			void mainServiceThread(int &argc, char **argv);
			void signalMainServiceThread(NtService::SignalReason signalReason);

			unsigned short udpPort() const
				{ return m_udpPort; }

			enum Parameters
			{
				ParamUdpPort,					///< Port UDP du Data Link Layer IP
				ParamBindIP,					///< Adresse IP du Data Link Layer IP
				ParamLast
			};

			DevIOParameters parameters;	///< Liste des paramètres formels

			static PCSTR szVersion;	///< Version

		private:
			void receiveProcessing();
			static bool addressFromIP(unsigned long & address, const std::string & ip);
			static bool ipComponentToOctet(const std::string & asciiNumber, unsigned char & result);
			static std::string addressAndPortToString(unsigned long address, unsigned short port);
			static bool addressAndPortFromString(unsigned long & address, unsigned short & port, const std::string & text);

			volatile bool m_stopping;
			unsigned short m_udpPort;
			UdpSocket * m_socket;
			DevIOMutex m_mutex;

			bool m_serverRegistered;
			unsigned long m_registeredServerAddress;
			unsigned short m_registeredServerPort;
			DevIOTime m_registeredServerExpirationTime;

			static DevIOParameterDescription m_parametersDescription[];
	};

} }

#endif
