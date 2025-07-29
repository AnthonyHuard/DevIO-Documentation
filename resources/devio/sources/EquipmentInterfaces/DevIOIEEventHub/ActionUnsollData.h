//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _eventhubie_ActionUnsollData_h_
#define _eventhubie_ActionUnsollData_h_

#include "Equipment.h"
#include "Action.h"
#include "DevioOPCServer.h"
namespace DevIO { namespace EventHubIE {

	class ActionUnsollData : public Action
	{
		public:
			ActionUnsollData(Equipment& equipment, Equipment::s_msgInfo&  msgInfo);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			bool readData();
			bool setIthems(const std::string& dataAddress, json_spirit::mObject& dataObject);
			void opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState);

			Equipment::s_msgInfo m_msgInfo;
	};
}}
#endif