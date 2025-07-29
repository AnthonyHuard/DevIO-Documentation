//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _EventChannel_h
#define _EventChannel_h

#include "Event.h"
#include "AutoRequest.h"
#include <string>

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class EventChannel : public Event
{
	public:
		EventChannel(const char *s, unsigned long l, PDEVIO_SRV_SEND e);
		~EventChannel();
		virtual void clean();

		std::string m_source;
		PDEVIO_SRV_SEND m_eventData;

	protected:
		virtual void process();
		unsigned long m_length;
};

#endif // _EventChannel_h
