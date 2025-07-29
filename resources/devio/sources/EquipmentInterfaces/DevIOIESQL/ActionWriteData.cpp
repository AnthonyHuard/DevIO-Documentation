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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionWriteData.h"
#include "Interface.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitTime.h"
#include <string>
#include <iostream>
#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>
#include <DevIOKitTime.h>
#include "DevIOKit.h"

namespace DevIO { namespace IESQL {

// class ActionWriteData
ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest ) 
{
}

std::string ActionWriteData::traceName() const
{
	return "writing Data";
}

Action::Result ActionWriteData::start()
{
	if (m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") 
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}
	else if (! m_equipment.connected() ) // Si le Serveur n'est pas Connecté -----> envoyer une déconnexion non sollicitée aux équipements
	{
		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									"",
									"" ,
									(PSZ)m_equipment.getAddress().c_str(),
									"");

		setAllDataState(DEVIO_DISCONNECTION);
		return Failed;
	}

	std::string mode =Interface::global().getMode();	
	if (mode == "Total")
	{
		if(!m_equipment.getDataBase()->isConnected())
		{
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return Failed;
		}

		TablePtr tbl;
		std::string tableName = (PSTR)m_readWriteRequest->aucBlocAddress;
		if(tableName == "CONNECTION")
		{
			tableName = "CONNECTION_REQUESTS";
			tbl = m_equipment.getTableWrite();
		}
		else if(tableName == "IN_LIST")
			tbl = m_equipment.getTableWriteInList();
		else if(tableName == "OUT_LIST")
			tbl = m_equipment.getTableOutList();

		std::string insertClause = "", deleteClause = "";
		if(tableName == "OUT_LIST") // delete line from table
		{
			for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
			{
				DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
				if (_stricmp((PSTR)object.aucAddress, "tag_id") == 0)
				{
					std::string tag_id;
					DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
					DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>( object.usType ), object.sValue);
					devioValue >> tag_id;

					if(!tag_id.empty())
						deleteClause = (boost::format("delete from OUT_LIST where tag_id='%1%' and read_tm_stmp is not null") 
							% tag_id).str();
					else
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): tag_id value not found") 
							% m_equipment.id;

					break;
				}
			}	
		}
		else
		{
			std::string insertColumn, insertValues;
			_DEVIO_TIME timestamp;
			struct tm* psTime = 0;
			for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
			{
				DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>( object.usType ), object.sValue);
				std::string dataAddress((PSZ)object.aucAddress);
				timestamp = object.sTime;


				if((_stricmp(dataAddress.c_str(), "ACTION_RESULT") == 0) || (_stricmp(dataAddress.c_str(), "LOGIN_FO_CODES") == 0))
					continue;

				std::string value;
				devioValue >> value;

				if(!value.empty())
				{
					insertColumn+= dataAddress + ',';
					switch(object.usType)
					{
						case DEVIO_DATA_STRING :
							insertValues+= "'" + value + "',";
							break;
						default:
							insertValues+= value + ',';
							break;
					}
				}
			}

			// Add site name - Column SITE
			insertColumn += "site";
			insertValues += "'" + m_equipment.getAddress() + "'";

			// Add timestamp - Column TM_STMP(date)
			if (timestamp.ulTimeT == 0)
				timestamp.ulTimeT = 1;
			time_t ts = timestamp.ulTimeT;
			psTime = localtime(&ts);
			
			std::string date;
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

			insertColumn += ",tm_stmp";
			insertValues += "," + date;
			
		
		
			insertClause = (boost::format("insert into %1% (%2%) values (%3%)") 
				% tableName
				% insertColumn
				% insertValues).str();
		}
		

		// Excute Query SQL
		if (!insertClause.empty())
		{
			setAllDataState(DEVIO_NO_BD_REFRESH);
			if(m_equipment.getDataBase()->Execute(insertClause, *tbl, true) == DataBase::Failed)
			{
				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
											DEVIO_RID_UNSOLLICITED_DISCONNECTION,
											"",
											"" ,
											(PSZ)m_equipment.getAddress().c_str(),
											"");
				return Failed;
			}	
		}
		else if (!deleteClause.empty())
		{
			setAllDataState(DEVIO_NO_BD_REFRESH);
			if(m_equipment.getDataBase()->Execute(deleteClause, *tbl, true) == DataBase::Failed)
			{
				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
											DEVIO_RID_UNSOLLICITED_DISCONNECTION,
											"",
											"" ,
											(PSZ)m_equipment.getAddress().c_str(),
											"");
				return Failed;
			}
		}
		else
		{
			setAllDataState(DEVIO_NO_BD_REFRESH);
			return Failed;
		}
	}

	return Completed;
}

}}
