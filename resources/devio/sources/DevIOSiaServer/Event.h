//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_Event_h
#define _mopcs_Event_h

#include <DevIoKitNonCopiable.h>

#include <memory>

namespace DevIO { namespace SiaServer {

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
	/// @brief Représente un évenement d'arret
	class EventQuit : public Event
	{
	protected:
		virtual void process();
	};
}}
#endif // _mopcs_Event_h
