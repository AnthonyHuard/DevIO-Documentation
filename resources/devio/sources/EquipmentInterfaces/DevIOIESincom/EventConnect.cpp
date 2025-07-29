//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "EventConnect.h"
#include "interface.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace Sincom {


//-----------------------------------------------------------------------------
// class EventConnectDisconnect
//-----------------------------------------------------------------------------
EventConnectDisconnect::EventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_connectRequest( connectRequest )
{
}

void EventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}


//-----------------------------------------------------------------------------
// class EventConnect
//-----------------------------------------------------------------------------
EventConnect::EventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventConnect::process()
{
	std::string version;
	Interface::global().parameters[Interface::ParamEqVersion].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).getValue(version);

	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress,
		version);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

	equipment->startAction( new ActionConnect(*equipment, m_connectRequest) );

/*
	equipment->connect(m_connectRequest.data());

	m_connectRequest = DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT>(); // Acquitter la connexion


	DEVIO_SRV_WRITE sSrvWrite;
	memset( &sSrvWrite, 0, sizeof sSrvWrite );
	sSrvWrite.sHeader.usAcces				= DEVIO_ASYNCHRONE;
	sSrvWrite.sHeader.sStatus.usEquipment	= DEVIO_OK;
	sSrvWrite.hEquipmentHandle				= DEVIO_NO_HANDLE;
	sSrvWrite.hBlocHandle					= DEVIO_NO_HANDLE;
	sSrvWrite.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
	sSrvWrite.usNumberOfData = 1;
	strcpy( (PSZ)sSrvWrite.aucEquipmentAddress, equipment->id.equipmentAddress.c_str() );

	strcpy( (PSZ)sSrvWrite.aucBlocAddress, "ALARMS" );
	sSrvWrite.usBlocTypeIO = DEVIO_INPUT;

	DevIOReqSendL(	(PSZ) Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_WRITE,
					&sSrvWrite,
					sizeof(DEVIO_SRV_WRITE),
					DEVIO_PRIORITY_MIDDLE_HIGH );
*/
}


//-----------------------------------------------------------------------------
// class EventDisconnect
//-----------------------------------------------------------------------------
EventDisconnect::EventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventDisconnect::process()
{
	std::string version;
	Interface::global().parameters[Interface::ParamEqVersion].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).getValue(version);

	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress
		);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDisconnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) already disconnected" ) % equipmentId;
		clean();
		return;
	}

	equipment->wantToStop();
	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}


} }
