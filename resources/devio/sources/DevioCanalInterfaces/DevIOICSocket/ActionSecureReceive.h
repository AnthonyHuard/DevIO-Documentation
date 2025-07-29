//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionSecureReceive_h_
#define _icsocket_ActionSecureReceive_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionSecureReceive : public Action
	{
		public:
			ActionSecureReceive(Socket & socket, const std::string& data);
			~ActionSecureReceive();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);
			virtual Result processEvent(const EventTimerSocket & event);

		private:
			std::string m_data;
			char m_buffer[1024];
			int m_bufferLen;
	};

} }

#endif // _icsocket_ActionSecureReceive_h_
