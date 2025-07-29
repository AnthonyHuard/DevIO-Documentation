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

#ifndef EventWriteResult_h
#define EventWriteResult_h

#include "EventDispatchable.h"

namespace DevIO { namespace ICModem {

	class EventWriteResult : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventWriteResult(unsigned long aError, unsigned long aOpenId, unsigned long aNumberOfBytesTransferred, unsigned long aWriteId);

			virtual void process();

			const unsigned long numberOfBytesTransferred;
			const unsigned long writeId;

		private:
			const unsigned long m_error;
			const unsigned long m_openId;
	};

} }

#endif // EventWriteResult_h
