//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _nexcapie_EventReadWriteData_h
#define _nexcapie_EventReadWriteData_h

#include "Event.h"

namespace DevIO { namespace nexcapIE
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

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};
}}
#endif