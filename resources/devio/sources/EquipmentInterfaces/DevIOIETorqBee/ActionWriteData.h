//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_ActionWriteData_h_
#define _hs_technik_ActionWriteData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace HSTechnikIE
{
	class ActionWriteOneData;
	class ActionWriteBloc;

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction);
			Result subActionWriteBlocCompleted(Result subActionResult, ActionWriteBloc& subAction);

		private:
			int m_currentData;
	};
} }

#endif
