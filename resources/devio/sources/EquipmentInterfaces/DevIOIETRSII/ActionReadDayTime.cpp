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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionReadDayTime.h"
#include "ActionDate.h"
#include "ActionTime.h"
#include "ActionReadData.h"
#include "Interface.h"
#include "ActionEtat.h"
#include "data.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

namespace DevIO { namespace TrsIIIE {

ActionReadDayTime::ActionReadDayTime(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_TIME> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_firstPass( false )
{
}

std::string ActionReadDayTime::traceName() const
{
	return "reading read date time";
}

Action::Result ActionReadDayTime::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	return startSubAction( new ActionReadDate(m_equipment, m_date) );
}

Action::Result ActionReadDayTime::processEvent(const EventEndSubAction & event)
{	
	if( m_firstPass )
	{
		if( event.result == Completed )
		{
			std::istringstream iss( m_time.substr(0,2) );
			m_readWriteRequest->sDayTime.usHour;
			iss.str( m_time.substr(2,2) );
			m_readWriteRequest->sDayTime.usMinute;
			iss.str( m_time.substr(4,2) );
			m_readWriteRequest->sDayTime.usSecond;	

			setState( DEVIO_OK );
		}
		else
		{
			setState( DEVIO_NO_OK );
		}

		return event.result;
	}

	m_firstPass = true;

	if( event.result != Completed )
	{
		std::istringstream iss( m_date.substr(0,2) );
		iss >> m_readWriteRequest->sDayTime.usDay;
		iss.str( m_date.substr(2,2) );
		iss >> m_readWriteRequest->sDayTime.usMonth;
		iss.str( m_date.substr(4,2) );
		iss >> m_readWriteRequest->sDayTime.usYear;
	}
	else if( event.result == Failed )
	{
		return Failed;
	}

	return startSubAction( new ActionReadTime(m_equipment, m_time) );
}

void ActionReadDayTime::setState(USHORT usState)
{
	m_readWriteRequest->usState = usState;
	m_readWriteRequest->sTime = DevIOTime::now();
}

}}
