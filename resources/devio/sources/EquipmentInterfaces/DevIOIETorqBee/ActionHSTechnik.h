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

#ifndef _hs_technik_ActionHSTechnik_h_
#define _hs_technik_ActionHSTechnik_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>
#include <DevIoKitTime.h>

#include <vector>
#include <list>
#include <set>
#include <map>

namespace DevIO { namespace HSTechnikIE
{
	inline DevIODuration operator/(const DevIODuration& d, ULONG n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}
	inline DevIODuration operator/(const DevIODuration& d, size_t n) {
		return DevIODuration(d.lTimeT / n, (SHORT)(((d.lTimeT % n) * 1000 + d.sMs) / n));
	}

	class ActionHSTechnik : public Action
	{
		public:
			struct ErrorFieldDesc {
				ErrorFieldDesc() : number(0) {}
				ErrorFieldDesc(int n, const std::string& d) : number(n), desc(d) {}

				int number;
				std::string desc;
			};
			typedef std::map<unsigned int, ErrorFieldDesc> ErrorDescMap;
			typedef std::map<unsigned long long, ErrorFieldDesc> NotificationsDescMap;
			static const ErrorDescMap shutOffDesc;
			static const ErrorDescMap stepErrorDesc;
			static const ErrorDescMap CurveErrorDesc;
			static const ErrorDescMap CurveTG2;
			static const NotificationsDescMap ErrorNotification;
			static const NotificationsDescMap MessageNotifications;
			static const NotificationsDescMap CommandNotifications;
			static const NotificationsDescMap StatusNotifications;

			struct RecordFieldDesc {
				RecordFieldDesc() : index(-1), bit(-1), type(0), coef(0), bHex(false), bConversionFactor(false){}
				RecordFieldDesc(int a, USHORT t, const std::string& d) : index(a), bit(-1), type(t), desc(d), coef(0), bConversionFactor(false), bHex(false) {}
				RecordFieldDesc(int a, USHORT t, const std::string& d, USHORT c) : index(a), bit(-1), type(t), desc(d), coef(c), bConversionFactor(false), bHex(false) {}
				RecordFieldDesc(int a, USHORT t, const std::string& d, USHORT c, bool f) : index(a), bit(-1), type(t), desc(d), coef(c), bConversionFactor(f), bHex(false) {}
				RecordFieldDesc(int a, bool b, USHORT t, const std::string& d) : index(a), bHex(b), bit(-1), type(t), desc(d), coef(0), bConversionFactor(false) {}
				RecordFieldDesc(int a, int b, USHORT t, const std::string& d) : index(a), bit(b), type(t), desc(d), coef(0), bConversionFactor(false), bHex(false) {}

				int index;
				int bit;
				USHORT type;
				USHORT coef;
				std::string desc;
				bool bHex;
				bool bConversionFactor;
			};
			typedef std::vector<RecordFieldDesc> RecordDesc;
			static const RecordDesc scanCodeDesc;
			static const RecordDesc lastTighteningDescTG1;
			static const RecordDesc lastTighteningDescTG2;
			static const RecordDesc lastTighteningDescRJIOTG2;
			static const RecordDesc shortResultDesc;
			static const RecordDesc graphCurveDesc;
			static const RecordDesc graphCurveFileDesc;
			static const RecordDesc errorDesc;
			static const RecordDesc acknowledgeDesc;
			static const RecordDesc normalDiagnosisDesc;
			static const RecordDesc timeDiagnosisDesc;
			static const RecordDesc toolVersionDesc;
			static const RecordDesc scanCodeDisplayDesc;
			static const RecordDesc lifeDesc;
			static const RecordDesc seerResponse;

			struct CommandDesc;
			typedef bool (Equipment::* EqtFunctionSend)(ActionHSTechnik const* action, bool read, ActionHSTechnik::CommandDesc const& cd, std::string const& param, std::string& command, USHORT& e);
			typedef bool (Equipment::* EqtFunctionRecv)(ActionHSTechnik* action, ActionHSTechnik::CommandDesc const& cd, std::string const& parameter, const std::string& response, USHORT& e);

			struct CommandDesc {
				CommandDesc() : hasParameter(false), devioType(0), fctSend(0), fctRecv(0) {}
				CommandDesc(bool h, USHORT t, const char* ri, const char* d, RecordDesc const& rd)
					: hasParameter(h), devioType(t), responseId(ri), description(d), recordDescription(rd) {}
				CommandDesc(bool h, USHORT t, const char* ri, const char* d, RecordDesc const& rd, const char* b)
					: hasParameter(h), devioType(t), responseId(ri), description(d), recordDescription(rd), blocAddress(b) {}
				CommandDesc(bool h, USHORT t, const char* ri, const char* d, RecordDesc const& rd, EqtFunctionSend fs, EqtFunctionRecv fr)
					: hasParameter(h), devioType(t), responseId(ri), description(d), recordDescription(rd), fctSend(fs), fctRecv(fr) {}
				bool hasParameter;
				USHORT devioType;
				std::string responseId;
				std::string description;
				std::string blocAddress;
				RecordDesc recordDescription;
				EqtFunctionSend fctSend;
				EqtFunctionRecv fctRecv;
			};
			typedef std::map<std::string, CommandDesc> CommandList;
			static const CommandList commandList;


			ActionHSTechnik(Equipment & equipment);

			USHORT parseAddress(bool read, DEVIO_SRV_OBJECT& object, std::string& command, std::string& telegramId, USHORT& telegramNumber, std::string& description) const;
			USHORT parseAddress(bool read, const std::string& address, std::string& command, std::string& telegramId, USHORT& telegramNumber, std::string& description) const;
			USHORT parseResponse(bool read, DEVIO_SRV_OBJECT& object, const std::string& response, USHORT telegramNumber);
			USHORT parseResponse(bool read, const std::string& address, const std::string& response, USHORT telegramNumber);

			bool readTelegram(ActionHSTechnik* action, ActionHSTechnik::CommandDesc const& cd, std::string const& parameter, const std::string& response, USHORT telegramNumber);

		protected:
			virtual Result processEvent(const EventTimerEquipment & evt);
			USHORT m_failureReason;

			std::string m_programNumber;
			std::string m_tablePosition;
			std::string m_numberScrews;
			std::string m_vin;
			std::string m_errorsScrew;
			std::string m_reverseMode;
			std::string m_totalTime;
			std::string m_sendGraphCurve;
			std::string m_sendIndividualSteps;
	};
} }

#endif
