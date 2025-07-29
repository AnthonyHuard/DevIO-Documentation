//----------------------------------------------------------------------------+
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------+

#ifndef _lacbusie_UISerializer_h_
#define _lacbusie_UISerializer_h_

#include <boost/shared_array.hpp>
#include "PlanningData.h"

namespace DevIO { namespace LacbusPCIE
{

class LacbusPCMsg;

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
				BlockH( const FILETIME &t );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				FILETIME m_time;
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
				Blocka( USHORT num, bool val ,bool forced = false);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				bool m_value;
				bool m_forced;
		};
		class BlockbS : public Block {
			public:
				BlockbS( USHORT num, USHORT val ,bool forced = false);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				USHORT m_value;
				bool m_forced;
		};
		class Blockc : public Block {
			public:
				Blockc( USHORT num, ULONG val );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				union{
					BYTE by[sizeof(ULONG)];
					ULONG m_value;
				};
		};
		class Blockf : public Block {
			public:
				Blockf( USHORT num, bool val, Equipment::LockType lockingState = Equipment::LOCK_AND_VALUE );
				Blockf( USHORT num, double val, Equipment::LockType lockingState = Equipment::LOCK_AND_VALUE );
				Blockf( USHORT num, double val, bool isInput, Equipment::LockType lockingState );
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
				bool m_isInput;
				bool m_isBool;
		};
		class BlockA : public Block {
			public:
				BlockA( BYTE  byVal);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				BYTE m_val;
				unsigned int m_length;
		};
		class Blockp : public Block {
			public:
				Blockp( PlanningData::PlanningSlot planningSlot);
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				PlanningData::PlanningSlot m_planningSlot;
				unsigned int m_length;

		};
		class Blocku : public Block {
			public:
				Blocku( USHORT num, PlanningData::UniversalSlot universalSlot );
				virtual unsigned int length() const;
				virtual unsigned int serialize( unsigned char *b, unsigned long l ) const;
			private:
				USHORT m_number;
				PlanningData::UniversalSlot m_universalSlot;
				unsigned int m_length;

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


		UISerializer( unsigned short a_localStationNr, char ui, bool bLacbusPL );
		UISerializer( char ui );
		~UISerializer();

		UISerializer &operator<<( const Block & );
		void finalize();
		USHORT lengthInWords() const;
		UCHAR lengthInBytes() const;
		USHORT wordAt( int i ) const;
		UCHAR byteAt( int i ) const;
		bool getfirstbuffer();
		bool getnextbuffer();
		bool isLacbusPL(){return m_bLacbusPL;}
		unsigned short localStationNr(){return m_localStationNr;}
		
		PBYTE buffer(){return m_buffer.get();}
		

	private:
		boost::shared_array<unsigned char> m_buffer;
		std::vector< boost::shared_array<unsigned char> >::iterator it;
		std::vector< boost::shared_array<unsigned char> > m_buffers;	
		unsigned long m_UIlengthmax;
		unsigned short m_localStationNr;
		unsigned long m_allocated;
		unsigned long m_ppos;
		char m_UIType;
		bool m_bLacbusPL;
		void newBuffer();
		void resize( unsigned long ns );
};

}}

#endif // _lacbusie_UISerializer_h_

