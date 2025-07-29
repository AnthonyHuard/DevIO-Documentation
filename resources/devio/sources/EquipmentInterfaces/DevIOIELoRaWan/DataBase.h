//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef _LoRaWANIE_database_h_
#define _LoRaWANIE_database_h_

//SQLLITE
#include "sqlite3.h"


namespace DevIO { namespace LoRaWANIE {
//-----------------------------------------------------------------------------
// class DataBase
//-----------------------------------------------------------------------------

	class DataBase
	{
		public:
			typedef boost::shared_ptr<DataBase> Ptr;
			DataBase(std::string path);

			bool Initialize();
			bool ConnectDB(); 
			bool FindOrCreateTable(); 
			bool ExecuteQuery(const std::string &sQuery);
			bool AddOrUpdateParameters(const std::string& deviceID, const std::string& parameters, const std::string& equipmentAddress);
			bool deletedeviceID(const std::string& deviceID);
			bool BackUp();
			void DisconnectDB(); 
			void ExecuteQueryParameters(const std::string& deviceID, std::string& parameters);
			void ExecuteQueryEquipmentAddress(const std::string& deviceID, std::string& equipmentAddress);
			void ExecuteQuerydeviceIDs(const std::string& equipmentAddress, std::list<std::string>& deviceIDs);
			void ExecuteQueryStates(const std::string& deviceID, std::string& states);
			bool UpdateStates(const std::string& deviceID, const std::string& states);
			void BeginMutiTransaction();
			void EndMutiTransaction();
			
	
		private:
			sqlite3* m_db;
			bool m_bOpen;
			std::string m_path;
			std::string m_pathbackup;
	};

}}

#endif

