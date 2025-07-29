
#ifndef _utwxip_hpp_
#define _utwxip_hpp_

#include "windows.h"		// include standard WINDOWS

#include <stdio.h>

extern "C" {
#include "devio.h"		// include API DevIO : pour application et IE, IC
#include "deviokit.h"	// include propre au IE et IC : interface entre les couches serveur, IE, IC

#include "DevioIEUtwAddress.h"	// include propre aux interfaces DLL UTW

#include "DevioIEDLLUtw.h"		// include propre au protocole UTW toute liaison confondue
//#include "DevioIEDLLUtwInternal.h"		// include propre au protocole UTW toute liaison confondue
};

#include <string>
#include <map>
#include <vector>
#include <boost/shared_ptr.hpp>

#include "EventManager.h"

#include "Equipments.h"

class UtwXIP {
	public:
		typedef boost::shared_ptr<UtwXIP> Ptr;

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


		UtwXIP();
		~UtwXIP();

		USHORT initialize( PDEVIOIEDLLINIT request );
		USHORT connect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket );
		USHORT disconnect( DEVIO_SRV_EQUIPMENT &equip, DEVIO_SRV_HEADER &header, ULONG ulSocket );
		USHORT send( PDEVIOIEDLLSENDRECEIVE request );
		USHORT updateEquipmentAddress(PSZ szChannelInterface,
									  PSZ szChannelAddress,
									  PSZ szEquipmentCallAddress,
									  PSZ szCurrentEquipmentAddress,
									  PSZ szNewEquipmentAddress);
//		void receive(USHORT usRid,PSZ pszSource,USHORT usLength,PDEVIO_SRV_RECEIVE psRequest);

		void receiveThread( void );
		
		void signalClientAndEraseMessage( Equipment& equipment, MessageMap::iterator &mit, USHORT sEquip, USHORT sChannel = DEVIO_OK );

		void timerHandler( USHORT tid );

		volatile EventManager eventManager;
		Equipments equipments;

		static UtwXIP::Ptr global();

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

	private:
		struct TimerCookie {
			TimerCookie() {}
			TimerCookie( const EquipmentId &e, UCHAR m ) : channelAddress( e.channelAddress ), callAddress( e.callAddress ), socket( e.socket ), mid( m ) {}
			TimerCookie( const std::string &a, const std::string &ca, ULONG s, UCHAR m ) : channelAddress( a ), callAddress( ca ), socket( s ), mid( m ) {}
			std::string channelAddress;
			std::string callAddress;
			ULONG socket;
			UCHAR mid;
		};
		typedef std::map<USHORT,TimerCookie> TimerCookieMap;

		bool connect( const EquipmentId &key, const char *address = "", const char *parameters = "", ULONG to = 0, USHORT retry = 0 );
		bool processReceivedData( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventdata );
//		bool processIncomingCall( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventdata );
		bool processDisconnection( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventdata );
		bool processEventData( Equipment& equipment, const char *source, PDEVIO_SRV_SEND eventdata );
		bool timerHandler( const std::string &channelAddress, const std::string &callAddress, ULONG s, UCHAR mid );
		void allocAndStartTimer(Equipment& equipment, Message &message, const EquipmentId &key, UCHAR mid);

		std::string internalName;
		std::string serverName;
		std::string arguments;
		CALLBACKDEVIOIERECEIVE receive_cb;
		HANDLE hRecThread;
//typedef std::map<EquipmentId, Equipment> EquipmentMap;
//		EquipmentMap equipmentMap;
		Mutex mutexEquipments;
		TimerCookieMap timerCookies;

		static UtwXIP::Ptr m_holder;

		friend class ActionSend;
};


#endif // _utwxip_hpp_
