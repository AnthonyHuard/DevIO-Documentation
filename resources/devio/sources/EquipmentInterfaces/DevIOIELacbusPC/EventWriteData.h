//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LacbusPCie_EventWriteData_h
#define _LacbusPCie_EventWriteData_h

#include "Event.h"
#include "FR1000.h"

namespace DevIO { namespace LacbusPCIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de lecture/écriture de données
	class EventWriteData : public Event
	{
		public:
			EventWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual void clean();
			virtual void process();			
			void setState(USHORT usState);
			bool checkAddr();
			int numRTU;
			bool bLacbus;
			bool bLock;
			int item;
			std::string dataType;
			bool EncodeUpdateTime(PtrLacbusPCMsg &lacbusPCMsg);
			bool EncodeShutDone(PtrLacbusPCMsg &lacbusPCMsg);
			bool EncodeCnxCmd(PtrLacbusPCMsg &lacbusPCMsg);
			bool EncodeWriteData(PtrLacbusPCMsg &lacbusPCMsg);
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
	};

} }

#endif