
#ifndef _modbustcpip_hpp_
#define _modbustcpip_hpp_

#include "windows.h"		// include standard WINDOWS

#include <stdio.h>
#include <iostream>

extern "C" {
#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEModbusAddress.h"	// include propre aux interfaces DLL Modbus

#include "DevioIEDLLModbus.h"		// include propre au protocole MODBUS toute liaison confondue
#include "DevioIEDLLModbusInternal.h"		// include propre au protocole MODBUS toute liaison confondue
};

#include <string>
#include <map>
#include <vector>
#include <boost/shared_ptr.hpp>

class ModbusTCPIP {
	public:
		class ScopedLock;
		class Mutex {
			public:
				Mutex() { InitializeCriticalSection( &section ); }
				~Mutex() { DeleteCriticalSection( &section ); }
			private:
				void acquire() { EnterCriticalSection( &section ); }
				void release() { LeaveCriticalSection( &section ); }
				CRITICAL_SECTION section;
			friend class ScopedLock;
		};
		class ScopedLock {
			public:
				ScopedLock( Mutex &m ) : mutex( m ) { mutex.acquire(); }
				~ScopedLock() { mutex.release(); }
			private:
				Mutex &mutex;
		};


		ModbusTCPIP();
		~ModbusTCPIP();

		USHORT initialize( PDEVIOIEDLLINIT request );
		USHORT connect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket );
		USHORT disconnect( DEVIO_SRV_EQUIPMENT &equip, ULONG ulSocket );
		USHORT send( PDEVIOIEDLLSENDRECEIVE request );
		USHORT updateEquipmentAddress(PSZ szChannelInterface,
									  PSZ szChannelAddress,
									  PSZ szEquipmentCallAddress,
									  PSZ szCurrentEquipmentAddress,
									  PSZ szNewEquipmentAddress);
		void receive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest);

		void receiveThread( void );
		

		void timerHandler( USHORT tid );

	private:
		class EndianHelper {
			public:
				static EndianHelper fromLittleWord( USHORT v ) { return EndianHelper( v ); }
				static EndianHelper fromBigBytes( UCHAR a, UCHAR b ) { return EndianHelper( a, b ); }
				UCHAR bigLowByte() const { return val.c[1]; }
				UCHAR bigHighByte() const { return val.c[0]; }
				USHORT littleWord() const { return val.v; }
			private:
				EndianHelper( USHORT v ) { val.v = v; }
				EndianHelper( UCHAR a, UCHAR b ) { val.c[1] = a; val.c[0] = b; }
				union {
					USHORT v;
					UCHAR c[2];
				} val;
		};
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
		typedef std::map<USHORT,Message> MessageMap;
		struct Equipment {
			typedef boost::shared_ptr<Equipment> Ptr;
			Equipment() : lastMessageId( 0 ), timeout( 0 ), server( false ) { clearCurrentMessage(); }
			Equipment( const Equipment &r ) : lastMessageId( 0 ), timeout( 0 ), server( r.server ) { clearCurrentMessage(); }
			~Equipment();
			MessageMap messages;
			USHORT lastMessageId;
			ULONG timeout;
			USHORT maxRetry;
			std::string address;
			bool server;
			MessageMap::iterator currentMessage() const { return m_currentMessage; }
			void currentMessage( const MessageMap::iterator &ii );
			void clearCurrentMessage();
		private: MessageMap::iterator m_currentMessage;
		};
		struct EquipmentId {
			EquipmentId( const std::string &a, ULONG s ) : address( a ), socket( s ) {}
			bool operator<( const EquipmentId &r ) const { return socket < r.socket || ( socket == r.socket && address < r.address ); }
			friend std::ostream& operator<<(std::ostream& os, const EquipmentId& id)
			{
				os << id.address << "," << id.socket;
				return os;
			}
			std::string address;
			ULONG socket;
		};
		typedef std::map<EquipmentId,Equipment::Ptr> EquipmentMap;

		struct TimerCookie {
			TimerCookie() {}
			TimerCookie( const EquipmentId &e, USHORT m ) : equipmentName( e.address ), socket( e.socket ), mid( m ) {}
			TimerCookie( const std::string &n, ULONG s, USHORT m ) : equipmentName( n ), socket( s ), mid( m ) {}
			std::string equipmentName;
			ULONG socket;
			USHORT mid;
		};
		typedef std::map<USHORT,TimerCookie> TimerCookieMap;

		bool connect( const EquipmentId &key, bool s = true, const char *address = "", ULONG to = 0, USHORT retry = 0 );
		void processReceivedData( const char *source, PDEVIO_SRV_SEND eventdata );
		void processIncomingCall( const char *source, PDEVIO_SRV_SEND eventdata );
		void processDisconnection( const char *source, PDEVIO_SRV_SEND eventdata );
		void processEventData( const char *source, PDEVIO_SRV_SEND eventdata );
		void timerHandler( const std::string &n, ULONG s, USHORT mid );
		void signalClientAndEraseMessage( Equipment::Ptr equipment, MessageMap::iterator &mit, USHORT sEquip, USHORT sChannel = DEVIO_OK );
		void allocAndStartTimer(Equipment::Ptr equipment, Message &message, const EquipmentId &key, USHORT mid);

		std::string internalName;
		std::string serverName;
		std::string arguments;
		CALLBACKDEVIOIERECEIVE receive_cb;
		ULONG ulTimeOut;
		USHORT usMaxRetry;
		HANDLE hRecThread;
		EquipmentMap equipmentMap;
		Mutex mutexEquipments;
		TimerCookieMap timerCookies;
		bool ServerIsMaster;
};

#endif // _modbustcpip_hpp_
