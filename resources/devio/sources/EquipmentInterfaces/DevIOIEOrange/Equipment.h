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

#ifndef _orangeie_equipment_h_
#define _orangeie_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace OrangeIE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	struct DEVICE_INFO
	{
		std::string devEUI;
		std::string gatewayOrDevEUI;
		std::string fullAddress;
		std::string name;
		std::string model;
		std::list<std::string> tags;
		std::string tagsStr;
		std::string deviceStatus;
		std::string activationType;
		std::string appEUI;
		std::string appKey;
		std::string profile;
		std::string coeffA;
		std::string coeffB;
		std::string group;
		std::string cnxOptions;
		std::string properties;
		std::string connector;
		std::string ns;
		std::string s_downLink;
		std::string parameters;
		std::set<byte> Slaves;
		DevIO::kit::DiscoveredBloc bloc;
		DevIO::kit::DiscoveredBloc downLink;
		DevIO::kit::DiscoveredHistorical histo;
	};

	class Equipment
	{
		public:
			struct s_msgInfo
			{
				std::string qos;
				std::string topicName;
				std::string msgid;
				std::string frame;
				std::string devEUI;
				json_spirit::mObject obj;
			};

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			bool unsollicitedCnx() const;
			bool isUnneeded() const;
			bool data();
			void setConnected(bool connected);
			void setUnsollicitedCnx(bool unsollicitedCnx);
			void setKnownByDevio(bool knownByDevio){m_knownByDevio = knownByDevio;}
			bool getKnownByDevio(){return m_knownByDevio;}
			void restartInactivityTimer();

			USHORT getPort() const {  return m_port; }

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void startTimer(unsigned long delay);
			void stopTimer();
			void startInactivityTimer();

			void setOneDevice(bool aOneDevice) { m_oneDevice = aOneDevice;}
			bool oneDevice() const;
			void setForceOneDevice(bool aForceOneDevice) { m_forceOneDevice = aForceOneDevice; }
			bool forceOneDevice() const;

			void setdevEui(const std::string& deveui);
			void mqttAck(const std::string& msgAck);
			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
				{	m_retryMax = retry; m_timeOut = timeout;}

			void pushBackMsgInfo(s_msgInfo& msgInfo);
			void eraseMsgInfo(json_spirit::mObject& obj);
			void getMsgInfo(const std::string &deveui,std::vector<s_msgInfo> &msgInfo);

			void startAction(Action * pAction);
			void unsollicitedDisconnect();
			void setInactivityTimeout(unsigned long timeout);
			
			void processEvent(const EventTimerEquipmentInactivity & evnt);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventHttpResponse & evnt);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			std::string equipmentType() const { return m_sEquipmentType; }
			std::string equipmentParameters() const { return m_parameters; }

			const EquipmentId id;

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void inactivityTimerTimeout(const DevIOTimerEvent & evnt);
			void stopInactivityTimer();

			ActionQueue m_actions;

			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			DevIOTimer * m_timer;
			bool m_connected;
			bool m_renamed;
			bool m_oneDevice;
			bool m_forceOneDevice;
			bool m_unsollicitedCnx;
			bool m_knownByDevio;
			USHORT m_port;
			INT m_timeOut;
			INT m_retryMax;
			std::vector<s_msgInfo> m_mesg;
			std::string m_sEquipmentType;
			std::string m_parameters;
			std::list<std::string> m_deveui;
	};
}}
#endif
