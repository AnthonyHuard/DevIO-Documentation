//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace JsonMQTTIE {

const std::set<std::string> ActionReadWriteData::systemNames = boost::assign::list_of<std::string>("_CNX")("_CNX_IN")("_CNX_OUT")("_CNX_CMD")("_CNX_CHANNEL")("_ChannelName")
	("_ChannelState")("_IOCTRL")("_IOCTRL_STATE")("_IOCTRL_STATE_H")("_Polling")("_State");

ActionReadWriteData * DevIO::JsonMQTTIE::ActionReadWriteData::pActionReadWriteData = 0;
ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
}


void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

void ActionReadWriteData::setDataState(USHORT usState, USHORT usDataIndex)
{
	DevIOTime now = DevIOTime::now();
	m_readWriteRequest->sObject[usDataIndex].usState = usState;
	m_readWriteRequest->sObject[usDataIndex].sTime = now;
}

bool ActionReadWriteData::objectsTime(std::string& timestamp, DEVIO_SRV_OBJECT& object)
{
	const boost::regex itemISO("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).([0-9]{3})Z");
	boost::smatch what;
	if(timestamp.size() == 10) // UNIX timestamp.
	{
		unsigned long ultimestamp;
		if( !StringToValue<unsigned long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(UNIX timestamp)") % m_equipment.id;
			setAllDataState( DEVIO_NO_OK );
			return false;
		}
			
		object.sTime.ulTimeT = ultimestamp;
		object.sTime.usMs = 0; // 0 milliseconde
	}
	else if(timestamp.size() == 13)// Timestamp in milliseconds
	{
		unsigned long long ultimestamp;
		if( !StringToValue<unsigned long long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(Timestamp in milliseconds)") % m_equipment.id;
			setAllDataState( DEVIO_NO_OK );
			return false;
		}

		//1000 milliseconds in a second
		object.sTime.ulTimeT = ULONG(ultimestamp / 1000);
		object.sTime.usMs = USHORT(ultimestamp - 1000 * object.sTime.ulTimeT);
	}	
	else if(boost::regex_search(timestamp, what, itemISO)) // ISO : AAAA-mm-qqThh:mi:ss.msZ 
	{
		struct tm Tm;
		Tm.tm_year	= atoi(what[1].str().c_str()) - 1900;
		Tm.tm_mon	= atoi(what[2].str().c_str()) - 1;
		Tm.tm_mday	= atoi(what[3].str().c_str());
		Tm.tm_hour	= atoi(what[4].str().c_str());
		Tm.tm_min	= atoi(what[5].str().c_str());
		Tm.tm_sec	= atoi(what[6].str().c_str());
		Tm.tm_isdst = -1;
		object.sTime.ulTimeT = (ULONG)mktime(&Tm);
		object.sTime.usMs = (USHORT) atoi(what[7].str().c_str());
	} 
	else // Current Timestamp
	{
		DevIOTime now = DevIOTime::now();
		object.sTime = now;
	}

	return true;
}
} }