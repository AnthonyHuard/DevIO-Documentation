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

#ifndef _bacnetie_NatMap_h_
#define _bacnetie_NatMap_h_

#include <vector>
#include <string>

namespace DevIO { namespace BACnetIE
{

	class NatMap
	{
		public:
			NatMap();

			unsigned short setup(const std::string & dataBasePath, const std::string & internalName);
			const std::string & getPublicIP(const std::string & destination) const;

		private:
			class NatEntry
			{
				public:
					unsigned long filter;
					unsigned long mask;
					std::string publicIP;
			};

			bool m_configured;

			typedef std::vector<NatEntry> NatEntries;
			NatEntries natEntries;
	};

} }

#endif // _bacnetie_NatMap_h_
