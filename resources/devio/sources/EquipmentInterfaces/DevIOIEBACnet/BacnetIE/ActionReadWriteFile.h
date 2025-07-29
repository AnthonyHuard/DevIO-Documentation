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

#ifndef _bacnetie_ActionReadWriteFile_h_
#define _bacnetie_ActionReadWriteFile_h_

#include "BACnetIE/Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	class ActionReadWriteFile : public Action
	{
		protected:
			ActionReadWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

			virtual void clean();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
	};

} }

#endif // _bacnetie_ActionReadWriteFile_h_
