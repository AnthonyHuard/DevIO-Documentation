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

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251 )
#endif

#include "IDecoder.h"
#include "CONNIT.h"

namespace DevIO { namespace IoT {

	//Interface DECODER
	IDecoder::IDecoder(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
		: m_historicalRequest(historicalRequest),
		m_historicalHandle(0),
		m_model(model),
		m_serverName(serverName),
		m_interface(intf),
		m_piInterface(piInterface)
	{
		if(m_historicalRequest.valid())
			DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
	}

	IDecoder::~IDecoder()
	{
		if (m_historicalHandle)
		{
			DevIOStopHistoricalRecord(m_historicalHandle, DEVIO_OK);
		}
	}

	std::vector<byte> IDecoder::HexStringToBytes(const std::string& msg)
	{
		std::vector<byte> vByte;

		for (unsigned short i = 1; i < msg.length(); i += 2)
		{
			vByte.push_back(static_cast<byte>((stoi(msg.substr(i - 1, 2), nullptr, 16))));
		}

		return vByte;
	}

	// DECODETOOLS
	bool DecodeTools::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress, std::string & dataAddress, std::string & deviceId)
	{
		// address contient [<adresse du bloc>][<adresse de l'item>]
		// Exemple [1DB811_ACW-v2-DI2][1DB81_VALUE] ===>  blocAddress = 1DB811_ACW-v2-DI2; fullAddress = 1DB81_VALUE; dataAddress = VALUE
		size_t blocAddressBegin = address.find('[');
		if (blocAddressBegin == std::string::npos) return false;

		size_t blocAddressEnd = address.find(']', blocAddressBegin);
		if (blocAddressEnd == std::string::npos) return false;

		blocAddressBegin++;
		blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

		size_t itemAddressBegin = address.find('[', blocAddressEnd);
		if (itemAddressBegin == std::string::npos) return false;

		size_t itemAddressEnd = address.find(']', itemAddressBegin);
		if (itemAddressEnd == std::string::npos) return false;

		itemAddressBegin++;
		fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

		const boost::regex itemInfoFilter("([A-Fa-f0-9-]+)_(.+)");
		boost::smatch what;

		if (boost::regex_match(fullAddress, what, itemInfoFilter))
		{
			deviceId = what[1].str();
			dataAddress = what[2].str();
		}
		else
		{
			dataAddress = fullAddress;
			deviceId = "";
		}
		return true;
	}

	void DecodeTools::tokenize(std::vector<std::string> &Field, std::string string, std::string delim)
	{
		while (string.size() != 0)
		{
			std::string::size_type p = string.find(delim);
			if (p == std::string::npos)
			{
				Field.push_back(string);
				string = "";
			}
			else
			{
				if(string.substr(0, p).length())
					Field.push_back(string.substr(0, p));
				string.erase(0, p + 1);
			}
		}
	}

	time_t DecodeTools::getTimeStampInDateTime(const std::string& sTimeStamp)
	{
		time_t timeStamp = 0;
		const boost::regex itemInfoFilter("([0-9]+)-([0-9]+)-([0-9]+)T([0-9]+):([0-9]+):([0-9]+)");
		boost::smatch what;

		if (boost::regex_search(sTimeStamp, what, itemInfoFilter))
		{
			struct tm Tm;
			Tm.tm_year = atoi(what[1].str().c_str()) - 1900;
			Tm.tm_mon = atoi(what[2].str().c_str()) - 1;
			Tm.tm_mday = atoi(what[3].str().c_str());
			Tm.tm_hour = atoi(what[4].str().c_str());
			Tm.tm_min = atoi(what[5].str().c_str());
			Tm.tm_sec = atoi(what[6].str().c_str());
			timeStamp = _mkgmtime(&Tm);
		}
		return timeStamp;
	}

	time_t DecodeTools::getTimeStampInDateTime2(const std::string& sTimeStamp)
	{
		time_t timeStamp = 0;
		const boost::regex itemInfoFilter("([0-9]+)/([0-9]+)/([0-9]+) ([0-9]+):([0-9]+):([0-9]+)");
		boost::smatch what;

		if (boost::regex_search(sTimeStamp, what, itemInfoFilter))
		{
			struct tm Tm;
			Tm.tm_year = atoi(what[1].str().c_str()) - 1900;
			Tm.tm_mon = atoi(what[2].str().c_str()) - 1;
			Tm.tm_mday = atoi(what[3].str().c_str());
			Tm.tm_hour = atoi(what[4].str().c_str());
			Tm.tm_min = atoi(what[5].str().c_str());
			Tm.tm_sec = atoi(what[6].str().c_str());
			timeStamp = _mkgmtime(&Tm);
		}
		return timeStamp;
	}

	time_t DecodeTools::getTimeStampInDateTime3(const std::string& sTimeStamp)
	{
		time_t timeStamp = 0;
		const boost::regex itemDatetime("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2})");
		const boost::regex itemDatetimeMs("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).([0-9]{3}Z)");
		boost::smatch what;
		boost::smatch what2;
		if (boost::regex_search(sTimeStamp, what, itemDatetime))
		{
			struct tm Tm;
			Tm.tm_year	= atoi(what[1].str().c_str()) - 1900;
			Tm.tm_mon	= atoi(what[2].str().c_str()) - 1;
			Tm.tm_mday	= atoi(what[3].str().c_str());
			Tm.tm_hour	= atoi(what[4].str().c_str());
			Tm.tm_min	= atoi(what[5].str().c_str());
			Tm.tm_sec	= atoi(what[6].str().c_str());
			Tm.tm_isdst = -1;
			timeStamp = _mkgmtime(&Tm);
			//if(boost::regex_search(sTimeStamp, what2, itemDatetimeMs))
				//pTime->usMs = atoi(what2[7].str().c_str());
		}
		return timeStamp;
	}

	void DecodeTools::getContextInfos(const DevIOAutoRequest<DEVIO_SRV_HISTORICAL>& historicalRequest, std::vector<std::string>& vFields)
	{
		std::string sContext(historicalRequest->sHistorical.achIEContext);
		IoT::DecodeTools::tokenize(vFields, sContext, FLAG_SEPARATOR);
	}

	void DecodeTools::GetDeviceID(std::string FullAddress,std::string &DeviceId,std::string &GatewayOrDeviceId)
	{
		std::string DeviceID;
		boost::regex expr("([A-Z0-9]+)\\[([A-Z0-9]+)\\]");
		boost::smatch result;
		if(boost::regex_match(FullAddress, result, expr ))
		{
			DeviceId  = result.str(2);
			GatewayOrDeviceId = result.str(1);
		}
		else
		{
			DeviceId  = FullAddress;
			GatewayOrDeviceId = FullAddress;
		}
	}

	void DecodeTools::insertBlocData(const std::string& intf,DevIO::kit::DiscoveredBloc &bloc,
						 DevIO::kit::DiscoveredHistorical &histo,std::string add, e_DEVIO_Objects type,std::string name, std::string description ,
						std::string model, std::string prefix, std::string parameter, std::string unit, bool OneDevice)
	{
		DevIO::kit::DiscoveredHistoricalLink hlink; 
		DevIO::kit::DiscoveredData data;
		data.setType(type);
		data.sHeaderIO.usIOType = DEVIO_INPUT;
		data.sHeaderIO.ulPeriodicity = 0;
		data.setInfoFlags(DEVIO_NO_FLAG);
		std::string dataAdd,blocAdd;
		std::string GatewayOrDeviceId,prefixId ;
		GetDeviceID(prefix,prefixId,GatewayOrDeviceId);

		if(intf=="sigfox" || intf == "orange" || intf == "LoRaWan")
		{
			dataAdd = prefix + ADD_RESS_SEPARATOR + add;
			if(intf == "orange" || intf == "LoRaWan")
				blocAdd = prefix;
			else
				blocAdd = prefix + ADD_RESS_SEPARATOR + model;
			data.setAddress(dataAdd);
			data[ DEVIO_ID_PARAMETER_DESCRIPTION ] = (OneDevice ? std::string() : prefixId + ADD_RESS_SEPARATOR ) + (description.empty()? name:description);
		}
		else
		{
			blocAdd = ADD_BLOC;
			dataAdd = add;
			data.setAddress(dataAdd);
			data[DEVIO_ID_PARAMETER_DESCRIPTION] = name;
		}

		if (type == DEVIO_DATA_STRING)
		{
			data.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			data.sElectricalValue.sBuffer.usLength = 0;
			data.sElectricalValue.sBuffer.usLengthMax = 255;
		}

		if(type != DEVIO_DATA_BOOL)
		{
			if(!parameter.empty())
				data.setParameters(parameter);
			if(!unit.empty())
				data[DEVIO_ID_PARAMETER_UNIT] = unit;
		}
		else
		{
			if(!parameter.empty())
				data[DEVIO_ID_PARAMETER_LOW_STATE] = parameter;
			if(!unit.empty())
				data[DEVIO_ID_PARAMETER_HIGHT_STATE] = unit;
		}
		bloc.add(data);
		hlink.setBlocAddress(blocAdd);
		hlink.setDataLinkAddress(dataAdd);
		hlink.setDataAddress(dataAdd);
		hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = data[ DEVIO_ID_PARAMETER_DESCRIPTION ];
		hlink.setInfoFlags(DEVIO_NO_FLAG);
		histo.add(hlink);
	}

	void DecodeTools::addDataToBlock(const std::string& intf,DevIO::kit::DiscoveredBloc &devioBloc, std::string address, std::string mnemo, e_DEVIO_Objects type, std::string prefix, bool OneDevice)
	{
		DevIO::kit::DiscoveredData data;
		std::string dataAdd,dataName;
		if(intf=="sigfox" || intf=="orange" || intf=="LoRaWan")
		{
			std::string GatewayOrDeviceId,prefixId ;
			GetDeviceID(prefix,prefixId,GatewayOrDeviceId);
			dataAdd = prefix + ADD_RESS_SEPARATOR + address;
			dataName = (OneDevice ? std::string() : prefixId + ADD_RESS_SEPARATOR ) + mnemo;
		}
		else
		{
			dataAdd = address;
			dataName= mnemo;
		}

		data.setAddress(dataAdd);
		data.setType(type);
		if(type == DEVIO_DATA_ARRAY)
		{
			data.sElectricalValue.sBuffer.usLengthMax = 16;
			data.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
		}
		data.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
		data.sHeaderIO.ulPeriodicity = 0;
		data[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName;
		data.setInfoFlags(DEVIO_NO_FLAG);
		devioBloc.add(data);
	}

	void DecodeTools::getDataTypeFromParameters(const std::string &parameters, std::string &decodeDataType)
	{
		std::string hexle("LE"); //Little Endian
		size_t foundle = parameters.find("-" + hexle);
		if( foundle != std::string::npos )
		{
			decodeDataType = hexle;
			return;
		}

		std::string hexmle("MLE"); //Mid-Big Endian
		size_t foundmle = parameters.find("-" + hexmle);
		if(foundmle != std::string::npos)
		{
			decodeDataType = hexmle;
			return;
		}

		std::string hexmbe("MBE"); //Mid-Little Endian
		size_t foundmbe = parameters.find("-" + hexmbe);
		if(foundmbe != std::string::npos)
		{
			decodeDataType = hexmbe;
			return;
		}
	}

	void DecodeTools::decodeShortData(DEVIO_SRV_OBJECT& object, _DEVIO_HISTO_RECORD &sRecord, byte firstBy, byte secondBy, std::string decodeDataType)
	{
		union {
			short s;
			unsigned short us;
			BYTE byte[2];
			} u;

		if(_stricmp (decodeDataType.c_str(),"LE") == 0)
		{
			u.byte[1] = secondBy;
			u.byte[0] = firstBy;
		}
		else
		{
			u.byte[1] = firstBy;
			u.byte[0] = secondBy;
		}

		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		if(object.usType == DEVIO_DATA_USHORT)
			sRecord.usState = devioValue << u.us;
		else
			sRecord.usState = devioValue << u.s;

		if (sRecord.usState == DEVIO_OK)
			sRecord.sValue = devioValue.value();
	}

	void DecodeTools::decodeLongData(DEVIO_SRV_OBJECT& object, _DEVIO_HISTO_RECORD &sRecord, byte firstBy, byte secondBy, byte thirdBy, byte fourthBy, std::string decodeDataType)
	{
		union {
			long l;
			unsigned long ul;
			int i;
			unsigned int ui;
			float f;
			BYTE byte[4];
			} u;

		if(_stricmp (decodeDataType.c_str(),"LE") == 0)
		{
			u.byte[0] = firstBy;
			u.byte[1] = secondBy;
			u.byte[2] = thirdBy;
			u.byte[3] = fourthBy;
		}
		else if(_stricmp (decodeDataType.c_str(),"MLE") == 0)
		{
			u.byte[0] = secondBy;
			u.byte[1] = firstBy;
			u.byte[2] = fourthBy;
			u.byte[3] = thirdBy;
		}
		else if(_stricmp (decodeDataType.c_str(),"MBE") == 0)
		{
			u.byte[0] = thirdBy;
			u.byte[1] = fourthBy;
			u.byte[2] = firstBy;
			u.byte[3] = secondBy;
		}
		else
		{
			u.byte[0] = fourthBy;
			u.byte[1] = thirdBy;
			u.byte[2] = secondBy;
			u.byte[3] = firstBy;
		}

		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		if(object.usType == DEVIO_DATA_LONG)
			sRecord.usState = devioValue << u.l;
		else if(object.usType == DEVIO_DATA_ULONG)
			sRecord.usState = devioValue << u.ul;
		else if(object.usType == DEVIO_DATA_INT)
			sRecord.usState = devioValue << u.i;
		else if(object.usType == DEVIO_DATA_UINT)
			sRecord.usState = devioValue << u.ui;
		else
			sRecord.usState = devioValue << u.f;

		if (sRecord.usState == DEVIO_OK)
			sRecord.sValue = devioValue.value();
	}
}}