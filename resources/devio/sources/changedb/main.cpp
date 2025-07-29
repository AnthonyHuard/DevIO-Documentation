#pragma warning(disable: 4275)

#include <iostream>
#include <string>
#include <list>
#include <fstream>
#include <sys/stat.h>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <boost/regex.hpp>
#include <boost/format.hpp>
#include "DevIOCreateThread.h"
#include "DevIOKitScrambleText.h"
#include "ServError.h"

using namespace std;

#include "DevIO.h"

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
		hdl = CreateFileMapping( hFile, 0, PAGE_READWRITE, 0, 0, 0 );
		if ( hdl == 0 ) {
			int error = GetLastError();
			return false;
		}
		p = MapViewOfFile( hdl, FILE_MAP_ALL_ACCESS, 0, 0, 0);
		if ( p == 0 ) {
			int error = GetLastError();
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
typedef boost::shared_ptr<SCPFileMapping> SCPFileMappingPtr;

HANDLE mutexProject = NULL;

USHORT MutexProjectOpen(const char * pathBase)
{
CHAR mutexName[MAX_PATH];
BOOL notExist = FALSE;
USHORT index;
SECURITY_DESCRIPTOR sSecurityDescriptor;      
SECURITY_ATTRIBUTES sSecurityAttributs;
	
	::sprintf(mutexName, "Global\\%s", pathBase);

	// mutex de la base: remplacement des \ non autorises dans semaphore
	// par des caracteres non autorises dans les noms de fichiers
	for(index = 7; index < ::strlen(mutexName); index++)
	{
		if (mutexName[index] == '\\')
			mutexName[index] = '|';
	}

	// Initialisation du descripteur de securite
	InitializeSecurityDescriptor( &sSecurityDescriptor, SECURITY_DESCRIPTOR_REVISION );      
	// Ajout d'une liste de contrôle d'acces nulle
	SetSecurityDescriptorDacl( &sSecurityDescriptor, TRUE, (PACL)NULL, FALSE );      
	
	// Positionnement du flag pour pouvoir heriter du handle
	sSecurityAttributs.bInheritHandle = TRUE;
	sSecurityAttributs.nLength = sizeof( SECURITY_ATTRIBUTES );
	sSecurityAttributs.lpSecurityDescriptor = &sSecurityDescriptor;

	mutexProject = CreateMutex(&sSecurityAttributs, FALSE, mutexName);

	if (mutexProject)
	{
		if (WaitForSingleObject(mutexProject, 0) == WAIT_OBJECT_0)
		{
			return DEVIO_OK;
		}
		else
		{
			DWORD dw = GetLastError();
		}
	}
	else
	{
		DWORD dw = GetLastError();
	}

return DEVIO_ALREADY;
}

VOID MutexProjectClose()
{
	if (mutexProject != NULL)
	{
		ReleaseMutex(mutexProject);

		CloseHandle(mutexProject);
	}
}

struct _DEVIO_DECODE_MEMORY {
	char*			pchClass;
	CHAR			aucName[DEVIO_LEN_OBJECT_NAME+1];
	USHORT			usType;
	USHORT			usSizeofStruct;
} sDevIODb[] = {
	{"",			DEVIO_DB_FILE_DICTIONNARY,			DEVIO_SERVER,				sizeof(_DEVIO_RECORD_DICTIONNARY) },
	{"",			DEVIO_DB_FILE_CHANNEL_INTERFACE,	DEVIO_CHANNEL_INTERFACE,	sizeof(_DEVIO_CHANNEL_INTERFACE) },
	{"",			DEVIO_DB_FILE_CHANNEL_PARAMETERS,	DEVIO_CHANNEL_PARAMETERS,	sizeof(_DEVIO_CHANNEL_PARAMETERS) },
	{"",			DEVIO_DB_FILE_BOARD,				DEVIO_BOARD,				sizeof(_DEVIO_BOARD) },
	{"channel",		DEVIO_DB_FILE_CHANNEL,				DEVIO_CHANNEL,				sizeof(_DEVIO_CHANNEL) },
	{"",			DEVIO_DB_FILE_EQUIPMENT_INTERFACE,	DEVIO_EQUIPMENT_INTERFACE,	sizeof(_DEVIO_EQUIPMENT_INTERFACE) },
	{"equipment",	DEVIO_DB_FILE_EQUIPMENT,			DEVIO_EQUIPMENT,			sizeof(_DEVIO_EQUIPMENT) },
	{"bloc",		DEVIO_DB_FILE_BLOCK,				DEVIO_BLOC,					sizeof(_DEVIO_BLOC) },
	{"data",		DEVIO_DB_FILE_DATA_BOOL,			DEVIO_DATA_BOOL,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_BYTE,			DEVIO_DATA_BYTE,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_UCHAR,			DEVIO_DATA_UCHAR,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_CHAR,			DEVIO_DATA_CHAR,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_USHORT,			DEVIO_DATA_USHORT,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_SHORT,			DEVIO_DATA_SHORT,	 		sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_UINT,			DEVIO_DATA_UINT,	 		sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_INT,				DEVIO_DATA_INT,	 			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_ULONG,			DEVIO_DATA_ULONG,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_LONG,			DEVIO_DATA_LONG,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_FLOAT,			DEVIO_DATA_FLOAT,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_DOUBLE,			DEVIO_DATA_DOUBLE,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_ARRAY,			DEVIO_DATA_ARRAY,			sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_STRUCTURE,		DEVIO_DATA_STRUCTURE,		sizeof(_DEVIO_DATA) },
	{"data",		DEVIO_DB_FILE_DATA_STRING,			DEVIO_DATA_STRING,			sizeof(_DEVIO_DATA) },
	{"",			DEVIO_DB_FILE_DATA_DAY_TIME,		DEVIO_DATA_DAY_TIME,		sizeof(_DEVIO_DAY_TIME_DATA) },
	{"histo",		DEVIO_DB_FILE_DATA_HISTORICAL,		DEVIO_DATA_HISTORICAL,		sizeof(_DEVIO_HISTORICAL_DATA) },
	{"",			DEVIO_DB_FILE_HISTOLINK,			DEVIO_DATA_HISTORICALS_RECORDS,	sizeof(_DEVIO_OBJECTHISTO_LINK) },
	{"file",		DEVIO_DB_FILE_DATA_FILE,			DEVIO_DATA_FILE,			sizeof(_DEVIO_FILE_DATA) },
	{"",			DEVIO_DB_FILE_DATA_PHYSICAL,		DEVIO_DATA_PHYSICAL,		sizeof(_DEVIO_PHYSICAL_DATA) },
	{"",			DEVIO_DB_FILE_DATA_LOGICAL,			DEVIO_DATA_LOGICAL,			sizeof(_DEVIO_LOGICAL_DATA) },
	{"",			DEVIO_DB_FILE_DATA_COUNTER,			DEVIO_DATA_COUNTER,			sizeof(_DEVIO_COUNTERS_DATA) },
	{"",			DEVIO_DB_FILE_DATA_CHRONOMETER,		DEVIO_DATA_CHRONOMETER,		sizeof(_DEVIO_CHRONOMETERS_DATA) },
	{"",			DEVIO_DB_FILE_TASK,					DEVIO_TASK,					sizeof(_DEVIO_TASK) },
	{"",			DEVIO_DB_FILE_GROUP,				DEVIO_GROUP,				sizeof(_DEVIO_GROUP) },
	{"",			DEVIO_DB_FILE_SCRIPT,				DEVIO_SCRIPT,				sizeof(_DEVIO_SCRIPT) },
	{"",			DEVIO_DB_FILE_CONTEXT,				DEVIO_GROUP_CONTEXT,		sizeof(_DEVIO_GROUP_CONTEXT) },
	{"",			""}
};

struct Channel {
	int index;
	bool equal;
	USHORT condition;
	USHORT number;
	Channel(int i, bool e, USHORT c, USHORT n) : index(i), equal(e), condition(c), number(n) {}
};

void usage() {
	cout << "changedb -dbpath <chemin base binaire> <options>" << endl
#ifndef _M_AMD64
		 << "  Version 32 bit" << endl
#else
		 << "  Version 64 bit" << endl
#endif
		 << "  Options:" << endl
		 << "    -class <classe parmi channel/equipment/data/file/histo>" << endl
		 << "    -set <valeur a ajouter>" << endl
		 << "    -reset <valeur a enlever>" << endl
		 << "    -family <famille>" << endl
		 << "    -ts-min <valeur>" << endl
		 << "    -ts-max <valeur>" << endl
		 << "    -internal <true/false>" << endl
		 << "    -interface <numero interface equipement>" << endl
		 << "    -iotype <0/1/2 pour lecture, ecriture ou lecture-ecriture>" << endl
		 << "    -name <nom objet>" << endl
		 << "    -bloc-name <nom bloc>" << endl
		 << "    -channel <index> <condition> <position>" << endl
		 << "    -start <index debut>" << endl
		 << "    -stride <increment index>" << endl
		 << "    -exclude <index> <valeur>" << endl
		 << "    -pool <canal0> <canal1> <canal2> <canal3> <canal4> <canal5> <canal6> <canal7>" << endl
		 << "    -set-period <valeur>" << endl
		 << "    -set-timestamp <valeur>" << endl
		 << "    -set-timeout <valeur>" << endl
		 << "    -fix-users" << endl;
}

int fixUsers(const std::string& dbPath)
{
	HANDLE h = CreateFile((dbPath + sDevIODb[DEVIO_EQUIPMENT].aucName).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
	if (h == INVALID_HANDLE_VALUE)
		return -1;

	DWORD fileSize = GetFileSize(h, 0);

	SCPFileMappingPtr fm(new SCPFileMapping(h, fileSize));

	char* base = (char*)(void*)*fm;
	char* pt = base;
	bool modified = false;

	for (DWORD j = 0, k = 0; j < fileSize; j += sDevIODb[DEVIO_EQUIPMENT].usSizeofStruct, k += 1) {
		_PDEVIO_EQUIPMENT p = (_PDEVIO_EQUIPMENT)(base + j);

		std::string parameters = (PCSTR) p->aucParameters;

		bool modif = false;
		boost::regex ru("-USER +(([^ -][^ ]*) *)?"),
					 rp("-PWD +(([^ -][^ ]*) *)?");
		boost::cmatch m;
		if (boost::regex_search(parameters.c_str(), m, ru)) {
			std::string user = std::string(m[2].begin(), m[2].end());
			// Supprimer l'option
			parameters.erase(m[0].begin() - parameters.c_str(), m[0].end() - m[0].begin());
			strcpy((PSTR)p->aucUser, user.c_str());
			modif = true;
		}
		if (boost::regex_search(parameters.c_str(), m, rp)) {
			std::string password = std::string(m[2].begin(), m[2].end());
			// Supprimer l'option
			parameters.erase(m[0].begin() - parameters.c_str(), m[0].end() - m[0].begin());
			char pwd[DEVIO_LEN_PASSWORD + 1];

			if (password.length() >= 0)
			{
				// Test pour traiter le cas des password deja encodes
				if (DevIOKitUnscrambleText64(password.c_str(), pwd, DEVIO_LEN_PASSWORD) == DEVIO_OK)
					password = pwd;

				DevIOKitScrambleText64((PSZ)password.c_str(), pwd, DEVIO_LEN_PASSWORD);
				strcpy((PSTR)p->aucPassword, pwd);
			}
			else
				strcpy((PSTR)p->aucPassword, "");
			modif = true;
		}

		if (modif)
			strcpy((PSTR)p->aucParameters, parameters.c_str());

		modified = modified || modif;
	}
	return modified ? 1 : 0;
}

int main2(int argc, char* argv[]) {

	if (argc == 1) {
		usage();
		return 0;
	}

	string dbPath;
	list<Channel> channels;

	int i;
	char* pchClass = 0;
	char* pchName = 0;
	char* pchBlocName = 0;
	unsigned long setValue = 0, resetValue = ~0;
	long period = -1;
	long timestamp = -1, ts_min = -1, ts_max = -1;
	USHORT interf = 0xffff;
	USHORT iotype = 0xffff;
	int internal = 0;
	int start = -1, stride = 1;
	int exclude_idx = -1;
	int family = -1;
	long timeout = -1;
	USHORT exclude_cnl = 0xffff;
	string params_rep;
	boost::regex params_fmt;
	bool fix_users = false;
	for (i = 1; i < argc; ++i ) {
		string arg( argv[i] );
		if ( arg == "-dbpath" && argc - i >= 2 ) {
			dbPath = argv[++i];
		} else if ( arg == "-class" && argc - i >= 2 ) {
			pchClass = argv[++i];
		} else if ( arg == "-set" && argc - i >= 2 ) {
			setValue = strtoul(argv[++i], 0, 0);
		} else if ( arg == "-reset" && argc - i >= 2 ) {
			resetValue = ~strtoul(argv[++i], 0, 0);
		} else if ( arg == "-family" && argc - i >= 2 ) {
			family = atoi(argv[++i]);
		} else if ( arg == "-ts-min" && argc - i >= 2 ) {
			ts_min = (long)strtoul(argv[++i], 0, 0);
		} else if ( arg == "-ts-max" && argc - i >= 2 ) {
			ts_max = (long)strtoul(argv[++i], 0, 0);
		} else if ( arg == "-internal" && argc - i >= 2 ) {
			internal = (string(argv[++i]) == "true" ? 1 : -1);
		} else if ( arg == "-channel" && argc - i >= 4 ) {
			int idx = atoi(argv[++i]);
			USHORT c = atoi(argv[++i]);
			USHORT n = atoi(argv[++i]);
			channels.push_back(Channel(idx, true, c, n));
		} else if ( arg == "-interface" && argc - i >= 2 ) {
			interf = atoi(argv[++i]);
		} else if ( arg == "-iotype" && argc - i >= 2 ) {
			iotype = atoi(argv[++i]);
		} else if ( arg == "-name" && argc - i >= 2 ) {
			pchName = argv[++i];
		} else if ( arg == "-bloc-name" && argc - i >= 2 ) {
			pchBlocName = argv[++i];
		} else if ( arg == "-start" && argc - i >= 2 ) {
			start = atoi(argv[++i]);
		} else if ( arg == "-stride" && argc - i >= 2 ) {
			stride = atoi(argv[++i]);
		} else if ( arg == "-exclude" && argc - i >= 3 ) {
			exclude_idx = atoi(argv[++i]);
			exclude_cnl = atoi(argv[++i]);
		} else if ( arg == "-editparam" && argc - i >= 3 ) {
			params_fmt = boost::regex(argv[++i], boost::regex::no_except);
			params_rep = argv[++i];
		} else if ( arg == "-pool" && argc - i >= 17 ) {
			int n = 0, n0;
#define ADD_CHANNEL(ii) do { n0 = n; n = atoi(argv[++i]); if (n0 == DEVIO_UNSIGNIFIANT && n != DEVIO_UNSIGNIFIANT) { cout << "Ordre des canaux du pool non valide" << endl; return -1; } channels.push_back(Channel(ii, false, 0, n)); } while(0)

			ADD_CHANNEL(0);
			ADD_CHANNEL(1);
			ADD_CHANNEL(2);
			ADD_CHANNEL(3);
			ADD_CHANNEL(4);
			ADD_CHANNEL(5);
			ADD_CHANNEL(6);
			ADD_CHANNEL(7);
			ADD_CHANNEL(8);
			ADD_CHANNEL(9);
			ADD_CHANNEL(10);
			ADD_CHANNEL(11);
			ADD_CHANNEL(12);
			ADD_CHANNEL(13);
			ADD_CHANNEL(14);
			ADD_CHANNEL(15);
		} else if ( arg == "-set-period" && argc - i >= 2 ) {
			period = (long)strtoul(argv[++i], 0, 0);
		} else if ( arg == "-set-timestamp" && argc - i >= 2 ) {
			timestamp = (long)strtoul(argv[++i], 0, 0);
		} else if ( arg == "-set-timeout" && argc - i >= 2 ) {
			timeout = (long)strtoul(argv[++i], 0, 0);
		} else if ( arg == "-fix-users" ) {
			fix_users = true;
		} else {
			usage();
			return -1;
		}
	}

#ifndef _M_AMD64
	struct stat st;
	int rc = stat((dbPath + "\\Version.dvo").c_str(), &st);
	if (rc == 0)
	{
		cout << "presence du fichier version.dvo. Utiliser la version 64 bit" << endl;
		return -1;
	}
#elif defined(DEVIO_CURRENT_DB_VERSION)
	_DEVIO_VERSION_DB version;
	FILE* fdVersion = fopen((dbPath + "\\Version.dvo").c_str(), "rb");
	if (fdVersion == 0)
	{
		cout << "absence du fichier version.dvo. Utiliser la version 32 bit" << endl;
		return -1;
	}

	size_t nb = fread(&version, sizeof version, 1, fdVersion);
	if (nb != 1)
	{
		cout << "contenu du fichier version.dvo incorrect" << endl;
		return -1;
	}

	if (version.ulVersionDb != DEVIO_CURRENT_DB_VERSION)
	{
		cout << "version de la base incorrecte. Attendue : " << DEVIO_CURRENT_DB_VERSION << ", trouvee : " << version.ulVersionDb << endl;
		return -1;
	}
#endif

	if (params_rep != "" && params_fmt.status() != 0) {
		cout << "-editparam specifie et format invalide" << endl;
		return -1;
	}
	if (params_rep != "" && pchClass == 0) {
		cout << "-editparam specifie sans -class" << endl;
		return -1;
	}
	if (pchClass == 0 && (setValue != 0 || resetValue != ~0)) {
		cout << "-class non specifie" << endl;
		return -1;
	}
	if (channels.size() > 0 && interf == 0xffff) {
		cout << "-interface non specifie" << endl;
		return -1;
	}
	if (internal != 0 && (pchClass == 0 || string(pchClass) != "data")) {
		cout << "-internal specifie sans -class data" << endl;
		return -1;
	}
	if (iotype != 0xffff && (pchClass == 0 || string(pchClass) != "data")) {
		cout << "-iotype specifie sans -class data" << endl;
		return -1;
	}
	if (stride <= 0) {
		cout << "-stride illegal (negatif ou nul)" << endl;
		return -1;
	}
	if (stride != 1 && start == -1) {
		cout << "-stride specifie sans -start" << endl;
		return -1;
	}
	if (period != -1 && (pchClass == 0 || (string(pchClass) != "data" && string(pchClass) != "bloc"))) {
		cout << "-set-period specifie sans -class data" << endl;
		return -1;
	}
	if (timeout != -1 && (pchClass == 0 || string(pchClass) != "equipment")) {
		cout << "-set-timeout specifie sans -class equipment" << endl;
		return -1;
	}

	if (MutexProjectOpen(dbPath.c_str()) != DEVIO_OK) {
		cout << "Impossible d'ouvrir la base " << dbPath << " en acces exclusif" << endl;
		return -1;
	}
	dbPath += "\\";

	if (start == -1)
		start = 0;

	bool modified = false;
	do {

		if (fix_users) {
			modified = fixUsers(dbPath) != 0;
			break;
		}

		if (pchClass != 0) {
			boost::regex re;
			if (pchName != 0)
				re = pchName;

			boost::regex bre;
			if (pchBlocName != 0)
				bre = pchBlocName;

			SCPFileMappingPtr fmEquipment;
			_PDEVIO_EQUIPMENT baseEquipments = 0;
			DWORD fileSizeEq = 0;
			if (interf != 0xffff && string(pchClass) != "equipment") {
				HANDLE h = CreateFile((dbPath + (char*)sDevIODb[DEVIO_EQUIPMENT].aucName).c_str(), GENERIC_READ | GENERIC_WRITE, /*FILE_SHARE_READ | FILE_SHARE_WRITE*/ 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
				if (h == INVALID_HANDLE_VALUE) {
					MutexProjectClose();
					return -1;
				}
				fileSizeEq = GetFileSize(h, 0);

				fmEquipment.reset(new SCPFileMapping(h, fileSizeEq));
				baseEquipments = (_PDEVIO_EQUIPMENT)(void*)*fmEquipment;
			}

			string fileName;
			for (i = 0; string(sDevIODb[i].aucName) != ""; ++i) {
				if (string(sDevIODb[i].pchClass) != pchClass)
				continue;

				fileName = (char*)sDevIODb[i].aucName;

				cout << "Modifying " << fileName;

				HANDLE h = CreateFile( ( dbPath + fileName ).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 );
				if ( h == INVALID_HANDLE_VALUE ) {
					cout << " => invalid file" << endl;
					continue;
				}

				DWORD fileSize = GetFileSize(h, 0);
				if (fileSize == 0) {
					cout << " => empty file" << endl;
					continue;
				}

				cout << endl;

				SCPFileMappingPtr fm( new SCPFileMapping(h, fileSize) );

				char* base = (char*)(void*)*fm;
				char* pt = base;

				for (DWORD j = 0, k = 0; j < fileSize; j += sDevIODb[i].usSizeofStruct, k += 1) {
					_PDEVIO_OBJECT_HEADER p = (_PDEVIO_OBJECT_HEADER)(base + j);

					if (k < (DWORD)start)
						continue;
					if ((k - start) % stride != 0)
						continue;

					if (p->aucName[0] == '\0')
						continue;
						if (i == DEVIO_EQUIPMENT && interf != 0xffff && ((_PDEVIO_EQUIPMENT)p)->ulEquipmentInterfaceNumber != interf)
						continue;
					if ((i == DEVIO_BLOC || (i >= DEVIO_DATA_BOOL && i <= DEVIO_DATA_FILE)) && baseEquipments != 0) {
						DEVIO_OBJECT_NUMBER equip = ((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.ulEquipmentNumber;
						if (equip * sizeof(_DEVIO_EQUIPMENT) >= fileSizeEq || baseEquipments[equip].ulEquipmentInterfaceNumber != interf) {
							continue;
						}
					}
					if (internal ==  1 && p->aucName[0] != '_')
						continue;
					if (internal == -1 && p->aucName[0] == '_')
						continue;
					if (pchName != 0) {
						boost::cmatch what;
							if (!boost::regex_match((char*)p->aucName, what, re))
							continue;
					}
					if (pchBlocName != 0) {
						if ((pchBlocName[0] == '\0' && ((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.ulBlocNumber != DEVIO_UNSIGNIFIANT) ||
							(pchBlocName[0] != '\0' && ((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.ulBlocNumber == DEVIO_UNSIGNIFIANT))
							continue;

						if (pchBlocName[0] != '\0') {
							boost::cmatch what;
							if (!boost::regex_match((char*)p->aucName, what, bre))
								continue;
						}
					}
					if (ts_min != -1 && ((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeader.sTime.ulTimeT < ts_min)
						continue;
					if (ts_max != -1 && ((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeader.sTime.ulTimeT > ts_max)
						continue;
					if (iotype != 0xffff && ((_PDEVIO_DATA)p)->sHeaderIO.usIOType != iotype)
						continue;

					if (period != -1) {
						if (((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.ulPeriodicity != 0) {
							((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.ulPeriodicity = (unsigned long)period;
							modified = true;
						}
						continue;
					}

					if (params_rep != "") {
						boost::smatch matchResult;

						if (i == DEVIO_EQUIPMENT && boost::regex_match(std::string(reinterpret_cast<char *>(((_PDEVIO_EQUIPMENT)p)->aucParameters)), matchResult, params_fmt)) {
							string params_chg = matchResult.format(params_rep, boost::format_all);
							params_chg.copy(reinterpret_cast<char *>(((_PDEVIO_EQUIPMENT)p)->aucParameters), DEVIO_LEN_PARAMETERS);
							modified = true;
						}
						else if (i >= DEVIO_BLOC && i <= DEVIO_DATA_STRING && boost::regex_match(std::string(reinterpret_cast<char *>(((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.aucParameters)), matchResult, params_fmt)) {
							string params_chg = matchResult.format(params_rep, boost::format_all);
							params_chg.copy(reinterpret_cast<char *>(((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeaderIO.aucParameters), DEVIO_LEN_OBJECT_PARAMETERS);
							modified = true;
						}
						continue;
					}

					if (family >= 0 && family < 256) {
						p->usEvenFamilly = family;
						modified = true;
					}

					if (setValue != 0 || resetValue != ~0) {
							p->ulClients = (p->ulClients & resetValue) | setValue;
						modified = true;
					}

					if (timestamp != -1) {
						((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeader.sTime.ulTimeT = (unsigned long)timestamp;
						((_PDEVIO_OBJECT_GLOBAL_HEADER_IO)p)->sHeader.sTime.usMs = 0;
						modified = true;
					}

					if (timeout != -1) {
						((_PDEVIO_EQUIPMENT)p)->ulTimeOut = (unsigned long)timeout;
						modified = true;
					}
				}

				fm.reset();
				CloseHandle(h);

			}

			break;
		}

		if (!channels.empty()) {
			HANDLE h = CreateFile((dbPath + sDevIODb[DEVIO_EQUIPMENT].aucName).c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
			if (h != INVALID_HANDLE_VALUE) {

				DWORD fileSize = GetFileSize(h, 0);

				SCPFileMappingPtr fm(new SCPFileMapping(h, fileSize));

				_PDEVIO_EQUIPMENT base = (_PDEVIO_EQUIPMENT)(void*)*fm;

				int nb = fileSize / sDevIODb[DEVIO_EQUIPMENT].usSizeofStruct;
				for (int j = start; j < nb; j += stride) {

					if (base[j].sHeader.aucName[0] == '\0')
						continue;
					if (pchName != 0 && strcmp(pchName, (char*)base[j].sHeader.aucName) != 0)
						continue;
					if (base[j].ulEquipmentInterfaceNumber != interf)
						continue;
					if (stride != 1 && (base[j].aucCallAddress[0][0] == '\0' || strstr((char*)base[j].aucCallAddress[0], "??") != 0)) // modele d'equipement 
						continue;
					bool changed = false;
					for (list<Channel>::const_iterator ii = channels.begin(); ii != channels.end(); ++ii) {
						if (ii->index < 0 || ii->index >= DEVIO_MAX_CHANNEL_EQ)
							continue;

						if (ii->equal && base[j].ausChannelNumber[0] != ii->condition)
							continue;

						if (!ii->equal && exclude_idx != -1 && base[j].ausChannelNumber[exclude_idx] == exclude_cnl)
							continue;

						if (ii->equal) {
								::memcpy(base[j].aucCallAddress[ii->index], base[j].aucCallAddress[0], DEVIO_LEN_CALL_ADDRESS + 1);
							base[j].ausChannelParametersNumber[ii->index] = base[j].ausChannelParametersNumber[0];
						}
						base[j].ausChannelNumber[ii->index] = ii->number;
						changed = true;
					}
					if (changed) {
						cout << (char*)base[j].sHeader.aucName << endl;
						modified = true;
					}
				}

				fm.reset();
				CloseHandle(h);
			}
		}
	} while (false);

	if (modified) {
		FILE* fdVersionDB = fopen((dbPath + "VersionACBin.txt").c_str(), "w+t");
		if (fdVersionDB) {
			time_t lTime;
			time(&lTime);
			fprintf(fdVersionDB, "%lld", lTime);
			fclose(fdVersionDB);
		}
	}

	MutexProjectClose();

	return 0;
}

int main(int argc, char* argv[]) {

	__try
	{
		return main2(argc, argv);
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}
	return -1;
}

