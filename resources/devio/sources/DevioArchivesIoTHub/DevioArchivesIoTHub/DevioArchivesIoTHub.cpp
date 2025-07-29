// DevioArchivesIoTHub.cpp : définit les fonctions exportées pour l'application DLL.
//

#include "stdafx.h"

#pragma warning( disable: 4477 )

#define _DEVIO_ARCHIVES_DB_

#include "DevIO.h"

// include propres au projet
#include "DevioArchivesIoTHub.h"

using namespace ArchivesIoTHub;

#define NAME_ARCHIVE "DevioArchivesIoTHub"

#define TAG_HOSTNAME "HOSTNAME:"
#define TAG_DEVICEID "DEVICEID:"
#define TAG_ACCESSKEY "ACCESSKEY:"
#define TAG_TRANSPORTTYPE "TRANSPORTTYPE:"
#define TAG_REGISTER "REGISTER:"
#define TAG_EXCLUDE "EXCLUDE:"
#define TAG_INCLUDE "INCLUDE:"
#define TAG_VERBOSE "VERBOSE:"

std::string HostName;
std::string DeviceId;
std::string DeviceKey;
std::string TransportType;
bool registerDevices = false;
bool verbose = false;

typedef std::map<std::string, int> Equipments;
Equipments ExcludeEquipments;
Equipments IncludeEquipments;

// logs
#define LOG_ERROR "ERROR"
#define LOG_WARN "WARN "
#define LOG_INFO "INFO "
#define LOG_DEBUG "DEBUG"

std::fstream LogFile;

#define LEN_LOG_MSG 1023
CHAR achLogMsg[LEN_LOG_MSG + 1];


std::string GetTimeText()
{
	std::ostringstream oss;
	time_t lTime = 0;

	time(&lTime);
	struct tm* psTime = localtime(&lTime);

	if (!psTime)
		return "";

	oss << psTime->tm_year + 1900
		<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1
		<< std::setw(2) << std::setfill('0') << psTime->tm_mday
		<< std::setw(2) << std::setfill('0') << psTime->tm_hour
		<< std::setw(2) << std::setfill('0') << psTime->tm_min
		<< std::setw(2) << std::setfill('0') << psTime->tm_sec;

	return oss.str();
}

bool OpenOrCreateFile(IN const std::string& filePath, OUT std::fstream& file, int mode = std::fstream::in | std::fstream::out | std::fstream::app)
{
	if (filePath.length() == 0)
		return false;

	file.open(filePath.c_str(), mode);

	if (file.good() && file.is_open())
		return true;

	return false;
}

bool AddLineToLogFile(char* cat, int len)
{
	time_t ulTime = 0;
	time(&ulTime);
	struct tm *psTime = localtime(&ulTime);

	if (len)
	{
		if (!LogFile.is_open())
			return false;

		LogFile
			<< std::setw(4) << std::setfill('0') << psTime->tm_year + 1900 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mday << " "
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec << " "
			<< cat << " "
			<< achLogMsg
			<< "\n";
		LogFile.flush();
		return true;
	}

	return false;
}

bool GetTagsFromFileINI(IN std::fstream& file)
{
	std::string line;
	std::string stringToFind;
	std::string log = "Read .INI file parameter ";

	while (std::getline(file, line))
	{
		size_t found = std::string::npos;

		found = line.find(';');
		if (found != std::string::npos && found == 0)
		{
		}
		else
		{
			stringToFind = TAG_HOSTNAME;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				HostName = line.substr(found + stringToFind.length());
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), HostName.c_str()));
			}

			stringToFind = TAG_DEVICEID;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				DeviceId = line.substr(found + stringToFind.length());
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), DeviceId.c_str()));
			}

			stringToFind = TAG_ACCESSKEY;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				DeviceKey = line.substr(found + stringToFind.length());
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), DeviceKey.c_str()));
			}

			stringToFind = TAG_TRANSPORTTYPE;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				TransportType = line.substr(found + stringToFind.length());
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), TransportType.c_str()));
			}

			// paramètres optionnels exclusifs
			stringToFind = TAG_REGISTER;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				registerDevices = line.substr(found + stringToFind.length()) == "1" ? true : false;
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), registerDevices ? "True" : "False"));
			}

			stringToFind = TAG_VERBOSE;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				verbose = line.substr(found + stringToFind.length()) == "1" ? true : false;
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s %s = %s", log.c_str(), stringToFind.c_str(), verbose ? "True" : "False"));
			}

			stringToFind = TAG_EXCLUDE;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				if (IncludeEquipments.empty())
				{
					std::string list = line.substr(found + stringToFind.length());
					size_t pos = std::string::npos;

					std::string equipment;
					int i = 0;
					while (!list.empty())
					{
						pos = list.find(',');
						if (pos != std::string::npos)
						{
							equipment = list.substr(0, pos);
							list.erase(0, pos + 1);
						}
						else
						{
							equipment = list;
							list = "";
						}

						Equipments::iterator ii = ExcludeEquipments.find(equipment);
						if (ii == ExcludeEquipments.end())
							ExcludeEquipments[equipment] = i++;
					}

					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Create list of %s filtered equipments %s", ExcludeEquipments.size().ToString(), line.c_str()));
				}
				else
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "INCLUDE and EXCLUDE equipments are exclusives"));
					return false;
				}
			}

			stringToFind = TAG_INCLUDE;
			found = line.find(stringToFind.c_str());
			if (found != std::string::npos)
			{
				if (ExcludeEquipments.empty())
				{
					std::string list = line.substr(found + stringToFind.length());
					size_t pos = std::string::npos;

					std::string equipment;
					int i = 0;
					while (!list.empty())
					{
						pos = list.find(',');
						if (pos != std::string::npos)
						{
							equipment = list.substr(0, pos);
							list.erase(0, pos + 1);
						}
						else
						{
							equipment = list;
							list = "";
						}

						Equipments::iterator ii = IncludeEquipments.find(equipment);
						if (ii == IncludeEquipments.end())
							IncludeEquipments[equipment] = i++;
					}

					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Create list of %s filtered equipments : %s", IncludeEquipments.size().ToString(), line.c_str()));
				}
				else
				{
					AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "INCLUDE and EXCLUDE equipments lists are exclusives"));
					return false;
				}
			}
		}
	}

	return  true;
}

#define FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BYTE,	by,	BYTE ) \
	doMacro( DEVIO_DATA_UCHAR,	uc,	UCHAR ) \
	doMacro( DEVIO_DATA_CHAR,	c,	CHAR ) \
	doMacro( DEVIO_DATA_USHORT,	us,	USHORT ) \
	doMacro( DEVIO_DATA_SHORT,	s,	SHORT ) \
	doMacro( DEVIO_DATA_UINT,	ui,	UINT ) \
	doMacro( DEVIO_DATA_INT,	i,	INT ) \
	doMacro( DEVIO_DATA_ULONG,	ul,	ULONG ) \
	doMacro( DEVIO_DATA_LONG,	l,	LONG )

#define FOR_EACH_REAL_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_FLOAT,	f,	FLOAT ) \
	doMacro( DEVIO_DATA_DOUBLE,	d,	DOUBLE )

#define FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro ) \
	FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	FOR_EACH_REAL_DEVIO_TYPE( doMacro )

#define FOR_EACH_SCALAR_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BOOL,	b,	BOOL ) \
	FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro )

typedef std::pair<USHORT, _DEVIO_VALUE> AutoValue;

template <class Numeric>
USHORT assignNumericFromValue(const AutoValue & lhs, Numeric & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = static_cast<Numeric>(lhs.second.unionField); return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = static_cast<Numeric>(lhs.second.b ? 1 : 0); return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

template <>
USHORT assignNumericFromValue(const AutoValue & lhs, bool & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = (lhs.second.unionField == 0 ? false : true); return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator >> (const AutoValue & lhs, std::vector<AutoValue> & rhs)
{
	rhs.clear();

	size_t s = DevIoGetSizeType(lhs.second.sBuffer.usObjectType);
	for (size_t i = 0; i < lhs.second.sBuffer.usLength / s; ++i)
	{
		_DEVIO_VALUE dv;
		memset(&dv, 0, sizeof dv);
		memcpy(&dv, reinterpret_cast<char *>(lhs.second.sBuffer.pvData) + (i * s), s);

		AutoValue v(lhs.second.sBuffer.usObjectType, dv);
		rhs.push_back(v);
	}

	return DEVIO_OK;
}

USHORT operator >> (const AutoValue & lhs, bool & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = lhs.second.unionField ? true : false; return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator >> (const AutoValue & lhs, char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, signed char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, unsigned long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, float & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator >> (const AutoValue & lhs, double & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorFromValue(const AutoValue & lhs, std::vector<Numeric>& rhs)
{
	if (lhs.first != DEVIO_DATA_ARRAY && rhs.size() != 1)
		return DEVIO_BAD_CONFIG;

	if (lhs.first != DEVIO_DATA_ARRAY)
	{
		Numeric element;
		USHORT ret = assignNumericFromValue(lhs, element);
		rhs.push_back(element);
		return ret;
	}

	if (lhs.second.sBuffer.pvData == 0 && lhs.second.sBuffer.usLength != 0)
		return DEVIO_BAD_CONFIG;

	std::vector<AutoValue> data;
	USHORT status = lhs >> data;
	if (status != DEVIO_OK)
		return status;

	for (size_t i = 0; i < data.size(); ++i)
	{
		Numeric element;
		status = data[i] >> element;
		if (status != DEVIO_OK)
			return status;

		rhs.push_back(element);
	}

	return DEVIO_OK;
}

USHORT DevIOArchivesDB(_DEVIO_TIME sDevioTime, ULONG ulHandle, PSZ pszTable, PSZ pszName, _DEVIO_VALUE sValue, USHORT usState, USHORT usType, USHORT usTypeRecord, char sepMnemonic)
{
	std::stringstream oss;
	bool go = true;

	//name
	std::string mnemonic = pszName;
	std::string equipment;
	std::string name;
	std::string blocname;
	size_t found = mnemonic.find(sepMnemonic);
	if (found != std::string::npos)
	{
		equipment = mnemonic.substr(0, found);
		size_t found2 = mnemonic.rfind(sepMnemonic);
		if (found2 != std::string::npos)
			name = mnemonic.substr(found2 + 1);
		if (found2 != found)
			blocname = mnemonic.substr(found + 1, found2 - found - 1);
	}
	else
	{
		if (usType == DEVIO_EQUIPMENT)
			equipment = pszName;
		else
			name = pszName;
	}

	if (!equipment.empty())
	{
		if (!ExcludeEquipments.empty())
		{
			Equipments::iterator ii = ExcludeEquipments.find(equipment);
			if (ii != ExcludeEquipments.end())
			{
				go = false;
				if (name.empty()) // pas de traces pour les données pour ne pas surcharger
					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Equipment is excluded : %s", equipment.c_str()));
			}
		}
		if (!IncludeEquipments.empty())
		{
			Equipments::iterator ii = IncludeEquipments.find(equipment);
			if (ii == IncludeEquipments.end())
			{
				go = false;
				if (name.empty()) // pas de traces pour les données pour ne pas surcharger
					AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Equipment is not included : %s", equipment.c_str()));
			}
		}
	}

	if (go)
	{
		//timestamp
		oss.str("");
		time_t time = sDevioTime.ulTimeT;
		struct tm* psTime = gmtime(&time);
		oss << std::setw(4) << std::setfill('0') << psTime->tm_year + 1900 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mday << "T"
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec << '.'
			<< std::setw(3) << std::setfill('0') << sDevioTime.usMs
			<< "Z";
		std::string timestamp = oss.str();

		//type
		oss.str("");
		oss << DevIOObjectType2Text((e_DEVIO_Objects)usType);
		if (usType == DEVIO_DATA_ARRAY)
			oss << " of " << DevIOObjectType2Text((e_DEVIO_Objects)sValue.sBuffer.usObjectType);
		std::string type = oss.str();

		//id
		oss.str("");
		oss << ulHandle;
		std::string id = oss.str();

		//value
		oss.str("");




#if 0
		switch (usType)
		{
		case DEVIO_SERVER:
			oss.str("\"Server\"");
			break;
		case DEVIO_CHANNEL_INTERFACE:
			oss.str("\"ChannelInterface\"");
			break;
		case DEVIO_CHANNEL_PARAMETERS:
			oss.str("\"ChannelParameters\"");
			break;
		case DEVIO_BOARD:
			oss << sValue.us;
			break;
		case DEVIO_CHANNEL:
			oss << sValue.us;
			break;
		case DEVIO_EQUIPMENT_INTERFACE:
			oss << sValue.us;
			break;
		case DEVIO_EQUIPMENT:
			// buffer ou status
			if ((sValue.sBuffer.pvData) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
				&& (sValue.sBuffer.usLength > 0) && (sValue.sBuffer.usLength <= 511)) // secu supplementaire a cause des memset pas faits
			{
				oss << "\"";
				PBYTE pby = (PBYTE)sValue.sBuffer.pvData;
				for (USHORT usCmp = 0; usCmp < min(sValue.sBuffer.usLength, 511); usCmp++)
					oss << pby[usCmp];
				oss << "\"";
			}
			else
			{
				USHORT value = sValue.us;
				oss << value;
			}
			break;
		case DEVIO_BLOC:
			oss << sValue.us;
			break;
		case DEVIO_DATA_BOOL:
			oss << sValue.b;
			break;
		case DEVIO_DATA_BYTE:
			oss << sValue.by;
			break;
		case DEVIO_DATA_UCHAR:
			oss << sValue.uc;
			break;
		case DEVIO_DATA_CHAR:
			oss << sValue.c;
			break;
		case DEVIO_DATA_USHORT:
			oss << sValue.us;
			break;
		case DEVIO_DATA_SHORT:
			oss << sValue.s;
			break;
		case DEVIO_DATA_UINT:
			oss << sValue.ui;
			break;
		case DEVIO_DATA_INT:
			oss << sValue.i;
			break;
		case DEVIO_DATA_ULONG:
			oss << sValue.ul;
			break;
		case DEVIO_DATA_LONG:
			oss << sValue.l;
			break;
		case DEVIO_DATA_FLOAT:
			oss << sValue.f;
			break;
		case DEVIO_DATA_DOUBLE:
			oss << sValue.d;
			break;
		case DEVIO_DATA_DAY_TIME:
			oss.str("\"DayTime\"");
			break;
		case DEVIO_DATA_STRUCTURE:
		{
			oss << "\"structure <" << sValue.sBuffer.usLengthMax << "><" << sValue.sBuffer.usLength << ">";
			PBYTE pby = (PBYTE)sValue.sBuffer.pvData;
			for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
				oss << pby[usCmp];
			oss << "\"";
		}
		break;
		case DEVIO_DATA_ARRAY:
			if (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
			{
				oss << "\"";
				PCHAR pch = (PCHAR)sValue.sBuffer.pvData;
				for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					oss << pch[usCmp];
				oss << "\"";
			}
			else if ((sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE) || (sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR))
			{
				oss << "\"";
				PBYTE pby = (PBYTE)sValue.sBuffer.pvData;
				for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					oss << pby[usCmp];
				oss << "\"";
			}
			else
			{
				oss << "["
					PBYTE pby = (PBYTE)sValue.sBuffer.pvData;
				for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength; usCmp++)
					oss << pby[usCmp];
				oss << "]";
			}
			break;
		case DEVIO_DATA_STRING:
		{
			oss << "\"";
			PUSHORT pusString = (PUSHORT)sValue.sBuffer.pvData;
			for (USHORT usCmp = 0; usCmp < sValue.sBuffer.usLength / 2; usCmp++)
				oss << (CHAR)pusString[usCmp];
			oss << "\"";
		}
		break;
		case DEVIO_DATA_COUNTER:
			oss.str("\"Counter\"");
			break;
		case DEVIO_DATA_CHRONOMETER:
			oss.str("\"Chronometer\"");
			break;
		case DEVIO_DATA_HISTORICAL:
			oss.str("\"Historical\"");
			break;
		case DEVIO_DATA_HISTORICALS_RECORDS:
			// lorsque le type de donnee issu d'un historique n'est pas connu, on se permet de recuperer la valeur passee sous forme de double
			oss << sValue.d;
			break;
		case DEVIO_DATA_FILE:
			oss.str("\"File\"");
			break;
		case DEVIO_DATA_PHYSICAL:
			oss << sValue.d;
			break;
		case DEVIO_DATA_LOGICAL:
			oss << sValue.b;
			break;
		default:
			oss << "\"ObjectType: " << usType << "\"";
			break;
		}
#else
		if (usType & DEVIO_DATA_TYPE_2_DOUBLE)
			oss << sValue.d;
		else
		{
			switch (usType)
			{
			case DEVIO_SERVER:
				oss.str("\"Server\"");
				break;
			case DEVIO_EQUIPMENT:
				// buffer ou status
				if ((sValue.sBuffer.pvData) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
					&& (sValue.sBuffer.usLength > 0) && (sValue.sBuffer.usLength <= 511)) // secu supplementaire a cause des memset pas faits
				{
					oss << "\"";
					PBYTE pby = (PBYTE)sValue.sBuffer.pvData;
					for (USHORT usCmp = 0; usCmp < min(sValue.sBuffer.usLength, 511); usCmp++)
						oss << pby[usCmp];
					oss << "\"";
				}
				else
					oss << sValue.us;
				break;
			case DEVIO_BLOC:
				oss << sValue.us;
				break;
			case DEVIO_DATA_BOOL:
				oss << (sValue.b == 0 ? "false" : "true");
				break;
			case DEVIO_DATA_BYTE:
				oss << (int32_t)(sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				oss << (int32_t)(sValue.uc);
				break;
			case DEVIO_DATA_CHAR:
				oss << (int32_t)(sValue.c);
				break;
			case DEVIO_CHANNEL_INTERFACE:
			case DEVIO_CHANNEL_PARAMETERS:
			case DEVIO_BOARD:
			case DEVIO_CHANNEL:
			case DEVIO_EQUIPMENT_INTERFACE:
			case DEVIO_DATA_USHORT:
				oss << sValue.us;
				break;
			case DEVIO_DATA_SHORT:
				oss << (sValue.s);
				break;
			case DEVIO_DATA_UINT:
				oss << (int32_t)sValue.ui;
				break;
			case DEVIO_DATA_INT:
				oss << (sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				oss << (int32_t)sValue.ul;
				break;
			case DEVIO_DATA_LONG:
				oss << (sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				oss << (sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				oss << (sValue.d);
				break;
			case DEVIO_DATA_STRING:
			{
				std::string data;
				if (sValue.sBuffer.usObjectType == DEVIO_DATA_USHORT)
				{
					if (sValue.sBuffer.pvData != 0 && sValue.sBuffer.usLength != 0)
					{
						std::auto_ptr<char> in_buffer(new char[sValue.sBuffer.usLengthMax + 2]);
						memset(in_buffer.get(), 0, sValue.sBuffer.usLengthMax + 2);
						memcpy(in_buffer.get(), sValue.sBuffer.pvData, sValue.sBuffer.usLength);
						std::auto_ptr<char> out_buffer(new char[sValue.sBuffer.usLengthMax]);
						size_t lg = wcstombs(out_buffer.get(), reinterpret_cast<const wchar_t *>(in_buffer.get()), sValue.sBuffer.usLengthMax);
						if (lg != (size_t)-1)
							data.assign(out_buffer.get(), lg);
						else
							break;
					}
				}
				if (sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE || sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR || sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
				{
					data.assign(reinterpret_cast<const char * const>(sValue.sBuffer.pvData), sValue.sBuffer.usLength);
				}
				oss << "\"" << data << "\"";
				break;
			}

			case DEVIO_DATA_ARRAY:
			{
				switch (sValue.sBuffer.usObjectType)
				{
				case DEVIO_DATA_BOOL:
				{
					oss << "[";
					bool first = true;
					std::vector<bool> data;
					assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, sValue), data);
					for each(auto v in data)
					{
						if (!first)
							oss << ",";
						else
							first = false;
						oss << (v ? "true" : "false");
					}
					oss << "]";
					break;
				}
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
				{
					oss << "[";
					bool first = true;
					std::vector<BYTE> data;
					assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, sValue), data);
					for each(auto v in data)
					{
						if (!first)
							oss << ",";
						else
							first = false;
						oss << (int32_t)v;
					}
					oss << "]";
					break;
				}
				case DEVIO_DATA_USHORT:
				case DEVIO_DATA_SHORT:
				case DEVIO_DATA_UINT:
				case DEVIO_DATA_INT:
				case DEVIO_DATA_ULONG:
				case DEVIO_DATA_LONG:
				{
					oss << "[";
					bool first = true;
					std::vector<int32_t> data;
					assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, sValue), data);
					for each(auto v in data)
					{
						if (!first)
							oss << ",";
						else
							first = false;
						oss << v;
					}
					oss << "]";
					break;
				}
				case DEVIO_DATA_FLOAT:
				{
					oss << "[";
					bool first = true;
					std::vector<float> data;
					assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, sValue), data);
					for each(auto v in data)
					{
						if (!first)
							oss << ",";
						else
							first = false;
						oss << v;
					}
					oss << "]";
					break;
				}
				case DEVIO_DATA_DOUBLE:
				{
					oss << "[";
					bool first = true;
					std::vector<double> data;
					assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, sValue), data);
					for each(auto v in data)
					{
						if (!first)
							oss << ",";
						else
							first = false;
						oss << v;
					}
					oss << "]";
					break;
				}
				}
				break;
			}
			default:
				oss << "\"\"";
				break;
			}
		}
#endif
		std::string value = oss.str();

		//status
		oss.str("");
		oss << DevIOStatus2Text((e_DEVIO_Status)usState);
		std::string status = oss.str();

		//record
		oss.str("");
		oss << usTypeRecord;
		std::string record = oss.str();
		System::String ^archiveText = gcnew System::String("");

		bool ok = DevioArchivesIoTHubCS::Archive(gcnew System::String(timestamp.c_str()),
			gcnew System::String(pszTable),
			gcnew System::String(id.c_str()),
			gcnew System::String(equipment.c_str()),
			gcnew System::String(blocname.c_str()),
			gcnew System::String(name.c_str()),
			gcnew System::String(value.c_str()),
			gcnew System::String(status.c_str()),
			gcnew System::String(type.c_str()),
			gcnew System::String(record.c_str()),
			verbose,
			archiveText);

		if (!ok)
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Error archive : %s", archiveText));
			return DEVIO_NO_OK;
		}
		else if (!System::String::IsNullOrEmpty(archiveText))
		{
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "%s", archiveText));
		}
	}

	return DEVIO_OK;
}

//
// DevIOArchivesDBClose
//
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{

	if (!ExcludeEquipments.empty())
		ExcludeEquipments.clear();

	if (!IncludeEquipments.empty())
		IncludeEquipments.clear();

	if (LogFile.is_open())
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "End"));
		LogFile.close();
	}

	return (USHORT)DEVIO_OK;
}

//
// DevIOArchivesDBOpen
//
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin, PSZ pszDevIOPathFileDvo, PSZ pcArguments)
{
	//Sleep(30000);
	USHORT usError = DEVIO_OK;
	std::stringstream oss;

	std::string pathBin = pszDevIOPathFileBin;
	size_t found = pathBin.rfind('\\');
	if (found == pathBin.length() - 1)
	{
		pathBin.erase(found);
		found = pathBin.rfind('\\');
	}

	if (found == std::string::npos)
		return DEVIO_NO_OK;

	std::string pathLogDirectory = pathBin.substr(0, found);

	oss << pathLogDirectory << "\\log\\" << NAME_ARCHIVE << GetTimeText() << ".log";

	std::string pathLogFile = oss.str();

	if (!OpenOrCreateFile(pathLogFile, LogFile))
		return DEVIO_NO_OK;

	AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Log File Created"));

	oss.str("");
	oss << pathBin << "\\" << NAME_ARCHIVE << ".ini";

	std::string pathIniFile = oss.str();
	std::fstream fileINI;

	if (!OpenOrCreateFile(pathIniFile, fileINI, std::fstream::in))
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read File <%s> Failed", pathIniFile.c_str()));
		usError = DEVIO_NO_OK;
	}
	else
	{
		if (!GetTagsFromFileINI(fileINI))
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read Parametres from <%s> Error", pathIniFile.c_str()));
			usError = DEVIO_NO_OK;
		}
	}

	if (!usError)
	{
		if (!DeviceId.empty())
		{
			System::String ^init = DevioArchivesIoTHubCS::Init(gcnew System::String(HostName.c_str()), gcnew System::String(DeviceId.c_str()), gcnew System::String(DeviceKey.c_str()), gcnew System::String(TransportType.c_str()));
			if (init != "")
			{
				TransportType.clear();
				for (int i = 0; i < init->Length; i++)
					TransportType += static_cast<char>(init[i]);

				AddLineToLogFile(LOG_WARN, _snprintf(achLogMsg, LEN_LOG_MSG, "Error transport type; using default parameter %s", init));
			}

			System::String ^create = DevioArchivesIoTHubCS::Create();
			if (create != "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Error device client creation : %s", create));
				usError = DEVIO_NO_OK;
			}
			else
				AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Device client created with %s transport type", TransportType.c_str()));
		}
		else
		{
			System::String ^init = DevioArchivesIoTHubCS::Init(gcnew System::String(HostName.c_str()), gcnew System::String(DeviceKey.c_str()), gcnew System::String(TransportType.c_str()), registerDevices);
			if (init != "")
			{
				TransportType.clear();
				for (int i = 0; i < init->Length; i++)
					TransportType += static_cast<char>(init[i]);

				AddLineToLogFile(LOG_WARN, _snprintf(achLogMsg, LEN_LOG_MSG, "Error transport type; using default parameter %s", init));
			}
		}

	}

	if (usError)
	{
		if (LogFile.is_open())
			LogFile.close();
	}

	return usError;
}

//
//DevIOArchivesDBRecord
//
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
	_DEVIO_TIME sDevioTime,
	ULONG ulHandle,
	PSZ pszName,
	PSZ pszDescription,
	_DEVIO_VALUE sPhysicalValue,
	USHORT	usState,
	USHORT usType,
	PSZ pszOthersParameters,
	USHORT usTypeRecord)
{
	// differenciation historiques et temps réel
	std::string description = pszDescription;
	bool realTime = (description == "REAL_TIME");
	return DevIOArchivesDB(sDevioTime, ulHandle, realTime ? "REAL_TIME" : "HISTORY", pszName, sPhysicalValue, usState, usType, usTypeRecord, ':');
}

//
// DevIOArchivesDBRealTime
//
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
	ULONG ulHandle,
	PSZ pszName,
	PSZ pszDescription,
	_DEVIO_VALUE sValue,
	USHORT	usState,
	USHORT usType,
	PSZ pszOthersParameters)
{
	return DEVIO_OK;
}


