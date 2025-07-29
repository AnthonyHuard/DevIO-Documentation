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

#ifndef _dynasam_ActionData_h_
#define _dynasam_ActionData_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>
#include <DevIoKitTime.h>

#include <vector>
#include <list>
#include <set>

namespace DevIO { namespace DynaSAMIE
{
	inline DevIODuration operator/(const DevIODuration& d, ULONG n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}
	inline DevIODuration operator/(const DevIODuration& d, size_t n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}

	class ActionData : public Action
	{
	public:
		struct RecordFieldDesc {
			RecordFieldDesc() : index(-1), bit(-1), type(0) {}
			RecordFieldDesc(int a, USHORT t, const std::string& d) : index(a), bit(-1), type(t), desc(d) {}
			RecordFieldDesc(int a, int b, USHORT t, const std::string& d) : index(a), bit(b), type(t), desc(d) {}

			int index;
			int bit;
			USHORT type;
			std::string desc;
		};

		typedef std::list<std::string> TextValues;
		typedef std::vector<RecordFieldDesc> RecordDesc;
		typedef std::set<size_t> BitMaskCommandList;
		struct CommandDesc;
		typedef bool (Equipment::* EqtFunctionSend)(ActionData const* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& param, std::string& command, USHORT& e);
		typedef bool (Equipment::* EqtFunctionRecv)(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, TextValues const& textValues, USHORT& e);

		struct CommandDesc {
			CommandDesc() : address(0), hasParameter(false), needZero(false), noStreaming(false), devioType(0), fileRequest(false), fctSend(0), fctRecv(0) {}
			CommandDesc( int a, bool h, bool z, bool ns, USHORT t, const char *d, const char *rc, const char *rr, const char *fr = "" )
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), fileRequest(false), formatResponse(fr), fctSend(0), fctRecv(0) {}
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, bool, const char* arr)
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), altReadResponse(arr), fileRequest(false), fctSend(0), fctRecv(0) {}
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, bool fr)
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), fileRequest(fr), fctSend(0), fctRecv(0) {}
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, RecordDesc const& rd, EqtFunctionRecv fr = 0)
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), recordDesc(rd), fileRequest(false), fctSend(0), fctRecv(fr) { }
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, const char* wc, const char* wr, const char* fr = "", const char* pw = "", const char* fw = "")
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), writeCommand(wc), writeResponse(wr), fileRequest(false), formatResponse(fr), writePattern(pw), writeFormat(fw), fctSend(0), fctRecv(0) {}
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char *d, const char *rc, const char *rr, const char *wc, const char *wr, bool fr, const char *fwi, const char *ff )
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), writeCommand(wc), writeResponse(wr), fileRequest(fr), fileWaitIndex(fwi), fileFormat(ff), fctSend(0), fctRecv(0) {}

			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, const char* wc, const char* wr, EqtFunctionSend fs, EqtFunctionRecv fr)
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), writeCommand(wc), writeResponse(wr), fileRequest(false), fctSend(fs), fctRecv(fr) {}
			CommandDesc(int a, bool h, bool z, bool ns, USHORT t, const char* d, const char* rc, const char* rr, const char* wc, const char* wr, bool, const char* arr, EqtFunctionSend fs, EqtFunctionRecv fr)
				: address(a), hasParameter(h), needZero(z), noStreaming(ns), devioType(t), description(d), readCommand(rc), readResponse(rr), altReadResponse(arr), writeCommand(wc), writeResponse(wr), fileRequest(false), fctSend(fs), fctRecv(fr) {}
			int address;
			bool hasParameter;
			bool needZero;
			bool noStreaming;
			USHORT devioType;
			std::string description;
			std::string readCommand;
			std::string readResponse;
			std::string altReadResponse;
			std::string formatResponse;
			std::string writeCommand;
			std::string writeResponse;
			std::string writePattern;
			std::string writeFormat;
			bool fileRequest;
			std::string fileWaitIndex;
			std::string fileFormat;
			RecordDesc recordDesc;
			EqtFunctionSend fctSend;
			EqtFunctionRecv fctRecv;
		};
		typedef std::vector<CommandDesc> CommandList;
		static const CommandList commandList;

		static const RecordDesc torquingRecordDesc;
		static const RecordDesc checkUpRecordDesc;
		static const RecordDesc minMaxRecordDesc;
		static const RecordDesc sensorStaticValueRecordDesc;
		static const RecordDesc streamingRecordDesc;

		static const BitMaskCommandList bitMaskCommandList;

		ActionData(Equipment & equipment);

		USHORT parseAddress(bool read, DEVIO_SRV_OBJECT & object, std::string & command, size_t& descNo) const;
		USHORT parseAddress(bool read, DEVIO_SRV_OBJECT & object, std::string & command, std::string const& writePattern, std::string const& writeFormat, std::string const& param) const;
		USHORT parseAddress(bool read, const std::string & address, std::string & command, size_t& descNo) const;
		static USHORT parseResponse(const std::string& respTemplate, const std::string& response, std::string& parameter, TextValues& textValues);
		static USHORT parseResponse(const std::string& respTemplate, const std::string& altRespTemplate, const std::string& response, std::string& parameter, TextValues& textValues);
		static USHORT parseResponse(bool read, size_t descNo, const std::string & response, std::string& parameter, TextValues& textValues);
		static USHORT parseResponse(bool read, size_t descNo, const std::string & response, std::string& parameter, std::string& formattedString, TextValues& textValues);
		USHORT parseResponse(bool read, DEVIO_SRV_OBJECT & object, const std::string & response);
		USHORT parseResponse(bool read, DEVIO_SRV_OBJECT & object, const std::string & response, size_t descNo, std::string const& param);
		static USHORT searchResponse(Equipment& equipment, const std::string & response, size_t& descNo, std::string& parameter, std::string& formattedString, TextValues& textValues);

		void markStart() { m_start = DevIOTime::now(); m_started = true; }
		DevIODuration getDuration() { if (m_started) return m_started = false, DevIOTime::now() - m_start; else return 0; }
		DevIODuration getDuration(const DevIOTime& e) { if (m_started) return m_started = false, (m_duration = (e - m_start)); else return 0; }
		DevIODuration addDuration(const DevIODuration& d) { m_duration = m_duration + d; if (d.lTimeT != 0 || d.sMs != 0) m_occurences += 1; return m_occurences > 0 ? m_duration / m_occurences : 0; }

	protected:
		TextValues m_textValues;
		virtual Result processEvent(const EventTimerEquipment & evt);
		USHORT m_failureReason;
		DevIOTime m_start;
		bool m_started;
		DevIODuration m_duration;
		size_t m_occurences;
	};

} }

#endif
