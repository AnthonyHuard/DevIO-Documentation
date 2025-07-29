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

#ifndef _bacnetportforward_IpLpdu_h_
#define _bacnetportforward_IpLpdu_h_

namespace DevIO { namespace BACnetPortForward
{

	class IpLpdu
	{
		public:
			enum
			{
				BvlcType = 0x81
			};
	};

} }

#endif // _bacnetportforward_IpLpdu_h_
