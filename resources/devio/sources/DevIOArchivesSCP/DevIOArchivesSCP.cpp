#pragma warning( disable: 4786 4275 4042 4800 )

#define _DEVIO_ARCHIVES_DB_

#include <Winsock2.h>
#include <Ws2tcpip.h>

#include <devio.h>
#include "DevIOKitThreads.h"
#include "DevIOKitMemory.h"
#include "DevIoKitMutex.h"

#include <boost/crc.hpp>      // for boost::crc_basic, boost::augmented_crc
#include <boost/cstdint.hpp>  // for boost::uint16_t
#include <boost/tuple/tuple.hpp>

#include <time.h>
#include <sys/timeb.h>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <ctime>
#include <iomanip>

struct SCPFileRecord {
	unsigned short flag;
	char equipment[DEVIO_LEN_OBJECT_LONG_NAME+1];
	char mnemo[DEVIO_LEN_OBJECT_LONG_NAME+1];
	USHORT type;
	USHORT state;
	_DEVIO_VALUE value;
	_DEVIO_TIME time;
	boost::uint16_t crc;

	SCPFileRecord() {
		flag = 0;
		memset( equipment, 0, sizeof equipment );
		memset( mnemo, 0, sizeof mnemo );
		type = 0;
		state = 0;
		memset( &value, 0, sizeof value );
		memset( &time, 0, sizeof time );
		crc = 0;
	}

	/*
	<?xml version="1.0"?>
	<HISTO id="idmsg">
		<TRANSMETTEUR id="Equip">
			<TM id="Mnemo_tm" dat="jj/mm/aaaa hh:mm:ss" valint="99999"/>
			<TM id="Mnemo_tm" dat="jj/mm/aaaa hh:mm:ss" valreal="99999.999"/>
			<TS id="Mnemo_ts" dat="jj/mm/aaaa hh:mm:ss" eta="1"/>
			<TCG id="Mnemo_tcg" dat="jj/mm/aaaa hh:mm:ss" valtcg="9999999999"/>
			<TCG id="Mnemo_tcg" dat="jj/mm/aaaa hh:mm:ss" valreal="99999.9999"/>
		</TRANSMETTEUR>
	</HISTO>
	*/
	std::string serialize( const std::string &id ) {
		std::ostringstream oss;

		oss << serializeHistoOpen( id );
		oss << serializeEqOpen();
		oss << serializeData();
		oss << serializeEqClose();
		oss << serializeHistoClose();

		return oss.str();
	}
	static std::string serializeHistoOpen( const std::string &id ) {
		std::ostringstream oss;
		oss << "<?xml version=\"1.0\"?>";
		oss << "<HISTO id=\"" << id << "\">";
		return oss.str();
	}
	std::string serializeEqOpen() {
		std::ostringstream oss;
		oss << "<TRANSMETTEUR id=\"" << equipment << "\">";
		return oss.str();
	}
	static std::string serializeEqOpen( const std::string &eq ) {
		std::ostringstream oss;
		oss << "<TRANSMETTEUR id=\"" << eq << "\">";
		return oss.str();
	}
	static std::string serializeEqClose() {
		std::ostringstream oss;
		oss << "</TRANSMETTEUR>";
		return oss.str();
	}
	static std::string serializeHistoClose() {
		std::ostringstream oss;
		oss << "</HISTO>";
		return oss.str();
	}
	std::string serializeData() {

		time_t ulTimeT = time.ulTimeT;
		struct tm* psTime = localtime (&ulTimeT);
		if ( !psTime )
		{
			time_t now;
			::time( &now );
			psTime = localtime( &now );
		}
		std::ostringstream oss;
		oss << std::setw(2) << std::setfill('0') << psTime->tm_mday << "/"
			<< std::setw(2) << std::setfill('0') << ( psTime->tm_mon + 1 ) << "/"
			<< ( psTime->tm_year + 1900 ) << " "
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec;
		std::string date = oss.str();
		oss.str("");

		if ( ( type & ~DEVIO_DATA_TYPE_2_DOUBLE ) == DEVIO_DATA_BOOL ) {
			oss << "<TS id=\"" << mnemo << "\" dat=\"" << date << "\" eta=\"" << value.b << "\"/>";
		} else if ( ( type & ~DEVIO_DATA_TYPE_2_DOUBLE ) == DEVIO_DATA_USHORT ) {
			oss << "<TM id=\"" << mnemo << "\" dat=\"" << date;
			if ( type & DEVIO_DATA_TYPE_2_DOUBLE )
				oss << "\" valreal=\"" << value.d << "\"/>";
			else
				oss << "\" valint=\"" << value.us << "\"/>";
		} else if ( ( type & ~DEVIO_DATA_TYPE_2_DOUBLE ) == DEVIO_DATA_ULONG ) {
			oss << "<TCG id=\"" << mnemo << "\" dat=\"" << date;
			if ( type & DEVIO_DATA_TYPE_2_DOUBLE )
				oss << "\" valreal=\"" << std::setprecision( 10 ) << value.d << "\"/>";
			else
				oss << "\" valint=\"" << value.ul << "\"/>";
		} else if ( ( type & ~DEVIO_DATA_TYPE_2_DOUBLE ) == DEVIO_DATA_FLOAT ||
				( type & ~DEVIO_DATA_TYPE_2_DOUBLE ) == DEVIO_DATA_DOUBLE ) {
			std::string mnemo_up = mnemo;
			std::transform(mnemo_up.begin(), mnemo_up.end(), mnemo_up.begin(), ::toupper );
			if ( mnemo_up.find("COMPTAGE") != std::string::npos )
				oss << "<TCG id=\"" << mnemo << "\" dat=\"" << date;
			else
				oss << "<TM id=\"" << mnemo << "\" dat=\"" << date;

			if ( type == DEVIO_DATA_DOUBLE || (type & DEVIO_DATA_TYPE_2_DOUBLE) != 0 )
				oss << "\" valreal=\"" << std::setprecision( 10 ) << value.d << "\"/>";
			else
				oss << "\" valreal=\"" << value.f << "\"/>";
		}
		return oss.str();
	}
};
const int SCP_QUEUE_SIZE = 1000;

class SCPFileMapping {

	HANDLE hdl;
	void *base;
	size_t size;

public:
	SCPFileMapping( HANDLE hFile, size_t s )
		: size( s ), base( 0 ), hdl( 0 )
	{
		mapFile( hFile, size, base, hdl );
	}
	~SCPFileMapping() {
		unmapFile( hdl, base );
	}

	void *operator->() {
		return base;
	}
	operator void *() {
		return base;
	}

private:
	static bool mapFile( HANDLE hFile, size_t s, void *&p, HANDLE &hdl ) {
		hdl = CreateFileMapping( hFile, 0, PAGE_READWRITE, 0, (DWORD)s, 0 );
		if ( hdl == 0 )
			return false;
		p = MapViewOfFile( hdl, FILE_MAP_ALL_ACCESS, 0, 0, s);
		if ( p == 0 ) {
			CloseHandle( hdl );
			return false;
		}
		return true;
	}

	static void unmapFile( HANDLE h, void *p ) {
		UnmapViewOfFile( p );
		CloseHandle( h );
	}
};

template<class T>
class SCPFileQueue : DevIONonCopiable {

	typedef DevIOSharedPtr<SCPFileMapping> SCPFileMappingPtr;
	typedef std::set<std::string> FileSet;
	std::string name;
	std::string directory;
	std::string currentInputFile;
	HANDLE hCurrentInputFile;
	std::string currentOutputFile;
	HANDLE hCurrentOutputFile;

	SCPFileMappingPtr outFileMapping;
	size_t outIndex;
	size_t outIndex2;
	SCPFileMappingPtr inFileMapping;
	size_t inIndex;

	FileSet files;
	unsigned short counter;

public:
	SCPFileQueue( const std::string &root, const std::string &h, unsigned short p )
		: hCurrentInputFile( INVALID_HANDLE_VALUE )
		, hCurrentOutputFile(INVALID_HANDLE_VALUE)
		, inIndex( SCP_QUEUE_SIZE )
		, outIndex( SCP_QUEUE_SIZE )
		, outIndex2( SCP_QUEUE_SIZE )
		, counter( 0 )
	{
		std::ostringstream oss;
		oss << h << "_" << p;
		name = oss.str();
		directory = root + "/" + name;
		files = enumerateDirectory( directory );
	}
	~SCPFileQueue() {
		inFileMapping.reset();
		outFileMapping.reset();
		if ( hCurrentInputFile != INVALID_HANDLE_VALUE )
			CloseHandle( hCurrentInputFile );
		if ( hCurrentOutputFile != INVALID_HANDLE_VALUE )
			CloseHandle( hCurrentOutputFile );
	}
	bool hasFiles() const {
		return files.size() != 0;
	}
	bool saveData( T &d ) {
		if ( inIndex == SCP_QUEUE_SIZE ) {
			if ( hCurrentInputFile != INVALID_HANDLE_VALUE ) {
				CloseHandle( hCurrentInputFile );
				hCurrentInputFile = INVALID_HANDLE_VALUE;
			}
			std::ostringstream oss;
			oss << time(0) << "." << std::setfill( '0' ) << std::setw( 4 ) << (counter++) << ".dat";
			currentInputFile = oss.str();
			hCurrentInputFile = createBlankFile( directory, currentInputFile, SCP_QUEUE_SIZE * sizeof(T) );
			files.insert( currentInputFile );
			if ( hCurrentInputFile != INVALID_HANDLE_VALUE ) {
				inFileMapping.reset( new SCPFileMapping( hCurrentInputFile, SCP_QUEUE_SIZE * sizeof(T) ) );
				if ( !*inFileMapping )
					return false;
				inIndex = 0;
			} else {
				return false;
			}
		}
		void *p = *inFileMapping;
		((T*)p)[ inIndex ] = d;
		inIndex += 1;
		if ( inIndex == SCP_QUEUE_SIZE ) {
			inFileMapping.reset();
		}
		return true;
	}

	std::string getName() const {
		return name;
	}

	std::string getNextData( const std::string &id ) {
		std::string msg;
		if ( outIndex == SCP_QUEUE_SIZE ) {
			outFileMapping.reset();
			if ( !currentOutputFile.empty() ) {
				if ( currentOutputFile == currentInputFile ) {
					hCurrentOutputFile = hCurrentInputFile;
					hCurrentInputFile = INVALID_HANDLE_VALUE;
				}
				CloseHandle( hCurrentOutputFile );
				DeleteFile( ( directory + "/" + currentOutputFile ).c_str() );
				DWORD err = GetLastError();
				hCurrentOutputFile = INVALID_HANDLE_VALUE;
				currentOutputFile = "";
			}

			if ( files.size() != 0 ) {
				currentOutputFile = *files.begin();
				if ( currentOutputFile == currentInputFile ) {
					outFileMapping = inFileMapping;
					outIndex = 0;
					outIndex2 = 0;
				} else {
					hCurrentOutputFile = CreateFile( ( directory + "/" + currentOutputFile ).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 );
					if ( hCurrentOutputFile != INVALID_HANDLE_VALUE ) {
						outFileMapping.reset( new SCPFileMapping( hCurrentOutputFile, SCP_QUEUE_SIZE * sizeof(T) ) );
						outIndex = 0;
						outIndex2 = 0;
					}
				}
				files.erase( files.begin() );
			}
		}
		if ( !outFileMapping.get() )
			return "";

		std::map<std::string,std::string> dataIndex;
		void *p = *outFileMapping;
		size_t msglen = 57;
		while ( outIndex2 != SCP_QUEUE_SIZE && msglen < 64000 && ( outFileMapping.get() != inFileMapping.get() || outIndex2 < inIndex ) ) {

			T &r = ((T*)p)[ outIndex2 ];
			if ( r.flag == 0xffff ) {
				boost::crc_basic<16> crc_ccitt1( 0x1021, 0xFFFF, 0, false, false );
				crc_ccitt1.process_bytes( ((char *)&r) + sizeof r.flag, offsetof(T,crc) - sizeof r.flag );
				if ( r.crc != crc_ccitt1.checksum() ) {
					r.flag = 0;
					archiveMgr->trace( "Mauvais CRC vers ", getName() );
				}
			}
			if ( outIndex == outIndex2 && r.flag == 0 ) {
				++outIndex2;
				outIndex = outIndex2;
			} else if ( r.flag == 0 ) {
				break;
			} else {
				if ( dataIndex[ r.equipment ].empty() ) {
					msglen += 35 + strlen( r.equipment );
				}
				std::string d = r.serializeData();
				if ( msglen + d.length() > 64000 )
					break;
				dataIndex[ r.equipment ] += d;
				msglen += d.length();
				++outIndex2;
			}
		}

		if ( outIndex != outIndex2 ) {
			std::ostringstream oss;

			oss << SCPFileRecord::serializeHistoOpen( id );
			for ( std::map<std::string,std::string>::const_iterator ii = dataIndex.begin(); ii != dataIndex.end(); ++ii ) {
				oss << SCPFileRecord::serializeEqOpen( ii->first );
				oss << ii->second;
				oss << SCPFileRecord::serializeEqClose();
			}
			oss << SCPFileRecord::serializeHistoClose();
			msg = oss.str();
		}
		return msg;
	}

	void markSent() {
		void *p = *outFileMapping;
		for ( size_t i = outIndex; i < outIndex2; ++i ) {
			T &r = ((T*)p)[ i ];
			r.flag = 0;
		}
		outIndex = outIndex2;
	}

private:
	static FileSet enumerateDirectory( const std::string &d ) {
		FileSet l;
		DWORD err = 0;
		WIN32_FIND_DATA fsd;
		HANDLE h = FindFirstFile( ( d + "/*.dat" ).c_str(), &fsd );
		if ( h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_FILE_NOT_FOUND ) {
			createDirectory( d );
			h = FindFirstFile( d.c_str(), &fsd );
		}
		if ( h != INVALID_HANDLE_VALUE ) {
			BOOL ok = TRUE;
			while ( ok ) {
				if ( fsd.dwFileAttributes & ~FILE_ATTRIBUTE_DIRECTORY ) {
					l.insert( fsd.cFileName );
				}

				ok = FindNextFile( h, &fsd );
			}
			FindClose( h );
		} else {
			err = GetLastError();
		}
		return l;
	}

	static HANDLE createBlankFile( const std::string &d, const std::string &f, size_t s ) {
		HANDLE hFile = CreateFile( (d + "/" + f ).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, 0 );
		if ( hFile == INVALID_HANDLE_VALUE ) {
			createDirectory( d );
			hFile = CreateFile( (d + "/" + f ).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, 0 );
		}
		if ( hFile != INVALID_HANDLE_VALUE ) {
			SetFilePointer( hFile, (LONG)(s-1), 0, FILE_BEGIN );
			DWORD dBytesWritten;
			WriteFile (hFile, "\0", 1, &dBytesWritten, NULL);
		}
		return hFile;
	}

	static BOOL createDirectory( std::string d ) {
		if ( !CreateDirectory( d.c_str(), 0 ) ) {
			size_t p = d.find_last_of( "\\/" );
			if ( p == std::string::npos )
				return FALSE;
			if ( createDirectory( d.substr( 0, p ) ) )
				return CreateDirectory( d.c_str(), 0 );
		}
		return TRUE;
	}
};

template<class T>
class SCPQueue : DevIONonCopiable {

	std::string host;
	std::string idMsgSent;
	std::string idNextMsg;
	std::string nextMsg;
	unsigned short port;
	SCPFileQueue<T> queue;
	SOCKET sk;
	volatile bool connected;
	DevIOMutex mutex;
	clock_t lastTry;
	unsigned short counter;
	int timeOutResponse;

public:
	SCPQueue( const std::string &root, const std::string &h, unsigned short p, int to )
		: host( h )
		, port( p )
		, queue( root, h, p )
		, connected( false )
		, sk( -1 )
		, lastTry( 0 )
		, counter( 0 )
		, timeOutResponse( to )
	{
		archiveMgr->trace( "Creation de ", queue.getName() );
	}

	~SCPQueue() {
		if ( sk != -1 )
			closesocket( sk );
	}

	void init() {
	}

	void send( SCPFileRecord &r ) {
		DevIOScopedLock lck( mutex );
		queue.saveData( r );
	}

	clock_t timeout() const {
		return ( clock() - lastTry ) * 1000 / CLOCKS_PER_SEC;
	}

	SOCKET getSocketForRead() {
		if ( !connected && sk == -1 ) {
			lastTry = clock();
			sk = socket(AF_INET, SOCK_STREAM, 0);
			if ( sk == -1 ) {
				int a = WSAGetLastError();
				// Problème avec les sockets
				return sk;
			}
			DWORD optval = 1;
			ioctlsocket(sk, FIONBIO, &optval);
			ADDRINFOA info, *result;
			std::ostringstream oss;
			oss << port;
			memset( &info, 0, sizeof info );
			info.ai_family = AF_INET;
			info.ai_socktype = SOCK_STREAM;
			info.ai_protocol = IPPROTO_TCP;
			if ( getaddrinfo( host.c_str(), oss.str().c_str(), &info, &result ) == 0 &&
				connect( sk, result->ai_addr, (int)result->ai_addrlen ) == 0 ) {
				connected = true;
				archiveMgr->trace( "Connexion de ", queue.getName() );
			}
		} else if ( !connected && timeout() > timeOutResponse ) {
			closesocket( sk );
			sk = -1;
		}
		return sk;
	}
	SOCKET getSocketForWrite() {
		if ( !connected )
			return sk;

		if ( !nextMsg.empty() && timeout() <= timeOutResponse )
			return -1;

		if ( nextMsg.empty() ) {
			DevIOScopedLock lck( mutex );
			std::string id = getId();
			idNextMsg = id;
			nextMsg = queue.getNextData( id );
		}
		if ( nextMsg.empty() ) {
			return -1;
		}
		return sk;
	}
	SOCKET getSocket() const {
		return sk;
	}
	bool canConnect() const {
		if ( connected )
			return true;
		return timeout() > timeOutResponse;
	}
	std::string getId() {
		std::ostringstream oss;
		oss << time(0) << "." << std::setfill( '0' ) << std::setw( 4 ) << (counter++);
		return oss.str();
	}
	void setReadable() {
		char buffer[65000];
		int r = ::recv( sk, buffer, sizeof buffer, 0 );
		if ( r <= 0 ) {
			closesocket( sk );
			sk = -1;
			connected = false;
			idMsgSent = ""; // Le message est peut-être resté coincé dans le tuyau
			archiveMgr->trace( "Deconnexion de ", queue.getName() );
		} else if ( r > 0 ) {
			char *p = strstr( buffer, "<HISTO " );
			if ( p ) {
				char *p2 = strstr( p, "id=\"" );
				char *p3 = strstr( p, ">" );
				if ( p2 < p3 ) {
					char *p4 = strstr( p2+4, "\"" );
					std::string id( p2+4, p4 );
					if ( id == idMsgSent ) {
						if (archiveMgr->log)
							archiveMgr->trace( "Réception de l'acquittement du message ", id + " (" + queue.getName() + ")" );
						idMsgSent = "";
						nextMsg = "";
						queue.markSent();
						setWriteable();
					}
				}
			}
		}
	}
	void setWriteable() {
		if ( !connected )
			archiveMgr->trace( "Connexion de ", queue.getName() );
		connected = true;

		DevIOScopedLock lck( mutex );
		if ( !idMsgSent.empty() )
			return;
		if ( !nextMsg.empty() ) {
			idMsgSent = idNextMsg;
			::send( sk, nextMsg.c_str(), (int)nextMsg.length(), 0 );
			if (archiveMgr->log)
				archiveMgr->trace( "Emission du message ", idMsgSent + " (" + queue.getName() + ")" );
			lastTry = clock();
		}
	}
	void setTimeout() {
		if ( lastTry == 0 )
			return;

		if ( ( idMsgSent.empty() || timeout() > timeOutResponse ) && connected ) {
			if (!idMsgSent.empty())
				archiveMgr->trace( queue.getName(), "Timeout sur message ", idMsgSent );

			idMsgSent = "";
			setWriteable();
		}
	}
};

class SCPArchive {

	typedef SCPQueue<SCPFileRecord> MyQueue;

	// Répertoire de base de la persistance
	std::string dir;

	struct Client {
		std::string ipAddress;
		unsigned short port;
		bool only;
		std::set<std::string> equipments;
		DevIOSharedPtr<MyQueue> queue;
	};

	static Client make_client(const std::string &i, unsigned short p) { Client c; c.ipAddress = i; c.port = p; c.only = false; return c; }

	// Clients à surveiller
	typedef std::vector<Client> ClientList;
	ClientList clients;

	// Thread de surveillance
	volatile DevIO::kit::Thread socketMonitoringThread;
	volatile bool endThread;

	std::ofstream trfs;
	DevIOMutex mutexTraces;

public:
	SCPArchive() : log(false) {}
	~SCPArchive() {}

	bool log;

	void decodeClientClause(const std::string &client) {
		size_t pos;
		std::string ipAddress = client,
					eqClause = "";

		if ((pos = client.find('|')) != std::string::npos)
		{
			ipAddress.erase(pos);
			eqClause = client.substr(pos + 1);
		}
		pos = ipAddress.find( ':' );
		if ( pos != std::string::npos )
		{
			std::istringstream iss( ipAddress.substr( pos + 1 ) );
			unsigned short port;
			iss >> port;
			if ( !iss.fail() )
			{
				if (eqClause.empty())
					clients.push_back( make_client( ipAddress.substr( 0, pos ), port ) );
				else
				{
					bool only;
					if ((only = (eqClause.substr(0, 5) == "ONLY:")) || eqClause.substr(0, 8) == "EXCLUDE:")
					{
						clients.push_back( make_client( client.substr( 0, pos ), port ) );

						clients.back().only = only;
						eqClause.erase(0, only ? 5 : 8);
						std::string eqt;
						while (!eqClause.empty())
						{
							pos = eqClause.find(',');
							if (pos != std::string::npos)
							{
								eqt = eqClause.substr(0, pos);
								eqClause.erase(0, pos + 1);
							}
							else
							{
								eqt = eqClause;
								eqClause = "";
							}
							clients.back().equipments.insert(eqt);
						}
					}
				}
			}
		}
	}

	USHORT init( const char *pathBin ) {
		endThread = false;
		std::string iniPath = pathBin ? pathBin : "";
		if ( !iniPath.empty() )
			iniPath += "\\";
		iniPath += "DevIOArchivesSCP.ini";


		std::ifstream ifini( iniPath.c_str() );
		std::string line;
		int timeout = 10000;
		while ( std::getline( ifini, line ) )
		{
			if ( line.find( "LOG=" ) == 0 )
			{
				log = !line.substr( 4 ).empty() && line[4] != '0';
			}
			else if ( line.find( "DIR=" ) == 0 )
			{
				dir = line.substr( 4 );
			}
			else if ( line.find( "TIMEOUT=" ) == 0 )
			{
				timeout = atoi( line.substr( 8 ).c_str() );
			}
			else if ( line.find( "CLIENT=" ) == 0 )
			{
				std::string client = line.substr( 7 );
				decodeClientClause(client);
			}
		}

		if ( dir.empty() || clients.size() == 0 )
			return DEVIO_NO_OK;

		for ( ClientList::iterator ii = clients.begin(); ii != clients.end(); ++ii ) {
			MyQueue *q = new MyQueue( dir, ii->ipAddress, ii->port, timeout );
			ii->queue.reset(q);
		}

		socketMonitoringThread.start( this, &SCPArchive::socketMonitoring );

		return DEVIO_OK;
	}

	void stop() {
		endThread = true;
	}

	void send( SCPFileRecord &r ) {
		for ( ClientList::iterator ii = clients.begin(); ii != clients.end(); ++ii ) {
			if (ii->only && ii->equipments.find(r.equipment) == ii->equipments.end())
				continue;
			else if (!ii->only && ii->equipments.find(r.equipment) != ii->equipments.end())
				continue;

			ii->queue->send( r );
		}
	}

	DWORD socketMonitoring(LPVOID unused) {
		WSADATA	wsaData;
		WSAStartup( MAKEWORD(2,2), &wsaData );

		while ( !endThread ) {
			fd_set readfds, writefds, exceptfds;
			FD_ZERO( &readfds );
			FD_ZERO( &writefds );
			FD_ZERO( &exceptfds );

			for ( ClientList::iterator ii = clients.begin(); ii != clients.end(); ++ii ) {
				if ( ii->queue->canConnect() ) {
					FD_SET( ii->queue->getSocketForRead(), &readfds );
					SOCKET s = ii->queue->getSocketForWrite();
					if ( s != -1 ) {
						FD_SET( s, &writefds );
					}
					FD_SET( ii->queue->getSocket(), &exceptfds );
				}
			}
			TIMEVAL timeout, *pTimeout = 0;
			timeout.tv_sec = 1;
			timeout.tv_usec = 0;
			int retval = select( 0, &readfds, &writefds, &exceptfds, &timeout );
			if ( retval < 0 ) {
				Sleep( 1000 );
			} else if ( retval == 0 ) {
				// Timeout
				for ( ClientList::iterator ii = clients.begin(); ii != clients.end(); ++ii ) {
					ii->queue->setTimeout();
				}
			} else {
				while ( retval > 0 ) {
					bool next = false;
					for ( ClientList::iterator ii = clients.begin(); ii != clients.end(); ++ii ) {
						if ( FD_ISSET( ii->queue->getSocket(), &readfds ) ) {
							ii->queue->setReadable();
							next = true;
						} else if ( FD_ISSET( ii->queue->getSocket(), &writefds ) ) {
							ii->queue->setWriteable();
							next = true;
						} else if ( FD_ISSET( ii->queue->getSocket(), &exceptfds ) ) {
							next = true;
						}
						ii->queue->setTimeout();
						if ( next )
							break;
					}
					retval -= 1;
				}
			}
		}
		SCPArchive::trace( "Arrêt des traitements" );
		return 0;
	}

	void initTraces( const char *p ) {
		CHAR achRepDevIoTraces[ MAX_PATH ];
		CHAR achPathLog[MAX_PATH + 1];
		time_t lTime;
		time( &lTime );
		if (p) {
			DevioSetGetPathSameLevel( (char *)p, DEVIO_PATH_LOG, achPathLog );
			sprintf( achRepDevIoTraces,"%s\\DevioArchivesSCP%ld.log", achPathLog, static_cast<ULONG>(lTime) );
		} else {
			sprintf( achRepDevIoTraces,"DevioArchivesSCP%ld.log", static_cast<ULONG>(lTime));
		}
		trfs.open( achRepDevIoTraces );
		trace( "Creation du fichier de trace" );
	}

	std::string timestamp() {
		struct timeb sFTime;
		ftime(&sFTime);
		struct tm *psTime = localtime(&sFTime.time);

		char acTime[50];
		sprintf(acTime,"%02u/%02u %02u:%02u:%02u %03u|",
					psTime->tm_mday,psTime->tm_mon+1,
					psTime->tm_hour,psTime->tm_min,psTime->tm_sec,sFTime.millitm);
		return std::string(acTime);
	}

	void trace( const char *st ) {
		DevIOScopedLock lck( mutexTraces );
		trfs << timestamp() << " " << st << std::endl;
	}

	 void trace( const char *st1, const std::string &st2 ) {
		DevIOScopedLock lck( mutexTraces );
		trfs << timestamp() << " " << st1 << st2 << std::endl;
	}

	void trace( const std::string &st ) {
		DevIOScopedLock lck( mutexTraces );
		trfs << timestamp() << " " << st << std::endl;
	}

	void trace( const std::string &st, const char *st1, const std::string &st2 ) {
		DevIOScopedLock lck( mutexTraces );
		trfs << timestamp() << " " << st << ": " << st1 << st2 << std::endl;
	}
};

SCPArchive *archiveMgr = 0;

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin,
											 PSZ pszDevIOPathFileDvo,
											 PSZ pcArguments)
{
bool v = 0;
while ( v ) {
	Sleep( 100 );
}

	archiveMgr = new SCPArchive;
	archiveMgr->initTraces( pszDevIOPathFileBin );
	return archiveMgr->init( pszDevIOPathFileBin );
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
	archiveMgr->stop();
	return DEVIO_OK;
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
											   _DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sPhysicalValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters,
											 USHORT usTypeRecord)
{
	if ( usTypeRecord != 1 && usTypeRecord != 2 )
		return DEVIO_OK;

	if (std::string("REAL_TIME") == pszDescription)
		return DEVIO_OK;

	std::string name = pszName;

	size_t found1 = name.find(':');
	size_t found2 = std::string::npos;
	if (found1 != std::string::npos)
		found2 = name.rfind(':');

	if (found1 == std::string::npos) // Equipment or Channel
		return DEVIO_OK;

	SCPFileRecord record;
	record.flag = 0xffff;
	strcpy( record.equipment, name.substr(0, found1).c_str() );
	strcpy( record.mnemo, name.substr(found2 + 1).c_str() );
	record.type = usType;
	record.state = usState;
	record.value = sPhysicalValue;
	record.time = sDevioTime;
	boost::crc_basic<16> crc_ccitt1( 0x1021, 0xFFFF, 0, false, false );
	crc_ccitt1.process_bytes( ((char *)&record) + sizeof record.flag, offsetof(SCPFileRecord,crc) - sizeof record.flag );
	record.crc = crc_ccitt1.checksum();

	archiveMgr->send( record );

	return DEVIO_OK;
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters)
{
	return DEVIO_NO_OK;
}
