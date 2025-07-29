#pragma once

#include "Data.h"

#include <list>
#include <unordered_map>

namespace DevIO { namespace MqttServer {

	struct OPCInfo {
		OPCInfo() : systimeComputed(false), timestamp(0) {}
		OPCInfo(Data::Ptr d, json_spirit::mValue& v, USHORT s, FILETIME& ft, USHORT tr, BOOL h, BOOL bh, __int64 mid)
			: name(d->dataName()), blocName(d->blocName()), sValue(v), objectType(d->iFormat), type(d->iType)
			, state(s), fTime(ft), isHisto((bh != 0) ? true : false), systimeComputed(false), timestamp(0), address(d->address())
			, histoValue((h != 0) ? true : false), typeRecord(tr), family(d->usFamily), messageId(mid) {}
		std::string name;
		std::string blocName;
		std::string address;
		json_spirit::mValue sValue;
		USHORT objectType;
		USHORT state;
		FILETIME fTime;
		int type;
		bool isHisto;
		bool histoValue;
		USHORT typeRecord;
		USHORT family;
		__int64 messageId;

		WORD getYear() { getSysdate(); return st.wYear; }
		WORD getMonth() { getSysdate(); return st.wMonth; }
		WORD getDay() { getSysdate(); return st.wDay; }
		WORD getHours() { getSysdate(); return st.wHour; }
		WORD getMinutes() { getSysdate(); return st.wMinute; }
		WORD getSeconds() { getSysdate(); return st.wSecond; }
		WORD getMilliseconds() { getSysdate(); return st.wMilliseconds; }
		unsigned __int64 getTimestamp();// { if (timestamp == 0) timestamp = filetimeToTimetMs(fTime); return timestamp; }
	private:
		void getSysdate() { if (!systimeComputed) { ::FileTimeToSystemTime(&fTime, &st); systimeComputed = true; } }
		bool systimeComputed;
		SYSTEMTIME st;
		unsigned __int64 timestamp;
	};
	typedef std::list<std::pair<Equipment::Ptr, OPCInfo>> OPCInfoList;
	typedef std::unordered_map<ModelConfig::Ptr, OPCInfoList> OPCInfoListMap;
	typedef std::unordered_map<std::string, OPCInfoListMap> OPCInfoMap;

}}
