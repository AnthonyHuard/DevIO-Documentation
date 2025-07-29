//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _Equipment_h_
#define _Equipment_h_

#include "Action.h"
//#include "Version.h"
#include "DevIoKitTime.h"
#include "DevioIEDLLUtw.h"

#include <queue>
#include <map>


struct Message {
	Message() : retry(0), request( 0 ), alreadyReceived( 0 ), timerOk( false ), timerId( 0 ), protocol(-1) {}
	~Message();
	PDEVIOIEDLLSENDRECEIVE request;
	std::vector<UCHAR> data;
	int retry;
	ULONG alreadyReceived;
	USHORT timerId;
	USHORT protocol;
	bool timerOk;
};
typedef std::map<UCHAR,Message> MessageMap;

class EquipmentId {
public:
	EquipmentId( const std::string &a, const std::string &ca, ULONG s ) : channelAddress( a ), callAddress( ca ), socket( s ) {}
	bool operator<( const EquipmentId &r ) const {
		if (socket != r.socket)
			return socket < r.socket;
		std::string a1 = callAddress;
		if (a1.empty()) a1 = channelAddress;
		std::string a2 = r.callAddress;
		if (a2.empty()) a2 = r.channelAddress;
		return a1 < a2;
	}
	std::string channelAddress;
	std::string callAddress;
	ULONG socket;

	friend std::ostream & operator<<(std::ostream & os, const EquipmentId & rhs);
};

class Equipment {
	public:
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef std::queue<Action::Ptr> ActionQueue;

//		Equipment() : lastMessageId( 0 ), timeout( 0 ), m_connected(false) { clearCurrentMessage(); }
		Equipment( const EquipmentId &i );
		Equipment( const Equipment &r );
		~Equipment();
		MessageMap messages;
		UCHAR lastMessageId;
		ULONG timeout;
		USHORT maxRetry;
		std::string address;
		std::string parameters;
		EquipmentId id;
		MessageMap::iterator currentMessage() const { return m_currentMessage; }
		void currentMessage( const MessageMap::iterator &ii );
		void clearCurrentMessage();

		void startAction(Action * pAction);
		bool isUnneeded() const { return !m_connected && m_actions.empty(); }
		bool connected() const;
		void setConnected(bool connected);
		void processEvent(const EventChannel & event);
		void processEvent(const EventTimer & event);

	private:
		void startNextAction();
		MessageMap::iterator m_currentMessage;
		ActionQueue m_actions;
		bool m_connected;
};


#if 0
class EventTimerEquipment;

class Equipment
{
	public:
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef std::queue<Action::Ptr> ActionQueue;

		Equipment(const EquipmentId & aId);
		~Equipment();

		bool connected() const;
		void setConnected(bool connected, bool stop = true);

		bool disconnectionWaiting() const;
		void wantToStop();

		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

		const std::string & equipmentCallAddress() const;
		bool setEquipmentCallAddress(PUCHAR pszCallAddress);

		void updateEquipmentAddress( const std::string &address );

		void setStatus( USHORT s );

		void startTimer(unsigned long delay);
		void stopTimer();

		void startAction(Action * pAction);
		bool isUnneeded() const;

		void processEvent(const EventTimerEquipment & event);
		void processEvent(const EventModbus & event);

		bool incomingConnection() const { return m_incomingConnection; }
		void incomingConnection( bool );

		void setGenericFlag( const std::string &n, bool f = true );
		bool getGenericFlag( const std::string &n );

	private:
		void startNextAction();
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);

		bool m_connected;
		bool m_incomingConnection;
		bool m_wantToStop;
		std::string m_equipmentParameters;
		std::string m_equipmentCallAddress;
		DevIOTimer m_timer;
		DevIOTimer m_timerConnect;

		USHORT m_status;

		ActionQueue m_actions;
};
#endif
#endif // _Equipment_h_
