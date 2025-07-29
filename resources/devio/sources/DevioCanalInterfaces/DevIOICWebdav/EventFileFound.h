#ifndef _ICWebd_EventFileFound_h
#define _ICWebd_EventFileFound_h

#include "Event.h"
#include "WebDrvId.h"
#include "WebDrv.h"

namespace DevIO { namespace ICWebd {

	class EventFileFound : public Event
	{
	public:

		EventFileFound(const std::string& webdrvId,const std::string& flname);
		virtual void clean();

		std::string m_webdrvId;
	
		std::string m_flName;
	protected:
		virtual void process();

	};

}}
#endif // _ICWebd_EventFileFound_h