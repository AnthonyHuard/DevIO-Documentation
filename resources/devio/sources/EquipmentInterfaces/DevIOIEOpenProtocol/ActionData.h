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

#ifndef _IEOpPr_ActionData_h_
#define _IEOpPr_ActionData_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>
#include "boost/shared_array.hpp"
#include <vector>
#include <list>

namespace DevIO { namespace IEOpenProtocol
{

	class ActionData : public Action
	{
	public:

		typedef std::vector<USHORT> RecordTypes;
		static const RecordTypes recordTypes;

		ActionData(Equipment & equipment);

		USHORT parseAddress(bool read, DEVIO_SRV_OBJECT & object, std::string & command, std::string& midCode, std::string const& parameters = std::string()) const;
		USHORT parsePSetParam(DEVIO_SRV_OBJECT & object, std::string & strparamlist, std::string& midCode) const;
		USHORT WritePSetDes(DEVIO_SRV_OBJECT & object, std::string & strparamlist, std::string& midCode) const;
		USHORT parseMID(bool &read,DEVIO_SRV_OBJECT & object, std::string & strparamlist, std::string& midCode, std::string const& parameters = std::string()) const;
		std::string MIDbuilder(bool read, DEVIO_SRV_OBJECT & object,std::string& midCode) const;
		USHORT parseResponse(std::string const& midCode, const std::string & response);
		static std::string searchResponse(std::string& midCode);
		static std::string lrZeropadd(std::string const& strValue, USHORT lng, bool RL = true);
		int m_TraceTyp;	
		USHORT m_DataRev;
		USHORT m_SendAlt;
		int m_DataFirstIdx;
		int m_DataLastIdx;
		USHORT m_PrmCount;

	protected:
		virtual Result processEvent(const EventTimerEquipment & evt);
	
		USHORT m_failureReason;
	};

} }

#endif
