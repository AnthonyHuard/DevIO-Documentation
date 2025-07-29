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

#ifndef ActionModemResponse_h
#define ActionModemResponse_h

#include "Action.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class ActionModemResponse : public Action
	{
		public:
			virtual void trace(const std::string & text) const;
	};

	class SubActionModemResponse : public ActionModemResponse
	{
		public:
			bool modemUnplugged() const
				{ return m_modemUnplugged; }

		protected:
			SubActionModemResponse();
			~SubActionModemResponse();

			void startTimerModemResponse(unsigned long delai);
			void stopTimerModemResponse();
			void detectModemUnplugged(unsigned long eventMask);

			DevIOTimer m_timerModemResponse;
			bool m_modemUnplugged;

		private:
			void timerModemResponseCallback(const DevIOTimerEvent & event);
	};

} }

#endif // ActionModemResponse_h
