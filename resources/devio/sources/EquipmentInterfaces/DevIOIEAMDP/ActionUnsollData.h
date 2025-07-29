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

#ifndef _amdp_ActionUnsollData_h_
#define _amdp_ActionUnsollData_h_

#include "Action.h"
#include "Equipment.h"

#define SELECTED_PRG "SELECTED_PRG"
namespace DevIO { namespace AMDPIE
{
	class ActionUnsollData : public Action
	{
		public:
			ActionUnsollData(Equipment & equipment, Equipment::s_msgInfo& msgInfo);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual void clean();
			
		private :
			Action::Result sendUnsollicitedOneData(json_spirit::mObject& obj);
			Action::Result sendUnsollicitedOneBloc(json_spirit::mObject& obj);
			Equipment::s_msgInfo m_msgInfo;
			DevIOTime m_now;
	};

} }

#endif
