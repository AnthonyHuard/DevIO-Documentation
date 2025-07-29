//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_Data_h_
#define _mopcs_Data_h_

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>
#include "Event.h"

//BOOST
#include <memory>
#include <boost/shared_array.hpp>

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <map>
#include <queue>
namespace DevIO { namespace MqttServer {

	class Equipment;
	class Data : public OPCINFOVAR {

		public:
			typedef std::shared_ptr<Data> Ptr;
	
			template<typename T>
			static bool stringToValue(const char* string, T& value)
			{
				std::istringstream ss(string);
				ss.imbue(std::locale::classic());
				if (ss >> value)
					return true;
				return false;
			}
			template<>
			static bool stringToValue(const char* string, bool& value)
			{
				std::istringstream ss(string);
				ss.imbue(std::locale::classic());
				if (ss >> std::boolalpha >> value)
					return true;
				int v;
				if (!stringToValue(string, v))
					return false;
				value = v != 0;
				return true;
			}

			Data(const OPCINFOVAR& sInfoVar, ULONG index, bool ignore);

			ULONG index() const { return m_index; }
			
			bool dataRead(json_spirit::mValue& sValue);
			static bool dataRead(json_spirit::mValue& sValue, int iFormat, _OPCDEVIO_VALUE& v);
			void writeVar(Data::Ptr self, OPCINFOVAR& sInfoVar);
			void setEquipment(std::shared_ptr<Equipment> e);
			void registerData();
			void dataWrite(const std::string& value, bool noUpdate);
			void isIgnoredFromRead(bool ir) { m_ignoredRead = ir; }
			void isIgnoredFromWrite(bool iw) { m_ignoredWrite = iw; }
			void set(_OPCDEVIO_VALUE& v, FILETIME& t, USHORT& s, const boost::shared_array<BYTE> &m, USHORT tr, BOOL hv, BOOL h);
			void writeDiscoverArray(std::map<std::string, json_spirit::mArray>& discoverdata);

			std::string equipmentName() const { return m_equipmentName; }
			std::weak_ptr<Equipment> equipment() const { return m_equipment; }
			std::string blocName() const { return m_blocName; }
			std::string dataName() const { return m_dataName; }
			std::string address() const { return m_address; }

		private:
			void dataWriteArray(const std::string& sValue);

			USHORT OPCType2DevIOType(USHORT format);
			json_spirit::mValue dataReadArray();
			static json_spirit::mValue dataReadArray(_OPCDEVIO_VALUE& v);

			bool m_ignored;
			bool m_ignoredMsg;
			bool m_ignoredRead;
			bool m_ignoredWrite;
			bool m_ignoredWriteMsg;
			bool m_archive;
			bool m_lastValue;
			ULONG m_index;	
			USHORT m_family;
			std::weak_ptr<Equipment> m_equipment;
			boost::shared_array<BYTE> m_arrayMemory;

			std::string m_equipmentName;
			std::string m_dataName;
			std::string m_blocName;
			std::string m_address;
			std::string m_parameters;
	};
}}
#endif