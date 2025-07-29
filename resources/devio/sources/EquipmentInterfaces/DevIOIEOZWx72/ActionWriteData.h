//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_ActionWriteData_h_
#define _ozwx72ie_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE
{
	class ActionAuthentification;
	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionWriteData();

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionWriteDataPoint();

			Result subActionHttpGetWriteDataPointCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);

			std::string type(DEVIO_SRV_OBJECT& sObject);
			std::string value(DEVIO_SRV_OBJECT& sObject, const std::string& type);

			USHORT m_currentData;
	};

} }

#endif