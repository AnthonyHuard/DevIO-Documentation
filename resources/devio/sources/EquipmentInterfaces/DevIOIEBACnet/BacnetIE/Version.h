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

#ifndef _bacnetie_Version_h_
#define _bacnetie_Version_h_

#include <string>

namespace DevIO { namespace BACnetIE
{

	class ProtocolVersion
	{
		public:
			ProtocolVersion(unsigned long aVersion = 1, unsigned long aRevision = 0);
		
			bool operator==(const ProtocolVersion & rhs) const;
			bool operator<(const ProtocolVersion & rhs) const;
			bool operator>(const ProtocolVersion & rhs) const;
			bool operator<=(const ProtocolVersion & rhs) const;
			bool operator>=(const ProtocolVersion & rhs) const;
			
			unsigned long version;
			unsigned long revision;
	};

} }

#endif // _bacnetie_Version_h_
