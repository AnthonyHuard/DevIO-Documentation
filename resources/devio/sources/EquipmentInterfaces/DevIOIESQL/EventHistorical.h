//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------



#ifndef EventHistorical_h
#define EventHistorical_h

#include "DevIOKitAutoRequest.h"
#include "Event.h"
#include "Equipment.h"


namespace DevIO { namespace IESQL {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de lecture d'historique
class EventHistorical : public Event
{
	public:
		EventHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest );

		virtual void clean();

	protected :

		virtual void process();

	private:
		
		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
};
}}

#endif // EventHistorical_h