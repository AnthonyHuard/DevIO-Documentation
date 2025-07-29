//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_ActionWriteData_h_
#define _sgeneriqueie_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace GeneriqueIE
{
	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			Action::Result atlanticWriteData();

			std::string convertValueToWrite(DEVIO_SRV_OBJECT sObject);
	};
}}
#endif