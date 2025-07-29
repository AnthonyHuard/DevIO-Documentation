//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_EventCallbacks_h
#define _generiqueie_EventCallbacks_h

#include "Event.h"
#include "Interface.h"
#include "Equipment.h"

namespace DevIO { namespace GeneriqueIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance d'un timer
	class EventServiceCallback : public Event
	{
		public:
			EventServiceCallback(unsigned long ctx,std::string data,std::string deviceId);

		protected:
			virtual void process();
			unsigned long m_ctx;
			std::string m_data;
			std::string m_deviceId;
			
	};
	class EventFileCallback : public Event
	{
		public:
			EventFileCallback(unsigned long ctx,std::string data,std::string deviceId);

		protected:
			virtual void process();
			unsigned long m_ctx;
			std::string m_data;
			std::string m_deviceId;
			int SaveFileInfo(Equipment & equipment);
	};

	class EventDataCallback : public Event
	{
		public:
			EventDataCallback(unsigned long ctx,std::string data,std::string deviceId);

		protected:
			virtual void process();

		private:
			void saveValue(const std::string& keyValue, std::string& value, Equipment::s_LINE_DATA& lineData);	
			void saveData(Equipment & equipment, json_spirit::mObject& response, const std::string& deviceId);
			void parseData(Equipment & equipment, json_spirit::mArray& arrayResponse, const std::string& deviceId);
			void getDeviceIdFromObject(json_spirit::mObject& response, std::string& deviceId);
			void getDeviceIdFromArray(json_spirit::mArray& arrayResponse, std::string& deviceId);

			unsigned long m_ctx;
			std::string m_data;
			std::string m_deviceId;
	};

	class EventHistoricalCallback : public Event
	{
		public:
			typedef std::list<Equipment::s_LINE_DATA> historicalDataList;
			typedef std::map<std::string, historicalDataList> historicalDataMap;
			
			EventHistoricalCallback(unsigned long ctx,std::string data,std::string deviceId);

		protected:
			virtual void process();

		private:
			void saveValue(const std::string& keyValue, std::string& value, Equipment::s_LINE_DATA& lineData);
			void parseHistoricalData(json_spirit::mObject& response);
			void saveHistoricalData(json_spirit::mArray& arrayResponse);

			unsigned long m_ctx;
			std::string m_data;
			std::string m_deviceId;
			historicalDataMap m_historicalDataMap;
	};
} }
#endif