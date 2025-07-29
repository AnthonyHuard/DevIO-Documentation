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
#ifndef _LacbusPCParser_h_
#define _LacbusPCParser_h_

#include <boost/scoped_array.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>
#include <map>

namespace DevIO { namespace LacbusPCIE
{

class LacbusPCMsg;

class LacbusPCParser {
	public:
		class Block {
		public:
			CHAR type() const { return m_type; }
			USHORT length() const { return m_length + 3; }
			USHORT dataLength() const { return m_length; }
		protected:
			Block( CHAR t, USHORT l ) : m_type(t), m_length( l ) {}
			virtual ~Block() {}
		private:
			CHAR m_type;
			USHORT m_length;
		};
		typedef boost::shared_ptr<Block> BlockPtr;
		typedef std::vector<BlockPtr> BlockList;

		// LacBusPC blocks
		//-------------------
		class Block_B : public Block {
		public:
			Block_B( USHORT l ) : Block( 'B', l ) {}
			struct Data {
				USHORT usNumData;
				BYTE   byDataType;
				union {
					bool b;
					float f;
					double d;
				} value;
			};
			std::vector<Data> m_data;
			friend LacbusPCParser &operator>>( LacbusPCParser &, Block_B & );
		};
		class Block_Unknown : public Block {
		public:
			Block_Unknown( CHAR t, USHORT l ) : Block( t, l ) {}
			std::vector<BYTE> m_data;
			friend LacbusPCParser &operator>>( LacbusPCParser &, Block_Unknown & );
		};

		class MissingData {};
		class UnknownData {};
		class UnknownBlock : public Block {
		public:
			UnknownBlock( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		LacbusPCParser(BYTE aMsgType);
		~LacbusPCParser();

		void reset();
		void rewind( int n ) { if ( m_gpos >= n ) m_gpos -= n; }
		unsigned long position() const { return m_gpos; }
		unsigned short length() const { return m_length; }

		LacbusPCParser &operator>>( char & );
		LacbusPCParser &operator>>( unsigned char & );
		LacbusPCParser &operator>>( unsigned short & );
		LacbusPCParser &operator>>( unsigned long & );
		LacbusPCParser &operator>>( float & );
		LacbusPCParser &operator>>( double & );
		LacbusPCParser &operator>>( BlockPtr & );
		
		friend LacbusPCMsg &operator>>( LacbusPCMsg &lc, LacbusPCParser &uis );

	private:
		boost::scoped_array<unsigned char> m_buffer;
		unsigned short m_length;
		unsigned long m_gpos;
		BYTE m_msgType;
};
}}
#endif