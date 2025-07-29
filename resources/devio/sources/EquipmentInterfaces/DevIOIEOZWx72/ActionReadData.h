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

#ifndef _ozwx72ie_ActionReadData_h_
#define _ozwx72ie_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE
{
	class ActionReadFault;
	class ActionReadEnergyIndicator;
	class ActionAuthentification;

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			static const std::map<std::string, unsigned short> nameOfMonth;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionReadInfo();
			Result subActionReadDataPoint();

			Result subActionHttpGetReadDataPointCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);
			Result subActionReadFaultCompleted(Result subActionResult, ActionReadFault & subAction);
			Result subActionReadEnergyIndicatorCompleted(Result subActionResult, ActionReadEnergyIndicator & subAction);


			std::string dateTimeValue(json_spirit::mObject data);
			std::string timeOfDayValue(json_spirit::mObject data);

			void replace(std::string& str, const std::string& from, const std::string& to);
	
			USHORT m_currentData;
	};
} }

#endif