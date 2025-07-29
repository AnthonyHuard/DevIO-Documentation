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

#ifndef _lacbusie_UIParser_h_
#define _lacbusie_UIParser_h_

#include <windows.h>

#include <boost/scoped_array.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>
#include <map>

#include "Equipment.h"
#include <DevIOKitTime.h>

namespace DevIO { namespace LacbusIE
{

class ModbusSender;

class UIParser {
	public:
		struct Header {
			USHORT length;
			USHORT localStationNr;
			CHAR type;
			CHAR info;
			USHORT reserved;
		};

		class Block {
		public:
			CHAR type() const { return m_type; }
			USHORT length() const { return m_length + 3; }
			USHORT dataLength() const { return m_length; }
			virtual void sendUnsolicited( Equipment &eq ) const {}
		protected:
			Block( CHAR t, USHORT l ) : m_type(t), m_length( l ) {}
			virtual ~Block() {}
		private:
			CHAR m_type;
			USHORT m_length;
		};
		typedef boost::shared_ptr<Block> BlockPtr;
		typedef std::vector<BlockPtr> BlockList;

		class Block_Unknown : public Block {
		public:
			Block_Unknown( CHAR t, USHORT l ) : Block( t, l ) {}
			std::vector<BYTE> m_data;
			friend UIParser &operator>>( UIParser &, Block_Unknown & );
		};

		// Sofbus UI_I blocks
		//-------------------
		class Block_L : public Block {
		public:
			Block_L( USHORT l ) : Block( 'L', l ) {}
			std::vector<ULONG> m_data;
			friend UIParser &operator>>( UIParser &, Block_L & );
		};

		class Block_M : public Block {
		public:
			Block_M( USHORT l ) : Block( 'M', l ) {}
			std::vector<USHORT> m_data;
			friend UIParser &operator>>( UIParser &, Block_M & );
		};

		class Block_N : public Block {
		public:
			Block_N( USHORT l ) : Block( 'N', l ) {}
			std::vector<BYTE> m_data;
			friend UIParser &operator>>( UIParser &, Block_N & );
		};

		class Block_S : public Block {
		public:
			Block_S( USHORT l ) : Block( 'S', l ) {}
			std::vector<bool> m_data;
			friend UIParser &operator>>( UIParser &, Block_S & );
		};

		// Sofbus UI_H blocks
		//-------------------
		class Block_AH : public Block {
		public:
			Block_AH( USHORT l ) : Block( 'A', l ) {}
			struct Data {
				DevIOTime time;
				bool word;
				USHORT number;
				ULONG value;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_AH & );
		};

		class Block_BHS : public Block {
		public:
			Block_BHS( USHORT l ) : Block( 'B', l ) {}
			virtual bool hasAlarm() const { return true; }
			virtual bool hasNumber(int i) const { return m_data[i].info == 1 || m_data[i].info == 2 || m_data[i].info == 6; }
			virtual USHORT number(int i) const { return hasNumber(i) ? m_data[i].val : (USHORT)-1; }
			virtual Equipment::VariableKind alarmKind() const { return Equipment::BOOL_ALARM; }
			virtual Equipment::VariableKind variableKind() const { return Equipment::BOOL_INPUT; }
			virtual const char *variableAddress( int i, bool a ) const;
			virtual void value( int i, _DEVIO_VALUE &v ) const;
			virtual void value( int i, USHORT &v ) const;

			struct Data {
				DevIOTime time;
				USHORT info;
				USHORT val;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_BHS & );
		protected:
			Block_BHS( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		class Block_CHS : public Block_BHS {
		public:
			Block_CHS( USHORT l ) : Block_BHS( 'C', l ) {}
			virtual bool hasAlarm() const { return false; }
			virtual bool hasNumber(int i) const { return true; }
			virtual const char *variableAddress( int i, bool a ) const { return "TS"; }
			virtual void value( int i, _DEVIO_VALUE &v ) const { v.b = m_data[i].info == 1; }
			virtual void value( int i, USHORT &v ) const { v = 2 - m_data[i].info; }
		};

		// Sofbus UI_B blocks
		//-------------------
		class Block_AB : public Block {
		public:
			Block_AB( USHORT l ) : Block( 'A', l ) {}
			struct Data {
				USHORT number;
				USHORT value;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_AB & );
		protected:
			Block_AB( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		class Block_BBS : public Block_AB {
		public:
			Block_BBS( USHORT l ) : Block_AB( 'B', l ) {}
		};

		class Block_CBS : public Block_AB {
		public:
			Block_CBS( USHORT l ) : Block_AB( 'C', l ) {}
		};

		class Block_DS : public Block {
		public:
			Block_DS( USHORT l ) : Block( 'D', l ) {}
			struct Data {
				USHORT number;
				ULONG value;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_DS & );
		protected:
			Block_DS( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		class Block_ES : public Block_DS {
		public:
			Block_ES( USHORT l ) : Block_DS( 'E', l ) {}
		};

		class Block_FS : public Block_DS {
		public:
			Block_FS( USHORT l ) : Block_DS( 'F', l ) {}
		};

		class Block_GS : public Block_DS {
		public:
			Block_GS( USHORT l ) : Block_DS( 'G', l ) {}
		};

		class Block_IS : public Block_DS {
		public:
			Block_IS( USHORT l ) : Block_DS( 'I', l ) {}
		};

		class Block_JS : public Block_DS {
		public:
			Block_JS( USHORT l ) : Block_DS( 'J', l ) {}
		};

		class Block_ZS : public Block {
		public:
			Block_ZS( USHORT l ) : Block( 'Z', l ) {}
			DevIOTime time;
			friend UIParser &operator>>( UIParser &, Block_ZS & );
		};

		// Sofbus UI_P blocks
		//-------------------
		class Block_g : public Block {
		public:
			Block_g( USHORT l ) : Block( 'g', l ) {}

			friend UIParser &operator>>( UIParser &, Block_g & );
		};

		class Block_i : public Block {
		public:
			Block_i( USHORT l ) : Block( 'i', l ) {}

			std::string stationName;

			friend UIParser &operator>>( UIParser &, Block_i & );
		};

		class Block_s : public Block {
		public:
			Block_s( USHORT l ) : Block( 's', l ) {}
			struct Data {
				USHORT number;
				std::string name;
				std::string suffix0;
				std::string suffix1;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_s & );
		};

		class Block_c : public Block {
		public:
			Block_c( USHORT l ) : Block( 'c', l ) {}
			struct Data {
				USHORT number;
				std::string name;
				std::string suffix0;
				std::string suffix1;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_c & );
		};

		class Block_m : public Block {
		public:
			Block_m( USHORT l ) : Block( 'm', l ) {}
			struct Data {
				USHORT number;
				std::string name;
				std::string unit;
				float minValue;
				float maxValue;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_m & );
		};

		class Block_rS : public Block {
		public:
			Block_rS( USHORT l ) : Block( 'r', l ) {}
			struct Data {
				USHORT number;
				std::string name;
				std::string unit;
				float minValue;
				float maxValue;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_rS & );
		};

		class Block_l : public Block {
		public:
			Block_l( USHORT l ) : Block( 'l', l ) {}
			struct Data {
				USHORT number;
				std::string name;
				std::string unit;
				float coeff;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_l & );
		};

		// LACBUS
		class Block_b : public Block {
		public:
			Block_b( USHORT l ) : Block( 'b', l ) {}
			struct Data {
				USHORT info;
				std::vector<BYTE> badge;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_b & );
		};
		class Block_BL : public Block {
		public:
			Block_BL( USHORT l ) : Block( 'B', l ) {}
			struct Data {
				bool analog;
				bool output;
				USHORT number;
				double value;
				BYTE lock;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_BL & );
		protected:
			Block_BL( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		class Block_CL : public Block {
		public:
			Block_CL( USHORT l ) : Block( 'C', l ) {}
			friend UIParser &operator>>( UIParser &, Block_CL & );
		};

		class Block_DL : public Block {
		public:
			Block_DL( USHORT l ) : Block( 'D', l ) {}
			virtual void sendUnsolicited( Equipment &eq ) const;

			USHORT id1;
			USHORT id2;
			BYTE serialNumber[5];
		
			friend UIParser &operator>>( UIParser &, Block_DL & );
		};

		class Block_EL : public Block {
		public:
			Block_EL( USHORT l ) : Block( 'E', l ) {}
			struct Data {
				DevIOTime time;
				bool analog;
				bool output;
				USHORT number;
				union {
					bool b;
					double d;
				};
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_EL & );
		};

		class Block_FL : public Block_BHS {
		public :
			Block_FL( USHORT l ) : Block_BHS( 'F', l ) {}
			virtual Equipment::VariableKind alarmKind() const { return Equipment::DIGITAL_ALARM; }
			virtual Equipment::VariableKind variableKind() const { return Equipment::DIGITAL_INPUT; }
			virtual const char *variableAddress( int i, bool a ) const { return a ? "DIAlarm" : "DI"; }
		};

		class Block_GL : public Block{
			public:
			Block_GL( USHORT l ) : Block( 'G', l ) {}
			friend UIParser &operator>>( UIParser &, Block_GL & );
		};

		class Block_H : public Block {
		public:
			Block_H( USHORT l ) : Block( 'H', l ) {}
			bool analog;
			bool output;
			USHORT number;
			struct Data {
				DevIOTime time;
				double value;
			};
			std::vector<Data> data;
			friend UIParser &operator>>( UIParser &, Block_H & );
		};

		class Block_IL : public Block {
		public:
			Block_IL( USHORT l ) : Block( 'I', l ) {}

			std::string serialnumber;
			std::string stationName;
			std::string text;

			friend UIParser &operator>>( UIParser &, Block_IL & );
		};

		class Block_JL : public Block {
		public:
			Block_JL( USHORT l ) : Block( 'J', l ) {}
			virtual void sendUnsolicited( Equipment &eq ) const;

			struct Data {
				BYTE type;
				std::vector<BYTE> value;
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_JL & );
		};
		class Block_pK : public Block {
		public:
			Block_pK( USHORT l ) : Block( 'p', l ) {}	
			std::vector< std::vector<USHORT> >  m_data;
			friend UIParser &operator>>( UIParser &, Block_pK & );
		};
		class Block_Q : public Block {
		public:
			Block_Q( USHORT l ) : Block( 'Q', l ) {}

			struct Data {		
				USHORT number;
				std::string name;
				bool archive;
				bool analog;
				std::string unit;
				std::string downState;
				std::string upState;
				bool output;
				bool allowedWriting;
				float minValue;
				float maxValue;
				BYTE associedExploitParam;
			};
			std::vector<Data> m_data;
		protected:
			Block_Q( CHAR t, USHORT l ) : Block( t, l ) {}

			friend UIParser &operator>>( UIParser &, Block_Q & );
		};
		class Block_q : public Block_Q {
		public:
			Block_q( USHORT l ) : Block_Q( 'q', l ) {}

			friend UIParser &operator>>( UIParser &, Block_q & );
		};
		class Block_pP : public Block_Q {
		public:
			Block_pP( USHORT l ) : Block_Q( 'p', l ) {}
		};
		class Block_rL : public Block {
		public:
			Block_rL( USHORT l ) : Block( 'r', l ) {}
			std::vector< std::vector<USHORT> >  m_data;
			friend UIParser &operator>>( UIParser &, Block_rL & );
		};
		class Block_R : public Block {
		public:
			Block_R( USHORT l ) : Block( 'R', l ) {}
			BYTE wakeUpHour;
			BYTE wakeUpMinute;
			friend UIParser &operator>>( UIParser &, Block_R & );
		};
		class Block_t : public Block {
		public:
			Block_t( USHORT l ) : Block( 't', l ) {}
			struct Data {		
				USHORT desti;
				bool   valid;
				std::string number;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_t & );
		};

		class Block_u : public Block {
		public:
			Block_u( USHORT l ) : Block( 'u', l ) {}
			std::vector< std::vector<USHORT> >  m_data;
			friend UIParser &operator>>( UIParser &, Block_u & );
		};

		class Block_T : public Block {
		public:
			Block_T( USHORT l ) : Block( 'T', l ) {}
			bool output;
			USHORT number;
			struct Data {
				DevIOTime time;
				double value;
			};
			std::vector<Data> data;
			friend UIParser &operator>>( UIParser &, Block_T & );
		};
		class Block_ZL : public Block {
		public:
			Block_ZL( USHORT l ) : Block( 'Z', l ) {}
			BYTE configDataMax;
			BYTE configDataCurrent;

			friend UIParser &operator>>( UIParser &, Block_ZL & );
		};

		class MissingData {};
		class UnknownBlock : public Block {
		public:
			UnknownBlock( CHAR t, USHORT l ) : Block( t, l ) {}
		};
		class ForbiddenBlock : public UnknownBlock {
		public:
			ForbiddenBlock( CHAR t, USHORT l ) : UnknownBlock( t, l ) {}
		};

		UIParser( bool l );
		UIParser( const char *allowedBlocks, bool l, BYTE ui );
		~UIParser();

		void reset();
		void rewind( int n ) { if ( m_gpos >= static_cast<unsigned long>(n) ) m_gpos -= n; }
		unsigned long position() const { return m_gpos; }
		unsigned short length() const { return m_length; }
		void setUI( BYTE ui ) { m_UI = ui; }

		UIParser &operator>>( char & );
		UIParser &operator>>( unsigned char & );
		UIParser &operator>>( unsigned short & );
		UIParser &operator>>( unsigned long & );
		UIParser &operator>>( time_t & );
		UIParser &operator>>( float & );
		UIParser &operator>>( double & );
		UIParser &operator>>( std::string & );
		UIParser &operator>>( DevIOTime & );
		UIParser &operator>>( BlockPtr & );
		UIParser &operator>>( Header & );

		friend ModbusSender &operator>>( ModbusSender &ms, UIParser &uis );

		// State data for UI_P blocks
		BYTE m_stationNameLength;
		BYTE m_namesLength[Equipment::LAST_VARIABLE_KIND];
		BYTE m_suffixesLength[Equipment::LAST_VARIABLE_KIND];
		BYTE m_nbMaxPeriodesDerog;;

		static void strip( std::string &s );

	private:
		boost::scoped_array<unsigned char> m_buffer;
		unsigned short m_length;
		unsigned long m_gpos;
		std::string m_allowedBlocks;
		bool m_lacbus;
		BYTE m_UI;
};

typedef UIParser::Block_JL UIParserBlock_JL;

} }

#endif // _lacbusie_UIParser_h_
