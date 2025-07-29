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

#ifndef _generiqueie_ActionReadData_h_
#define _generiqueie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace GeneriqueIE{

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction); //  mode atlantic
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);  //  mode atlantic
			Action::Result readPushData();
			Action::Result atlanticReadData();

			bool objectsTime(std::string& timestamp, DEVIO_SRV_OBJECT& object);
			void objectsValue(std::string& value, DEVIO_SRV_OBJECT& object);
	};
}}
#endif