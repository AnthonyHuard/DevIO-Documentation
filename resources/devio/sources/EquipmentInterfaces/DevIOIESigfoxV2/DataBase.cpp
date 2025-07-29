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

#include "stdafx.h"
#include "DataBase.h"

namespace DevIO { namespace SigFoxIE {

// class DataBase


DataBase::DataBase(std::string path)
	: m_path(path)
	, m_bOpen(false)
{
	m_pathbackup = path.erase(path.find(".db")) + "_backup.db";
}

bool DataBase::Initialize() 
{
	int ret = 0;
	if (( ret = sqlite3_initialize()) != SQLITE_OK)
    {
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n DataBase::Initialize Failed To Initialize DataBase : <%d>") %ret;
        return false;
    }

	return true;
}

bool DataBase::ConnectDB() 
{
	m_bOpen = false;
	if (!Initialize())
		return m_bOpen;

	int ret = 0;
	ret = sqlite3_open_v2(m_path.c_str(), &m_db,  (SQLITE_OPEN_READWRITE), NULL);
	if( ret == SQLITE_OK )
    {
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DataBase::ConnectDB: sqlite3_open_v2 OK : <%d>") % ret;
        m_bOpen = FindOrCreateTable();
    }
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::ConnectDB: Failed To sqlite3_open_v2 : <%d>") % ret;
	}
	if(!m_bOpen)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n DataBase::ConnectDB: Failed To Connect or FindOrCreateTable to DataBase : <%d>") % ret;
		if (ret == SQLITE_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n DataBase::ConnectDB: remove DataBase ");
			sqlite3_close(m_db);
			std::remove(m_path.c_str());
		}
		if ((ret = sqlite3_open_v2(m_path.c_str(), &m_db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, NULL)) == SQLITE_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DataBase::ConnectDB: create new DataBASE and try To Connect to BackUpDataBase ");
			sqlite3* dbbackup;
			if ((ret = sqlite3_open_v2(m_pathbackup.c_str(), &dbbackup, SQLITE_OPEN_READWRITE, NULL)) == SQLITE_OK)
			{
				sqlite3_backup * pBackup = sqlite3_backup_init(m_db, "main", dbbackup, "main");
				if (pBackup)
				{
					sqlite3_backup_step(pBackup, -1);
					sqlite3_backup_finish(pBackup);
				}
				ret = sqlite3_errcode(dbbackup);
				if (ret != SQLITE_OK)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::ConnectDB: getBackUp : Can't copy backupdatabase : <%d>") % ret;
					sqlite3_close(dbbackup);
					m_bOpen = false;
					return m_bOpen;
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DataBase::ConnectDB: copy BackUpDataBase to  DataBASE");
				}

				sqlite3_close(dbbackup);
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n DataBase::ConnectDB : Failed To Connect to BackUpDataBase : <%d>") % ret;
			}
			m_bOpen = FindOrCreateTable();
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::ConnectDB : Failed To create a new DataBase : <%d>") % ret;
			m_bOpen = false;
		}
	}
    return m_bOpen;
}

void DataBase::DisconnectDB() 
{
	if ( m_bOpen ) 
    {
        sqlite3_close(m_db);
    }
}

bool DataBase::FindOrCreateTable() 
{
	bool retour = false;
	int ret = 0;
	std::string sQuery = "CREATE TABLE IF NOT EXISTS T_PARAMETERS (deviceID TEXT NOT NULL, parameters TEXT,equipmentAddress TEXT, PRIMARY KEY(deviceID) );";
	sqlite3_stmt* stmt = 0; 
    if(( ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK )
	{
		if (( ret = sqlite3_step(stmt)) == SQLITE_DONE) 
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DataBase::FindOrCreateTable :find or Create Table in DataBase");
			sqlite3_finalize(stmt);
			sqlite3_exec(m_db, "PRAGMA journal_mode = MEMORY", 0, 0, 0);
			retour = true;
		}
		else
			sqlite3_finalize(stmt);
	}

	const char *datatype, *collation;
	int isNotNull, isPrimary, isAutoinc;
	if ((ret = sqlite3_table_column_metadata(m_db, 0, "T_PARAMETERS", "states", &datatype, &collation, &isNotNull, &isPrimary, &isAutoinc)) != SQLITE_OK)
	{
		sqlite3_exec(m_db, "alter table T_PARAMETERS ADD COLUMN states TEXT;", 0,0,0);
	}
   
	if (!retour)
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n DataBase::FindOrCreateTable :Failed To Create Table in DataBase : <%d>, <%s>") %ret %sqlite3_errmsg(m_db);
	return retour;
}

bool DataBase::AddOrUpdateParameters(const std::string& deviceID, const std::string& parameters, const std::string& equipmentAddress) 
{
	if ( !m_bOpen && !ConnectDB()) 
		return false;

	std::string sUpdate = (boost::format("UPDATE T_PARAMETERS set parameters='%2%', equipmentAddress='%3%' WHERE deviceID = UPPER('%1%')")
				%deviceID % parameters % equipmentAddress).str();
	std::string sInsert = (boost::format("INSERT INTO T_PARAMETERS (deviceID,parameters,equipmentAddress) VALUES(UPPER('%1%'),'%2%','%3%')")
				%deviceID % parameters % equipmentAddress).str();

	bool ok = false;
	int ret = 0;
	sqlite3_stmt* stmt = 0; 
    if(( ret = sqlite3_prepare_v2(m_db, sUpdate.c_str(), sUpdate.size(), &stmt, NULL)) == SQLITE_OK )
	{
		ok = (ret = sqlite3_step(stmt)) == SQLITE_DONE;
		sqlite3_finalize(stmt);

		if (sqlite3_changes(m_db) == 0)
		{
			ok = false;
			if(( ret = sqlite3_prepare_v2(m_db, sInsert.c_str(), sInsert.size(), &stmt, NULL)) == SQLITE_OK )
			{
				ok = (ret = sqlite3_step(stmt)) == SQLITE_DONE;
				sqlite3_finalize(stmt);
			}
		}
	}
   
	if (!ok)
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n DataBase::AddOrUpdateParameters :Failed To Execute Query in DataBase : <%d>, <%s>") % ret % sqlite3_errmsg(m_db);

	return ok;
}
bool DataBase::deletedeviceID(const std::string& deviceID)
{
	if (!m_bOpen && !ConnectDB())
		return false;

	std::string sDelete = (boost::format("DELETE FROM T_PARAMETERS WHERE deviceID = UPPER('%1%')")
		% deviceID ).str();
	bool ok = false;
	int ret = 0;
	sqlite3_stmt* stmt = 0;
	if ((ret = sqlite3_prepare_v2(m_db, sDelete.c_str(), sDelete.size(), &stmt, NULL)) == SQLITE_OK)
	{
		ok = (ret = sqlite3_step(stmt)) == SQLITE_DONE;
		sqlite3_finalize(stmt);
	}

	if (!ok)
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::deletedeviceID :Failed To Execute Query in DataBase : <%d>, <%s>") % ret % sqlite3_errmsg(m_db);

	return ok;

}

bool DataBase::UpdateStates(const std::string& deviceID, const std::string& states) 
{
	if ( !m_bOpen && !ConnectDB()) 
		return false;

	std::string escapedStates;
	size_t pos = 0, p = 0;
	while((pos = states.find('\'', p)) != std::string::npos)
	{
		escapedStates += states.substr(p, pos - p + 1);
		escapedStates += "'";
		p = pos + 1;
	}
	escapedStates += states.substr(p);

	std::string sUpdate = (boost::format("UPDATE T_PARAMETERS SET states='%2%' WHERE deviceID = UPPER('%1%')")
				%deviceID % escapedStates).str();
	std::string sInsert = (boost::format("INSERT INTO T_PARAMETERS (deviceID,states) VALUES(UPPER('%1%'),'%2%')")
				%deviceID % escapedStates).str();

	bool ok = false;
	int ret = 0;
	sqlite3_stmt* stmt = 0; 
    if(( ret = sqlite3_prepare_v2(m_db, sUpdate.c_str(), sUpdate.size(), &stmt, NULL)) == SQLITE_OK )
	{
		ok = (ret = sqlite3_step(stmt)) == SQLITE_DONE;
		sqlite3_finalize(stmt);

		if (sqlite3_changes(m_db) == 0)
		{
			ok = false;
			if(( ret = sqlite3_prepare_v2(m_db, sInsert.c_str(), sInsert.size(), &stmt, NULL)) == SQLITE_OK )
			{
				ok = (ret = sqlite3_step(stmt)) == SQLITE_DONE;
				sqlite3_finalize(stmt);
			}
		}
	}
   
	if (!ok)
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n DataBase::ExecuteQuery :Failed To Execute Query in DataBase : <%d>, <%s>") % ret % sqlite3_errmsg(m_db);

	return ok;
}

void DataBase::ExecuteQueryParameters(const std::string& deviceID, std::string& parameters) 
{
	if ( !m_bOpen && !ConnectDB()) 
		return;

	int ret =0 ;
	std::string sQuery = (boost::format("SELECT parameters FROM T_PARAMETERS WHERE deviceID = UPPER('%1%')")
				%deviceID).str();
	sqlite3_stmt* stmt = 0; 
	if(( ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK )
	{
		char *value = 0;
		if(( ret = sqlite3_step(stmt)) == SQLITE_ROW) 
			parameters = (value = (char*)sqlite3_column_text(stmt, 0)) != 0 ? value : "";

		sqlite3_finalize(stmt);
		return;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n ExecuteQueryParameters :Failed To Execute Query in DataBase : <%d>, <%s>") %ret %sqlite3_errmsg(m_db);
}

void DataBase::ExecuteQueryEquipmentAddress(const std::string& deviceID, std::string& equipmentAddress) 
{
	if ( !m_bOpen && !ConnectDB()) 
		return;

	int ret =0 ;
	std::string sQuery = (boost::format("SELECT equipmentAddress FROM T_PARAMETERS WHERE deviceID = UPPER('%1%')")
				%deviceID.c_str()).str();
	sqlite3_stmt* stmt = 0; 
	if(( ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK )
	{
		char *value = 0;
		if(( ret = sqlite3_step(stmt)) == SQLITE_ROW) 
			equipmentAddress = (value = (char*)sqlite3_column_text(stmt, 0)) != 0 ? value : "";

		sqlite3_finalize(stmt);
		return;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n DataBase::ExecuteQueryEquipmentAddress :Failed To Execute Query in DataBase : <%d>, <%s>") %ret %sqlite3_errmsg(m_db);
}

void  DataBase::ExecuteQuerydeviceIDs(const std::string& equipmentAddress, std::list<std::string>& deviceIDs)
{
	deviceIDs.clear();
	if (!m_bOpen && !ConnectDB())
		return;

	int ret = 0;
	std::string sQuery = (boost::format("SELECT deviceID FROM T_PARAMETERS WHERE equipmentAddress = '%1%'")
		% equipmentAddress.c_str()).str();
	sqlite3_stmt* stmt = 0;
	if ((ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK)
	{
		char *value = 0;
		while ((ret = sqlite3_step(stmt)) == SQLITE_ROW)
		{
			char *value = 0;
			value = (char*)sqlite3_column_text(stmt, 0);
			if (value != 0)
				deviceIDs.push_back(std::string(value));

		}

		sqlite3_finalize(stmt);
		return;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DataBase::ExecuteQuerydeviceIDs :Failed To Execute Query in DataBase : <%d>, <%s>") % ret %sqlite3_errmsg(m_db);

}

void DataBase::ExecuteQueryStates(const std::string& deviceID, std::string& states) 
{
	if ( !m_bOpen && !ConnectDB()) 
		return;

	int ret =0 ;
	std::string sQuery = (boost::format("SELECT states FROM T_PARAMETERS WHERE deviceID = UPPER('%1%')")
				%deviceID).str();
	sqlite3_stmt* stmt = 0; 
	if(( ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK )
	{
		char *value = 0;
		if(( ret = sqlite3_step(stmt)) == SQLITE_ROW) 
			states = (value = (char*)sqlite3_column_text(stmt, 0)) != 0 ? value : "";

		sqlite3_finalize(stmt);
		return;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK,"\n DataBase::ExecuteQueryStates :Failed To Execute Query in DataBase : <%d>, <%s>") %ret %sqlite3_errmsg(m_db);
}

void DataBase::BeginMutiTransaction()
{
	sqlite3_exec(m_db,"BEGIN TRANSACTION", 0, 0, 0);
}

void DataBase::EndMutiTransaction()
{
	sqlite3_exec(m_db, "END TRANSACTION", 0, 0, 0);
}

bool DataBase::ExecuteQuery(const std::string& sQuery)
{
	if ( !m_bOpen && !ConnectDB()) 
		return false;

	int ret =0 ;
	sqlite3_stmt* stmt = 0; 
    if(( ret = sqlite3_prepare_v2(m_db, sQuery.c_str(), sQuery.size(), &stmt, NULL)) == SQLITE_OK )
	{
		if (( ret = sqlite3_step(stmt)) == SQLITE_DONE) 
		{
			sqlite3_finalize(stmt);
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n DataBase::ExecuteQuery :Execute Query in DataBase : <%d>, <%s>") % ret % sQuery.c_str();
			return true;
		}
		sqlite3_finalize(stmt);
	}
   
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n DataBase::ExecuteQuery :Failed To Execute Query in DataBase : <%d>, <%s>") %ret %sqlite3_errmsg(m_db);
	return false;
}

bool DataBase::BackUp()
{
	if (!m_bOpen && !ConnectDB())
		return false;

	int ret = 0;
	sqlite3* dbbackup;
	if ((ret = sqlite3_open_v2(m_pathbackup.c_str(), &dbbackup, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE, NULL)) == SQLITE_OK)
	{
		sqlite3_backup * pBackup = sqlite3_backup_init(dbbackup, "main",m_db, "main");
		if (pBackup)
		{
			sqlite3_backup_step(pBackup, -1);
			sqlite3_backup_finish(pBackup);
		}
		ret = sqlite3_errcode(dbbackup);
		if (ret != SQLITE_OK)
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::BackUp : Can't copy database : <%d>") % ret;
		sqlite3_close(dbbackup);
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DataBase::BackUp : Failed To Connect to BackUpDataBase : <%d>") % ret;

	if(ret != SQLITE_OK)
		return false;
	return true;
}
}}