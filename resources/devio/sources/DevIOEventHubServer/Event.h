//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mevths_Event_h
#define _mevths_Event_h

#include <DevIoKitNonCopiable.h>

#include <memory>

namespace DevIO {	namespace EventHubServer {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
	class Event : private DevIONonCopiable
	{
		public:
			typedef std::shared_ptr<Event> Ptr;

			virtual ~Event() {}
			virtual void clean() {}
			virtual void process() = 0;

		protected:
			Event() {}
	};

//-----------------------------------------------------------------------------
/// @brief Représente un évenement d'arret de l'interface équipement
	class EventQuit : public Event
	{
		protected:
			virtual void process();
	};

}}
#endif // _mevths_Event_h

