//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _SevbusIE_UISerializer_h_
#define _SevbusIE_UISerializer_h_

#include "DevIoKitTime.h"
#include "Equipment.h"

#include <boost/shared_array.hpp>

namespace DevIO { namespace SevbusIE
{

class ModbusSender;

class UISerializer {
	public:
		class Block {
			public:
				Block( char b );
				virtual unsigned int length() const = 0;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const = 0;
			protected:
				char m_type;
				unsigned short m_length;

			friend class UISerializer;
		};

		class BlockH : public Block {
			public:
				BlockH( const DevIOTime &t );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				DevIOTime m_time;
		};
		class BlockZ : public Block {
			public:
				BlockZ( bool ack );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				bool m_ackAlarms;
		};
		class Blocka : public Block {
			public:
				Blocka( USHORT num, bool val, bool noForced  );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				bool m_value;
				bool m_noForced;
		};
		class BlockbS : public Block {
			public:
				BlockbS( USHORT num, USHORT val, bool noForced );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				USHORT m_value;
				bool   m_noForced;
		};
		class Blockc : public Block {
			public:
				Blockc( USHORT num, ULONG val );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				ULONG m_value;
		};
		class Blockf : public Block {
			public:
				Blockf( USHORT num, bool val, Equipment::LockType lockingState = Equipment::LOCK_AND_VALUE );
				Blockf( USHORT num, double val, Equipment::LockType lockingState = Equipment::LOCK_AND_VALUE );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				Equipment::LockType m_lockingState;
				USHORT m_number;
				union {
					BYTE by[sizeof(double)];
					double m_doubleval;
					bool m_boolval;
				};

				bool m_isBool;
		};
		class BlockA : public Block {
			public:
				BlockA( BYTE  byVal);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				BYTE m_val;
		};
		class BlockU : public Block {
			public:
				BlockU( USHORT usVal);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_val;
		};
		class BlockbL : public Block {
			public:
				struct Badge {
					USHORT info;
					std::vector<BYTE> badge;
				};
				typedef std::vector<Badge> BadgeList;

				BlockbL( const BadgeList &bl );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				BadgeList m_badges;
		};
		class Blockp : public Block {
			public:
#pragma pack(push)
#pragma pack(1)
				struct DataByte {
					BYTE num[sizeof(USHORT)];
					BYTE low[sizeof(float)];
					BYTE high[sizeof(float)];
					BYTE delta[sizeof(float)];

					USHORT lownum;
					USHORT highnum;
					USHORT deltanum;
				};
				struct Data {
					USHORT num;
					float low;
					float high;
					float delta;

					USHORT lownum;
					USHORT highnum;
					USHORT deltanum;
					void serialize(unsigned char *b, unsigned int& i) const;
				};
#pragma pack(pop)
				typedef std::map<USHORT,Data> DataMap;
				Blockp( DataMap& dm );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			protected:
				Blockp( char b );
				DataMap dataMap;
		};
		class Blockr : public Blockp {
			public:
#pragma pack(push)
#pragma pack(1)
				struct DataByte : public Blockp::DataByte {
					BYTE prelow[sizeof(float)];
					BYTE prehigh[sizeof(float)];
					BYTE gradient[sizeof(float)];

					USHORT prelownum;
					USHORT prehighnum;
					USHORT gradientnum;
				};
				struct Data : public Blockp::Data {
					float prelow;
					float prehigh;
					float gradient;

					USHORT prelownum;
					USHORT prehighnum;
					USHORT gradientnum;
					void serialize(unsigned char *b, unsigned int& i) const;
				};
#pragma pack(pop)
				typedef std::map<USHORT,Data> DataMap;
				Blockr( DataMap& dm );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			protected:
				DataMap dataMap;
		};


		UISerializer( const Equipment &equipment, char ui );
		UISerializer( char ui );
		~UISerializer();

		UISerializer &operator<<( const Block & );
		bool finalize();
		USHORT lengthInWords() const;
		UCHAR lengthInBytes() const;
		USHORT wordAt( int i ) const;
		UCHAR byteAt( int i ) const;
		bool getfirstbuffer();
		bool getnextbuffer();

		struct BufferChunk {
			BufferChunk( UISerializer &uis, unsigned long s, unsigned long l ) : m_uis( uis ), m_start( s ), m_length( l ) {}
			UISerializer &m_uis;
			unsigned long m_start;
			unsigned long m_length;
		};

		friend ModbusSender &operator<<( ModbusSender &ms, UISerializer::BufferChunk &bs );

	private:
		boost::shared_array<unsigned char> m_buffer;
		std::vector< boost::shared_array<unsigned char> >::iterator it;
		std::vector< boost::shared_array<unsigned char> > m_buffers;	
		unsigned long m_UIlengthmax;
		unsigned short m_localStationNr;
		unsigned long m_allocated;
		unsigned long m_ppos;
		char m_UIType;
		void newBuffer();
		void resize( unsigned long ns );
};

} }

#endif // _SevbusIE_UISerializer_h_
