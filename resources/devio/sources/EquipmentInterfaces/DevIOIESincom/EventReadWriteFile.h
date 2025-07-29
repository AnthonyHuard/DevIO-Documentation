//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_EventReadWriteFile_h
#define _sincom_EventReadWriteFile_h

#include "Event.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace Sincom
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

#endif // _sincom_EventReadWriteFile_h
