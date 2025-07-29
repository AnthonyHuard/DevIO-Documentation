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

#include "ActionWriteDayTime.h"
#include "ActionDate.h"
#include "ActionTime.h"
#include "ActionReadData.h"
#include "Interface.h"
#include "ActionEtat.h"
#include "data.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"

#include <iomanip>

namespace DevIO { namespace TrsIIIE {

// class ActionReadData
ActionWriteDayTime::ActionWriteDayTime(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_TIME> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_firstPass( false )
{
}

std::string ActionWriteDayTime::traceName() const
{
	return "reading read date time";
}

Action::Result ActionWriteDayTime::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	std::ostringstream oss;
	std::ostringstream oss2; 
	oss2 << m_readWriteRequest->sDayTime.usYear;
	oss << std::setfill('0') 
		<< std::setw(2) << m_readWriteRequest->sDayTime.usDay << "/" 
		<< std::setw(2)<< m_readWriteRequest->sDayTime.usMonth << "/" 
		<< oss2.str().substr(2,2);

	m_date = oss.str();
	return startSubAction( new ActionWriteDate(m_equipment, m_date) );
}

Action::Result ActionWriteDayTime::processEvent(const EventEndSubAction & event)
{	
	if( m_firstPass )
	{
		if( event.result == Completed )
			setState( DEVIO_OK );
		else
			setState( DEVIO_NO_OK );

		return event.result;
	}
	
	m_firstPass=true;
	
	std::ostringstream oss;
	oss << std::setfill('0') 
		<< std::setw(2) << m_readWriteRequest->sDayTime.usHour << ":" 
		<< std::setw(2) << m_readWriteRequest->sDayTime.usMinute << ":" 
		<< std::setw(2) << m_readWriteRequest->sDayTime.usSecond;
	m_time = oss.str();
	return startSubAction( new ActionWriteTime(m_equipment, m_time) );	 
}

void ActionWriteDayTime::setState(USHORT usState)
{
	m_readWriteRequest->usState = usState;
	m_readWriteRequest->sTime = DevIOTime::now();
}

}}
