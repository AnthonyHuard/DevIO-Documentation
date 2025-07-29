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

#ifndef _mopcs_EventWriteVar_h
#define _mopcs_EventWriteVar_h

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>
#include "Event.h"
#include "Data.h"
#include "Equipment.h"
#include "ModelConfig.h"

namespace DevIO { namespace IoTHubServer {

	class EventWriteVar : public Event
	{
		public:
			EventWriteVar(ModelConfig::Ptr model, Data::Ptr data, OPCINFOVAR& sInfoVar, const boost::shared_array<BYTE> &m);
			EventWriteVar(ModelConfig::Ptr model, Equipment::Ptr e);
			virtual void clean();
			virtual void process();
			Data::Ptr data() { return m_data; }
			_OPCDEVIO_VALUE& value() { return m_value; }
			FILETIME& time() { return m_time; }
			USHORT state() { return m_state; }
			USHORT typeRecord() { return m_typeRecord; }
			BOOL histoValue() { return m_histoValue; }
			BOOL isHisto() { return m_isHisto; }
			ModelConfig::Ptr model() const { return m_model; }
			Equipment::Ptr equipment() const { return m_equipment; }
			virtual void messageId(__int64 mid) { m_messageId = mid; }
			__int64 messageId() const { return m_messageId; }

		private:
			Data::Ptr m_data;
			_OPCDEVIO_VALUE m_value;
			boost::shared_array<BYTE> m_arrayMemory;
			FILETIME m_time;
			USHORT m_state;
			USHORT m_typeRecord;
			BOOL m_histoValue;
			BOOL m_isHisto;
			ModelConfig::Ptr m_model;
			Equipment::Ptr m_equipment;
			__int64 m_messageId;
	};
}}
#endif // _mopcs_EventWriteVar_h
