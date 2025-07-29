//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _trsiiie_EventReadWriteDayTime_h
#define _trsiiie_EventReadWriteDayTime_h

#include "Event.h"
#include "DevIOKit.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace TrsIIIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventReadWriteDayTime : public Event
	{
		public:
			EventReadWriteDayTime(DevIOAutoRequest<DEVIO_SRV_TIME> readWriteRequest);

		protected:
			virtual void clean();
			virtual void process();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_TIME> m_readWriteRequest;
	};

} }

#endif
