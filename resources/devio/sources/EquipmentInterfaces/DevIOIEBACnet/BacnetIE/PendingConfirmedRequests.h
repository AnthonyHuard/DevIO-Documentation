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

#ifndef _bacnetie_PendingConfirmedRequests_h_
#define _bacnetie_PendingConfirmedRequests_h_

#include "BACnetIE/ApplicationLayerTsm.h"
#include "BACnetIE/EquipmentId.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class PendingConfirmedRequests : public std::map<ApplicationLayerTsm::Id, EquipmentId>
	{
	};

} }

#endif // _bacnetie_PendingConfirmedRequests_h_
