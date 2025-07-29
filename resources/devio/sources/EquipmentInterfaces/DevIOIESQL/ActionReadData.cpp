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

#include "ActionReadData.h"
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

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest ) 
{
}

std::string ActionReadData::traceName() const
{
	return "Reading Data";
}

Action::Result ActionReadData::start()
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

	bool firstPass = true;
	std::string mode =Interface::global().getMode();
	
	if (mode == "") // par defaut, mode airbus
	{
		TablePtr tbl = m_equipment.getTable();
		std::string formatCmd = m_equipment.getCmd();

		std::vector<Box> vBox;
		unsigned short count = 0;
	size_t i = 0;

		// Execute Query SQL
		if(m_equipment.getDataBase()->Execute(formatCmd, *tbl, true) != DataBase::Failed)
		{
			columnVector vColumnInfos;
			tbl->GetColumnInfos(vColumnInfos);

			while(!tbl->ISEOF())
			{	
				count = 0;
				std::ostringstream oss;

				// récupérer l'ID (numéro de ligne )
				for (USHORT i = 0; i < vColumnInfos.size(); i++)
				{
					_variant_t var;

					if( firstPass)
					{
						if(!tbl->ISEOF())
						{
							firstPass = false;
							tbl->MoveFirst();
						}
						else
						{
							return Failed;
						}
					} 

					std::string columnName  = vColumnInfos[i].columnName;

					if( vColumnInfos[i].bPrimaryKey)
					{
						count ++;
						std::string sId;

						if(!tbl->ISEOF())
						{
							if(tbl->Get(columnName,var,true) != DataBase::Success)
							{
								return Failed;
							}
							else
							{
								DecodeTools::variant2string(sId, &var);
								DecodeTools::deleteSpaceChar(sId);

								if( count > 1)
									oss << ID_SEPARATOR ;

								oss << sId;
							}
						}
					}
				}
				// Récupere la valeur de chaque colonne
				for (i = 0; i < vColumnInfos.size(); i++)
				{	
					if( !vColumnInfos[i].bPrimaryKey)
					{
						std::string columnName = vColumnInfos[i].columnName;
						
						if(!tbl->ISEOF())
						{
							_variant_t var;
							if(tbl->Get(columnName, var, true) == DataBase::Success)
							{
								Box box;
								box.Id = oss.str();
								box.columnInfos = vColumnInfos[i];
								box.val = var;
								vBox.push_back(box);
							}
						}
					}
				}
				oss.str("");
				tbl->MoveNext();
			}
		}
		else
		{
			setAllDataState(DEVIO_MAX_ECHANGES);

			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										"",
										"" ,
										(PSZ)m_equipment.getAddress().c_str(),
										"");
			return Failed;
		}
    

		setData(vBox);
	}
	else if (mode == "Total")
	{
		if(!m_equipment.getDataBase()->isConnected())
		{
			setAllDataState( DEVIO_DISCONNECTION );
			return Failed;
		}

		TablePtr tbl;
		std::string tableName = (PSTR)m_readWriteRequest->aucBlocAddress;
		if(tableName == "CONNECTION")
		{
			tableName = "CONNECTION_ANSWERS";
			tbl = m_equipment.getTable();
		}
		else
			tbl = m_equipment.getTableOutList();

		
		_DEVIO_TIME timestamp = DevIOTime::now();
		std::string dateClause, requestClause, formatCmd;
		if(_stricmp(tableName.c_str(), "CONNECTION_ANSWERS") == 0)
		{
			if (Interface::global().getType() == "ORACLE")
				requestClause = "select * from (select * from %1% where SITE='%2%' order by TM_STMP desc) where rownum = 1";
			else
				requestClause = "select top(1) * from %1% where SITE='%2%'order by TM_STMP desc";

			formatCmd = (boost::format(requestClause) % tableName %m_equipment.getAddress()).str();
		}
		else
		{
			std::ostringstream resendTime ;
			resendTime << Interface::global().resendTime() ;

			if (Interface::global().getType() == "ORACLE")
				dateClause = (boost::format("cast((CURRENT_TIMESTAMP - interval '%1%' SECOND) as date)")
					%resendTime.str()).str();
			else
				dateClause = (boost::format("convert(datetime, DATEADD(SS, -%1%, CURRENT_TIMESTAMP), 121)")
					%resendTime.str()).str();

			if (Interface::global().getType() == "ORACLE")
			{
				requestClause = "select * from (select rowid as ROW_ID,%1%.* from %2% where (READ_TM_STMP is NULL or READ_TM_STMP < %3%) and SITE ='%4%' and TAG_ID= (select * from (select TAG_ID from %5% where (READ_TM_STMP is NULL or READ_TM_STMP < %6%) order by TM_STMP asc) where rownum=1) order by TM_STMP desc) where rownum=1";
				formatCmd = (boost::format(requestClause) %tableName %tableName %dateClause %m_equipment.getAddress() %tableName %dateClause).str();
			}
			else
			{
				requestClause = "select top(1) rowid ROW_ID,* from %1% where (READ_TM_STMP IS NULL OR READ_TM_STMP < %2%) and SITE='%3%' and TAG_ID= (select top(1) TAG_ID from %4% where (READ_TM_STMP is NULL or READ_TM_STMP < %5%) order by TM_STMP asc) order by TM_STMP desc";
				formatCmd = (boost::format(requestClause)  %tableName %dateClause %m_equipment.getAddress() %tableName %dateClause).str();
			}
		}
	
		// Execute Query SQL
		if(m_equipment.getDataBase()->Execute(formatCmd, *tbl,Interface::global().trace()) == DataBase::Failed)
		{
			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
							DEVIO_RID_UNSOLLICITED_DISCONNECTION,
							"",
							"" ,
							(PSZ)m_equipment.getAddress().c_str(),
							"");

			setAllDataState(DEVIO_NO_OK);
			return Failed;
		}

		columnVector vColumnInfos;
		tbl->GetColumnInfos(vColumnInfos);
		if (!tbl->ISEOF())
		{
			std::string tag_id_val = "";
			std::string reqId_val = "";
			std::string row_id_val = "";
			bool dup = false;

			if (_stricmp(tableName.c_str(), "OUT_LIST") == 0)
			{
				_variant_t row_id_var;
				if (tbl->Get("ROW_ID", row_id_var, Interface::global().trace()) != DataBase::Success)
				{
					setAllDataState(DEVIO_NO_OK);
					return Failed;
				}
				else
					DecodeTools::variant2string(row_id_val, &row_id_var);
			}

			setAllDataState(DEVIO_NO_BD_REFRESH);
			for (int i = 0; i < vColumnInfos.size(); i++)
			{
				std::string columnName = vColumnInfos[i].columnName;
				_variant_t var;

				if (tbl->Get(columnName, var, Interface::global().trace()) == DataBase::Success)
				{
					if (_stricmp(columnName.c_str(), "tm_stmp") == 0)
					{
						SYSTEMTIME systemTime;
						VariantTimeToSystemTime(var.dblVal, &systemTime);
						FILETIME fileTime;
						SystemTimeToFileTime(&systemTime, &fileTime);

						__int64 tsms = ((*(__int64*)&fileTime) - (__int64)116444736000000000) / 10000;
						timestamp.ulTimeT = (unsigned long)(tsms / (__int64)1000);
						timestamp.usMs = (USHORT)(tsms % (__int64)1000);

						struct tm* pgmtime = gmtime( (time_t*)&timestamp.ulTimeT );
						timestamp.ulTimeT = mktime(pgmtime); // mktime converti une structure locale. En passant une structure utc, on va obtenir le décalage local - utc
					}

					if ((_stricmp(columnName.c_str(), "read_tm_stmp") == 0) && var.vt != VT_NULL && var.vt != VT_EMPTY )
						dup = true;

					for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
					{
						DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
						DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>( object.usType ), object.sValue);
						std::string dataAddress((PSZ)object.aucAddress);
						if (_stricmp(columnName.c_str(), dataAddress.c_str()) == 0)
						{		
							object.usState = devioValue << var;

							if ((_stricmp(tableName.c_str(), "OUT_LIST") == 0) && (_stricmp(columnName.c_str(), "tag_id") == 0))
								devioValue >> tag_id_val;
							else if ((_stricmp(tableName.c_str(), "CONNECTION_ANSWERS") == 0) && (_stricmp(columnName.c_str(), "reqId") == 0))
								devioValue >> reqId_val;
							break;
						}
					}	
				}
			}

			for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
			{
				DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>( object.usType ), object.sValue);
				std::string dataAddress((PSZ)object.aucAddress);
				if ((_stricmp(tableName.c_str(), "OUT_LIST") == 0) && (_stricmp(dataAddress.c_str(), "dup") == 0))
					object.usState = devioValue << dup;

				object.sTime = timestamp;
			}

				
			if (_stricmp(tableName.c_str(), "OUT_LIST") == 0)
			{		
				if (Interface::global().getType() == "ORACLE")
					dateClause = "cast(CURRENT_TIMESTAMP as date)";
				else
					dateClause = "convert(datetime, CURRENT_TIMESTAMP, 121)";

				// update READ_TM_STMP in OUT_LIST
				std::string updateClause = (boost::format("update %1% set READ_TM_STMP = %2% where rowid = '%3%'")
					% tableName 
					% dateClause
					% row_id_val).str();
				if (m_equipment.getDataBase()->Execute(updateClause, *tbl, true)== DataBase::Failed)
				{
					DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
							DEVIO_RID_UNSOLLICITED_DISCONNECTION,
							"",
							"" ,
							(PSZ)m_equipment.getAddress().c_str(),
							"");

					setAllDataState(DEVIO_NO_OK);
					return Failed;
				}

				// delete from OUT_LIST
				std::string tm_stmp_val = devioToSqlDate(timestamp);
				std::string deleteClause = (boost::format("delete from OUT_LIST where tag_id='%1%' and rowid <> '%2%' and TM_STMP < %3%") 
						% tag_id_val
						% row_id_val
						% tm_stmp_val).str();
				m_equipment.getDataBase()->Execute(deleteClause, *tbl, true);
			}
			else
			{
				// delete from CONNECTION_ANSWERS
				std::string deleteClause = (boost::format("delete from CONNECTION_ANSWERS where reqId='%1%'") 
					% reqId_val).str();
				m_equipment.getDataBase()->Execute(deleteClause, *tbl, true);

				// delete from CONNECTION_REQUESTS
				deleteClause = (boost::format("delete from CONNECTION_REQUESTS where reqId='%1%'") 
					% reqId_val).str();
				m_equipment.getDataBase()->Execute(deleteClause, *tbl, true);
			}
		}
		else
			setAllDataState(DEVIO_NO_BD_REFRESH);
	}
	else
	{
		setAllDataState(DEVIO_MAX_ECHANGES);

		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									"",
									"" ,
									(PSZ)m_equipment.getAddress().c_str(),
									"");
		return Failed;
	}	

	return Completed;
}

void ActionReadData::setData(std::vector<Box> &vBox)
{	
	DevIOTime now = DevIOTime::now();
	long size = vBox.size();

	if( size != 0)
	{
		for ( int i = 0; i < m_readWriteRequest->usNumberOfData; i++ )
		{
			bool check = false;
			std::string id;
			std::string ColumnName;
			std::ostringstream oss; oss<<m_readWriteRequest->sObject[i].aucAddress;

			if( getIdAndColumnName(oss.str(), id, ColumnName) )
			{
				for( int j=0; j<size; j++ )
				{
					if( vBox[j].Id == id && vBox[j].columnInfos.columnName == ColumnName )
					{
						check = true;
						vBox[j].devVal.sBuffer.pvData = m_readWriteRequest->sObject[i].sValue.sBuffer.pvData;

						DevIO::kit::RefValue devioSqlValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[i].usType), m_readWriteRequest->sObject[i].sValue);
						m_readWriteRequest->sObject[i].usState = devioSqlValue << vBox[j].val;

						m_readWriteRequest->sObject[i].sTime= now;
			
						break;
					}
				} 

				if( !check )
				{
					m_readWriteRequest->sObject[i].sTime= now;
					m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				m_readWriteRequest->sObject[i].sTime= now;
				m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			}				
		}
	}
	else
	{
		setAllDataState(DEVIO_NOT_FOUND);
	}
}

}}
