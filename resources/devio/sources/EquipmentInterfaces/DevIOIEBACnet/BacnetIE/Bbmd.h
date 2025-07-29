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

#ifndef _bacnetie_Bbmd_h_
#define _bacnetie_Bbmd_h_

#include "BACnetIE/IpLpdu.h"
#include <vector>
#include <map>

namespace DevIO { namespace BACnetIE
{

	class Bbmd
	{
		public:
			Bbmd();

			unsigned short setup(const std::string & dataBasePath, const std::string & internalName);

			void broadcastToAllBbmdAndForeignDevices(const std::string & npdu);
			void processForwardedNpdu(IpLpduForwardedNpdu & forwardedNpdu);
			bool processRegisterForeignDevice(const std::string & source, IpLpduRegisterForeignDevice & registerForeignDevice);
			bool processDeleteForeignDeviceTableEntry(IpLpduDeleteForeignDeviceTableEntry & deleteForeignDeviceTableEntry);
			bool processDistributeBroadcastToNetwork(const std::string & source, IpLpduDistributeBroadcastToNetwork & distributeBroadcastToNetwork);
			void processOriginalBroadcastNpdu(const std::string & source, IpLpduOriginalBroadcastNpdu & originalBroadcastNpdu);

		private:
			void removeExpiredFdtEntries();

			bool m_configured;

			typedef std::vector<BroadcastDistributionTableEntry> BdtEntries;
			BdtEntries bdtEntries;

			typedef std::map<std::string, ForeignDeviceTableEntry> FdtEntries;
			FdtEntries fdtEntries;
	};

} }

#endif // _bacnetie_Bbmd_h_
