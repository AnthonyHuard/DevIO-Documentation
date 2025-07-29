//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _focas_Action_h_
#define _focas_Action_h_

#include "DevIoKitMemory.h"
#include <string>

namespace DevIO { namespace Focas
{

	class Equipment;
	class EventTimerEquipment;
	class EventFocas;
	class EventReadWriteData;

	class Action
	{
		public:
			typedef DevIOSharedPtr<Action> Ptr;

			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

			virtual ~Action();

			Result doStart();

			void cleanAction();
			virtual Result processEvent(const EventTimerEquipment & event) { return Completed; }
			virtual Result processEvent(const EventFocas & event) { return Completed; }
			virtual Result processEvent(const EventReadWriteData & event) { return Completed; }

			void traceStart() const;
			void traceEnd(Result result) const;

		protected:
			Action(Equipment & equipment);

			virtual std::string traceName() const = 0;
			virtual void clean() {};
			virtual Result start() = 0;

			bool checkEquipmentConnected();

			Equipment & m_equipment;

		private:
			Action::Ptr m_subAction;
	};

} }

#endif // _focas_Action_h_
