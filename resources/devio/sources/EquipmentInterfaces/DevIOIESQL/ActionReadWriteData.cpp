//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "Interface.h"
#include "ActionReadWriteData.h"
#include "Equipment.h"
#include "DevIoKitTime.h"
#include "DevIOKitTrace.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace IESQL {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: Action( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

bool ActionReadWriteData::setup()
{
	return true;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		if (usState != DEVIO_NO_BD_REFRESH)
			m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

bool ActionReadWriteData::getIdAndColumnName(std::string address, std::string &id, std::string &ColumnName)
{
	size_t found = address.find_first_of("|");

	if( found != std::string::npos )
	{
		id = address.substr(found+1);
		ColumnName = address.substr(0, found);
		return true;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getIdAndColumnName:: Separator Error !!!");
	return false;
}

string ActionReadWriteData::devioToSqlDate(_DEVIO_TIME timestamp)
{
	std::string date = "";
	time_t time = timestamp.ulTimeT;
	struct tm* psTime = localtime(&time);
	if (Interface::global().getType() == "ORACLE")
	{
		date = (boost::format("to_date('%1$04u-%2$02u-%3$02u %4$02u:%5$02u:%6$02u', 'YYYY-MM-DD HH24:MI:SS')")
				% (psTime->tm_year + 1900)
				% (psTime->tm_mon + 1)
				% psTime->tm_mday
				% psTime->tm_hour
				% psTime->tm_min
				% psTime->tm_sec).str();
	}
	else
	{
		date = (boost::format("convert(datetime, '%1$04u-%2$02u-%3$02u %4$02u:%5$02u:%6$02u.%7$03u', 121)")
				% (psTime->tm_year + 1900)
				% (psTime->tm_mon + 1)
				% psTime->tm_mday
				% psTime->tm_hour
				% psTime->tm_min
				% psTime->tm_sec
				% timestamp.usMs).str();
	}

	return date;
}
} }
