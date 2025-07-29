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

#ifndef _orangeie_ActionReadData_h_
#define _orangeie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace OrangeIE
{
	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);

		private:
			void setCommandStatus(json_spirit::mObject& obj);
	};
} }

#endif