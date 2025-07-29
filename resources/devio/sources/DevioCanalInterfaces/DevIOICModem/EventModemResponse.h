//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef EventModemResponse_h
#define EventModemResponse_h

#include "EventDispatchable.h"
#include "Modem.h"
#include <list>

namespace DevIO { namespace ICModem {

	class EventModemResponse : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			typedef std::list<std::string> Lines;

			EventModemResponse( Modem::ResponseState aResponseState, const Lines & aLines = Lines() );

			virtual void process();

			Lines lines() const
				{ return m_lines; }

			const Modem::ResponseState responseState;

		private:
			Lines m_lines;
	};

} }

#endif // EventModemResponse_h
