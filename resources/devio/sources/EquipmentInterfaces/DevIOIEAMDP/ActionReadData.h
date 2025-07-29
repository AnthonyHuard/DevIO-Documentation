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

#ifndef _amdp_ActionReadData_h_
#define _amdp_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "Equipment.h"

namespace DevIO { namespace AMDPIE
{
	class ActionReadOneBloc;
	class ActionReadOneData;

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc & subAction);
			Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction);

		private :
			std::vector<Equipment::s_msgInfo> m_msgs;
			int m_currentData;
	};

} }
#endif