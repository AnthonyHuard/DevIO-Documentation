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

#ifndef _IDecoderFectory_h
#define _IDecoderFectory_h

#define ADD_RESS_SEPARATOR	"_"

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// KIT
#include <DevIOKitAutoRequest.h>
#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitTime.h>
#include <DevIOKitValue.h>
#include <DevIOKitDiscovery.h>
#include <DevioIdParameters.h>
//BOOST

#include <boost/shared_ptr.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/regex.hpp>

//STL
#include <set>

#include "IInterface.h"



#ifdef WIN32
	#if !defined(IOTDECODERDLL_EXPORTS)
		#define 	DEVIO_IOT  _declspec(dllimport) 
	#else
		#define 	DEVIO_IOT  _declspec(dllexport) 
	#endif
#endif

namespace DevIO { namespace IoT
{
	class CommonMsg;
	class DEVIO_IOT IDecoder
	{
	public:

		enum LinkQuality
		{
			LIMIT,
			AVERAGE,
			GOOD,
			EXCELLENT
		};

		template<typename T>
		class Parameter {
		public:
			Parameter() : m_valid(false), m_timestamp(0), m_type(0) {}
			Parameter(const T& v, long ts, unsigned short ty = 0) : m_valid(true), m_timestamp(ts), m_value(v), m_type(ty) {}
			Parameter(const Parameter& r) : m_valid(r.m_valid), m_timestamp(r.m_timestamp), m_value(r.m_value), m_type(r.m_type) {}

			Parameter& operator=(const Parameter& r) { m_valid = r.m_valid; m_timestamp = r.m_timestamp; m_value = r.m_value; m_type = r.m_type; return *this; }
			operator T() const { return m_value; }

			bool valid() const { return m_valid; }
			bool validAndNewerThan(const Parameter& r) const { return m_valid && (!r.m_valid || (r.m_valid && m_timestamp > r.m_timestamp)); }
			void reset() { m_valid = false; }
			void set() { m_valid = true; }
			long timestamp() const { return m_timestamp; }

			bool toObject(DEVIO_SRV_OBJECT& object, const std::string& prefix, const char* address)
			{
				if( !valid() || m_type == 0 )
					return false;

				object.usType = m_type;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_type), object.sValue);
				object.usState = devioValue << m_value;
				object.sTime.ulTimeT = timestamp();
				object.sTime.usMs = 0;
				strcpy(reinterpret_cast<char*>(object.aucAddress), prefix.c_str());
				strcat(reinterpret_cast<char*>(object.aucAddress), address);
				reset();
				return true;
			}

		private:
			bool m_valid;
			long m_timestamp;
			T m_value;
			unsigned short m_type;
		};

		template<typename T>
		static Parameter<T> makeParameter(const T& v, long ts, unsigned short ty = 0) { return Parameter<T>(v, ts, ty); }
		template<typename T>
		static bool StringToValue(const char* string, T& value)
		{
			std::istringstream ss(string);
			ss.imbue(std::locale::classic());
			if (ss >> value)
				return true;
			return false;
		}
		std::string getmodel(void) { return m_model; }
		virtual ~IDecoder();
		virtual bool MessageIsComplete(const std::string message) {return true;}
		virtual bool DecodeMessage(const json_spirit::mArray& dataArray) = 0;
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg) = 0;
		virtual void SendUnsollData(std::string parameter) = 0;
		virtual void SendUnsollRealTimeData(void) = 0;
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>()){return;}
		IInterface *m_piInterface;
	protected:
		IDecoder(IInterface *iInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);
		std::vector<byte> HexStringToBytes(const std::string& msg);
		
		

		template<typename T>
		std::string ValueToString(T& value)
		{
			std::ostringstream ss;
			ss.imbue(std::locale::classic());
			ss << value;
			return ss.str();
		}

		bool checkFlag(const std::vector<std::string>& vContextFied, std::string flag)
		{
			for (size_t i = 0; i < vContextFied.size(); ++i)
			{
				if (vContextFied[i] == flag)
					return false; // is not first frame
			}

			return true; // yes it is first frame
		}


		DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
		HANDLE m_historicalHandle;
		std::string m_msg;
		std::string m_serverName;
		std::string m_model;
		std::string m_interface;
	};

	template<> inline IDecoder::Parameter<bool>::Parameter(const bool& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_BOOL) {}
	template<> inline IDecoder::Parameter<byte>::Parameter(const byte& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_BYTE) {}
	template<> inline IDecoder::Parameter<unsigned short>::Parameter(const unsigned short& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_USHORT) {}
	template<> inline IDecoder::Parameter<unsigned int>::Parameter(const unsigned int& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_UINT) {}
	template<> inline IDecoder::Parameter<unsigned long>::Parameter(const unsigned long& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_ULONG) {}
	template<> inline IDecoder::Parameter<float>::Parameter(const float& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_FLOAT) {}
	template<> inline IDecoder::Parameter<double>::Parameter(const double& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_DOUBLE) {}
	template<> inline IDecoder::Parameter<std::string>::Parameter(const std::string& v, long ts, unsigned short ty) : m_valid(true), m_timestamp(ts), m_value(v), m_type(DEVIO_DATA_STRING) {}

	class DEVIO_IOT DecodeTools
	{
	public:
		static bool			tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress, std::string & dataAddress, std::string & deviceId);
		static void			tokenize(std::vector<std::string> &Field, std::string string, std::string delim);
		static time_t		getTimeStampInDateTime(const std::string& sTimeStamp);
		static time_t		getTimeStampInDateTime2(const std::string& sTimeStamp);
		static time_t		getTimeStampInDateTime3(const std::string& sTimeStamp);
		static void			getContextInfos(const DevIOAutoRequest<DEVIO_SRV_HISTORICAL>& historicalRequest, std::vector<std::string>& vFields);
		static void			insertBlocData(const std::string& intf,DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,
							std::string add, e_DEVIO_Objects Type,std::string name, std::string description="",std::string model="", std::string prefix="", std::string parameter="", std::string unit="", bool OneDevice=false);
		static void			addDataToBlock(const std::string& intf,DevIO::kit::DiscoveredBloc &devioBloc, std::string address, std::string mnemo, e_DEVIO_Objects type, std::string prefix="",bool OneDevice=false);
		static void			GetDeviceID(std::string FullAddress,std::string &DeviceId,std::string &GatewayOrDeviceId);
		static void			getDataTypeFromParameters(const std::string &parameters, std::string &decodeDataType);
		static void			decodeShortData(DEVIO_SRV_OBJECT& object,_DEVIO_HISTO_RECORD &sRecord,byte firstBy, byte secondBy,std::string decodeDataType);
		static void			decodeLongData(DEVIO_SRV_OBJECT& object,_DEVIO_HISTO_RECORD &sRecord,byte firstBy, byte secondBy, byte thirdBy, byte fourthBy ,std::string decodeDataType);
	};

}}
#endif

