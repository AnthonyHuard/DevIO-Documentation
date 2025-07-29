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

#ifndef _amdp_equipment_h_
#define _amdp_equipment_h_

#include "EquipmentId.h"
#include "ActionData.h"

namespace DevIO { namespace AMDPIE
{
	enum ERROR_STATUS
	{
		BATTERY = 1,
		INVALID_HALL_STATE,
		I2T,
		MOTOR_STALL,
		OVER_CURRENT,
		OVER_TEMPERATURE,
		CURRENT_OFFSET,
		SHUNT_CALIBRATION,
		TORQUE_OFFSET,
		TRANSDUCER,
		STEP_TIMEOUT,
		CONFIG_TIMEOUT,
		OVER_TORQUE,
		OVER_ANGLE,
		UNDER_TORQUE,
		UNDER_ANGLE,
		EARLY_TRIGGER_RELEASE,
		WATCH_DOG,
		STEPS_INCOMPLETE
	};

	enum STEP_TYPE
	{
		TORQUE = 1, 
		ANGLE
	};

	enum TORQUE_UNIT
	{
		NM = 1,
		DNM,
		IN_LBS,
		FT_LBS
	};

	enum JOIN_TYPE
	{
		HARD = 1,
		SOFT,
	};

	enum DIRECTION
	{
		CW = 1,
		CCW,
	};

	enum CONFIG_MODE
	{
		INTERNAL = 1,
		EXTERNAL,
		ANY
	};

	enum LED_COLOR
	{
		RED = 1,
		GREEN,
		BLUE,
		ORANGE
	};

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventChannel;

	class Equipment
	{
		public:

			template<typename V>
			std::string findByValue(std::map<std::string, V> mapOfElemen, byte& by)
			{
				std::string result = "";
				auto it = mapOfElemen.begin();
				while(it != mapOfElemen.end())
				{
					if(it->second == by)
					{
						result = it->first;
						return result;
					}

					it++;
				}

				return result;
			}

			template<typename V>
			byte findByKey(std::map<std::string, V> mapOfElemen, const std::string& key)
			{
				return (mapOfElemen.find(key)!= mapOfElemen.end())? mapOfElemen.find(key)->second:0;
			}


			typedef std::map<std::string, ERROR_STATUS> errStatus;
			typedef std::map<std::string, STEP_TYPE> stepType;
			typedef std::map<std::string, TORQUE_UNIT> torqueUnit;
			typedef std::map<std::string, JOIN_TYPE> joinType;
			typedef std::map<std::string, DIRECTION> direction;
			typedef std::map<std::string, CONFIG_MODE> configMode;
			struct s_msgInfo
			{
				std::string qos;
				std::string topicName;
				std::string msgid;
				std::string frame;
				std::string blocAddress;
				std::string reqid;
			};

			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef std::map<size_t,json_spirit::mObject> rpcJsonMap;
			
			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);
			void setUnsollicitedCnx(bool unsollicitedCnx);
			bool unsollicitedCnx() const;
			void setKnownByDevio(bool KnownByDevio){m_KnownByDevio = KnownByDevio;}
			bool getKnownByDevio(){return m_KnownByDevio;}
			bool data();

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			void setQos(unsigned short qos)
			{
				switch (qos)
				{
					case 0:	m_qos = "Qos0"; break;
					case 1:	m_qos = "Qos1"; break;
					case 2:	m_qos = "Qos2"; break;
					default: break;
				}
			}

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }
			std::string getQos() const {return m_qos;}

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay = 0);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			bool renamed() const { return m_renamed; }
			void renameTo( const EquipmentId& id );
			void renameOk();
			void unsollicitedDisconnect();
			void mqttAck(const std::string& msgAck);

			void pushBackMsgInfo(s_msgInfo& msgInfo);
			void getMsgInfo(std::vector<s_msgInfo> &msgInfo);
			void eraseMsgInfo(const std::string& frame);

			void setRpcJsonMap(rpcJsonMap& rpcJson) {m_rpcJsonMap = rpcJson;}
			void getRpcJsonMap(rpcJsonMap& rpcJson);

			void processEvent(const EventTimerEquipmentInactivity & event);
			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventChannel & evnt);
			void processUnsollicitedEvent(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string &response);
			void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string& msg = "");
			void Equipment::decodeAMDPArray(json_spirit::mArray& js_array, DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address);
			void Equipment::decodeAMDPObj(json_spirit::mObject& js_obj, DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address);
			void amdpStringtoByte(DEVIO_SRV_OBJECT& object, DevIO::kit::RefValue& devioValue, const std::string& address, const std::string& str);
			void amdpBytetoString(json_spirit::mObject& jsonParamName, const std::string& address, byte& by);

			byte getErrStatus(const std::string& s_errStatus){ 
				return findByKey(m_errorStatus, s_errStatus);
			}

			void addRequestID(const std::string& id) { m_requestsId.insert(id); }
			bool isIDUsed(const std::string id) { return m_requestsId.find(id) != m_requestsId.end(); }
			// Remove a given ID from the set of used ID 
			void removeRequestID(const std::string& id)  { m_requestsId.erase(id);}
			
			const EquipmentId id;
			EquipmentId newId;
			
		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & evnt);
			void inactivityTimerTimeout(const DevIOTimerEvent & evnt);
			void startInactivityTimer();
			void stopInactivityTimer();

			void getjsonParamName(DEVIO_SRV_OBJECT & object, json_spirit::mObject& jsonParamName,const std::string& jsonParam);
			void sendUnsollicitedData(json_spirit::mObject& result,const std::string& reqid);
			
			bool m_connected;
			bool m_renamed;
			bool m_KnownByDevio;
			bool m_unsollicitedCnx;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;	
			std::vector<s_msgInfo> m_mesg;
			rpcJsonMap m_rpcJsonMap;

			std::set<std::string> m_requestsId;
			std::string m_qos;

			static const errStatus m_errorStatus;
			static const stepType m_stepType;
			static const torqueUnit m_torqueUnit;
			static const joinType m_joinType;
			static const direction m_direction;
			static const configMode m_configMode;
	};

} }
#endif 
