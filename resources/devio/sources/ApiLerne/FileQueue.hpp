#pragma warning( disable: 4786 4275 4042 4800 )

#ifndef DevIoFileQueue_hpp
#define DevIoFileQueue_hpp


#include <boost/crc.hpp>      // for boost::crc_basic, boost::augmented_crc
#include <boost/cstdint.hpp>  // for boost::uint16_t

#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <ctime>
#include <iomanip> 

typedef USHORT (*LogMsg) (PSZ pszFunction,PSZ pszFormat,...); 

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
		hdl = CreateFileMapping( hFile, 0, PAGE_READWRITE, 0, s, 0 );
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
class SCPFileQueue {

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
	LogMsg pLogMsg;
	FileSet files;
	unsigned short counter;

public:
	SCPFileQueue( const std::string &root, const std::string &h, unsigned short p, LogMsg aLogMsg )
		: hCurrentInputFile( (HANDLE)0xffffffff )
		, hCurrentOutputFile( (HANDLE)0xffffffff )
		, inIndex( SCP_QUEUE_SIZE )
		, outIndex( SCP_QUEUE_SIZE )
		, outIndex2( SCP_QUEUE_SIZE )
		, counter( 0 )
		, pLogMsg(aLogMsg)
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

	PVOID getNextData( ) {
		PVOID pvData=NULL; 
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
			return NULL;

		std::map<std::string,std::string> dataIndex;
		void *p = *outFileMapping;
		while ( outIndex2 != SCP_QUEUE_SIZE  && ( outFileMapping.get() != inFileMapping.get() || outIndex2 < inIndex ) ) {

			T &r = ((T*)p)[ outIndex2 ];
			if ( r.flag == 0xffff ) {
				boost::crc_basic<16> crc_ccitt1( 0x1021, 0xFFFF, 0, false, false );
				crc_ccitt1.process_bytes( ((char *)&r) + sizeof r.flag, r.length() );
				if ( r.crc != crc_ccitt1.checksum() ) {
					r.flag = 0;
					if(pLogMsg)
						pLogMsg("DevioLerneFront getNextData","Error checksum file %s//%s line %d",directory.c_str(),currentOutputFile.c_str(),outIndex2);
				}
			}
			if ( outIndex == outIndex2 && r.flag == 0 ) {
				++outIndex2;
				outIndex = outIndex2;
			} else if ( r.flag == 0 ) {
				break;
			} else {
				pvData = &(r.msgLerne);
				++outIndex2;
				break;
			}
		}
		return pvData;

		
		
	}

	void markSent() {
		void *p = *outFileMapping;
		for ( int i = outIndex; i < static_cast<int>(outIndex2); ++i ) {
			T &r = ((T*)p)[ i ];
			r.flag = 0;
		}
		outIndex = outIndex2;
	}
	void markErrorSent() {	
		outIndex2 = outIndex;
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
			SetFilePointer( hFile, s-1, 0, FILE_BEGIN );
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
#endif /* DevIoFileQueue_hpp */