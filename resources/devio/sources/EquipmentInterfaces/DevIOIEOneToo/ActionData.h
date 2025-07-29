//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _onetoo_ActionData_h_
#define _onetoo_ActionData_h_

#include "Action.h"
#include "Value.h"

#include <DevIoKitAutoRequest.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>

#include <map>
#include <list>
#include <vector>
#include <sstream>
#include <iomanip>

inline std::ostream& operator<<(std::ostream& os, const DevIODuration& d) {
	if (d.sMs >= 1000)
		os << (d.lTimeT + 1) << "." << std::setfill('0') << std::setprecision(3) << (d.sMs - 1000);
	else
		os << d.lTimeT << "." << std::setfill('0') << std::setprecision(3) << d.sMs;
	return os;
}

namespace DevIO { namespace OneTooIE
{
	class EquipmentId;

	inline DevIODuration operator/(const DevIODuration& d, ULONG n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}

	class ActionData : public Action
	{
	public:
		enum FieldCode {
			opStopStreaming = -2,
			opInAddress = -1,
			opUnknown = 0,
			opGetCurrentValues = 0x56,
			opExtension = 0x2E,
			opIndex = 0x78,
			opCurAngle = 0x72,
			opCurTorque = 0x74,
			opTorqueApply = 0x40,
			opAngleApply = 0x61,
			opWrenchId = 0x77,
			opGetStatus = 0x34,
			opGetResult = 0x35,
			opTorqueTarget = 0x2A,
			opAngleTarget = 0x3D,
			opSnugTorque = 0x67,
			opProgType = 0x75,
			opBatLevel = 0x65,
			opDelSeq = 0x38,
			opAddSeq = 0x39,
			opStartSeq = 0x33,
			opManageSeq = 0x36,
			opAction = 0x47,
			opProgAccessory = 0x41,
			opProgMinAngle = 0x6d,
			opProgMaxAngle = 0x6f,
			opProgAngleTarget = 0x49,
			opProgTorqueTarget = 0x54,
			opProgName = 0x70,
			opProgNum = 0x43,
			opProgState = 0x44,
			opSeqName = 0x60,
			opSeqNum = 0x53,
			opSeqState = 0x5E,
			opCurve = 0x63,
			opShowIndex = 0x7e,
			opIdSeq = 0x69,
			opStatus = 0x25,
			opYear = 0x59,
			opMonth = 0x4d,
			opDay = 0x4a, 
			opHours = 0x48,
			opMinutes = 0x30,
			opSecondes = 0x73,
			opBatchState = 0x5a,
			opErrCode = 0x23,
			opManageButton = 0x82,
			opResetZero = 0x83,
			opGetWrenchInfo = 0x85,
			opType = 0x20,
			opLength = 0x21,
			opAnswer = 0x24,
			opInfoCode = 0x27,
		};
		enum WrenchInfoCode {
			wiInAddress = -1,
			wiEtatWifi = 0,
			wiNumeroDeSerie = 1,
			wiDateDeCalibration = 2,
			wiNombreAccessoiresConnectes = 3,
			wiIdAccessoire1 = 4,
			wiIdAccessoire2 = 5,
			wiBouton1Programme = 6,
			wiBouton2Programme = 7,
			wiNombreDeSerrages = 8,
			wiCoupleTournevisMaxi = 9,
			wiFlexionMaxi1 = 10,
			wiFlexionMaxi2 = 11,
			wiZeroTournevis = 12,
			wiZeroFlexion1 = 13,
			wiZeroFlexion2 = 14,
			wiHostname = 15,
			wiId1 = 16,
			wiLevel1 = 17,
			wiLength1 = 18,
			wiCoef1 = 19,
			wiTorqueMax1 = 20,
			wiFlexion1 = 21,
			wiNote1 = 22,
			wiId2 = 23,
			wiLevel2 = 24,
			wiLength2 = 25,
			wiCoef2 = 26,
			wiTorqueMax2 = 27,
			wiFlexion2 = 28,
			wiNote2 = 29,
			wiProtocolVersion = 30,
			wiSoftwareVersion = 31,
			wiBatteryLevel = 32,
		};
		enum Request {
			None = 0,
			GetStatus = 1,
			GetResult = 2,
			GetCurrentValues = 4,
			AddSequence = 8,
			StartSequence = 16,
			GetWrenchInfo = 32,
			GetSequenceFreeId = 64,
			ManageSequence = 128,
			DeleteSequence = 256,
			ManageDevice = 512,
			ResetZero = 1024,
			ResetParameters = 2048,
			CompensationFactor = 4096,
			NbRequestBits = 13,
			AllRequests = 0xffffffff
		};
		struct ValuedRequest {
			ValuedRequest(Request r = None, int v = opUnknown) : request(r), value(v) {}
			Request request;
			int value;
			bool operator<(const ValuedRequest& r) const { return request == GetWrenchInfo ? value < r.value : request < r.request; }
		};
		typedef double (Equipment::*AdjustmentFunction)() const;
		struct CommandDesc {
			CommandDesc() : address(0), readCommand(false), writeCommand(false), request(0), field_read(0), field_write(0), devioType(0) {}
			CommandDesc( int a, bool r, bool w, USHORT t, int rq, const char *d )
				: address(a), readCommand(r), writeCommand(w), devioType(t), request(rq), field_read(0), field_write(0), description(d) {}
			CommandDesc( int a, bool r, bool w, USHORT t, int rq, int f, const char *d )
				: address(a), readCommand(r), writeCommand(w), devioType(t), request(rq), field_read(f), field_write(f), description(d) {}
			CommandDesc( int a, bool r, bool w, USHORT t, int rq, int fr, int fw, const char *d )
				: address(a), readCommand(r), writeCommand(w), devioType(t), request(rq), field_read(fr), field_write(fw), description(d) {}
			int address;
			bool readCommand;
			bool writeCommand;
			USHORT devioType;
			int request;
			int field_read;
			int field_write;
			std::string description;
		};
		typedef std::map<int,CommandDesc> CommandList;
		static const CommandList commandList;
		typedef std::vector<USHORT> RecordTypes;
		static const RecordTypes recordTypes;
		struct FieldDesc {
			FieldDesc(int c, USHORT t, char* d, int r = AllRequests, double s = 1., AdjustmentFunction af = 0) : code(c), devioType(t), description(d), requests(r), scale(s), adjustmentFunction(af), wrenchInfoField(false) {}
			FieldDesc(int c, USHORT t, char* d, double s, AdjustmentFunction af = 0) : code(c), devioType(t), description(d), requests(AllRequests), scale(s), adjustmentFunction(af), wrenchInfoField(false) {}
			FieldDesc(int c, USHORT t, char* d, bool wif) : code(c), devioType(t), description(d), requests(AllRequests), scale(1.), adjustmentFunction(0), wrenchInfoField(wif) {}
			int code;
			USHORT devioType;
			std::string description;
			int requests;
			double scale;
			AdjustmentFunction adjustmentFunction;
			bool wrenchInfoField;
		};
		typedef std::map<int, FieldDesc> FieldListVersion;
		typedef std::map<int, FieldListVersion> FieldList;
		static const FieldList fieldList;

		struct WrenchInfoCodeDesc {
			WrenchInfoCodeDesc(int c, char* d, USHORT t, double s = 1.) : code(c), devioType(t), description(d), scale(s) {}
			int code;
			USHORT devioType;
			std::string description;
			double scale;
		};
		typedef std::map<int, WrenchInfoCodeDesc> WrenchInfoCodeList;
		static const WrenchInfoCodeList wrenchInfoCodeList;

		ActionData(Equipment & equipment, unsigned int rc = opUnknown, Request re = None);


		const ValueMap& valueList() { return m_valueList; }
		Request request() { return m_request; }

		struct RequestDesc {
			RequestDesc(Request r, unsigned char c) : request(r), code(c) {}

			Request request;
			unsigned char code;
		};
		typedef std::map<int, RequestDesc> RequestList;
		static const RequestList requestList;

		struct FieldToBloc {
			FieldToBloc(const char *a, USHORT t = DEVIO_SERVER) : address(a), type(static_cast<e_DEVIO_Objects>(t)) {}
			std::string address;
			e_DEVIO_Objects type;
		};
		typedef std::map<FieldCode, FieldToBloc> FieldToBlocMap;
		typedef std::map<std::string, FieldToBlocMap> BlocToFieldsMap;
		static const BlocToFieldsMap blocToFields;

		template<class T>
		class Field {
		public:
			Field(T v) : code(opUnknown), value(v) {}
			Field(FieldCode c, T v) : code(c), value(v) {}

			FieldCode code;
			T value;
		};

		class RequestBuilder {
		public:
			RequestBuilder(Equipment& eq, Request r, const std::string& wid);

			template<class T>
			RequestBuilder& operator<<(Field<T>& fi)
			{
				std::ostringstream oss;
				std::string desc;
				if (fi.code != opUnknown)
				{
					oss << std::hex << std::setfill('0') << std::setw(2) << fi.code;
					ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(m_version);
					if (fli != ActionData::fieldList.end())
					{
						ActionData::FieldListVersion::const_iterator ii = fli->second.find(fi.code);
						if (ii != fli->second.end())
							desc = ii->second.description;
					}
				}
				if (sizeof(T) == 1)
				{
					oss << std::hex << std::setfill('0') << std::setw(sizeof(T) * 2) << (unsigned int)fi.value;
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> <%s.%s>(%X) : %s") % m_wrenchId % desc % fi.code % (unsigned int)fi.value;
				}
				else
				{
					oss << std::hex << std::setfill('0') << std::setw(sizeof(T) * 2) << fi.value;
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> <%s.%s>(%X) : %s") % m_wrenchId % desc % fi.code % fi.value;
				}
				m_buffer += oss.str();

				return *this;
			}

			template<>
			RequestBuilder& operator<<<const char*>(Field<const char*>& fi)
			{
				std::ostringstream oss;
				std::string desc;
				size_t l;
				if (fi.code != opUnknown)
				{
					oss << std::hex << std::setfill('0') << std::setw(2) << fi.code;
					ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(m_version);
					if (fli != ActionData::fieldList.end())
					{
						ActionData::FieldListVersion::const_iterator ii = fli->second.find(fi.code);
						if (ii != fli->second.end())
							desc = ii->second.description;
					}
				}
				oss << std::setfill('0') << std::setw(2) << (l = strlen(fi.value));
				for (size_t i = 0; i < l; ++i)
					oss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)fi.value[i];
				m_buffer += oss.str();
				DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> <%s.%s>(%X) : %s%s%s") % m_wrenchId % desc % fi.code % "\"" % fi.value % "\"";

				return *this;
			}

			RequestBuilder& operator<<(ValueMap& vl);

			std::string str();

		private:
			std::string m_buffer;
			std::string m_wrenchId;
			Equipment& m_equipment;
			int m_version;
		};

		USHORT failureReason() const { return m_failureReason; };
		static bool processBuffer(const Equipment& eq, const std::string& r, ValueMap& valueList, Request& req, size_t& len);
		static std::string cleanUp(const std::string& r, bool& ok, bool& error, size_t& rawlen);

		void markStart();
		DevIODuration getDuration();
		DevIODuration getDuration(const DevIOTime& e);
		DevIODuration addDuration(const DevIODuration& d);

	protected:
		virtual Result processEvent(const EventTimerEquipment & evt);
		static bool parseField(const Equipment& eq, const FieldDesc& f, const std::string& r, Value::Ptr& v, int& s);
		static bool parseField(const Equipment& eq, const FieldDesc& f, const std::string& r, Value::Ptr& v) { int s; return parseField(eq, f, r, v, s); }
		static bool parseField(const Equipment& eq, USHORT t, double sc, AdjustmentFunction af, int c, const std::string& d, const std::string& r, Value::Ptr& v, int l, int& s);
		static bool processGetCurrentValues(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len);
		static bool processGetWrenchInfo(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len);
		static bool processResponse(const Equipment& eq, const std::string& r, ValueMap& valueList, size_t& len);
		std::string formatRequest(Request r, ValueMap& vl);


		USHORT parseAddress(bool read, PUCHAR pucAddress, std::string & command, size_t& descNo, std::string& param) const;

		virtual Result startCommand(const std::string& cmd);
		virtual Result processEvent(const EventChannel & evt);

		USHORT m_failureReason;
		std::string m_response;
		unsigned int m_responseCode;
		ValueMap m_valueList;
		Request m_request;

		DevIOTime m_start;
		bool m_started;
		DevIODuration m_duration;
		size_t m_occurences;
	};

} }

#endif
