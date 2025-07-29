
#pragma warning( disable: 4786 4503 )

#define _DEVIO_ARCHIVES_DB_


/****************************************************************************
	Liste des includes
****************************************************************************/

// includes Windows
#include <windows.h>
//#include <stdlib.h>
#include <stdio.h>
//#include <string.h>
#include <io.h>
#include <ctime>
#include <fstream>
#include <math.h>
#include <float.h>


//#include <sys\types.h>
//#include <sys\stat.h>

// includes des produits
#include "DevIOCreateThread.h"
extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
}
#include "DevIO.h"		// DEVIO

// includes globals du projet
#include <Odbcinst.h>
#include <Odbcss.h>
//#include <Odbcver.h>

#include <sql.h>
#include <sqlext.h>
#include <list>
#include <iterator>
#include <map>
#include <sstream>


#include "DevioArchives.h"
#include "DevIOKitScrambleText.h"

#include <boost/format.hpp>
#include <boost/shared_array.hpp>
#include <boost/regex.hpp>

// include propres au projet
#include "DevioArchiveODBC.h"

#define MAX_BYTE_LINE 1024

#define TAG_BASE			"BASE:"
#define TAG_USER			"USER:"
#define TAG_PWD				"PWD:"
#define TAG_HISTO_TABLE		"HISTO_TABLE(_([0-9]+))?\\:(.*)"
#define TAG_REAL_TIME_TABLE	"REAL_TIME_TABLE(_([0-9]+))?\\:(.*)"
#define TAG_HISTO_TABLE_REJ	"HISTO_TABLE_REJECTED:"
#define TAG_RT_LIVE_TABLE	"RT_LIVE_TABLE:"
#define TAG_DATE_FORMAT		"DATE_FORMAT:"
#define TAG_INSERT_REQUEST	"INSERT_REQUEST:"
#define TAG_UPDATE_REQUEST	"UPDATE_REQUEST:"
#define TAG_ARGUMENT		"ARGUMENT:"
#define TAG_PERFORMANCE		"PERFORMANCE:"
#define TAG_BULK_MODE		"BULK_MODE:"
#define TAG_BULK_BATCH_SIZE	"BULK_BATCH_SIZE:"
#define TAG_BULK_REQUEST	"BULK_REQUEST:"
#define TAG_BULK_TABLENAME	"BULK_TABLENAME:"
#define TAG_BIND_COLUMN		"BIND_COLUMN_([1-9][0-9]*)\\:(.*)"
#define TAG_MAP_SQL_TYPE	"MAP_SQL_TYPE:"
#define TAG_MULTI_MODE		"MULTI_MODE:"
#define TAG_MULTI_BATCH_SIZE "MULTI_BATCH_SIZE:"

#define OBJ_DATA_LEN 255

boost::regex reTagHistoTable(TAG_HISTO_TABLE);
boost::regex reTagRTHistoTable(TAG_REAL_TIME_TABLE);
boost::regex reTagBindColumn(TAG_BIND_COLUMN);


struct ColumnBindingBase {
	typedef boost::shared_ptr<ColumnBindingBase> Ptr;
	ColumnBindingBase() {}
	ColumnBindingBase(SQLSMALLINT t, const std::string& d, SQLUSMALLINT i) : type(t), desc(d), devioField(0), index(i) {
		boost::regex re("%([0-9]+)%");
		boost::cmatch mr;
		if ( boost::regex_match( (PSZ)desc.c_str(), mr, re ) ) {
			devioField = atoi(mr.str(1).c_str());
		}
	}
	ColumnBindingBase(const ColumnBindingBase& r)
		: indicators(new SQLLEN[batchSize]), type(r.type), desc(r.desc), devioField(r.devioField), index(r.index) {}
	virtual ~ColumnBindingBase() {}
	virtual ColumnBindingBase* clone() const = 0;
	virtual SQLPOINTER getDataArray() = 0;
	virtual SQLLEN getDataSize() = 0;
	virtual void setDataElementFromString(size_t i, const char* e) = 0;
	virtual void setDataElementFromTime(size_t i, const struct tm* e, USHORT ms) = 0;
	static ColumnBindingBase* create(const std::string& d, SQLUSMALLINT i);
	SQLRETURN bind(SQLHSTMT hstmt) {
		return SQLBindCol(hstmt, index, type, getDataArray(), getDataSize(), indicators.get());
	}
	void ignore(size_t i) { indicators[i] = SQL_IGNORE; }

	boost::shared_array<SQLLEN> indicators;
	std::string desc;
	SQLSMALLINT type;
	int devioField;
	SQLUSMALLINT index;
	static size_t batchSize;
};
typedef std::vector<ColumnBindingBase::Ptr> ColumnList;

template<class T>
struct ColumnBinding : public ColumnBindingBase {
	ColumnBinding<T>() {}
	ColumnBinding<T>(SQLSMALLINT t, const std::string& d, SQLUSMALLINT i, size_t s = 1) : ColumnBindingBase(t, d, i), size(s) {}
	ColumnBinding<T>(const ColumnBinding<T>& r) : ColumnBindingBase(r), values(new T[r.size * batchSize]), size(r.size) {}
	virtual ColumnBindingBase* clone() const { return new ColumnBinding<T>(*this); }
	virtual SQLPOINTER getDataArray() { return values.get(); }
	virtual SQLLEN getDataSize() { return sizeof T; }
	T* getDataElement(size_t i) { return values[i]; }
	void setDataElement(size_t i, T* e) { values[i] = *e; indicators[i] = sizeof T; }
	virtual void setDataElementFromString(size_t i, const char* e) {
		char* pt = 0;
		long vi = strtol(e, &pt, 0);
		T v = (T)vi;
		setDataElement(i, &v);
	}
	virtual void setDataElementFromTime(size_t i, const struct tm* e, USHORT ms) {}

	boost::shared_array<T> values;
	size_t size;
};
SQLLEN ColumnBinding<SQLCHAR>::getDataSize() { return size; }
SQLCHAR* ColumnBinding<SQLCHAR>::getDataElement(size_t i) { return &values[i*size]; }
void ColumnBinding<SQLCHAR>::setDataElement(size_t i, SQLCHAR* e) {
	if (e == 0)
		indicators[i] = SQL_NULL_DATA;
	else
	{
		strncpy((PSTR)&values[i*size], (PSTR)e, size);
		indicators[i] = strlen((PSTR)e);
		if (indicators[i] == 0)
			indicators[i] = SQL_NULL_DATA;
	}
}
void ColumnBinding<SQLCHAR>::setDataElementFromString(size_t i, const char* e) {
	setDataElement(i, (SQLCHAR*)e);
}
void ColumnBinding<SQL_TIMESTAMP_STRUCT>::setDataElementFromString(size_t i, const char* e) {
}
void ColumnBinding<SQL_TIME_STRUCT>::setDataElementFromString(size_t i, const char* e) {
}
void ColumnBinding<SQL_DATE_STRUCT>::setDataElementFromString(size_t i, const char* e) {
}
void ColumnBinding<SQLGUID>::setDataElementFromString(size_t i, const char* e) {
	if (e == 0) {
		indicators[i] = SQL_NULL_DATA;
		return;
	}

	SQLGUID& elt = values[i];
	std::string val = e;
	if (val.empty()) {
		indicators[i] = SQL_NULL_DATA;
		return;
	}
	size_t p;
	while (!val.empty() && (p = val.find('-')) != std::string::npos)
		val.erase(p,1);
	val += "00000000000000000000000000000000";
	std::string d1 = val.substr(0,8),
				d2 = val.substr(8,4),
				d3 = val.substr(12,4),
				d4 = val.substr(16,16);
	elt.Data1 = strtoul(d1.c_str(), 0, 16);
	elt.Data2 = strtoul(d2.c_str(), 0, 16);
	elt.Data3 = strtoul(d3.c_str(), 0, 16);
	for (int j = 0; j < 8; ++j)
		elt.Data4[j] = strtoul(d4.substr(j*2,2).c_str(), 0, 16);
	indicators[i] = sizeof SQLGUID;
}
void ColumnBinding<SQLDOUBLE>::setDataElementFromString(size_t i, const char* e) {
	char* pt = 0;
	double vi = strtod(e, &pt);
	SQLDOUBLE v = (SQLDOUBLE)vi;
	setDataElement(i, &v);
}
void ColumnBinding<SQL_TIMESTAMP_STRUCT>::setDataElementFromTime(size_t i, const struct tm* e, USHORT ms) {
	SQL_TIMESTAMP_STRUCT& elt = values[i];
	elt.year = e->tm_year + 1900;
	elt.month = e->tm_mon + 1;
	elt.day = e->tm_mday;
	elt.hour = e->tm_hour;
	elt.minute = e->tm_min;
	elt.second = e->tm_sec;
	elt.fraction = ms * 1000000;
	indicators[i] = sizeof SQL_TIMESTAMP_STRUCT;
}
void ColumnBinding<SQL_TIME_STRUCT>::setDataElementFromTime(size_t i, const struct tm* e, USHORT ms) {
	SQL_TIME_STRUCT& elt = values[i];
	elt.hour = e->tm_hour;
	elt.minute = e->tm_min;
	elt.second = e->tm_sec;
	indicators[i] = sizeof SQL_TIME_STRUCT;
}
void ColumnBinding<SQL_DATE_STRUCT>::setDataElementFromTime(size_t i, const struct tm* e, USHORT ms) {
	SQL_DATE_STRUCT& elt = values[i];
	elt.year = e->tm_year + 1900;
	elt.month = e->tm_mon + 1;
	elt.day = e->tm_mday;
	indicators[i] = sizeof SQL_DATE_STRUCT;
}

typedef std::map<std::string, SQLSMALLINT> StringToTypeMap;
StringToTypeMap stringToTypeMap;
StringToTypeMap::value_type stringToTypeMapInit[] = {
	StringToTypeMap::value_type("CHAR", SQL_C_CHAR),
	StringToTypeMap::value_type("VARCHAR", SQL_C_CHAR),
	StringToTypeMap::value_type("DECIMAL", SQL_C_CHAR),
	StringToTypeMap::value_type("NUMERIC", SQL_C_CHAR),
	StringToTypeMap::value_type("INTEGER", SQL_C_LONG),
	StringToTypeMap::value_type("SMALLINT", SQL_C_SHORT),
	StringToTypeMap::value_type("REAL", SQL_C_FLOAT),
	StringToTypeMap::value_type("FLOAT", SQL_C_DOUBLE),
	StringToTypeMap::value_type("DOUBLE", SQL_C_DOUBLE),
	StringToTypeMap::value_type("SIGNED BIGINT", SQL_C_SBIGINT),
	StringToTypeMap::value_type("UNSIGNED BIGINT", SQL_C_UBIGINT),
	StringToTypeMap::value_type("SIGNED INTEGER", SQL_C_SLONG),
	StringToTypeMap::value_type("SIGNED SMALLINT", SQL_C_SSHORT),
	StringToTypeMap::value_type("SIGNED TINYINT", SQL_C_STINYINT),
	StringToTypeMap::value_type("UNSIGNED INTEGER", SQL_C_ULONG),
	StringToTypeMap::value_type("UNSIGNED SMALLINT", SQL_C_USHORT),
	StringToTypeMap::value_type("UNSIGNED TINYINT", SQL_C_UTINYINT),
	StringToTypeMap::value_type("TIMESTAMP", SQL_C_TIMESTAMP),
	StringToTypeMap::value_type("DATE", SQL_C_DATE),
	StringToTypeMap::value_type("TIME", SQL_C_TIME),
	StringToTypeMap::value_type("GUID", SQL_C_GUID),
};

size_t ColumnBindingBase::batchSize = 10000;

ColumnBindingBase* ColumnBindingBase::create(const std::string& d, SQLUSMALLINT i)
{
	size_t p = d.find(';');
	if (p == std::string::npos)
		return 0;

	std::string type = d.substr(0, p);
	if (stringToTypeMap.empty())
		stringToTypeMap.insert(stringToTypeMapInit, stringToTypeMapInit + (sizeof stringToTypeMapInit / sizeof stringToTypeMapInit[0]));

	std::string desc = d.substr(p+1);

	int length;
	boost::regex re("([A-Z ]+)\\[([0-9]+)\\]");
	boost::cmatch mr;
	if ( boost::regex_match( (PSZ)type.c_str(), mr, re ) ) {
		length = atoi(mr.str(2).c_str());
		type = mr.str(1);
	}

	StringToTypeMap::const_iterator ii = stringToTypeMap.find(type);
	if (ii == stringToTypeMap.end())
		return 0;

	switch (ii->second)
	{
	case SQL_C_CHAR: return new ColumnBinding<SQLCHAR>(ii->second, desc, i, length);
	case SQL_C_LONG: return new ColumnBinding<SQLINTEGER>(ii->second, desc, i);
	case SQL_C_SHORT: return new ColumnBinding<SQLSMALLINT>(ii->second, desc, i);
	case SQL_C_ULONG: return new ColumnBinding<SQLUINTEGER>(ii->second, desc, i);
	case SQL_C_SBIGINT: return new ColumnBinding<SQLINTEGER>(ii->second, desc, i);
	case SQL_C_UBIGINT: return new ColumnBinding<SQLUINTEGER>(ii->second, desc, i);
	case SQL_C_SSHORT: return new ColumnBinding<SQLSMALLINT>(ii->second, desc, i);
	case SQL_C_USHORT: return new ColumnBinding<SQLUSMALLINT>(ii->second, desc, i);
	case SQL_C_STINYINT: return new ColumnBinding<SQLSMALLINT>(ii->second, desc, i);
	case SQL_C_UTINYINT: return new ColumnBinding<SQLUSMALLINT>(ii->second, desc, i);
	case SQL_C_FLOAT: return new ColumnBinding<SQLFLOAT>(ii->second, desc, i);
	case SQL_C_DOUBLE: return new ColumnBinding<SQLDOUBLE>(ii->second, desc, i);
	case SQL_C_TIMESTAMP: return new ColumnBinding<SQL_TIMESTAMP_STRUCT>(ii->second, desc, i);
	case SQL_C_TIME: return new ColumnBinding<SQL_TIME_STRUCT>(ii->second, desc, i);
	case SQL_C_DATE: return new ColumnBinding<SQL_DATE_STRUCT>(ii->second, desc, i);
	case SQL_C_GUID: return new ColumnBinding<SQLGUID>(ii->second, desc, i);
	default: return 0;
	}
}

struct BulkContext {
	BulkContext() : hstmt(0), tableError(false) {}

	SQLHSTMT hstmt;
	bool tableError;
	ColumnList columnBindings;
	boost::shared_array<SQLUSMALLINT> rowStatus;
};
typedef std::map<std::string, BulkContext> BulkContextMap;
BulkContextMap G_bulkContextMap;

class ODBCMutex
{
	public:
		ODBCMutex() {
			InitializeCriticalSection( &m_criticalSection );
		}

		~ODBCMutex() {
			DeleteCriticalSection( &m_criticalSection );
		}

	private:
		bool try_acquire() volatile {
			return TryEnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) ) != FALSE;
		}
		void acquire() volatile {
			EnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		void release() volatile {
			LeaveCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		CRITICAL_SECTION m_criticalSection;

	friend class ODBCScopedLock;
	friend class ODBCScopedUnlock;
};

class ODBCScopedLock {
	public:
		ODBCScopedLock(volatile ODBCMutex & mutex, bool nowait = false)
			: m_mutex( mutex )
			, m_acquired(true) {
			if (nowait)
				m_acquired = m_mutex.try_acquire();
			else
				m_mutex.acquire();
		}

		bool acquired() const { return m_acquired; }

		~ODBCScopedLock() {
			if (m_acquired)
				m_mutex.release();
		}

	private:
		volatile ODBCMutex & m_mutex;
		bool m_acquired;

	friend class ODBCScopedUnlock;
};

BOOL G_bclose = FALSE;
HANDLE  G_hDevIOThread;		// Handle du thread
ODBCMutex G_odbcMutex;
HSYSSEM hDevIOLimitODBC = 0;

USHORT G_usNbErrorWrite = 0;
FILE  *hFILEDevIoSQLAnalyseur;
CHAR  achRepDevIoSQLAnalyser[MAX_PATH];

typedef std::map<int,std::string> StringByTypeRecordMap;
StringByTypeRecordMap		g_tableRealTimeMap;
StringByTypeRecordMap		g_tableHistoMap;
std::string		g_tableRTLive;
CHAR		G_aucTableHistoRejected[LEN_TABLE_NAME + 1] = "";

/**
	%1%		Year
	%2%		Month
	%3%		Day
	%4%		Hours
	%5%		Minutes
	%6%		Seconds
	%7%		Millisecs
 */
std::string		g_dateFormat = "%3$02u/%2$02u/%1$04u %4$02u:%5$02u:%6$02u";

enum DevIOField {
	dfUnknown = 0,
	dfTableName = 1,
	dfFormattedDate,
	dfType,
	dfEquipmentName,
	dfNameSeparator,
	dfVariableName,
	dfHandle,
	dfStatusText,
	dfStatusNumber,
	dfValue,
	dfRecordType,
	dfYear,
	dfMonth,
	dfDay,
	dfHours,
	dfMinutes,
	dfSeconds,
	dfMillisecs,
	dfArgument,
	dfServerName,
	dfComputerName,
	dfOriginalTypeName,
	dfFinalTypeName,
	dfRecordTypeName,
	dfRecordFamilyName,
	dfTimestamp,
	dfSqlValue,
};

/**
	%1%		TableName
	%2%		FormattedDate
	%3%		Type
	%4%		EquipmentName
	%5%		NameSeparator
	%6%		VariableName
	%7%		Handle
	%8%		StatusText
	%9%		StatusNumber
	%10%	Value
	%11%	RecordType
	%12%	Year
	%13%	Month
	%14%	Day
	%15%	Hours
	%16%	Minutes
	%17%	Seconds
	%18%	Millisecs
	%19%	Argument
	%20%	ServerName
	%21%	ComputerName
	%22%	OriginalTypeName
	%23%	FinalTypeName
	%24%	RecordTypeName
	%25%	RecordFamilyName
	%26%	Subsampling test passed
	%27%	Timestamp
	%28%	SqlValue
 */
std::string		g_insertRequestFormat = "insert into %1% (szDate,usMseconds,szType,szName,ulHandle,szState,szValue,usState,usTypeRecord) \
values('%2%',%18%,'%3%','%4%%5%%6%',%7%,'%8%','%10%','%9%','%11%')";
std::string		g_updateRequestFormat = "update %1% set szDate='%2%',usMseconds=%18%,szType='%3%',ulHandle=%7%,szState='%8%',szValue='%10%',usState=%9% WHERE szName='%4%%5%%6%' and usTypeRecord=%11%";
std::string		g_bulkRequestFormat = "select ulId, szDate, usMseconds, szType, szName, ulHandle, szState, szValue, usState, usTypeRecord, szDateRecord from \"%1%\"";
std::string		g_tableNameFormat = "%1%";

std::string		g_argument;
std::string		g_serverName;
std::string		g_computerName;
char		G_performance = 0;
bool		G_doBulk = false;
bool		G_doMulti = false;
int			G_multiBatchSize = 1000;
ColumnList	G_bulkColumns;

CHAR		aucDSN[SQL_MAX_DSN_LENGTH + 1] = CST_DSN;
CHAR		aucUID[MAXNAME + 1] = CST_UID;
CHAR		aucPWD[MAXNAME + 1] = CST_PWD;

/****************************************************************************
	Declarations globales
****************************************************************************/

// Handle SQL
SQLHENV		henv = NULL;	// environment	
SQLHDBC		hdbc = NULL;	// connection
SQLHSTMT	hstmt = NULL;	// statement


struct ODBC_ARCHIVE_RECORD : DEVIO_ARCHIVE_RECORD {
	CHAR achFinalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achFinalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achOriginalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achOriginalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achTypeRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achFamilyRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	BOOL bSubsamplingPassed;
	CHAR achSqlValueTxt[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
};

struct ArchiveData {
	ArchiveData() {
		memset(&record, 0, sizeof record);
		memset(&time, 0, sizeof time);
		ms = 0;
	}
	ArchiveData(bool u, ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& dt, struct tm* psTime, USHORT m, PCSTR pszTable) : update(u), record(*psRecord), devioTime(dt), time(*psTime), ms(m), tableName(pszTable) {}
	ODBC_ARCHIVE_RECORD record;
	_DEVIO_TIME devioTime;
	struct tm time;
	USHORT ms;
	std::string tableName;
	bool update;
};
typedef std::list<ArchiveData> ArchiveRecordList;
typedef std::map<std::string, ArchiveRecordList> ArchiveRecordMap;
typedef std::map<bool, ArchiveRecordMap> ArchiveRecordListMap;
ArchiveRecordListMap G_archiveRecordListMap;

/****************************************************************************
	Code des fonctions
****************************************************************************/

VOID escapeQuote(std::string& aucEscapedName, std::string const& aucName)
{
	aucEscapedName = "";
	size_t p, p0 = 0;
	size_t n = 0;
	while ((p = aucName.find('\'', p0 + n)) != std::string::npos)
	{
		aucEscapedName.append(aucName.substr(p0 + n, p - (p0 + n)));
		aucEscapedName.append(2, '\'');
		p0 = p;

		n = 1;
	}
	aucEscapedName.append(aucName.substr(p0 + n));
}

VOID escapeQuote( PCHAR aucEscapedName, PCHAR aucName )
{
PCHAR		pti1, pti2, pto;
int         n;

    pto = aucEscapedName;
    *pto = '\0';
	pti2 = aucName;
	n = 0;
	while ( pti2 != 0 )
	{
		pti1 = pti2;
		pti2 = strchr( pti1 + n, '\'' );
		if ( pti2 == 0 )
		{
			strcpy( pto, pti1 );
		}
		else
		{
			strncpy( pto, pti1, pti2 - pti1 );
			pto += ( pti2 - pti1 );
			*pto = '\'';
			pto += 1;
            *pto = '\0';
		}
		n = 1;
    }
}

USHORT DevioGetArchiveDataBase(PSZ pszRepBin, PSZ pszBase, PSZ pszUser, PSZ pszPwd)
{
USHORT usError = DEVIO_OK;
//CHAR  pszCurrentDirectory[MAX_PATH];
CHAR pszPathFileIni[MAX_PATH];
CHAR	achPathLog[MAX_PATH + 1];
time_t	lTime;

	// Modif CF 27/02/07
	// pszRepBin remplace GetCurrentDirectory 
	// correctif bug sur fopen
	/*
	if(GetCurrentDirectory(MAX_PATH,pszCurrentDirectory))
		sprintf(pszPathFileIni,"%s\\DevioArchivesODBC.INI",pszCurrentDirectory );
	else
		sprintf(pszPathFileIni,"DevioArchivesODBC.INI");

	hFileIni = fopen("DevioArchivesODBC.INI","r+t" );
	*/
	if (pszRepBin)
		sprintf(pszPathFileIni,"%s\\DevioArchivesODBC.INI",pszRepBin );
	else
		sprintf(pszPathFileIni,"DevioArchivesODBC.INI");

	std::ifstream fileIni(pszPathFileIni);

	if(fileIni)
	{
		int colIndex = 1;
		do {
			std::string line;
			std::getline(fileIni, line);

			if (!line.empty() && fileIni.good())
			{
				boost::smatch mr;

				if (line[0] == ';')
					continue;

				size_t posTag = line.find(TAG_BASE);
				if (posTag != std::string::npos)
				{
					strcpy(pszBase, line.substr(posTag + strlen(TAG_BASE)).c_str());
					continue;
				}

				posTag = line.find( TAG_USER);
				if (posTag != std::string::npos)
				{
					strcpy(pszUser, line.substr(posTag + strlen(TAG_USER)).c_str());
					continue;
				}

				posTag = line.find(TAG_PWD);
				if (posTag != std::string::npos)
				{
					strcpy(pszPwd, line.substr(posTag + strlen(TAG_PWD)).c_str());

					char pwd[256];
					if (DevIOKitUnscrambleText64(pszPwd, pwd, 256) == DEVIO_OK)
						strcpy( pszPwd, pwd );
					continue;
				}

				if (boost::regex_match( line, mr, reTagHistoTable))
				{
					int index = -1;
					if (mr.length(1) != 0)
						index = atoi(mr.str(2).c_str());
					g_tableHistoMap[index] = mr.str(3);
					continue;
				}

				posTag = line.find(TAG_HISTO_TABLE_REJ);
				if (posTag != std::string::npos)
				{
					strcpy(G_aucTableHistoRejected, line.substr(posTag + strlen(TAG_HISTO_TABLE_REJ)).c_str());
					continue;
				}

				if (boost::regex_match( line, mr, reTagRTHistoTable))
				{
					int index = -1;
					if (mr.length(1) != 0)
						index = atoi(mr.str(2).c_str());
					g_tableRealTimeMap[index] = mr.str(3);
					continue;
				}

				posTag = line.find(TAG_RT_LIVE_TABLE);
				if (posTag != std::string::npos)
				{
					g_tableRTLive = line.substr(posTag + strlen(TAG_RT_LIVE_TABLE));
					continue;
				}

				posTag = line.find(TAG_DATE_FORMAT);
				if (posTag != std::string::npos)
				{
					g_dateFormat = line.substr(posTag + strlen(TAG_DATE_FORMAT));
					continue;
				}

				posTag = line.find(TAG_INSERT_REQUEST);
				if (posTag != std::string::npos)
				{
					g_insertRequestFormat = line.substr(posTag + strlen(TAG_INSERT_REQUEST));
					continue;
				}

				posTag = line.find(TAG_UPDATE_REQUEST);
				if (posTag != std::string::npos)
				{
					g_updateRequestFormat = line.substr(posTag + strlen(TAG_UPDATE_REQUEST));
					continue;
				}

				posTag = line.find(TAG_ARGUMENT);
				if (posTag != std::string::npos)
					{
					std::string argument;

					argument = line.substr(posTag + strlen(TAG_ARGUMENT));

					escapeQuote(g_argument, argument);
					continue;
				}

				posTag = line.find(TAG_PERFORMANCE);
				if (posTag != std::string::npos)
				{
					G_performance = atoi(line.substr(posTag + strlen(TAG_PERFORMANCE)).c_str());
					continue;
				}

				posTag = line.find(TAG_MULTI_MODE);
				if (posTag != std::string::npos)
				{
					G_doMulti = atoi(line.substr(posTag + strlen(TAG_MULTI_MODE)).c_str()) != 0;
					continue;
				}
				posTag = line.find(TAG_MULTI_BATCH_SIZE);
				if (posTag != std::string::npos)
				{
					G_multiBatchSize = atoi(line.substr(posTag + strlen(TAG_MULTI_BATCH_SIZE)).c_str());
					continue;
				}

				posTag = line.find(TAG_BULK_MODE);
				if (posTag != std::string::npos)
				{
					G_doBulk = atoi(line.substr(posTag + strlen(TAG_BULK_MODE)).c_str()) != 0;
					continue;
				}

				posTag = line.find(TAG_BULK_BATCH_SIZE);
				if (posTag != std::string::npos)
				{
					ColumnBindingBase::batchSize = atoi(line.substr(posTag + strlen(TAG_BULK_MODE)).c_str());
					continue;
				}

				posTag = line.find(TAG_BULK_REQUEST);
				if (posTag != std::string::npos)
				{
					g_bulkRequestFormat = line.substr(posTag + strlen(TAG_BULK_REQUEST));
					continue;
				}

				posTag = line.find(TAG_BULK_TABLENAME);
				if (posTag != std::string::npos)
				{
					g_tableNameFormat = line.substr(posTag + strlen(TAG_BULK_TABLENAME));
					continue;
				}

				if (boost::regex_match( line, mr, reTagBindColumn))
				{
					int index = atoi(mr.str(1).c_str());
					if (index != colIndex)
						continue;
					std::string argument = mr.str(2);
					G_bulkColumns.push_back(ColumnBindingBase::Ptr(ColumnBindingBase::create(argument, index)));
					colIndex += 1;
					continue;
				}
			}

		} while(fileIni.good());
		fileIni.close();
	}
	else
		usError = DEVIO_NOT_FOUND;

	if (g_tableHistoMap.find(-1) == g_tableHistoMap.end())
	{
		usError = DEVIO_NOT_FOUND;
	}

	//ftime (&sFTime);
	//psTime = localtime (&sFTime.time);
	time( &lTime );
	
	if (pszRepBin)
	{
		DevioSetGetPathSameLevel( pszRepBin, DEVIO_PATH_LOG, achPathLog );
		sprintf(achRepDevIoSQLAnalyser,"%s\\DevioArchivesODBC%I64u.log", achPathLog, lTime );
	}
	else
		sprintf(achRepDevIoSQLAnalyser,"DevioArchivesODBC%I64u.log", lTime);

	hFILEDevIoSQLAnalyseur = fopen(achRepDevIoSQLAnalyser,"w+t");
	if( hFILEDevIoSQLAnalyseur )
	{
		fprintf( hFILEDevIoSQLAnalyseur, "File DevioArchivesODBC%I64u.log created on %s\n", lTime, ctime (&lTime) );
		fflush( hFILEDevIoSQLAnalyseur );
	}

	if( hFILEDevIoSQLAnalyseur && usError == DEVIO_NOT_FOUND )
		fprintf( hFILEDevIoSQLAnalyseur,"DevioArchivesODBC.INI not found" );

	if (usError != DEVIO_OK)
		fclose( hFILEDevIoSQLAnalyseur );

return usError;
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/

USHORT DevIOBaseODBCDBClose(VOID);
USHORT DevioBaseODBCreOpen(VOID);

std::string FormatDate( struct tm* psTime, USHORT ms );
std::string FormatRequest( ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& sDevioTime, struct tm* psTime, const std::string& pszTable, const std::string& pszRequest, BOOL& connectError );
std::string FormatField(enum DevIOField field, ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& sDevioTime, struct tm* psTime, const std::string& pszTable);

USHORT doBulk(ArchiveRecordMap& recordListMap)
{
	USHORT usError = DEVIO_OK;
	UCHAR aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];

	for (ArchiveRecordMap::iterator ii = recordListMap.begin(); ii != recordListMap.end(); ++ii)
	{
		ArchiveRecordList& records = ii->second;
		BulkContext& context = G_bulkContextMap[ii->first];

		if (!context.tableError && context.hstmt == 0)
		{
			SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_STMT, hdbc, &context.hstmt);
			if (rc != SQL_SUCCESS)
			{
				context.hstmt = 0;
				return DEVIO_NO_OK;
			}

			aucSQLErrorMessage[0] = '\0';
			if ((rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)SQL_CURSOR_DYNAMIC, 0)) != SQL_SUCCESS)
				SQLError (henv, hdbc, context.hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			context.rowStatus.reset(new SQLUSMALLINT[ColumnBindingBase::batchSize]);
			rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_ROW_STATUS_PTR, (SQLPOINTER)context.rowStatus.get(), 0);
			rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_ROW_BIND_TYPE, SQL_BIND_BY_COLUMN, 0);
			rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_USE_BOOKMARKS, (SQLPOINTER)SQL_UB_VARIABLE, 0);
			rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_CONCURRENCY, (SQLPOINTER)SQL_CONCUR_LOCK, 0);

			ArchiveData ad;
			BOOL connectError;
			std::string bulkRequest = FormatRequest(&ad.record, ad.devioTime, &ad.time, ii->first, g_bulkRequestFormat, connectError);
			if ((rc = SQLExecDirect(context.hstmt, (SQLCHAR*)bulkRequest.c_str(), SQL_NTS)) == SQL_ERROR)
			{
				SQLError(henv, hdbc, context.hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"ERROR SQLExecDirect: %s\n", aucSQLErrorMessage );
					fflush(hFILEDevIoSQLAnalyseur);
				}
				context.tableError = true;
			}

			context.columnBindings.clear();
			for (ColumnList::iterator ci = G_bulkColumns.begin(); ci != G_bulkColumns.end(); ++ci)
			{
				ColumnBindingBase::Ptr column( (*ci)->clone() );
				context.columnBindings.push_back(column);
				if (!context.tableError && (rc = column->bind(context.hstmt)) != SQL_SUCCESS)
				{
					SQLError(henv, hdbc, context.hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
					if(hFILEDevIoSQLAnalyseur)
					{
						fprintf(hFILEDevIoSQLAnalyseur,"ERROR SQLBindCol: %s\n", aucSQLErrorMessage );
						fflush(hFILEDevIoSQLAnalyseur);
					}
					context.hstmt = 0;
					return DEVIO_NO_OK;
				}
			}
		}

		ArchiveRecordList::iterator ri = records.begin(), ri0;
		size_t done = 0;
		size_t number = records.size();
		while (ri != records.end())
		{
			clock_t before;
			
			if (G_performance)
				before = clock();

			size_t todo = number - done;
			if (todo > ColumnBindingBase::batchSize)
				todo = ColumnBindingBase::batchSize;

			SQLRETURN rc;
			if (!context.tableError && (rc = SQLSetStmtAttr(context.hstmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)todo, 0)) == SQL_ERROR || rc == SQL_INVALID_HANDLE)
			{
				aucSQLErrorMessage[0] = '\0';
				SQLError(henv, hdbc, context.hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"ERROR SQLSetStmtAttr: %s\n", aucSQLErrorMessage );
					fflush(hFILEDevIoSQLAnalyseur);
				}
				rc = SQLFreeStmt(context.hstmt, SQL_UNBIND);
				rc = SQLCloseCursor(context.hstmt);
				context.hstmt = 0;
				G_usNbErrorWrite += 1;
				return DEVIO_NO_OK;
			}

			int i = 0;
			ri0 = ri;
			for (; ri != records.end() && i < todo; ++ri)
			{
				std::ostringstream onTableError;
				for (ColumnList::iterator ci = context.columnBindings.begin(); ci != context.columnBindings.end(); ++ci)
				{
					ColumnBindingBase::Ptr column = *ci;
					BOOL error = FALSE;

					switch (column->devioField)
					{
					case dfTableName:
						if (context.tableError)
							onTableError << "[" << column->devioField << "]: " << ri->tableName << "; ";
						else
							column->setDataElementFromString(i, ri->tableName.c_str());
						break;
					case dfFormattedDate:
						if (context.tableError)
						{
							onTableError << "[" << column->devioField << "]: " << FormatDate(&ri->time, ri->ms) << "; ";
							break;
						}
						switch (column->type)
						{
						case SQL_C_TIMESTAMP:
						case SQL_C_TIME:
						case SQL_C_DATE:
							column->setDataElementFromTime(i, &ri->time, ri->ms);
							break;
						case SQL_C_CHAR:
						default:
							column->setDataElementFromString(i, FormatDate( &ri->time, ri->ms ).c_str());
						}
						break;
					case dfUnknown:
						if (context.tableError)
							onTableError << "[" << column->devioField << "]: " << FormatRequest( &ri->record, ri->devioTime, &ri->time, ri->tableName, column->desc, error ) << "; ";
						else
							column->setDataElementFromString(i, FormatRequest( &ri->record, ri->devioTime, &ri->time, ri->tableName, column->desc, error ).c_str());
						break;
					default:
						if (context.tableError)
							onTableError << "[" << column->devioField << "]: " << FormatField( (DevIOField)column->devioField, &ri->record, ri->devioTime, &ri->time, ri->tableName ) << "; ";
						else
							column->setDataElementFromString(i, FormatField( (DevIOField)column->devioField, &ri->record, ri->devioTime, &ri->time, ri->tableName ).c_str());
						break;
					}
				}
				if (context.tableError)
				{
					if(hFILEDevIoSQLAnalyseur)
					{
						fprintf(hFILEDevIoSQLAnalyseur, "ERROR table %s: %s\n", ii->first.c_str(), onTableError.str().c_str() );
						fflush(hFILEDevIoSQLAnalyseur);
					}
				}
				else
					++i;
				++done;
			}

			if (context.tableError)
			{
				ArchiveRecordList cleanList;
				ArchiveRecordList::iterator it = cleanList.begin();
				cleanList.splice( it, records, ri0, ri );
			}
			else if ((rc = SQLBulkOperations(context.hstmt, SQL_ADD)) == SQL_ERROR)
			{
				SQLError(henv, hdbc, context.hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"ERROR SQLBulkOperations: %s\n", aucSQLErrorMessage );
					fflush(hFILEDevIoSQLAnalyseur);
				}
				rc = SQLFreeStmt(context.hstmt, SQL_UNBIND);
				rc = SQLCloseCursor(context.hstmt);
				context.hstmt = 0;
				G_usNbErrorWrite += 1;
				return DEVIO_NO_OK;
			}
			else if (rc == SQL_NEED_DATA)
			{
				SQLPOINTER pointer;
				rc = SQLParamData(context.hstmt, &pointer);
			}
			else
			{
				ArchiveRecordList cleanList;
				ArchiveRecordList::iterator it = cleanList.begin();
				cleanList.splice( it, records, ri0, ri );
			}

			if (!context.tableError && G_performance)
			{
				clock_t after = clock();
				fprintf(hFILEDevIoSQLAnalyseur,"%ld: SQLBulkOperation(%s): duration: %ld - number: %lu\n",
					(long)( 1000L * clock() / CLOCKS_PER_SEC ),
					ii->first.c_str(),
					(long)( 1000L * ( after - before ) / CLOCKS_PER_SEC ),
					(unsigned long)todo);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}
	}
	return usError;
}

USHORT noBulkMulti(ArchiveRecordMap& recordListMap)
{
static std::string insertHeader, insertData;
	USHORT usError = DEVIO_OK;
	if (insertHeader.empty())
	{
		// do once
		for (int i = 0; g_insertRequestFormat[i] != '\0'; ++i)
			insertData.append(1, ::toupper(g_insertRequestFormat[i]));
		boost::smatch m;
		size_t p = std::string::npos;
		if (boost::regex_search(insertData, m, boost::regex("[Vv][Aa][Ll][Uu][Ee][sS]")))
			p = m.prefix().length();
		if (p == std::string::npos)
			return DEVIO_NOT_FOUND;
		p = insertData.find('(', p);
		if (p == std::string::npos)
			return DEVIO_NOT_FOUND;
		insertHeader = g_insertRequestFormat.substr(0, p);;
		insertData = g_insertRequestFormat.substr(p);
	}
	for (ArchiveRecordMap::iterator ii = recordListMap.begin(); ii != recordListMap.end(); ++ii)
	{
		ArchiveRecordList& records = ii->second;

		if (G_bclose && G_usNbErrorWrite != 0)
		{
			while (!records.empty())
			{
				ArchiveData& ad = *records.begin();

				BOOL connectError;
				std::string formattedRequest = FormatRequest(&ad.record, ad.devioTime, &ad.time, ad.tableName, g_insertRequestFormat, connectError);

				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", formattedRequest.c_str() );
				}

				records.pop_front();
				ReleaseSemaphore(hDevIOLimitODBC, 1, 0);
			}
			break;
		}

		if (records.size() == 0)
		{
			Sleep(G_usNbErrorWrite == 0 && usError == 0 ? 45 : 1000);
			continue;
		}

		UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];

		clock_t before = clock();

		size_t number = records.size();

		int nbInBatch = 0;
		short rc;
		std::string dataBuffer;
		static size_t dataBufferReserve = 10;
		dataBuffer.reserve(dataBufferReserve);
		while (true)
		{
			if ((records.empty() && nbInBatch != 0) || nbInBatch == G_multiBatchSize)
			{
				std::string formattedRequest;
				try {
					boost::format fmter(insertHeader);
					fmter.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );

					formattedRequest = (fmter % ii->first).str();
				} catch (std::exception&) {
				}
				std::string fullRequest = formattedRequest + dataBuffer;

				/* Execute query */
				if ((rc = SQLExecDirect(hstmt, (SQLCHAR*)fullRequest.c_str(), SQL_NTS)) != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
				{
					usError = DEVIO_ILLEGAL;

					// recup msg d'erreur SQL ODBC
					SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
					if(hFILEDevIoSQLAnalyseur)
					{
						fprintf( hFILEDevIoSQLAnalyseur, "ERROR noBulkMulti SQLExecDirect: %s\n", aucSQLErrorMessage );
						fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", fullRequest.c_str() );
						fflush(hFILEDevIoSQLAnalyseur);
					}

					G_usNbErrorWrite += 1;
					break;
				}
				if (dataBuffer.length() > dataBufferReserve)
					dataBufferReserve = dataBuffer.length() + 10;
				dataBuffer = "";
				nbInBatch = 0;
			}
			if (records.empty())
				break;

			ArchiveData& ad = *records.begin();

			BOOL connectError;
			std::string formattedRequest = FormatRequest(&ad.record, ad.devioTime, &ad.time, ad.tableName, insertData, connectError);
			if (dataBuffer.empty())
				dataBuffer = formattedRequest;
			else
			{
				dataBuffer += ",";
				dataBuffer += formattedRequest;
			}
			nbInBatch += 1;

			records.pop_front();
			ReleaseSemaphore(hDevIOLimitODBC, 1, 0);
		}

		if(G_performance != 0 && hFILEDevIoSQLAnalyseur != 0)
		{
			clock_t after = clock();
			fprintf(hFILEDevIoSQLAnalyseur, "%ld: SQLExecDirect x%lu: duration: %ld - number: %llu\n",
				(long)( 1000L * clock() / CLOCKS_PER_SEC ),
				G_multiBatchSize,
				(long)( 1000L * ( after - before ) / CLOCKS_PER_SEC ),
				number);
			fflush(hFILEDevIoSQLAnalyseur);
		}
	}
	return usError;
}

USHORT noBulkOneByOne(ArchiveRecordMap& recordListMap)
{
	USHORT usError = DEVIO_OK;
	for (ArchiveRecordMap::iterator ii = recordListMap.begin(); ii != recordListMap.end(); ++ii)
	{
		ArchiveRecordList& records = ii->second;

		if (G_bclose && G_usNbErrorWrite != 0)
		{
			while (!records.empty())
			{
				ArchiveData& ad = *records.begin();

				BOOL connectError;
				std::string formattedRequest = FormatRequest(&ad.record, ad.devioTime, &ad.time, ad.tableName, g_insertRequestFormat, connectError);

				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", formattedRequest.c_str() );
				}

				records.pop_front();
				ReleaseSemaphore(hDevIOLimitODBC, 1, 0);
			}
			break;
		}

		if (records.size() == 0)
		{
			Sleep(G_usNbErrorWrite == 0 && usError == 0 ? 45 : 1000);
			continue;
		}

		// Insert classic

		UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];

		clock_t before = clock();

		size_t number = records.size();
		short rc;
		while (!records.empty())
		{
			ArchiveData& ad = *records.begin();

			BOOL connectError;
			std::string formattedRequest = FormatRequest(&ad.record, ad.devioTime, &ad.time, ad.tableName, g_insertRequestFormat, connectError);

			/* Execute query */
			if ((rc = SQLExecDirect(hstmt, (SQLCHAR*)formattedRequest.c_str(), SQL_NTS)) != SQL_SUCCESS && rc != SQL_SUCCESS_WITH_INFO)
			{
				usError = DEVIO_ILLEGAL;

				// recup msg d'erreur SQL ODBC
				SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf( hFILEDevIoSQLAnalyseur, "ERROR noBulkOneByOne SQLExecDirect: %s\n", aucSQLErrorMessage );
					fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", formattedRequest.c_str() );
					fflush(hFILEDevIoSQLAnalyseur);
				}

				G_usNbErrorWrite += 1;
				break;
			}

			records.pop_front();
			ReleaseSemaphore(hDevIOLimitODBC, 1, 0);
		}

		if(G_performance != 0 && hFILEDevIoSQLAnalyseur != 0)
		{
			clock_t after = clock();
			fprintf(hFILEDevIoSQLAnalyseur,"%ld: SQLExecDirect x1: duration: %ld - number: %lu\n",
				(long)( 1000L * clock() / CLOCKS_PER_SEC ),
				(long)( 1000L * ( after - before ) / CLOCKS_PER_SEC ),
				(unsigned long)number);
			fflush(hFILEDevIoSQLAnalyseur);
		}
	}
	return usError;
}

USHORT DevioBaseODBCUpdate( ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME sDevioTime, struct tm* psTime, PSZ pszTable );

DWORD WINAPI DevIOThreadODBC(LPVOID unused)
{
	USHORT usError;
	ArchiveRecordListMap recordListMap;
	while(true)
	{
		{
			ODBCScopedLock sl(G_odbcMutex);
			if (G_bclose && G_archiveRecordListMap[false].empty() && recordListMap[false].empty() && G_archiveRecordListMap[true].empty() && recordListMap[true].empty())
			{
				DevIOBaseODBCDBClose();
				break;
			}

			if (G_usNbErrorWrite != 0)
			{
				for (ArchiveRecordMap::iterator ii = recordListMap[false].begin(); ii != recordListMap[false].end(); ++ii)
				{
					if (!G_archiveRecordListMap[false][ii->first].empty())
						G_archiveRecordListMap[false][ii->first].splice(G_archiveRecordListMap[false][ii->first].begin(), ii->second);
					else if (!ii->second.empty())
						G_archiveRecordListMap[false][ii->first].swap(ii->second);
				}

				fprintf(hFILEDevIoSQLAnalyseur,"DevioThreadODBC reinit connection ODBC\n");
				fflush(hFILEDevIoSQLAnalyseur);
				DevIOBaseODBCDBClose();
				usError = DevioBaseODBCreOpen();
				if(!usError)
				{			
					G_usNbErrorWrite = 0;
					if(G_bclose)
						DevIOBaseODBCDBClose();
				}
			}

			if (G_bclose || G_usNbErrorWrite == 0)
			{
				G_archiveRecordListMap.swap(recordListMap);
			}
		}

		if (G_doBulk)
			usError = doBulk(recordListMap[false]);
		else if (G_doMulti)
		{
			usError = noBulkMulti(recordListMap[false]);
			if (usError == DEVIO_NOT_FOUND)
			{
				// Si requete d'insertion non valide
				G_doMulti = FALSE;
				usError = noBulkOneByOne(recordListMap[false]);
			}
		}
		else
			usError = noBulkOneByOne(recordListMap[false]);

		for (ArchiveRecordMap::iterator ii = recordListMap[true].begin(); ii != recordListMap[true].end(); ++ii)
		{
			for (ArchiveRecordList::iterator ri = ii->second.begin(); ri != ii->second.end(); ++ri)
			{
				ArchiveData& record = *ri;
				USHORT usError = DevioBaseODBCUpdate( &record.record, record.devioTime, &record.time, (PSZ)record.tableName.c_str() );
				if (usError != DEVIO_OK)
				{
					G_usNbErrorWrite += 1;
					break;
				}
			}
			if (usError == DEVIO_OK)
			{
				ReleaseSemaphore(hDevIOLimitODBC, ii->second.size(), 0);
				ii->second.clear();
			}
		}
		do {
			for (ArchiveRecordListMap::iterator ii = recordListMap.begin(); ii != recordListMap.end(); ++ii)
			{
				while (true)
				{
					ArchiveRecordMap::iterator ii2 = ii->second.begin();
					for (; ii2 != ii->second.end(); ++ii2)
					{
						if (ii2->second.empty())
							break;
					}
					if (ii2 != ii->second.end())
					{
						ii->second.erase(ii2);
						ReleaseSemaphore(hDevIOLimitODBC, 1, 0);
					}
					else
						break;
				}
			}
		} while(0);

		if (usError != DEVIO_OK && G_bclose == 1)
			break;

		Sleep(G_usNbErrorWrite == 0 && usError == 0 ? 45 : 1000);
	}

	return 0;
}


DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin,
											 PSZ pszDevIOPathFileDvo,
											 PSZ pcArguments)
{
USHORT		usError = DEVIO_OK;
DWORD	dwDevIOThreadID;	// ID du thread 

	// On attend "servername computername" (cf DevIOArchiveStart)
	std::string args( pcArguments );
	if (!args.empty())
	{
		size_t pos = args.find(' ');
		g_serverName = args.substr(0, pos);
		g_computerName = args.substr(pos + 1);
	}

	usError = DevioGetArchiveDataBase(pszDevIOPathFileBin, aucDSN, aucUID, aucPWD);
	if (usError != DEVIO_OK)
		return usError;

	usError = DevioBaseODBCreOpen( );
	if (usError == DEVIO_DISCONNECTION)
		usError = DEVIO_OK; // on va réessayer
	if (usError != DEVIO_OK)
		return usError;

	ULONG limit = G_doBulk ? ColumnBindingBase::batchSize : G_doMulti ? G_multiBatchSize : 50;
	hDevIOLimitODBC = CreateSemaphore(0, 4*limit, 4*limit, 0);

	// Lancement du thread de gestion des taches
	G_hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
									0, 
									DevIOThreadODBC,
									NULL,				// paramètres du thread
									0,	
									&dwDevIOThreadID);

	return (usError);
}

USHORT DevioBaseODBCreOpen(VOID)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];

	
	// si connection non encore etablie
	if ((henv != NULL) || (hdbc != NULL) || (hstmt != NULL))
	{
		usError = DEVIO_CONNECTION;
	}

	// Allocation du handle d'environnement
	if (!usError)
	{
		henv = NULL;
		sqlReturn = SQLAllocHandle (SQL_HANDLE_ENV, SQL_NULL_HANDLE, &henv);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur alloc handle environment
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}

		}
	}

	// attribution du handle d'environnement
	if (!usError)
	{
		sqlReturn = SQLSetEnvAttr (henv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur attribution handle environment
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLSetEnvAttr <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}

			// liberation du handle d'environnement
			sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv);
			henv = NULL;
		}
	}

	// allocation du handle de connexion
	if (!usError)
	{
		hdbc = NULL;
		sqlReturn = SQLAllocHandle (SQL_HANDLE_DBC, henv, &hdbc);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur allocation handle connexion
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
			// liberation du handle d'environnement
			sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv);
			henv = NULL;
		}
	}

	// connexion par le DSN windows
	if (!usError)
	{
		sqlReturn = SQLConnect (hdbc,
								(SQLCHAR*) aucDSN,
								SQL_NTS,
								(SQLCHAR*) aucUID,
								SQL_NTS,
								(SQLCHAR*) aucPWD,
								SQL_NTS);

		if (sqlReturn != SQL_SUCCESS && sqlReturn != SQL_SUCCESS_WITH_INFO)
		{
			// erreur de connexion à la bd
			usError = DEVIO_DISCONNECTION;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLConnect <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}

			// libération de la connexion
			SQLFreeConnect (hdbc);
			hdbc = NULL;
			
			// liberation du handle d'environnement
			sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv);
			henv = NULL;
		}
	}

	// allocation d'un handle d'instruction
	if (!usError)
	{
		hstmt = NULL;
		sqlReturn = SQLAllocHandle (SQL_HANDLE_STMT, hdbc, &hstmt);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur allocation handle d'instruction
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}

			// deconnection de la BD
			sqlReturn = SQLDisconnect (hdbc);
			if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
			{
				// erreur allocation handle connexion
				usError = DEVIO_CONNECTION;

				// recup msg d'erreur SQL ODBC
				SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);

				if(hFILEDevIoSQLAnalyseur)
				{
					fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBOpen SQLDisconnect <%s>\n", aucSQLErrorMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

			// libération des precedentes allocations
			sqlReturn = SQLFreeHandle (SQL_HANDLE_DBC, hdbc);
			hdbc = NULL;

			sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv);
			henv = NULL;
		}
	}

	if(!usError)
	{
		if(hFILEDevIoSQLAnalyseur)
		{
			fprintf(hFILEDevIoSQLAnalyseur,"DevIOArchivesDBOpen OK BASE<%s> USER<%s> PASSWORD<******> HISTO_TABLE<%s> REAL_TIME_HISTO<%s>\n", aucDSN, aucUID, g_tableHistoMap[-1].c_str(), g_tableRealTimeMap[-1].c_str());
			fflush(hFILEDevIoSQLAnalyseur);
		}
	}

	return (usError);
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
time_t		lTime;

	G_bclose = TRUE;
	WaitForSingleObject(G_hDevIOThread, INFINITE);

	ODBCScopedLock sl(G_odbcMutex);
	G_usNbErrorWrite = 0;
	// liberations des handles
	if (hstmt != NULL)
	{
		sqlReturn = SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle\n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		hstmt = NULL;
	}

	if (hdbc != NULL)
	{
		// deconnexion
		sqlReturn = SQLDisconnect (hdbc);
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_CONNECTION;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLDisconnect <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		sqlReturn = SQLFreeHandle (SQL_HANDLE_DBC, hdbc); 
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		hdbc = NULL;
	}

	if (henv != NULL)
	{
		sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv); 
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		henv = NULL;
	}

	if(hFILEDevIoSQLAnalyseur)
	{
		time( &lTime );
		fprintf( hFILEDevIoSQLAnalyseur, "File closed on %s\n", ctime (&lTime) );
		fflush( hFILEDevIoSQLAnalyseur );
		fclose(hFILEDevIoSQLAnalyseur);
	}

	return (usError);
}

USHORT DevIOBaseODBCDBClose(VOID)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];

	// liberations des handles
	if (hstmt != NULL)
	{
		sqlReturn = SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle\n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		hstmt = NULL;
	}
  
	if (hdbc != NULL)
	{
		// deconnexion
		sqlReturn = SQLDisconnect (hdbc);
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_CONNECTION;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLDisconnect <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		sqlReturn = SQLFreeHandle (SQL_HANDLE_DBC, hdbc); 
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		hdbc = NULL;
	}

	if (henv != NULL)
	{
		sqlReturn = SQLFreeHandle (SQL_HANDLE_ENV, henv); 
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		henv = NULL;
	}

	return (usError);
}


std::string FormatDate( struct tm* psTime, USHORT ms )
{
	std::string formattedDate;
	try {
		boost::format fmter(g_dateFormat);
		fmter.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );

		formattedDate = (fmter % 
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					ms).str();
	} catch (std::exception& e) {
		formattedDate = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>") % 
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					ms).str();
		fprintf(hFILEDevIoSQLAnalyseur, "ERROR Bad date format <%s>\n", e.what());
		fflush(hFILEDevIoSQLAnalyseur);
	}

	return formattedDate;
}

std::string FormatField(enum DevIOField field, ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& sDevioTime, struct tm* psTime, const std::string& pszTable)
{

	switch (field)
	{
	case dfTableName:
		return pszTable;
	case dfFormattedDate:
		{
		std::string formattedDate = FormatDate(psTime, atoi(psRecord->achMilliSeconds));
		return formattedDate;
		}
	case dfType:
		return psRecord->achObjectTypeTxt;
	case dfEquipmentName:
	case dfNameSeparator:
	case dfVariableName:
		{
		PCHAR pchSeparator = "";
		CHAR aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
		strcpy(aucName,psRecord->aucName);
		PCHAR p = strchr( aucName, '.' );
		if ( p == 0 )
		{
			p = strchr(aucName, ':');
			if (p == 0)
				p = "";
			else
			{
				pchSeparator = ":";
				*p = '\0';
				p += 1;
				PCHAR p2 = strchr(p, ':');
				if (p2 != 0)
				{
					p = p2 + 1;
				}
			}
		}
		else
		{
			pchSeparator = ".";
			*p = '\0';
			p += 1;
		}

		if (field == dfEquipmentName) return aucName;
		if (field == dfNameSeparator) return pchSeparator;
		return p;
		}
	case dfHandle:
		return psRecord->achHandle;
	case dfStatusText:
		return psRecord->achStateTxt;
	case dfStatusNumber:
		return psRecord->achState;
	case dfValue:
		{
		CHAR achEscapedValueTxt[ 2*DEVIO_LEN_ARCHIVE_VALUE_ASCII+2 ];
		escapeQuote( achEscapedValueTxt, psRecord->achValueTxt );
		return achEscapedValueTxt;
		}
	case dfRecordType:
		return psRecord->achTypeRecord;
	case dfYear:
		return (boost::format("%1%") % (psTime->tm_year + 1900)).str();
	case dfMonth:
		return (boost::format("%1%") % (psTime->tm_mon + 1)).str();
	case dfDay:
		return (boost::format("%1%") % psTime->tm_mday).str();
	case dfHours:
		return (boost::format("%1%") % psTime->tm_hour).str();
	case dfMinutes:
		return (boost::format("%1%") % psTime->tm_min).str();
	case dfSeconds:
		return (boost::format("%1%") % psTime->tm_sec).str();
	case dfMillisecs:
		return (boost::format("%1%") % psRecord->achMilliSeconds).str();
	case dfArgument:
		return g_argument;
	case dfServerName:
		return g_serverName;
	case dfComputerName:
		return g_computerName;
	case dfOriginalTypeName:
		return psRecord->achOriginalTypeTxt;
	case dfFinalTypeName:
		return psRecord->achFinalTypeTxt;
	case dfRecordTypeName:
		return psRecord->achTypeRecordTxt;
	case dfRecordFamilyName:
		return psRecord->achFamilyRecordTxt;
	case dfSqlValue:
		return psRecord->achSqlValueTxt;
	case dfTimestamp:
	default:
		return "";
	}
}

std::string FormatRequest( ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& sDevioTime, struct tm* psTime, const std::string& pszTable, const std::string& pszRequest, BOOL& connectError )
{
CHAR		aucEscapedName[ 2 * DEVIO_LEN_OBJECT_LONG_NAME + 2 ];
CHAR		achEscapedValueTxt[ 2*DEVIO_LEN_ARCHIVE_VALUE_ASCII+2 ];
PCHAR		pchSeparator = "";

	// quel que soient les problemes qui surviendront, preparation de la requete pour traces
	escapeQuote( aucEscapedName, psRecord->aucName );
	escapeQuote( achEscapedValueTxt, psRecord->achValueTxt );

	CHAR aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	strcpy(aucName,psRecord->aucName);
	PCHAR p = strchr( aucName, '.' );
	if ( p == 0 )
	{
		p = strchr(aucName, ':');
		if (p == 0)
			p = "";
		else
		{
			pchSeparator = ":";
			*p = '\0';
			p += 1;
			PCHAR p2 = strchr(p, ':');
			if (p2 != 0)
			{
				p = p2 + 1;
			}
		}
	}
	else
	{
		pchSeparator = ".";
		*p = '\0';
		p += 1;
	}

	std::string formattedDate = FormatDate(psTime, atoi(psRecord->achMilliSeconds));

	std::string formattedRequest;
	try {
		boost::format fmter(pszRequest);
		fmter.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );

		formattedRequest = (fmter %
					pszTable %
					formattedDate %
					psRecord->achObjectTypeTxt %
					aucName %
					pchSeparator %
					p %
					psRecord->achHandle %
					psRecord->achStateTxt %
					psRecord->achState %
					achEscapedValueTxt %
					psRecord->achTypeRecord %
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->achMilliSeconds %
					g_argument %
					g_serverName %
					g_computerName %
					psRecord->achOriginalTypeTxt %
					psRecord->achFinalTypeTxt %
					psRecord->achTypeRecordTxt %
					psRecord->achFamilyRecordTxt %
					(psRecord->bSubsamplingPassed ? "TRUE" : "FALSE") %
					((sDevioTime.ulTimeT * 1.0) + (sDevioTime.usMs * 0.001)) %
					psRecord->achSqlValueTxt).str();
	} catch (std::exception& e) {
		fprintf(hFILEDevIoSQLAnalyseur,"ERROR Bad insert request format <%s>\n", e.what());
		fflush(hFILEDevIoSQLAnalyseur);

		formattedRequest = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>,<%9%>,<%10%>,<%11%>,<%12%>,<%13%>,<%14%>,<%15%>,<%16%>,<%17%>,<%18%>,<%19%>,<%20%>,<%21%>") %
					pszTable %
					formattedDate %
					psRecord->achObjectTypeTxt %
					aucName %
					pchSeparator %
					p %
					psRecord->achHandle %
					psRecord->achStateTxt %
					psRecord->achState %
					achEscapedValueTxt %
					psRecord->achTypeRecord %
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->achMilliSeconds %
					g_argument %
					g_serverName %
					g_computerName %
					psRecord->achOriginalTypeTxt %
					psRecord->achFinalTypeTxt %
					psRecord->achTypeRecordTxt %
					psRecord->achFamilyRecordTxt %
					(psRecord->bSubsamplingPassed ? "TRUE" : "FALSE") %
					((sDevioTime.ulTimeT * 1.0) + (sDevioTime.usMs * 0.001)) %
					psRecord->achSqlValueTxt).str();
		connectError = true;
	}

	return formattedRequest;
}

USHORT DevioBaseODBCBatchWrite( ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME& sDevioTime, struct tm* psTime, USHORT m, const std::string& pszTable )
{
	WaitForSingleObject(hDevIOLimitODBC, INFINITE);

	bool update = (g_tableRTLive == pszTable);
	BOOL syntaxError = FALSE;
	ODBCScopedLock sl(G_odbcMutex);
	std::string tableName = update ? std::string(pszTable) : FormatRequest( psRecord, sDevioTime, psTime, pszTable, g_tableNameFormat, syntaxError );

	G_archiveRecordListMap[update][tableName].push_back(ArchiveData(update, psRecord, sDevioTime, psTime, m, tableName.c_str()));
	return DEVIO_OK;
}

USHORT DevioBaseODBCUpdate ( ODBC_ARCHIVE_RECORD* psRecord, const _DEVIO_TIME sDevioTime, struct tm* psTime, PSZ pszTable )
{
USHORT			usError = DEVIO_OK;
SQLRETURN		sqlReturn;
UCHAR			aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
CHAR			acTableName[LEN_TABLE_NAME + 1] = TABLE_REAL_TIME;
SQLLEN		lRowCount=0;
BOOL			syntaxError = FALSE;

	std::string insertRequest = FormatRequest( psRecord, sDevioTime, psTime, pszTable, g_insertRequestFormat, syntaxError );
	std::string updateRequest = FormatRequest( psRecord, sDevioTime, psTime, pszTable, g_updateRequestFormat, syntaxError );

	// si handle d'instruction OK
	if (!syntaxError && hstmt != NULL)
	{
		// nettoyage du handle d'instruction
		sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

		if (sqlReturn != SQL_SUCCESS && sqlReturn != SQL_SUCCESS_WITH_INFO)
		{
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			if(hFILEDevIoSQLAnalyseur)
			{
				fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevioBaseODBCUpdate SQLFreeStmt <%s>\n", aucSQLErrorMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}
		else
		{
			// execution de la requete
			sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)updateRequest.c_str(), SQL_NTS);

			if (sqlReturn == SQL_SUCCESS || sqlReturn == SQL_SUCCESS_WITH_INFO)
			{
				// Get the query properties (Records)
				sqlReturn = SQLRowCount (hstmt, &lRowCount);
			}

			if ((sqlReturn != SQL_SUCCESS && sqlReturn != SQL_SUCCESS_WITH_INFO) || lRowCount <= 0)
			{
				//on n'a pas trouver le mnémo!
				sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

				if (sqlReturn != SQL_SUCCESS && sqlReturn != SQL_SUCCESS_WITH_INFO)
				{
					usError = DEVIO_SYSTEM_ERROR;

					// recup msg d'erreur SQL ODBC
					SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
					if(hFILEDevIoSQLAnalyseur)
					{
						fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevioBaseODBCUpdate SQLFreeStmt <%s>\n", aucSQLErrorMessage);
						fflush(hFILEDevIoSQLAnalyseur);
					}
				}
				else
				{
					// execution de la requete
					sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)insertRequest.c_str(), SQL_NTS);

					if (sqlReturn != SQL_SUCCESS && sqlReturn != SQL_SUCCESS_WITH_INFO)
					{
						usError = DEVIO_ILLEGAL;

						// recup msg d'erreur SQL ODBC
						SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
						if(hFILEDevIoSQLAnalyseur)
						{
							fprintf(hFILEDevIoSQLAnalyseur, "ERROR DevioBaseODBCUpdate SQLExecDirect: %s\n", aucSQLErrorMessage );
							fflush(hFILEDevIoSQLAnalyseur);
						}
					}
				}
			}
		}
	}
	else
	{
		usError = DEVIO_DISCONNECTION;
	}

	if( usError )
	{
		if( hFILEDevIoSQLAnalyseur )
		{
			fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s # %s\n", updateRequest.c_str(), insertRequest.c_str() );
			fflush( hFILEDevIoSQLAnalyseur );
		}
	}

return (usError);
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
/*DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBEventAscii (CHAR achArchives[], struct tm* psTime)
{
USHORT					usError = DEVIO_OK;
PCHAR					pchToken, pSearch;
DEVIO_ARCHIVE_RECORD	sArchiveRecord;


	// decoupage des archives en mots
	pchToken = strtok (achArchives, "\t");

	while (pchToken != NULL && usError == DEVIO_OK)
	{
		// init de la structure
		memset (&sArchiveRecord, 0, sizeof(DEVIO_ARCHIVE_RECORD));

		// recup type
		if (pchToken)
		{
			if (pchToken[0] == CH_END_LINE)
			{
				strncpy (sArchiveRecord.achObjectTypeTxt, &pchToken[1], DEVIO_LEN_ARCHIVE_MEMBER_ASCII);
			}
			else
			{
				strncpy (sArchiveRecord.achObjectTypeTxt, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);
			}

			pchToken = strtok (NULL, FIELD_SEPARATOR);
			// recup nom
			if (pchToken)
			{
				strncpy (sArchiveRecord.aucName, pchToken, DEVIO_LEN_OBJECT_NAME);

				pchToken = strtok (NULL, FIELD_SEPARATOR);
				// recup handle
				if (pchToken)
				{
					strncpy (sArchiveRecord.achHandle, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);

					pchToken = strtok (NULL, FIELD_SEPARATOR);
					// recup minutes
					if (pchToken)
					{
						strncpy (sArchiveRecord.achMinutes, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);

						pchToken = strtok (NULL, FIELD_SEPARATOR);
						// recup secondes
						if (pchToken)
						{
							strncpy (sArchiveRecord.achSeconds, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);

							pchToken = strtok (NULL, FIELD_SEPARATOR);
							// recup millisecondes
							if (pchToken)
							{
								strncpy (sArchiveRecord.achMilliSeconds, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);

								pchToken = strtok (NULL, FIELD_SEPARATOR);
								// recup etat
								if (pchToken)
								{
									strncpy (sArchiveRecord.achStateTxt, pchToken, DEVIO_LEN_ARCHIVE_MEMBER_ASCII);

									pchToken = strtok (NULL, FIELD_SEPARATOR);
									// recup valeur
									if (pchToken)
									{
										// soit <valeur hex><valeur dec> (element simple)
										// soit <NbMax><Nb> (tableau)
										strncpy (sArchiveRecord.achValueTxt, pchToken, DEVIO_LEN_ARCHIVE_VALUE_ASCII);
										
										pchToken = strtok (NULL, FIELD_SEPARATOR);
										if (pchToken)
										{
											if (pchToken[0] != CH_END_LINE)
											{
												// valeurs d'un tableau
												strncpy (sArchiveRecord.achValueTxt, pchToken, DEVIO_LEN_ARCHIVE_VALUE_ASCII);

												pchToken = strtok (NULL, FIELD_SEPARATOR);
												if (pchToken[0] != CH_END_LINE)
												{
													// ne pas continuer
													// les archives ne respectent pas le format
													usError = DEVIO_NOT_SUPPORTED;
												}
											}
											else
											{
												// recup de la valeur simple:
												// recherche du 2eme '<' (esquive du 1er caractere)
												pSearch = strchr (&sArchiveRecord.achValueTxt[1], BEGIN_VALUE);
												if (pSearch)
												{
													strcpy (sArchiveRecord.achValueTxt, &sArchiveRecord.achValueTxt[pSearch - sArchiveRecord.achValueTxt + 1]);
													// retirer le dernier '>'
													sArchiveRecord.achValueTxt[strlen(sArchiveRecord.achValueTxt) - 1] = '\0';

													pSearch = NULL;
												}
												else
												{
													// ne pas continuer: risque d'erreurs pour les autres champs
													usError = DEVIO_NOT_FOUND;
												}

											}

											if (pchToken[1] == '\0')
											{
												//fin des archives
												pchToken = NULL;
											}

										}
									}
									else
									{
										// ne pas continuer: risque d'erreurs pour les autres champs
										usError = DEVIO_NOT_FOUND;
									}
								}
								else
								{
									// ne pas continuer: risque d'erreurs pour les autres champs
									usError = DEVIO_NOT_FOUND;
								}
							}
							else
							{
								// ne pas continuer: risque d'erreurs pour les autres champs
								usError = DEVIO_NOT_FOUND;
							}
						}
						else
						{
							// ne pas continuer: risque d'erreurs pour les autres champs
							usError = DEVIO_NOT_FOUND;
						}
					}
					else
					{
						// ne pas continuer: risque d'erreurs pour les autres champs
						usError = DEVIO_NOT_FOUND;
					}
				}
				else
				{
					// ne pas continuer: risque d'erreurs pour les autres champs
					usError = DEVIO_NOT_FOUND;
				}
			}
			else
			{
				// ne pas continuer: risque d'erreurs pour les autres champs
				usError = DEVIO_NOT_FOUND;
			}
		}
		else
		{
			// ne pas continuer: risque d'erreurs pour les autres champs
			usError = DEVIO_NOT_FOUND;
		}


		if (usError == DEVIO_OK)
		{
			usError = DevioBaseODBCWrite (&sArchiveRecord, psTime,g_tableHistoMap[-1]);
		}
	}


return (usError);
}*/

VOID DevIOValue2TextODBC(PSZ pszValue, ULONG ulengthbuffer, USHORT usObjectType, _DEVIO_VALUE sValue, BOOL bSQL)
{
CHAR pszValeur[512];
CHAR pszValeurArray[10];
USHORT usCmp;
	// raz chaine ;

	memset(pszValeur,0,512);
    memset(pszValue,0,ulengthbuffer);

	if(usObjectType != DEVIO_UNSIGNIFIANT_S)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur,"%.20g",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_SERVER:
				sprintf(pszValeur,"%sServer%s", bSQL ? "'" : "", bSQL ? "'" : "");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				sprintf(pszValeur,"%sChannelInterface%s", bSQL ? "'" : "", bSQL ? "'" : "");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				sprintf(pszValeur,"%sChannelParameters%s", bSQL ? "'" : "", bSQL ? "'" : "");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				// a t'on un buffer
				if(sValue.sBuffer.pvData != 0 && sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR
						&& sValue.sBuffer.usLength > 0 && sValue.sBuffer.usLength <= (bSQL ? 509 : 511)) // secu supplementaire a cause des memset pas faits
				{
					size_t lg = min(sValue.sBuffer.usLength, bSQL ? 509 : 511);
					std::string val;
					escapeQuote(val, std::string((char*)sValue.sBuffer.pvData, lg));
					if (bSQL)
						val = "'" + val + "'";

					strcpy(pszValeur, val.c_str());
				}
				else
					sprintf(pszValeur,"%u",sValue.us);
				break;

			case DEVIO_BLOC:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur,"%u",sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur,"%u",sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur,"%c",sValue.c);
				
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur,"%c",sValue.c);
				
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur,"%hu",sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur,"%hi",sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur,"%u",sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur,"%i",sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur,"%lu",sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur,"%li",sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				if (_isnan(sValue.f))
					strcpy(pszValeur, "null");
				else
					sprintf(pszValeur,"%.20g",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				if (_isnan(sValue.d))
					strcpy(pszValeur, "null");
				else
					sprintf(pszValeur,"%.20g",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur,"DayTime");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur,"%sstructure <%u><%u>	", bSQL ? "\'" : "",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
				{
					if((strlen(pszValeur) + sizeof(pszValeurArray) ) < 512)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray,"<%02x>",
							((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
						// ajouter la valeur
						strcat(pszValeur,pszValeurArray);
					}
				}
				if (bSQL)
					strcat(pszValeur,"\'");
				break;
			case DEVIO_DATA_ARRAY:
				if(	(sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)	)
				{
					memset(pszValeur,0,255);
					memcpy(pszValeur,sValue.sBuffer.pvData,min(sValue.sBuffer.usLength,511));
				}
				else
				{
					sprintf(pszValeur,"ARRAY <%u><%u>",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

					for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
					{
						if((strlen(pszValeur) + sizeof(pszValeurArray) ) < 512)
						{
							// encore de la place...creer l'affichage de l avaleur de cet octet
							sprintf(pszValeurArray,"<%02x>",
								((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
							// ajouter la valeur
							strcat(pszValeur,pszValeurArray);
						}
					}
					break;

				}
				break;
			case DEVIO_DATA_STRING:
				{
					if (bSQL)
						strcpy(pszValue, "'");
					std::wstring ws((wchar_t*)sValue.sBuffer.pvData, sValue.sBuffer.usLength/2);
					int lg = wcstombs(pszValeur, ws.c_str(), min(sizeof pszValeur, ulengthbuffer - (bSQL ? 2 : 0)));
					if (lg < 0) lg = 0;
					escapeQuote(pszValue + (bSQL ? 1 : 0), pszValeur);
					if (bSQL)
						strcpy(pszValue + (bSQL ? 1 : 0) + lg, "'");
					pszValue = 0; // copie déjà faite
				}
				break;

			case DEVIO_DATA_COUNTER:
				strcpy(pszValeur,"Counter");
				break;

			case DEVIO_DATA_CHRONOMETER:
				strcpy(pszValeur,"Chronometer");
				break;
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur,"?Historical");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				//sprintf(pszValeur,"?HistoricalRecords");
				// lorsque le type de donnee issu d'un historique n'est pas connu,
				// on se permet de recuperer la valeur passee sous forme de double
				sprintf(pszValeur,"%e",sValue.d);
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur,"?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur,"%e",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur,"%u",sValue.b);
				break;
			default:
				sprintf(pszValeur,"<?ObjectType:%u ",usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur,"?ObjectType:%u ",usObjectType);
	}

	if (pszValue)
		memcpy(pszValue, pszValeur, min(strlen(pszValeur),ulengthbuffer));


}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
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
USHORT					usError = DEVIO_OK;
ODBC_ARCHIVE_RECORD		sArchiveRecord;
struct tm*				psTime;
std::string				tableName;

	PCHAR p1, p2;
	CHAR achName[DEVIO_LEN_OBJECT_LONG_NAME];

	p1 = strchr( pszName, ':' );
	p2 = strrchr( pszName, ':' );
	if (p1 != p2)
	{
		strcpy( achName, pszName );
		strcpy( achName + (p1 - pszName), "." );
		strcpy( achName + (p1 - pszName) + 1, p2 + 1 );
		pszName = achName;
	}
	else if (p1 != 0)
	{
		strcpy( achName, pszName );
		achName[ p1 - pszName ] = '.';
		pszName = achName;
	}

	// preparation de la structure
	memset (&sArchiveRecord, 0, sizeof sArchiveRecord);

	// formatage de l'heure
	time_t horo = sDevioTime.ulTimeT;
	psTime = localtime (&horo);
	if ( !psTime )
	{
		time_t now;
		time( &now );
		psTime = localtime( &now );
	}

	if(psTime)
	{
		// Ed le 22/12/2006 !! test pointeur NULL
		sprintf (sArchiveRecord.achMinutes, "%02u", psTime->tm_min);
		sprintf (sArchiveRecord.achSeconds, "%02u", psTime->tm_sec);
		sprintf (sArchiveRecord.achMilliSeconds, "%03u", sDevioTime.usMs);
	}

	sprintf (sArchiveRecord.achHandle, "%lu", ulHandle);

	sArchiveRecord.bSubsamplingPassed = (usTypeRecord & HISTO_RECORD_TYPE_SUBSAMPLING) == 0 ? TRUE : FALSE;
	usTypeRecord = usTypeRecord & ~HISTO_RECORD_TYPE_SUBSAMPLING;

	strcpy (sArchiveRecord.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
	strcpy (sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
	strcpy (sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
	strcpy (sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(usTypeRecord) );
	strcpy (sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(usTypeRecord) );
	strcpy (sArchiveRecord.aucName, pszName);
	strcpy (sArchiveRecord.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));
	
	sprintf (sArchiveRecord.achState, "%u", usState);
	sprintf (sArchiveRecord.achTypeRecord, "%u", usTypeRecord);
	sprintf (sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
	sprintf (sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

	// valeur
	//JR modif
	DevIOValue2TextODBC(sArchiveRecord.achValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII+1, usType, sPhysicalValue, FALSE);
	DevIOValue2TextODBC(sArchiveRecord.achSqlValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII+1, usType, sPhysicalValue, TRUE);

	StringByTypeRecordMap::iterator ii;
	if ((ii = g_tableHistoMap.find(usTypeRecord)) == g_tableHistoMap.end())
		tableName = g_tableHistoMap[-1];
	else
		tableName = ii->second;
	if(pszDescription)
	{
		if(strcmp(pszDescription,"REAL_TIME")==0)
		{
			if ((ii = g_tableRealTimeMap.find(usTypeRecord)) == g_tableRealTimeMap.end())
				tableName = g_tableRealTimeMap[-1];
			else
				tableName = ii->second;
		}
	}
	if (!sArchiveRecord.bSubsamplingPassed)
		tableName = G_aucTableHistoRejected;

	return tableName == "exclude" ? DEVIO_OK : DevioBaseODBCBatchWrite( &sArchiveRecord, sDevioTime, psTime, sDevioTime.usMs, tableName );
}

DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters)
{
USHORT					usError = DEVIO_OK;
ODBC_ARCHIVE_RECORD	sArchiveRecord;
struct tm*				psTime;

	// preparation de la structure
	memset (&sArchiveRecord, 0, sizeof(DEVIO_ARCHIVE_RECORD));

	// formatage de l'heure
	time_t horo = sDevioTime.ulTimeT;
	psTime = localtime(&horo);
	if ( !psTime )
	{
		time_t now;
		time( &now );
		psTime = localtime( &now );
	}

	if(psTime)
	{
		// Ed le 22/12/2006 !! test pointeur NULL
		sprintf (sArchiveRecord.achMinutes, "%02u", psTime->tm_min);
		sprintf (sArchiveRecord.achSeconds, "%02u", psTime->tm_sec);
		sprintf (sArchiveRecord.achMilliSeconds, "%03u", sDevioTime.usMs);
	}

	sprintf (sArchiveRecord.achHandle, "%lu", ulHandle);

	strcpy (sArchiveRecord.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
	strcpy (sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
	strcpy (sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
	strcpy (sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM) );
	strcpy (sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM) );
	strcpy (sArchiveRecord.aucName, pszName);
	strcpy (sArchiveRecord.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));

	sprintf (sArchiveRecord.achState, "%u", usState);
	sprintf (sArchiveRecord.achTypeRecord, "%u", HISTO_RECORD_TYPE_MEASURE_STATE_ALARM);
	sprintf (sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
	sprintf (sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

	DevIOValue2TextODBC(sArchiveRecord.achValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII+1, usType, sValue, FALSE);
	DevIOValue2TextODBC(sArchiveRecord.achSqlValueTxt, DEVIO_LEN_ARCHIVE_VALUE_ASCII+1, usType, sValue, TRUE);

	return DevioBaseODBCBatchWrite( &sArchiveRecord, sDevioTime, psTime, sDevioTime.usMs, g_tableRTLive );
}
