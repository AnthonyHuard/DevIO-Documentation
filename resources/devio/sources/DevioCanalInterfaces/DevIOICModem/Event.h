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

#ifndef Event_h
#define Event_h

#include <boost/shared_ptr.hpp>

namespace DevIO { namespace ICModem {

	class Action;

	class Event
	{
		public:
			typedef boost::shared_ptr<Event> Ptr;

			virtual ~Event() {}

			virtual void clean() {}
			virtual void process() {}

		protected:
			Event() {}

			void startActionByChannel(Action * action);
			void cancelAllChannelActions();
	};

} }

#endif // Event_h
