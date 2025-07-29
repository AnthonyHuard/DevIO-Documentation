//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IEOpPr_ActionReadOneData_h_
#define _IEOpPr_ActionReadOneData_h_

#include "ActionData.h"


namespace DevIO { namespace IEOpenProtocol
{
	class EventBLM;
	class ActionReadOneData : public ActionData
	{
	public:
		ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, bool top = false, bool wait = true, bool process = true);
		ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, std::string const& parameters, bool process = true);
		USHORT failureReason() const { return m_failureReason; };
		struct MidValues {	
			std::vector<std::string>strData;
			std::vector<USHORT>dataType;
			std::vector<std::string>strDesc;
		};
		std::string m_response;
	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & evt);
		virtual Result processEvent(const EventTimerEquipment & evt);
		virtual Result processEvent(const EventBLM& evt);
		USHORT m_nDataLength;
		DEVIO_SRV_OBJECT & m_object;
		bool m_top;
		bool m_wait;
		bool m_process;
		std::string m_midCodeResponse;
		std::string m_midCode;
		std::string m_parameters;
	};

} }

#endif
