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

#include "TBoxIE/EventEndFunction.h"
#include "TBoxIE/ActionTime.h"
#include "TBoxIE/Equipment.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/Error.h"
#include "DevIOKitTrace.h"
#include <time.h>

namespace DevIO { namespace TBoxIE {

ActionTime::ActionTime(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest)
	: Action( equipment )
	, m_timeRequest( timeRequest )
	, dwTimeStamp(0)
{
}

std::string ActionTime::traceName() const
{
	return "Time";
}

void ActionTime::clean()
{
	m_TCommSetOrGetTimeThread.wait();
	Action::clean();
	setDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionTime::start()
{
	
	//recherche ou création du alternate channel
	FileAlternateChannelId AlternateChannelId(	m_timeRequest->sHeader.aucChannelInterface,
												m_timeRequest->sHeader.aucChannelAddress,
												m_timeRequest->aucEquipmentCallAddress);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(!AltChannel)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData not found alternateChannel for:[%s]")%AlternateChannelId;
		setDataState( DEVIO_SYSTEM_ERROR );
		return Failed;
	}	
	if( !AltChannel->IsConnect())
		m_equipment.setConnected(false);
	if ( !checkEquipmentConnected() )
	{
		setDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}
	hFileInUse = AltChannel->m_hFile;

	switch ( m_timeRequest.rid() )
	{
		case DEVIO_RID_READ_DAYTIME:
			m_state = e_GetTime;
			break;

		case DEVIO_RID_WRITE_DAYTIME:
			m_state = e_SetTime;
			dwTimeStamp = GeTimeInData();
			break;

		default:
			setDataState( DEVIO_NOT_SUPPORTED );
			return Failed;
	}
	
	m_TCommSetOrGetTimeThread.start(this, &ActionTime::processingTCommSetOrGetTime);
	
	return StillActive;
}

Action::Result ActionTime::processEvent(const EventEndFunction & event)
{

	if(!event.bRet)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nERROR ActionTime::processEvent=> NOT OK for[%s]\n")% m_equipment.id;	
		setDataState( Interface::global().ErrorTCommToDevIO(event.ErrorCode)  );
		return Failed;
	}
	else
	{

		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n ActionTime::processEvent=> OK for[%s]") % m_equipment.id;		

		if(m_state == e_SetTime)
			setDataState( DEVIO_OK );
		else
			setDataWithTime();
		
		return Completed;
	}

}


DWORD ActionTime::processingTCommSetOrGetTime(LPVOID unused)
{

	BOOL bRet=FALSE;
	ULONG ulErrorCode=0;
	try{
		if(m_state == e_SetTime)
		{
			bRet = TCommSetTime(hFileInUse,
								m_equipment.TboxINFO.nType,
								m_equipment.nStation,
								dwTimeStamp,
								m_equipment.bPSTN);
		}
		else
		{
			bRet = TCommGetTime(hFileInUse,
								m_equipment.TboxINFO.nType,
								m_equipment.nStation,
								&dwTimeStamp,
								m_equipment.bPSTN);

		}
		if(!bRet)
		{
			ulErrorCode = GetLastError();
			throw ErrorTComm( ulErrorCode, "for TCommSetTime or TCommGetTime CTX[%s]" )% m_equipment.id;
		}
	}
	catch ( Error & e )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n%s") % e;
	}
	Interface::global().eventManager.pushEvent(
		new EventEndFunction( m_equipment.id, bRet,ulErrorCode )
		); 
	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n pushEvent EventEndFunction");
	return 0;
}


void ActionTime::setDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	m_timeRequest->usState = usState;
	m_timeRequest->sTime = now;

}

DWORD ActionTime::GeTimeInData(void)
{
	struct tm atm;
	atm.tm_year	= m_timeRequest->sDayTime.usYear	- 1900;
	atm.tm_mon	= m_timeRequest->sDayTime.usMonth	- 1;	
	atm.tm_mday	= m_timeRequest->sDayTime.usDay;			
	atm.tm_hour	= m_timeRequest->sDayTime.usHour;			
	atm.tm_min	= m_timeRequest->sDayTime.usMinute;		
	atm.tm_sec	= m_timeRequest->sDayTime.usSecond;		
	atm.tm_isdst = -1;
	
	return((DWORD) mktime(&atm));

}

void ActionTime::setDataWithTime(void)
{
	struct tm * atm;
	struct tm tm2;
	struct tm * tmFirstDayYear; 
	time_t atime2;
	time_t atime;
	int iyDay;
	
	m_timeRequest->sDayTime.sTime.ulTimeT = dwTimeStamp;
	m_timeRequest->sDayTime.sTime.usMs = 0;
	
	atime = m_timeRequest->sDayTime.sTime.ulTimeT;
	m_timeRequest->usState = DEVIO_NO_OK;
	atm = localtime (&(atime));
	
	if(atm)
	{
		m_timeRequest->sDayTime.usYear =  atm->tm_year + 1900;
		m_timeRequest->sDayTime.usMonth = atm->tm_mon + 1;
		m_timeRequest->sDayTime.usDay = atm->tm_mday;
		m_timeRequest->sDayTime.usHour = atm->tm_hour;
		m_timeRequest->sDayTime.usMinute = atm->tm_min;
		m_timeRequest->sDayTime.usSecond = atm->tm_sec;
		m_timeRequest->sDayTime.usNumDayInWeek = atm->tm_wday;
		iyDay = atm->tm_yday;
	    
	    tm2.tm_year		= atm->tm_year;
		tm2.tm_mon		= 0; //janvier
		tm2.tm_mday		= 1; //1er
		tm2.tm_hour		= 0;
		tm2.tm_sec		= 0;
		tm2.tm_min		= 0;
		tm2.tm_isdst	= -1;
	    atime2 =  mktime(&tm2);
	    tmFirstDayYear  = localtime(&atime2);	
		if(tmFirstDayYear)
		{
			m_timeRequest->sDayTime.usNumWeekInYear = (iyDay + tmFirstDayYear->tm_wday)/7;
			if(((iyDay + tmFirstDayYear->tm_wday)%7) != 0)
				m_timeRequest->sDayTime.usNumWeekInYear++;
			m_timeRequest->usState = DEVIO_OK;
		}

	}
	
	DevIOTime now = DevIOTime::now();

	m_timeRequest->sTime = now;
}

} }