//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _tw_EventWriteVar_h
#define _tw_EventWriteVar_h

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "Event.h"
#include "Property.h"

namespace DevIO {
	namespace Thingworx {

		class EventWriteVar : public Event
		{
		public:
			EventWriteVar(Property::Ptr property, OPCINFOVAR& sInfoVar, const std::shared_ptr<BYTE[]> &m);
			EventWriteVar(Property::Ptr property, jsoncons::json& obj);
			virtual void clean();
			virtual void process();
			virtual void process(jsoncons::json& obj);

		private:
			Property::Ptr m_property;
			std::string m_jsonValue;
			_OPCDEVIO_VALUE m_value;
			std::shared_ptr<BYTE[]> m_arrayMemory;
			FILETIME m_time;
			USHORT m_state;
		};

	}
}

#endif // _tw_EventWriteVar_h