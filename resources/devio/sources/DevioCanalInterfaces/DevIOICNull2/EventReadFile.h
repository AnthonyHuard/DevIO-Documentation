//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventReadFile_h
#define _icnull2_EventReadFile_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
{
	class EventReadFile : public Event
	{
		public:
			EventReadFile();
			
		protected:
			virtual void process();
			void writeFile( std::string path, std::string input );
			void readFile( std::string path );
	};

} }

#endif
