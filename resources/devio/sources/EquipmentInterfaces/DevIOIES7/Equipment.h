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

#ifndef _S7_equipment_h_
#define _S7_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "S7Client.h"

namespace DevIO { namespace S7IE {

	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventCompletion;
	class EventReadWriteData;

	class Equipment: public S7Client
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef std::map<S7Object, Action::Ptr> ActionMap;


			Equipment(const EquipmentId & aId);
			~Equipment();
			

			const std::string & equipmentCallAddress() const;
			bool setEquipmentCallAddress(PUCHAR pszCallAddress);
			bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			unsigned long timeout() const { return m_timeout; }
			const std::string& hostAddress() const { return m_address; }

			bool connected() const;
			bool disconnectionWaiting() const;
			void wantToStop();
			void startTimer(unsigned long delay);
			void stopTimer();
			void startAction(Action * pAction);
			bool isUnneeded() const;
			bool isRunning();
			const EquipmentId id;
			S7Object getNewS7Client();
			void jettisonClient(S7Object& client);
			void startUsingS7Client(S7Object client);
			void stopUsingS7Client(S7Object client, bool error = false);
			void disconnect();
			S7Object connect();
			Action::Result connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventCompletion & event);
			void processEvent(const EventReadWriteData & event);

			void incrementPendingEvents() { ++m_pendingEvents; }
			void decrementPendingEvents() { --m_pendingEvents; }

			void addPendingBloc(const std::string& b) { m_pendingBlocs.insert(b); }
			void removePendingBloc(const std::string& b) { m_pendingBlocs.erase(b); }
			bool blocIsPending(const std::string& b) const { return m_pendingBlocs.find(b) != m_pendingBlocs.end(); }

		private:
			typedef ActionMap::iterator ActionIterator;
			typedef std::pair<ActionIterator, bool> ActionInsertResult;
			struct CliCompletionCookie {
				typedef boost::shared_ptr<CliCompletionCookie> Ptr;
				CliCompletionCookie() : used(false), error(false), equipment(0) {}
				Equipment* equipment;
				S7Object client;
				bool used;
				bool error;
			};
			typedef std::map<S7Object, CliCompletionCookie::Ptr> S7ObjectMap;
			typedef std::set<std::string> BlocMap;

			void CliCompletionS7(int opCode, int opResult, S7Object client);
			static void S7API CliCompletion(void *usrPtr, int opCode, int opResult);

			void timerTimeout(const DevIOTimerEvent & event);
			void timerConnect(const DevIOTimerEvent & event);
			
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			int m_CompResult;
			S7ObjectMap m_clients;	//Clients S7
			DevIOTimer m_timerConnect;
			ActionMap m_actions;
			long m_uploadSize;
			long m_downloadSize;
			unsigned long m_timeout;
			long m_pendingEvents;
			bool m_wantToStop;
			BlocMap m_pendingBlocs;

			WORD SetWordConnType(std::string contype);
			uint16_t getTSAPValue(const std::string & TSAPString);
			bool in_vect(std::string value, std::vector<std::string> vectOfvalue);
			
			//Données de connexion
			std::string m_typecnn;
			std::string m_rack;
			std::string m_slot;
			std::string m_loctsap;
			std::string m_remtsap;
			std::string m_address;
			unsigned short m_port;
			std::string m_modecnx;

	};
} }
#endif 