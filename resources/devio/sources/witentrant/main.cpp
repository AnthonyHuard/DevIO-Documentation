#pragma warning( disable: 4786 )

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <memory>
#include <time.h>

enum State { IDLE, CONNECTED, SEND, RECEIVE, DECODED, TIMEOUT };

time_t timeFromString( std::string s ) {
	struct tm tim;
	tim.tm_sec = atoi( s.substr( 12, 2 ).c_str() );
	tim.tm_min = atoi( s.substr( 9, 2 ).c_str() );
	tim.tm_hour = atoi( s.substr( 6, 2 ).c_str() );
	tim.tm_mday = atoi( s.substr( 0, 2 ).c_str() );
	tim.tm_mon = atoi( s.substr( 3, 2 ).c_str() ) - 1;
	tim.tm_year = 109;
	tim.tm_wday = 0;
	tim.tm_yday = 0;
	tim.tm_isdst = -1;
	return mktime( &tim );
}

struct AddProp {
	AddProp():begin(0),end(0),cnt(0){}
	AddProp(long b, const std::string &t ):begin(b),end(b),cnt(1),trans(t){}
	long begin;
	long end;
	unsigned long cnt;
	std::string trans;
};

typedef std::map<std::string, AddProp > Addresses;

int
main( int argc, char *argv[] ) {

	if ( argc == 1 ) {
		std::cout << argv[0] << " necessite au moins un argument" << std::endl;
	}

	std::set<std::string> good;
	Addresses bad;

	for ( int i = 1; i < argc; ++i ) {
		WIN32_FIND_DATA sJobInfos;
		HANDLE hFileFind = FindFirstFile(argv[i],&sJobInfos);
		BOOL ok = hFileFind != INVALID_HANDLE_VALUE;

		while ( ok ) {
			std::cout << ".";
			std::ifstream ifs( sJobInfos.cFileName );
			unsigned long lineCnt = 0;

			std::string buffer, address;
			long date;
			State s = IDLE;
			while ( ifs.good() ) {
				std::string line;
				std::getline( ifs, line );
				if ( !ifs.good() )
					break;
				lineCnt += 1;

				switch ( s ) {
				case IDLE:
					if ( line.find( "_CONNECTED" ) != std::string::npos ) {
						buffer = "";
						date = timeFromString( line.substr( 0, 14 ) );
						s = CONNECTED;
					}
					break;
				case CONNECTED:
					if ( line.find( "SEND:4944454e543f094403" ) == 0 )
						s = SEND;
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					break;
				case SEND:
					if ( line.find( "RECEIVE:49" ) == 0 ) {
						buffer = line.substr( 8 );
						s = RECEIVE;
					}
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					break;
				case RECEIVE:
					if ( line.find( "RECEIVE:" ) == 0 ) {
						buffer += line.substr( 8 );
						if ( buffer.length() > 2 && buffer.substr( buffer.length() - 2 ) == "03" ) {
							size_t p = buffer.find( "09" );
							if ( p != std::string::npos ) {
								buffer.erase( 0, p + 2 );
								p = buffer.find( "09" );
								if ( p != std::string::npos ) {
									buffer.erase( p );
									address = "";
									while ( buffer.size() ) {
										long v = strtol( buffer.substr( 0, 2 ).c_str(), 0, 16 );
										address.append( 1, (char)v );
										buffer.erase( 0, 2 );
									}
									s = DECODED;
								}
							}
						}
					}
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					break;
				case DECODED:
					if ( line.find( "<TIMEOUT_ACTIVITY>" ) != std::string::npos )
						s = TIMEOUT;
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					if ( line.find( "SEND:" ) == 0 && line.find( "SEND:01" ) == std::string::npos && line.find( "SEND:1b" ) == std::string::npos && line.find( "4944454e543f094403" ) != 5 ) {
						Addresses::iterator ii = bad.find( address );
						if ( ii != bad.end() ) {
							bad.erase( ii );
						}
						good.insert( address );
						s = IDLE;
					}
					break;
				case TIMEOUT:
					if ( line.find( "_DISCONNECTED" ) != std::string::npos ) {
						if ( good.find( address ) == good.end() ) {
							if ( bad.find( address ) == bad.end() ) {
								//std::cout << address << "\t" << sJobInfos.cFileName << std::endl;
								bad.insert( std::make_pair( address, AddProp( date, address ) ) );
							} else {
								AddProp &p = bad[ address ];
								if ( p.begin > date )
									p.begin = date;
								if ( p.end < date )
									p.end = date;
								p.cnt += 1;
							}
						}
						s = IDLE;
					}
					break;
				}
			}

			ok = FindNextFile( hFileFind, &sJobInfos );
		}

		std::cout << std::endl;

		if ( hFileFind != INVALID_HANDLE_VALUE )
			FindClose( hFileFind );
	}

	for ( Addresses::const_iterator ii = bad.begin(); ii != bad.end(); ++ii ) {
		struct tm beg = *localtime( &ii->second.begin );
		struct tm end = *localtime( &ii->second.end );
		std::cout << ii->second.trans << ";" << ii->first << ";" << ii->second.cnt << ";"
			<< beg.tm_mday << "/" << std::setfill('0') << std::setw(2) << (beg.tm_mon+1) << " " << std::setfill('0') << std::setw(2) << beg.tm_hour << ":" << std::setfill('0') << std::setw(2) << beg.tm_min << ";"
			<< end.tm_mday << "/" << std::setfill('0') << std::setw(2) << (end.tm_mon+1) << " " << std::setfill('0') << std::setw(2) << end.tm_hour << ":" << std::setfill('0') << std::setw(2) << end.tm_min << std::endl;
	}

	return 0;
}
