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

#ifndef _bacnetie_Address_h_
#define _bacnetie_Address_h_

#include "BACnetIE/Error.h"
#include <string>

namespace DevIO { namespace BACnetIE
{

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorBadIpAddress )

	class Address
	{
		public:
			typedef unsigned short Net;
			enum Local { local };

			Address();

			bool operator<(const Address & rhs) const;
			bool operator==(const Address & rhs) const;
			bool operator!=(const Address & rhs) const;

			bool isLocal() const;
			Net net() const;
			void setNet(Local aLocal);
			void setNet(Net value);

			static void writeAdrTo(std::ostream & os, const std::string & adr);
			static void writeAdrTo(std::ostream& os, const std::vector<BYTE>& adr);
			static std::string adrToText(const std::string & adr);
			static std::string adrToText(const std::vector<BYTE> & adr);

			static Address makeFromIpAndPort(const std::string & ipAndPort);
			static Address makeFromIpAndPort(const std::string & ipAndPort, unsigned short defaultPort);
			static Address makeFromVMAC(const std::string& vmac);
			static Address makeFromUrlEndpoint(const std::string& urlEndpoint, const std::string& certName,
				bool currentUser, bool acceptUntrusted);
			static unsigned short ipComponentToInt(const std::string & asciiNumber, unsigned short maxValue, bool hex = false);

			std::string adr;

			// BACnet SC Hub/Direct connecxions informations
			std::string urlEndpoint;
			std::string bscIP;
			std::string bscPath;
			std::string certName;
			bool currentUser;
			bool acceptUntrusted;
			int bscPort;

			static const Net broadcast;

		private:
			bool m_local;
			Net m_net;

		friend std::ostream & operator<<(std::ostream & os, const Address & rhs);
	};

} }

#endif // _bacnetie_Address_h_
