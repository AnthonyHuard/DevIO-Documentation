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

#include "ActionDeleteFile.h"
#include "Equipment.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

ActionDeleteFile::ActionDeleteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest, true )
{
}

std::string ActionDeleteFile::traceName() const
{
	return "deleting file";
}

RpcResult ActionDeleteFile::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	std::ostringstream oss;
	oss	<< "C_DELETE_M("
		<< "host=" << hostName
		<< ", machine=" << machine
		<< ", orderNum=" << orderNum
		<< ", sfc=" << 1
		<< ", name1=" << m_destination
		<< ", name2="
		<< ")";
	m_requestText = oss.str();

	return m_equipment.getRpcMachine()->c_delete_m(	binding,
													const_cast<unsigned char *>(hostName),
													const_cast<unsigned char *>(machine),
													orderNum,
													1,
													reinterpret_cast<unsigned char *>( const_cast<char *>(m_destination.c_str()) ),
													reinterpret_cast<unsigned char *>( const_cast<char *>("") ) );
}

Action::Result ActionDeleteFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	m_destination = (PSZ)m_fileRequest->sFile.aucDirFileEquipment;

	SincomResult result = callRequest();

	if (result == ActionRpc::Async)
	{
		return StillActive;
	}

	if (result == ActionRpc::ResultOk)
	{
		m_fileRequest->usState = DEVIO_OK;
		return Completed;
	}

	m_fileRequest->usState = DEVIO_NO_OK;
	return Failed;
}

Action::Result ActionDeleteFile::processEvent(const EventRpcComplete & event)
{
	SincomResult result = event.m_result;

	if (result == ActionRpc::ResultOk)
	{
		m_fileRequest->usState = DEVIO_OK;
		return Completed;
	}

	m_fileRequest->usState = DEVIO_NO_OK;
	return Failed;
}

} }
