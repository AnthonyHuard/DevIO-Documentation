//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _EventTimer_h
#define _EventTimer_h

#include "Event.h"

#include <string>

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de timer de socket
class EventTimer : public Event
{
	public:

		EventTimer( const std::string &channelAddress, const std::string &callAddress, ULONG s, UCHAR mid );
		virtual void clean();

		const std::string m_channelAddress;
		const std::string &m_callAddress;
		ULONG m_socket;
		UCHAR m_mid;
		
	protected:
		virtual void process();
};

#endif // _EventTimer_h
