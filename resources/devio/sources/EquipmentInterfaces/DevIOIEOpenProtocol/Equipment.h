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

#ifndef _IEOpPr_equipment_h_
#define _IEOpPr_equipment_h_

#include "EquipmentId.h"
#include "ActionData.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>
#include "MIDdata.h"
#include <string>
#include <map>
#include <queue>

namespace DevIO { namespace IEOpenProtocol
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventChannel;
	class EventBLM;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);
			void setEquipmentRetryMaxAndTimeout(PDEVIO_SRV_IOCTRL_EQUIPMENT req);

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay = 0);
			void stopTimer();

			void startAction(Action * pAction);
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity & evnt);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventChannel & evnt);
			void processEvent(const EventBLM & evnt, bool recurs);
			void appendResponseData(const std::string &response) { m_response += response; }
			void processResponse() { std::string midCode; processResponse(std::string(), midCode); }
			void processResponse(const std::string &response) { std::string midCode; processResponse(response, midCode); }
			void processResponse(const std::string &response, std::string& midCode);
			void processResponse(std::string midCode, const std::string& parameter, const std::string&response);
			void processResponse(std::string midCode, DEVIO_SRV_READ& request, std::string const& parameters, std::string const& dataString);
/*			
			struct MidValues {	
				std::vector<std::string> strData;
				std::vector<USHORT> dataType;
				std::vector<std::string> strDesc;
			};
*/
			struct MidValue {
				std::string data;
				USHORT type;
				std::string description;
				std::string address;
			};
			typedef std::map<int, MidValue> MidValues;

			struct TighteningParameters  {
				int id;
				std::string timestamp;
				std::string toolSN;
				std::string midCode;
				std::string curveData;
				int curveType;
			};
			TighteningParameters m_tighteningParameters;

			struct EquDataParams {
				std::string RevCNX;
				std::string DefResult;
				std::vector<USHORT>Subscriptions;
			};

			EquDataParams m_EquDataParams;

			void clearTighteningParameters() { m_tighteningParameters.id = 0; m_tighteningParameters.toolSN = ""; m_tighteningParameters.timestamp = ""; m_tighteningParameters.curveData = ""; m_tighteningParameters.midCode = ""; }
			static void fcBrnData(std::string const& midCode, MidDataDescriptionList &miDdataValuesList)
				{ USHORT nb; fcBrnData(midCode, nb, 1, miDdataValuesList); }
			static void fcBrnData(std::string const& midCode, USHORT &nombre, USHORT RevNum, MidDataDescriptionList &miDdataValuesList);
			void fcReadMID(std::string midCode, const std::string &formattedString);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			std::string getMidNumber(const std::string& respString) { return "MID" + respString.substr(4, 4); }
			int getMidLength(const std::string& respString) { return atoi(respString.substr(0, 4).c_str()); }
			USHORT getPartNumber(const std::string& respString) { return atoi(respString.substr(85, 2).c_str()); }

			USHORT getRevNumParam() const { return m_RevNumParam; }
			USHORT getNumRevRES() const { return m_RevResValue; }
			bool getSafeMode() const { return m_ModeSafe; }
			
			void setSerialNumber(std::string &SerialNumber) { m_serialNumber = SerialNumber; }
			std::string getSerialNumber() const { return m_serialNumber; }

			bool useBlmStreaming() const { return m_useBlmStreaming; }
			int blmDeviceId() const { return m_blmDeviceId; }
			void blmDeviceId(int id) { m_blmDeviceId = id; }

			bool isSubscribed(std::string const& m) const { return m_subscribed.find(m) != m_subscribed.end(); }
			bool setSubscribed(std::string const& m) { return m_subscribed.insert(m).second; }
			void clearSubscribed() { m_subscribed.clear(); }

			_DEVIO_OBJECT_HANDLE handle() const { return m_handle; }
			void handle(_DEVIO_OBJECT_HANDLE h) { m_handle = h; }

			bool messageAck() const { return m_messageAck; }

			_DEVIO_OBJECT_HANDLE currentValuesHandle(int i) const { auto ii = m_currentValuesHandle.find(i); return ii == m_currentValuesHandle.end() ? DEVIO_NO_HANDLE : ii->second; }
			void currentValuesHandle(int i, _DEVIO_OBJECT_HANDLE h) { m_currentValuesHandle[i] = h; }

			void resetTighteningIds() { m_lastLastTighteningId = -1; m_lastOldTighteningId = -1; }
			int lastLastTighteningId() const { return m_lastLastTighteningId; }
			void lastLastTighteningId(int id) { m_lastLastTighteningId = id; }
			int lastOldTighteningId() const { return m_lastOldTighteningId; }
			void lastOldTighteningId(int id) { m_lastOldTighteningId = id; }
			
			const EquipmentId id;
			EquipmentId newId;

		protected:
			void processDataDessouter();
			USHORT convertdataDesoutter(float& timeValCoef, std::vector<float>& dataPoints);
			USHORT sendDataCurveDesoutter(float timeValCoef, const std::vector<float>& dataPoints);
			USHORT sendDataHistoDesoutter(float timeValCoef, const std::vector<float>& dataPoints);
			ULONG convertTsDesoutter(const std::string &ts);
			void processResponseMID0900(const std::string& parameter, const std::string& dataString);
			void processResponseMID0901(const std::string& parameter, const std::string& dataString);
			void processReponseOPv20(const std::string& parameter, const std::string& dataString);

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void inactivityTimerTimeout(const DevIOTimerEvent & evnt);
			void startInactivityTimer(int src);
			void stopInactivityTimer(int src);

			_DEVIO_OBJECT_HANDLE m_handle;
			Equipment::MidValues m_MidValues;
			USHORT m_nDataLength;
			bool m_connected;
			bool m_renamed;
			bool m_messageAck;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;
			std::string m_response;
			USHORT m_msgPart;
			USHORT m_partNumber;
			int m_desoutterTiD;
			std::string m_serialNumber;
			USHORT m_RevNumParam;
			USHORT m_RevResValue;
			bool m_ModeSafe;
			bool m_useBlmStreaming;
			int m_blmDeviceId;
			std::map<int, _DEVIO_OBJECT_HANDLE> m_currentValuesHandle;
			std::set<std::string> m_subscribed;
			int m_lastLastTighteningId;
			int m_lastOldTighteningId;
			
			DEVIO_SRV_OBJECT m_taskFlagsObject;
	};

} }
#endif 
