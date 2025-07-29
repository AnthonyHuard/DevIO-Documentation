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

#ifndef _SevbusIE_UIParser_h_
#define _SevbusIE_UIParser_h_

#include <windows.h>

#include <boost/scoped_array.hpp>
#include <boost/shared_ptr.hpp>
#include <vector>
#include <map>

#include "Equipment.h"
#include <DevIOKitTime.h>

namespace DevIO { namespace SevbusIE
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

		// Sofbus UI_B blocks
		//-------------------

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
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_T & );
		};
		class Block_ZL : public Block {
		public:
			Block_ZL( USHORT l ) : Block( 'Z', l ) {}
			BYTE configDataMax;
			BYTE configDataCurrent;

			friend UIParser &operator>>( UIParser &, Block_ZL & );
		};


		// Sevbus UI_I
		class Block_I : public Block {
		public:
			Block_I( USHORT l ) : Block( 'I', l ) {}
			struct Data {
				float volHorCur;
				float volJouCur;
				float volMenCur;
				float volHorPrec;
				float volJouPrec;
				float volMenPrec;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_I & );
		};

		class Block_m : public Block {
		public:
			Block_m( USHORT l ) : Block( 'm', l ) {}
			std::vector<float> m_data;
			friend UIParser &operator>>( UIParser &, Block_m & );
		};

		// Sevbus UI_H
		class Block_AH : public Block {
		public:
			Block_AH( USHORT l ) : Block( 'A', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				USHORT value;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_AH & );
		};
		class Block_aH : public Block {
		public:
			Block_aH( USHORT l ) : Block( 'a', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				float value;
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_aH & );
		protected:
			Block_aH( CHAR c, USHORT l ) : Block( c, l ) {}
		};
		class Block_v : public Block_aH {
		public:
			Block_v( USHORT l ) : Block_aH( 'v', l ) {}
		};

		class Block_BH : public Block {
		public:
			Block_BH( USHORT l ) : Block( 'B', l ) {}
			virtual const char *variableAddress( int i, bool a ) const;

			struct Data {
				DevIOTime time;
				BYTE info;
				USHORT number;
				BYTE val;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_BH & );
		protected:
			Block_BH( CHAR t, USHORT l ) : Block( t, l ) {}
		};

		class Block_CH : public Block {
		public:
			Block_CH( USHORT l ) : Block( 'C', l ) {}
			struct Data {
				DevIOTime time;
				USHORT number;
				BYTE value;
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_CH & );
		protected:
			Block_CH( CHAR c, USHORT l ) : Block( c, l ) {}
		};

		class Block_EH : public Block {
		public:
			Block_EH( USHORT l ) : Block( 'E', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				float value;
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_EH & );
		};
		class Block_FH : public Block_Unknown {
		public:
			Block_FH( USHORT l ) : Block_Unknown( 'F', l ) {}
		};
		class Block_GH : public Block_Unknown {
		public:
			Block_GH( USHORT l ) : Block_Unknown( 'G', l ) {}
		};

		// Sevbus UI_B
		class Block_AB : public Block {
		public:
			Block_AB( USHORT l ) : Block( 'A', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				USHORT average;
				USHORT minimum;
				BYTE minTimePrim;
				BYTE minTimeSec;
				USHORT maximum;
				BYTE maxTimePrim;
				BYTE maxTimeSec;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_AB & );
		protected:
			Block_AB( CHAR c, USHORT l ) : Block( c, l ) {}
		};
		class Block_BB : public Block_AB {
		public:
			Block_BB( USHORT l ) : Block_AB( 'B', l ) {}
		};

		class Block_aB : public Block {
		public:
			Block_aB( USHORT l ) : Block( 'a', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				float average;
				float minimum;
				BYTE minTimePrim;
				BYTE minTimeSec;
				float maximum;
				BYTE maxTimePrim;
				BYTE maxTimeSec;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_aB & );
		protected:
			Block_aB( CHAR c, USHORT l ) : Block( c, l ) {}
		};
		class Block_b : public Block_aB {
		public:
			Block_b( USHORT l ) : Block_aB( 'b', l ) {}
		};

		class Block_CB : public Block {
		public:
			Block_CB( USHORT l ) : Block( 'C', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				ULONG index;
				ULONG daily;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_CB & );
		protected:
			Block_CB( CHAR c, USHORT l ) : Block( c, l ) {}
		};

		class Block_D : public Block {
		public:
			Block_D( USHORT l ) : Block( 'D', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				ULONG index;
				ULONG onHours;
				ULONG offHours;
			};
			std::vector<Data> m_data;
			friend UIParser &operator>>( UIParser &, Block_D & );
		protected:
			Block_D( CHAR c, USHORT l ) : Block( c, l ) {}
		};

		class Block_EB : public Block {
		public:
			Block_EB( USHORT l ) : Block( 'E', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				ULONG index;
				ULONG onHours;
				ULONG offHours;
				ULONG peakHours;
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_EB & );
		protected:
			Block_EB( CHAR c, USHORT l ) : Block( c, l ) {}
		};

		class Block_FB : public Block_CB {
		public:
			Block_FB( USHORT l ) : Block_CB( 'F', l ) {}
		};

		class Block_GB : public Block_D {
		public:
			Block_GB( USHORT l ) : Block_D( 'G', l ) {}
		};

		class Block_mB : public Block {
		public:
			Block_mB( USHORT l ) : Block( 'm', l ) {}
			struct Data {
				DevIOTime time;
				BYTE number;
				float avrPress; // ECVAP
				float avrTemp;  // ECVAT
				float mesuredVol; // ECVMV
				float baseVol; // ECVBV
				float mesuredVolAlrm; // ECVMA
				float baseVolAlrm; // ECVBA
				double mesuredIndex; // ECVMI
				double baseIndex; // ECVBI
				double mesuredIndexAlrm; // ECVMJ
				double baseIndexAlrm; // ECVBJ
				USHORT tpsArret; // ECVTA
			};
			std::vector<Data> m_data;

			friend UIParser &operator>>( UIParser &, Block_mB & );
		protected:
			Block_mB( CHAR c, USHORT l ) : Block( c, l ) {}
		};

		class Block_n : public Block_mB {
		public:
			Block_n( USHORT l ) : Block_mB( 'n', l ) {}
		};

		class Block_o : public Block_mB {
		public:
			Block_o( USHORT l ) : Block_mB( 'o', l ) {}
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

		UIParser();
		UIParser( const char *allowedBlocks, BYTE ui );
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
		BYTE m_UI;
};

} }

#endif // _SevbusIE_UIParser_h_
