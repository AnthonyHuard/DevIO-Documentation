//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_EventUnsollData_h
#define _dnp3_EventUnsollData_h

#include "Event.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace DNP3IE {

	// class EventUnsollData
	class EventUnsollData : public Event
	{
		public:

			EventUnsollData(registrationInfo item, DNPDEFS_OBJ_GROUP_ID objectGroup, bool isEvent = false);

			virtual void process();

			static size_t registerBloc(PDEVIO_SRV_READ readRequest);
			static bool readBloc(BlocPtr bloc);

		private:
			SessionStruct m_sessionStruct;
			registrationInfo m_item;
			DNPDEFS_OBJ_GROUP_ID m_objectGroup;
			bool m_isEvent;

			static BlocDescList m_blocList;
			static DevIOMutex m_blocListMutex;

			bool setObjectValue(DEVIO_SRV_OBJECT& object, registrationInfo& item, PCHAR requestTail, ULONG& currentAdditionalLength);
			void setPvData(DEVIO_SRV_OBJECT& object, PCHAR data);
			void unsollicitedRead(registrationInfo& item);
			void unsollicitedReadWithNoRegistration(registrationInfo& item);
			void unsollicitedHisto(registrationInfo& item);
	};
}}
#endif

