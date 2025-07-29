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

#ifndef _rotronicRMSie_EventReadHistorical_h
#define _rotronicRMSie_EventReadHistorical_h

#include "Event.h"

namespace DevIO { namespace rotronicRMSIE
{
//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture/écriture de fichier
	class EventReadHistorical : public Event
	{
		public:
			EventReadHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual void clean();
			virtual void process();

			void setState(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
	};

}}
#endif