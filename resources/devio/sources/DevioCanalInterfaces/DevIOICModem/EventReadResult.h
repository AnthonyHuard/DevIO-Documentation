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

#ifndef EventReadResult_h
#define EventReadResult_h

#include "EventDispatchable.h"
#include <windows.h>
#include <string>

namespace DevIO { namespace ICModem {

	class EventReadResult : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventReadResult(unsigned long aOpenId, unsigned long aEventMask, unsigned long aComErrors, const COMSTAT & aComStatus);
			EventReadResult(unsigned long aError, unsigned long aOverlappedResultId, unsigned long aEventMask, unsigned long aComErrors, const COMSTAT & aComStatus, unsigned long aNumberOfBytesTransferred, const char * aData);

			virtual void process();

			const unsigned long eventMask;
			const unsigned long comErrors;
			const COMSTAT comStatus;
			const std::string data;

		private:
			const unsigned long m_error;
			const unsigned long m_openId;
	};

} }

#endif // EventReadResult_h
