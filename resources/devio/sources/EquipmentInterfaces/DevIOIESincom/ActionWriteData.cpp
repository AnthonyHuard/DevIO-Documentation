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

#include "ActionWriteData.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include "Equipment.h"
#include "Interface.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

namespace DevIO { namespace Sincom {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

RpcResult ActionWriteData::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	unsigned char* varSet = (unsigned char*)"";
	std::string varDescription;
	std::string varData;
	if ( m_readWriteRequest->usNumberOfData == 1 )
	{
		Interface::global().parameters[Interface::ParamDataDescription].in( (PSZ) m_readWriteRequest->sObject[0].aucParameters ).getValue(varDescription);

		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[0].usType), m_readWriteRequest->sObject[0].sValue );

		devioValue >> varData;
	}
	else
	{
		varSet = m_readWriteRequest->aucBlocAddress;

		std::vector<std::string> values( m_readWriteRequest->usNumberOfData );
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
				devioValue >> values[position.value().us];
			}
			else
			{
				// Position dans varset incorrecte
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
			}
		}

		varData = Equipment::join(values.begin(), values.end(), "|");
	}

	std::ostringstream oss;
	oss	<< "R_VAR_M("
		<< "host=" << hostName
		<< ", machine=" << machine
		<< ", orderNum=" << orderNum
		<< ", varMode=" << 0
		<< ", varSet=" << varSet
		<< ", varDescription=" << varDescription
		<< ", varData=" << varData
		<< ")";
	m_requestText = oss.str();
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nSending %s") % m_requestText;


	return m_equipment.getRpcMachine()->r_var_m(	binding,
													const_cast<unsigned char *>(hostName),
													const_cast<unsigned char *>(machine),
													orderNum,
													0,
													varSet,
													reinterpret_cast<unsigned char *>(const_cast<char *>(varDescription.c_str())),
													reinterpret_cast<unsigned char *>(const_cast<char *>(varData.c_str())) );
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( !setup() ) return Failed;

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	std::string blocHost;
	if (Interface::global().parameters[Interface::ParamBlocHost]
			.in( (PSZ)m_readWriteRequest->aucBlocParameters ).getValue( blocHost ) &&
		blocHost != m_equipment.hostname())
	{
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if ( m_readWriteRequest->usNumberOfData == 0 )
		return Failed;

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

Action::Result ActionWriteData::processEvent(const EventRpcComplete & event)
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

Action::Result ActionWriteData::processEvent(const EventRpc & event)
{
	stopTimer();

	if (event.m_kind == EventRpc::Report && event.m_reportType == 5)
	{
		setAllDataState( DEVIO_OK );
	}
	else
	{
		setAllDataState( DEVIO_NO_OK );
	}

	return Completed;
}



} }
