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

#ifndef _LoRaWANIE_equipment_h_
#define _LoRaWANIE_equipment_h_

#include "EquipmentId.h"
#include "Action.h"

namespace DevIO { namespace LoRaWANIE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventHttpResponse;

	struct s_DEVICE_INFO
	{
		s_DEVICE_INFO() : clusterId(0) {}

		std::string devEUI;
		std::string GatewayOrDevEUI;
		std::string FullAddress;
		std::string name;
		std::string model;
		std::list<std::string> tags;
		std::string deviceStatus;
		std::string activationType;
		std::string appEUI;
		std::string appKey;
		std::string profile;
		std::string deviceClass;
		std::string cluster;
		std::string coeffA;
		std::string coeffB;
		std::string group;
		std::string cnxOptions;
		std::string properties;
		std::string s_downLink;
		std::string parameters;
		std::set<byte> Slaves;
		int clusterId;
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
			bool isUnneeded() const;
			bool data() const;
			void setConnected(bool connected);
			void setKnownByDevio(bool KnownByDevio){m_KnownByDevio=KnownByDevio;}
			bool getKnownByDevio(){return m_KnownByDevio;}

			USHORT getPort() const { return m_port; }
			USHORT getRwWindows() const { return m_rxWnd; }
			USHORT getAckRetries() const { return m_ackRetries; }
			bool getAck() const { return m_ack; }

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void startTimer(unsigned long delay);
			void stopTimer();
			void startInactivityTimer();

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
				{	m_retryMax = retry; m_timeOut = timeout;}

			void pushBackMsgInfo(s_msgInfo& msgInfo);
			void eraseMsgInfo(json_spirit::mObject& obj);
			std::vector<s_msgInfo>* getMsgInfo(){return &m_mesg;}
			void getMsgInfo(const std::string &deveui, std::vector<s_msgInfo> &msgInfo);

			void startAction(Action * pAction);
			void unsollicitedDisconnect();
			void setInactivityTimeout(unsigned long timeout);
			
			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventHttpResponse & event);
			std::string getEquipmentType() const { return m_sEquipmentType; }
			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			EquipmentId id;
			void setEquipmentHandle(_DEVIO_OBJECT_HANDLE aEquipmentHandle){m_EquipmentHandle=aEquipmentHandle;}
			_DEVIO_OBJECT_HANDLE getEquipmentHandle(){return m_EquipmentHandle;}
			std::string getParameters() const { return m_parameters; }

			bool oneDevice() const;
			bool forceOneDevice() const;

			USHORT writeQos() const { return m_writeQos; }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void inactivityTimerTimeout(const DevIOTimerEvent & event);
			void stopInactivityTimer();
			_DEVIO_OBJECT_HANDLE m_EquipmentHandle;
			
			ActionQueue m_actions;	
			std::string m_sEquipmentType;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			DevIOTimer * m_timer;
			bool m_connected;
			bool m_KnownByDevio;
			USHORT m_port;
			USHORT m_rxWnd;
			USHORT m_ackRetries;
			bool m_ack;
			bool m_renamed;
			INT m_timeOut;
			INT m_retryMax;
			std::vector<s_msgInfo> m_mesg;
			USHORT m_writeQos;
			std::string m_parameters;
			
			bool m_oneDevice;
			bool m_forceOneDevice;
	};

} }
#endif 
