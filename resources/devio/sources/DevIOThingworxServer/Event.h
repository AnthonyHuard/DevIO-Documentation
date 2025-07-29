//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _tw_Event_h
#define _tw_Event_h

#include <DevIoKitNonCopiable.h>

#include <jsoncons/json.hpp>

namespace DevIO { namespace Thingworx {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement abstrait
	class Event : private DevIONonCopiable
	{
	public:
		typedef std::shared_ptr<Event> Ptr;

		virtual ~Event() {}
		virtual void clean() {}
		virtual void process() = 0;
		virtual void process(jsoncons::json& obj) {}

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

} }

#endif // _tw_Event_h
