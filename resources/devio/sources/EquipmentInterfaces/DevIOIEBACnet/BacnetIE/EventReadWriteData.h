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

#ifndef _bacnetie_EventReadWriteData_h
#define _bacnetie_EventReadWriteData_h

#include "BACnetIE/Event.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventReadWriteData : public Event
	{
		public:
			EventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual void clean();
			virtual void process();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif // _bacnetie_EventReadWriteData_h
