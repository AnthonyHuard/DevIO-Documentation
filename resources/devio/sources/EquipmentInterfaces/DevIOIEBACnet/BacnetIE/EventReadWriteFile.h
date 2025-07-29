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

#ifndef _bacnetie_EventReadWriteFile_h
#define _bacnetie_EventReadWriteFile_h

#include "BACnetIE/Event.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace BACnetIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de fichier
	class EventReadWriteFile : public Event
	{
		public:
			EventReadWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual void clean();
			virtual void process();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_FILE> m_fileRequest;
	};

} }

#endif // _bacnetie_EventReadWriteFile_h
