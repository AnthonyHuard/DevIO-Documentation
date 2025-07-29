//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _LacbusPCMsg_h_
#define _LacbusPCMsg_h_

#include <string>

#include <boost/scoped_array.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>

#include "Equipment.h"

namespace DevIO { namespace LacbusPCIE
{

class UIParser;
class UISerializer;

#pragma pack(1)
struct HeaderLacbusPC {
	UCHAR HeaderLen;
	UCHAR LacbusPCVersion;
	UCHAR ProtocoleSousJacent;
	CHAR MsgType;
	USHORT RTUnumber;
	std::string PhoneNumber;
	USHORT MsgSize;
};
#pragma pack()


class LacbusPCMsg {

	public:
		enum ProtocoleSousJacent {
			LACBUS_PC_MODBUS = 0,
			LACBUS_RTU,
			SMS,
			SOFBUS_PL,
			UNKNOWN
		};

		class Block {
			public:
				Block( char b );
				virtual unsigned int length() const = 0;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const = 0;
			protected:
				char m_type;
				unsigned short m_length;

			friend class LacbusPCMsg;
		};
		typedef boost::shared_ptr<Block> BlockPtr;
		typedef std::vector<BlockPtr> BlockList;

		class BlockH : public Block {
			public:
				BlockH( const FILETIME &t );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				FILETIME m_time;
		};
		class BlockC : public Block {
			public:
				BlockC( USHORT num, bool val );
				BlockC( USHORT num, double val );
				BlockC( USHORT num, float val );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				Equipment::InformationFormat m_format;
				USHORT m_number;
				union {
					BYTE byd[sizeof(double)];
					double m_doubleval;
				};
				union {
					BYTE byf[sizeof(float)];
					float m_floatval;
				};	
				bool m_boolval;
				
		};
		class BlockD : public Block {
			public:
				BlockD( const unsigned short seconde );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				unsigned short m_seconde;
		};
		class BlockS : public Block {
			public:
				BlockS( );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
		};
		
		class MissingData {};

		LacbusPCMsg(  BlockList &Blocks ,USHORT aRtuNumber=0 );
		LacbusPCMsg(  UISerializer &uis );
		LacbusPCMsg( VortexFrame      * frame );
		~LacbusPCMsg();
		std::string TraceHeaderAndDataZone();
		bool decodeHeaderAndDataZone();
		bool isLacbusPCMsg(){ return m_isLacbusPcMsg; }
		bool isReadyToSend(){ return (m_ppos == (USHORT) m_payloadsize); }
		int				payloadsize() {return m_payloadsize; }
		PCHAR			payload(){return m_payload; }
		

		HeaderLacbusPC header;
		PBYTE		   pData;
		USHORT		   usLenData;

		LacbusPCMsg &operator<<( char c );
		LacbusPCMsg &operator<<( unsigned char c );
		LacbusPCMsg &operator<<( unsigned short us );
		LacbusPCMsg &operator<<( const std::string &s );
		LacbusPCMsg &operator<<( HeaderLacbusPC &hs );
		LacbusPCMsg &operator<<( UISerializer &bs );

		LacbusPCMsg &operator<<( const BlockList &bs );

		LacbusPCMsg &operator>>( char &c );
		LacbusPCMsg &operator>>( unsigned char &c );
		LacbusPCMsg &operator>>( unsigned short &us );
		LacbusPCMsg &operator>>( std::string &s );
		LacbusPCMsg &operator>>( HeaderLacbusPC &hs );

		friend LacbusPCMsg &operator>>( LacbusPCMsg &ms, UIParser &uip );

	private:
		VortexFrame     * m_frame;
		int				m_payloadsize;
		PCHAR			m_payload;
		bool m_mustFreePayload;
		bool m_isLacbusPcMsg;
		USHORT m_gpos, m_ppos;
		int m_PhoneNumberLength;

		
};


}}
#endif