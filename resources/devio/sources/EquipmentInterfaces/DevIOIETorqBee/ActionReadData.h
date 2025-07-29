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

#ifndef _hs_technik_ActionReadData_h_
#define _hs_technik_ActionReadData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace HSTechnikIE
{
	class ActionReadOneData;
	class ActionReadOneBloc;

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction);
			Result subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc& subAction);

		private:
			int m_currentData;
	};

}}

#endif
