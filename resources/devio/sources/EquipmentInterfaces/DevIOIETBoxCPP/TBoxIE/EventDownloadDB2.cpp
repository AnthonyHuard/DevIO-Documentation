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

#include "TBoxIE/EventDownloadDB2.h"
#include "TBoxIE/interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace TBoxIE {


EventTCommDownloadDB2MSec::EventTCommDownloadDB2MSec(
	const EquipmentId & aId,
	BOOL aRet,
	ULONG aErrorCode,
	int aNumberOfRecordsRead,
	PTBOXDATARECORDMSEC aTBoxDataBuffer)
	: id(aId)
	, bRet(aRet)
	, ErrorCode(aErrorCode)
	, NumberOfRecordsRead(aNumberOfRecordsRead)
{
	if(aNumberOfRecordsRead)
	{
		pTBoxDataBuffer = new TBOXDATARECORDMSEC[aNumberOfRecordsRead];
		memcpy(pTBoxDataBuffer,aTBoxDataBuffer,sizeof(TBOXDATARECORDMSEC)*aNumberOfRecordsRead);
	}
	else
	{
		pTBoxDataBuffer = NULL;
	}
}
EventTCommDownloadDB2MSec::~EventTCommDownloadDB2MSec()
{
	if(pTBoxDataBuffer)
		delete pTBoxDataBuffer;
}

void EventTCommDownloadDB2MSec::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTCommDownloadDB2MSec for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}


} }