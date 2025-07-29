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

#ifndef _sql_equipment_h_
#define _sql_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "DevIoKitTime.h"

#include <queue>
#include <map>
#include <list>
#include <string>
#include "Database.h"


using namespace std;

namespace DevIO { namespace IESQL
{
	class EventTimerEquipmentInactivity;
	
	class Equipment
	{
	public:		
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef queue<Action::Ptr> ActionQueue;


		Equipment(const EquipmentId &,string,string,bool,string,string,string);
		Equipment(const EquipmentId &);

		~Equipment();

		void setEquipmentAdress( PUCHAR  pszAddress );
		std::string getAddress()const{ return m_address;}

		void processEvent(const EventTimerEquipment & event);
		void processEvent(const EventTimerEquipmentInactivity & evnt);

		bool connected();
		void setConnected(bool connected, bool stop = true);

		bool disconnectionWaiting() const;
		void wantToStop();

		const std::string & equipmentParameters() const;

		void startTimer(unsigned long delay);
		void stopTimer();
		bool isRunning();

		void startInactivityTimer();
		void stopInactivityTimer();
		void setInactivityTimeout(unsigned long timeout) { m_inactivityTimeout = timeout; }
		void unsollicitedDisconnect();

		void startAction(Action * pAction);
		bool isUnneeded() const;

		TablePtr getTable() const
			{ return m_table; }

		TablePtr getTableOutList() const
			{ return m_table_out_list; }

		void setTable(const Table& table)
			{ *m_table = table; }

		void setTableOutList(const Table& table)
			{ *m_table_out_list = table; }

		TablePtr getTableWrite() const
			{ return m_tableWrite; }

		void setTableWrite(const Table& table)
			{ *m_tableWrite = table; }

		TablePtr getTableWriteInList() const
			{ return m_tableWrite_in_list; }

		void setTableWriteInList(const Table& table)
			{ *m_tableWrite_in_list = table; }

		void setTableParameters();

		std::string getTableName() const
			{ return m_tableName; }

		void setTableName(std::string &tableName)
			{ m_tableName = tableName; }

		std::string getId() const
			{ return m_id; }

		std::string getUser() const
			{ return m_user; }

		std::string getpasswordBase64() const
			{ return m_passwordBase64; }

		void setCmd(std::string &cmd)
			{ m_cmd = cmd; }

		std::string getCmd() const
			{ return m_cmd; }

		void setId(std::string &id)
			{ m_id = id; }

		void setpasswordBase64(std::string &passwordBase64)
			{ m_passwordBase64 = passwordBase64; }

		void setUser(std::string &user)
			{ m_user = user; }

		DataBasePtr getDataBase() const
			{ return m_dataBase;}

		void getPrimaryColumns(stringVector& vPrimaryColumnName) const
			{ vPrimaryColumnName = m_vPrimaryColumnName; }

		Action::Result connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);
		bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);
		bool getIdFromAddress();
	
		

		const EquipmentId id;

	private:
		void startNextAction();
			
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);
		void inactivityTimerTimeout(const DevIOTimerEvent & event);
		

		bool m_connected;
		bool m_wantToStop;
		DevIOTimer m_timer;
		unsigned long m_inactivityTimeout;
		DevIOTimer* m_inactivityTimer;
		std::string m_equipmentParameters;
		ActionQueue m_actions;
		std::string m_address;
		std::string m_tableName;
		std::string	m_id;
		std::string m_passwordBase64;
		std::string m_pwd;
		std::string m_user;
		std::string m_cmd;
		stringVector m_vPrimaryColumnName;
		DataBasePtr m_dataBase;
		TablePtr m_table;
		TablePtr m_table_out_list;
		TablePtr m_tableWrite;
		TablePtr m_tableWrite_in_list;
	};

} }

#endif
