//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionReadData.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include <DevIOKitTrace.h>
#include <DevIOKitTime.h>
#include <DevIOKitValue.h>

namespace DevIO { namespace Sincom {

// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

RpcResult ActionReadData::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	unsigned char* varSet = (unsigned char*)"";
	std::string varDescription;
	if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ).empty() )
	{
		Interface::global().parameters[Interface::ParamDataDescription].in( (PSZ) m_readWriteRequest->sObject[0].aucParameters ).getValue(varDescription);
	}
	else
		varSet = m_readWriteRequest->aucBlocAddress;

	std::ostringstream oss;
	oss	<< "T_VAR_M("
		<< "host=" << hostName
		<< ", machine=" << machine
		<< ", orderNum=" << orderNum
		<< ", varMode=" << 0
		<< ", varSet=" << (PSZ)varSet
		<< ", varDescription=" << varDescription
		<< ")";
	m_requestText = oss.str();
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nSending %s") % m_requestText;

	return m_equipment.getRpcMachine()->t_var_m(	binding,
													const_cast<unsigned char *>(hostName),
													const_cast<unsigned char *>(machine),
													orderNum,
													0,
													varSet,
													reinterpret_cast<unsigned char *>(const_cast<char *>(varDescription.c_str())) );
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if (m_equipment.disconnectionWaiting())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): waiting for disconnection - Action cancelled")
			% m_equipment.id;
		setAllDataState( DEVIO_MAX_ECHANGES );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocHost;
	if (Interface::global().parameters[Interface::ParamBlocHost]
			.in( (PSZ)m_readWriteRequest->aucBlocParameters ).getValue( blocHost ) &&
		blocHost != m_equipment.hostname())
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( !setup() ) return Failed;

	SincomResult result = callRequest();

	if (result == ActionRpc::Async)
	{
		return StillActive;
	}
	else if (result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		return StillActive;
	}

	if (result == ActionRpc::ResultOk)
		return Completed;

	reportDisconnect();

	setAllDataState( DEVIO_NO_ANSWER );
	return Failed;
}

Action::Result ActionReadData::processEvent(const EventRpcComplete & event)
{
	SincomResult result = event.m_result;

	if (result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		return StillActive;
	}

	if (result == ActionRpc::ResultOk)
		return Completed;

	reportDisconnect();

	setAllDataState( DEVIO_NO_ANSWER );
	return Failed;
}

Action::Result ActionReadData::processEvent(const EventRpc & event)
{
	if (event.m_orderNum != m_orderNum)
		return StillActive;

	stopTimer();

	if (event.m_kind == EventRpc::Report)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Report says : %s") % resultCodeToText(event.m_number[0]);
		setAllDataState( DEVIO_NO_OK );
		return Failed;
	}

	if ( std::string( (PSZ)m_readWriteRequest->aucBlocAddress ).empty() )
	{
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[0].usType), m_readWriteRequest->sObject[0].sValue );

		m_readWriteRequest->sObject[0].usState = devioValue << event.m_varData;
		m_readWriteRequest->sObject[0].sTime = DevIOTime::now();
	}
	else
	{
		DevIOTime now = DevIOTime::now();
		std::vector<std::string> values;
		Equipment::tokenize(values, event.m_varData, '|');

		for (unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DevIO::kit::AutoValue position( static_cast<e_DEVIO_Objects>(DEVIO_DATA_USHORT) );
			std::string address( (PSZ)m_readWriteRequest->sObject[i].aucAddress );
			std::string::size_type p = address.rfind('/');
			if (p == std::string::npos)
			{
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
				continue;
			}

			USHORT ok = position << address.substr(p+1);

			if (ok == DEVIO_OK && position.value().us < values.size())
			{
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue );

				m_readWriteRequest->sObject[i].usState = devioValue << values[position.value().us];
				m_readWriteRequest->sObject[i].sTime = now;
			}
			else
			{
				// Position dans varset incorrecte
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
			}
		}
	}

	return Completed;
}

///////----------------------------------------------------


} }
