//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _jsonmqttie_ActionWriteData_h_
#define _jsonmqttie_ActionWriteData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace JsonMQTTIE
{

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionWriteData();

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			json_spirit::mValue value(DEVIO_SRV_OBJECT& sObject);
	};

} }

#endif