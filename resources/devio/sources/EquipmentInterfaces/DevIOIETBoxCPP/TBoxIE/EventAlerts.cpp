//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "TBoxIE/EventAlerts.h"
#include "TBoxIE/interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace TBoxIE {


EventTCommDownloadAlerts::EventTCommDownloadAlerts(
	const EquipmentId & aId,
	BOOL aRet,
	ULONG aErrorCode,
	int acRecords,
	PTCOMMEVENTRECORD aTBoxEventBuffer,
	DWORD adwTo)
	: id(aId)
	, bRet(aRet)
	, ErrorCode(aErrorCode)
	, cRecords(acRecords)
	, dwTo(adwTo)
{
	if(acRecords)
	{
		pTBoxEventBuffer = new TCOMMEVENTRECORD[acRecords];
		memcpy(pTBoxEventBuffer,aTBoxEventBuffer,sizeof(TCOMMEVENTRECORD)*acRecords);
	}
	else
	{
		pTBoxEventBuffer = NULL;
	}
}
EventTCommDownloadAlerts::~EventTCommDownloadAlerts()
{
	if(pTBoxEventBuffer)
		delete pTBoxEventBuffer;
}

void EventTCommDownloadAlerts::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTCommDownloadAlerts for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}

EventTCommReadMultipleAlerts::EventTCommReadMultipleAlerts(
	const EquipmentId & aId,
	BOOL aRet,
	ULONG aErrorCode,
	int acRecords,
	PTBOXALERT aTBoxAlert,
	DWORD adwTo)
	: id(aId)
	, bRet(aRet)
	, ErrorCode(aErrorCode)
	, cRecords(acRecords)
	, dwTo(adwTo)
{
	if(acRecords)
	{
		pTBoxAlert = new TBOXALERT[acRecords];
		memcpy(pTBoxAlert,aTBoxAlert,sizeof(TBOXALERT)*acRecords);
	}
	else
	{
		pTBoxAlert = NULL;
	}
}
EventTCommReadMultipleAlerts::~EventTCommReadMultipleAlerts()
{
	if(pTBoxAlert)
		delete pTBoxAlert;
}

void EventTCommReadMultipleAlerts::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTCommReadMultipleAlert for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}



} }