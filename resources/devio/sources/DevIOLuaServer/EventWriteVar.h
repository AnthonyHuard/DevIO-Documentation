//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mluas_EventWriteVar_h
#define _mluas_EventWriteVar_h

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>
#include "Event.h"
#include "Data.h"
#include "Equipment.h"

namespace DevIO { namespace LuaServer {

	class EventWriteVar : public Event
	{
		public:
			EventWriteVar(std::vector<ScriptConfig::Ptr> scripts, Data::Ptr data, OPCINFOVAR& sInfoVar, const boost::shared_array<BYTE> &m);
			virtual void clean();
			virtual void process();
			Data::Ptr data() { return m_data; }
			_OPCDEVIO_VALUE& value() { return m_value; }
			FILETIME& time() { return m_time; }
			USHORT state() { return m_state; }
			Equipment::Ptr equipment() const { return m_equipment; }
			std::vector<ScriptConfig::Ptr> scripts() const { return m_scripts; }

		private:
			Data::Ptr m_data;
			_OPCDEVIO_VALUE m_value;
			boost::shared_array<BYTE> m_arrayMemory;
			FILETIME m_time;
			USHORT m_state;
			Equipment::Ptr m_equipment;
			std::vector<ScriptConfig::Ptr> m_scripts;
	};

}}
#endif // _mluas_EventWriteVar_h

