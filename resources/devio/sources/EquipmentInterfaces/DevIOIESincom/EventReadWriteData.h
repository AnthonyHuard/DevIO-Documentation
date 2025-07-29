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

#ifndef _sincom_EventReadWriteData_h
#define _sincom_EventReadWriteData_h

#include "Event.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace Sincom
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventReadWriteData : public Event
	{
		public:
			EventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			void resetRequest();

		protected:
			virtual void clean();
			virtual void process();

			void setState(USHORT usState);
	};

} }

#endif // _sincom_EventReadWriteData_h
