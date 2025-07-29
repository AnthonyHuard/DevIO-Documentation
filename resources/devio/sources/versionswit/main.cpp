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
	std::string trans;
	std::string version;
	std::string model;
};

struct Models {
	char *code;
	char *libelle;
} modeles[] = {
	{"10", "MONET II" },
	{"12", "BIMONET" },
	{"20", "FORCE 100" },
	{"24", "FORCE X (0 a 16)" },
	{"25", "FORCE Bi Modem" },
	{"26", "FORCE MINI" },
	{"27", "FORCE PLUS" },
	{"28", "FORCE ECO" },

	{"30", "MODEM RTC" },
	{"31", "MODEM BUS LS" },
	{"32", "MODEM RADIO" },
	{"33", "MODEM LS" },

	{"29", "CLIP Nano" },
	{"2A", "CLIP" },
	{"2C", "EASY-PRO" },
	{"2E", "TwinY Cube" },
	{ 0, 0 }
};

std::map<std::string, std::string > modelMap;


typedef std::map<std::string, AddProp > Addresses;

int
main( int argc, char *argv[] ) {

	Models *p = modeles;
	while ( p->code != 0 ) {
		modelMap[ p->code ] = p->libelle;
		p += 1;
	}

	if ( argc == 1 ) {
		std::cout << argv[0] << " necessite au moins un argument" << std::endl;
		exit(1);
	}

	std::string exename = argv[0];
	size_t pos = exename.find_last_of( ":\\" );
	if ( pos != std::string::npos )
		exename.erase( 0, pos + 1 );
	pos = exename.rfind( '.' );
	if ( pos != std::string::npos )
		exename.erase( pos );

	bool connect = false;
	if ( exename == "connectwit" ) {
		std::cout << "En mode connect" << std::endl;
		connect = true;
	}

	Addresses addresses;

	for ( int i = 1; i < argc; ++i ) {
		WIN32_FIND_DATA sJobInfos;
		HANDLE hFileFind = FindFirstFile(argv[i],&sJobInfos);
		BOOL ok = hFileFind != INVALID_HANDLE_VALUE;

		while ( ok ) {
			if ( !connect )
				std::cout << addresses.size() << "      \r";
			std::ifstream ifs( sJobInfos.cFileName );
			unsigned long lineCnt = 0;

			std::string buffer, address, version, model, datetime;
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
						datetime = line.substr( 0, 14 );
						date = timeFromString( datetime );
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
						if ( buffer.length() > 2 && buffer.substr( buffer.length() - 2 ) == "03" && buffer.find( "4944454e54" ) == 0 ) {
							size_t p = buffer.find( "09" );
							if ( p != std::string::npos ) {
								buffer.erase( 0, p + 2 );
								std::string token;
								p = buffer.find( "09" );
								if ( p != std::string::npos ) {
									token = buffer.substr( 0, p );
									buffer.erase( 0, p + 2 );
									address = "";
									while ( token.size() ) {
										long v = strtol( token.substr( 0, 2 ).c_str(), 0, 16 );
										address.append( 1, (char)v );
										token.erase( 0, 2 );
									}
									version = "";
									buffer.append( "000000000000" );
									token = buffer.substr( 0, 6 );
									while ( token.size() ) {
										long v = strtol( token.substr( 0, 2 ).c_str(), 0, 16 );
										version.append( 1, (char)v );
										token.erase( 0, 2 );
									}
									model = "";
									token = buffer.substr( 8, 4 );
									while ( token.size() ) {
										long v = strtol( token.substr( 0, 2 ).c_str(), 0, 16 );
										model.append( 1, (char)v );
										token.erase( 0, 2 );
									}
									AddProp add;
									add.trans = address;
									add.version = version;
									add.model = model;
									if ( connect )
										std::cout << datetime << ": " << address << " " << version << " " << model << " " << modelMap[ model ] << std::endl;
									else
										addresses.insert( std::make_pair( address, add ) );
									s = DECODED;
								}
							}
						}
					}
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					break;
				case DECODED:
					if ( line.find( "_DISCONNECTED" ) != std::string::npos )
						s = IDLE;
					break;
				case TIMEOUT:
					if ( line.find( "_DISCONNECTED" ) != std::string::npos ) {
						s = IDLE;
					}
					break;
				}
			}

			ok = FindNextFile( hFileFind, &sJobInfos );
		}

		if ( !connect )
			std::cout << std::endl;

		if ( hFileFind != INVALID_HANDLE_VALUE )
			FindClose( hFileFind );
	}

	if ( !connect ) {
		for ( Addresses::const_iterator ii = addresses.begin(); ii != addresses.end(); ++ii ) {
			std::cout << ii->second.trans << ";" << ii->second.version << ";" << ii->second.model << ";" << modelMap[ ii->second.model ] << std::endl;
		}
	}

	return 0;
}
