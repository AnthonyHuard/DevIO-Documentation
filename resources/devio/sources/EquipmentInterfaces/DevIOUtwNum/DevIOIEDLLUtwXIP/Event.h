//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _Event_h
#define _Event_h

#include "DevIoKitNonCopiable.h"
#include "DevIoKitMemory.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement abstrait
class Event : private DevIONonCopiable
{
	public:
		typedef DevIOSharedPtr<Event> Ptr;

		virtual ~Event() {}
		virtual void clean() {}
		virtual void process() {}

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

#endif // _Event_h
