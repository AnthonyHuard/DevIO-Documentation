#pragma warning( disable: 4786 )

#include <string>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>
#include <memory>
#include <time.h>
#include <sstream>

#include <sys\types.h>
#include <sys\stat.h>

using namespace std;

#include "DevIO.h"

#include <boost/format.hpp>

unsigned long nbRemoved = 0;

typedef std::map<USHORT, std::string> EQUIPMENT_NAME;
EQUIPMENT_NAME EquipmentName;
typedef std::map<std::string, ULONG> EQUIPMENT_HANDLES;
EQUIPMENT_HANDLES EquipmentHandles;

typedef std::map<std::string, USHORT> PSD_DATA_NAME;
PSD_DATA_NAME PsdDataName;

struct Dico {
	Dico( bool u, USHORT t, DEVIO_OBJECT_NUMBER n, const char *na ) : used(u), type(t), num(n), name(na) {}
	bool used;
	USHORT type;
	DEVIO_OBJECT_NUMBER num;
	std::string name;
};
#ifndef DEVIO_CURRENT_DB_VERSION
	typedef USHORT DEVIO_OBJECT_NUMBER;
	typedef ULONG DICO_KEY;
#else
	typedef ULONGLONG DICO_KEY;
#endif

typedef vector<Dico> MemDico;
MemDico memdico;
typedef map<DICO_KEY,_DEVIO_OBJECT_HANDLE> IndexDico;
IndexDico idxdico;

typedef map<USHORT,auto_ptr<fstream> > FileCache;

bool errorDupliEq = true;

void fixDico( iostream &dico, USHORT ty, DEVIO_OBJECT_NUMBER n, bool ro, ULONG hdl, _PDEVIO_OBJECT_HEADER ph ) {
	IndexDico::key_type idx = ( IndexDico::key_type( ty ) << (sizeof(DEVIO_OBJECT_NUMBER) * 8) ) | n;
	IndexDico::iterator ii = idxdico.find( idx );
	if ( ii == idxdico.end() ) {
		size_t h;

		if( hdl < memdico.size() && (hdl > 0 || (hdl == 0 && ty == DEVIO_CHANNEL_INTERFACE)) ) {
			h = hdl;

			if ( !ro ) {
				dico.clear();
				_DEVIO_RECORD_DICTIONNARY record;
				dico.seekp( h * sizeof( record ), ios::beg);
				memset( &record, 0, sizeof record );

				record.hObjectHandle = (_DEVIO_OBJECT_HANDLE)h;
				record.usObjectType = ty;
				record.ulObjectNumber = n;
				strcpy( (PSTR)record.aucName, (PSTR)ph->aucName );
				if (ty >= DEVIO_DATA_ARRAY && ty <= DEVIO_DATA_STRING) {
					record.usBufferObjectType = ((_PDEVIO_DATA)ph)->sPhysicalValue.sBuffer.usObjectType;
					record.usBufferLengthMax = ((_PDEVIO_DATA)ph)->sPhysicalValue.sBuffer.usLengthMax;
				}

				dico.write( (char *)&record, sizeof record );
				memdico[h] = Dico( true, ty, n, (char*)record.aucName );
				idxdico[idx] = (_DEVIO_OBJECT_HANDLE)h;
			}
		}
		else {
			h = memdico.size();

			if ( !ro ) {
				dico.clear();
				dico.seekp( 0, ios::end );
				_DEVIO_RECORD_DICTIONNARY record;
				memset( &record, 0, sizeof record );

				record.hObjectHandle = (_DEVIO_OBJECT_HANDLE)h;
				record.usObjectType = ty;
				record.ulObjectNumber = n;

				dico.write( (char *)&record, sizeof record );
				memdico.push_back( Dico( false, ty, n, (char*)record.aucName ) );
				idxdico.insert( make_pair( idx, (_DEVIO_OBJECT_HANDLE)h ) );
				//idxdico[idx] = h;
			}
		}
		cout << "Entree de dico introuvable pour " << ty << "/" << n;
		if ( !ro )
			cout << " - creation handle " << h;
		cout << endl;
	} else {
		//cout << "Entree de dico " << ty << "/" << n << " OK" << endl;
		if (!ro && ph->aucName[0] != '\0' && memdico[hdl].name != (char*)ph->aucName)
		{
			if (memdico[hdl].type == ty && memdico[hdl].num == n)
			{
				cout << "Correction mnemonique dans dico pour " << ty << "/" << n << ": <" << (char*)ph->aucName << ">" << std::endl;
				dico.clear();
				_DEVIO_RECORD_DICTIONNARY record;
				dico.seekg( hdl * sizeof( record ), ios::beg);
				dico.read((char*)&record, sizeof record);
				dico.seekp( hdl * sizeof( record ), ios::beg);

				strcpy( (char*)record.aucName, (char*)ph->aucName );

				dico.write( (char *)&record, sizeof record );
				memdico[hdl] = Dico( true, ty, n, (char*)record.aucName );
				idxdico[idx] = hdl;
			}
		}
	}
}


void dupliObject( iostream &dico, iostream &is, USHORT len, USHORT ty, const string &n, bool ro, const string& dbPath ) {
	auto_ptr<char> buf( new char[ len ] );
	auto_ptr<char> zero( new char[ len ] );
	memset( zero.get(), 0, len );
	map<_DEVIO_OBJECT_HANDLE,streampos> handles;
	while ( is.good() ) {
		streampos p = is.tellg();
		is.read( buf.get(), len );
		if ( !is.good() )
			break;
		streampos p2 = is.tellg();
		_PDEVIO_OBJECT_HEADER ph = (_PDEVIO_OBJECT_HEADER)buf.get();

		if ( ph->aucName[0] != 0 ) {
			map<_DEVIO_OBJECT_HANDLE,streampos>::iterator ii = handles.find( ph->hHandle );
			if ( ii == handles.end() ) {
				handles.insert( make_pair( ph->hHandle, p ) );

				if( ty == DEVIO_EQUIPMENT ) {
					EquipmentName.insert( make_pair( p / len, (char*)ph->aucName ));
					if (errorDupliEq)
					{
						int indice = 1;
						std::string eqName = (char*)ph->aucName;
						while (true) {
							std::pair<EQUIPMENT_HANDLES::iterator, bool> inserted = EquipmentHandles.insert( std::make_pair(eqName, ph->hHandle) );
							if (inserted.second == false) {
								if (indice == 1)
									cout << "Erreur mnemonique equipement <" << (char*)ph->aucName << "> duplique" << endl;
								if (!ro) {
									eqName = (boost::format("%s_%s") % (char*)ph->aucName % indice).str();
									if (eqName.length() > DEVIO_LEN_OBJECT_NAME)
										eqName.erase(0, eqName.length()-DEVIO_LEN_OBJECT_NAME);
									indice += 1;
								}
								else
									break;
							} else {
								if (indice > 1) {
									cout << "==> mnemonique equipement <" << (char*)ph->aucName << "> modifie en <" << eqName << ">" << endl;
									strcpy((char*)ph->aucName, eqName.c_str());
									is.seekp( p );
									is.write( buf.get(), len );
								}
								break;
							}
						}
					}
				}

				if ( ty >= DEVIO_DATA_BOOL && ty <= DEVIO_DATA_DOUBLE ) {
					_PDEVIO_DATA pData = (_PDEVIO_DATA)buf.get();

					EQUIPMENT_NAME::iterator ii = EquipmentName.find( pData->sHeaderIO.ulEquipmentNumber );
					if( ii != EquipmentName.end() ) {
						std::string name;

						if( pData->sHeaderIO.usIOType != DEVIO_INPUT_OUTPUT ) {
							name = ii->second + "!" + (char*)ph->aucName;
							PSD_DATA_NAME::iterator jj = PsdDataName.find( name );
							if( jj == PsdDataName.end() )
								PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), pData->sHeaderIO.usIOType ));
							else
								cout << "Erreur insertion equation: " << name << endl;
						}
						else {
							name = ii->second + "!" + (char*)ph->aucName + "_1";
							PSD_DATA_NAME::iterator jj = PsdDataName.find( name );
							if ( jj == PsdDataName.end() ) {
								PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), pData->sHeaderIO.usIOType ));

								name = ii->second + "!" + (char*)ph->aucName + "_2";
								jj = PsdDataName.find( name );
								if( jj == PsdDataName.end() )
									PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), pData->sHeaderIO.usIOType ));
								else
									cout << "Erreur insertion equation: " << name << endl;
							}
							else
								cout << "Erreur insertion equation: " << name << endl;
						}
					}
				}

				if ( ty >= DEVIO_DATA_BOOL && ty <= DEVIO_DATA_STRUCTURE ) {
					_PDEVIO_OBJECT_HEADER_IO pIo = (_PDEVIO_OBJECT_HEADER_IO)(ph+1);
					USHORT objectNumber = (p/len);

					if (pIo->ulBlocNumber != DEVIO_UNSIGNIFIANT)
					{
					}
				}

				if (( ty >= DEVIO_DATA_PHYSICAL && ty <= DEVIO_DATA_CHRONOMETER ) || ty == DEVIO_DATA_ALARM ) {
					_PDEVIO_PHYSICAL_DATA pAna;
					_PDEVIO_LOGICAL_DATA pLog;
					_PDEVIO_ALARM_DATA pAlarm;
					_PDEVIO_COUNTERS_DATA pCpt;
					_PDEVIO_CHRONOMETERS_DATA pChr;
					USHORT usEquipment;

					switch( ty )
					{
					case DEVIO_DATA_PHYSICAL:
						pAna = (_PDEVIO_PHYSICAL_DATA)buf.get();
						usEquipment = pAna->ulEquipmentNumber;
						break;
					case DEVIO_DATA_LOGICAL:
						pLog = (_PDEVIO_LOGICAL_DATA)buf.get();
						usEquipment = pLog->ulEquipmentNumber;
						break;
					case DEVIO_DATA_ALARM:
						pAlarm = (_PDEVIO_ALARM_DATA)buf.get();
						usEquipment = pAlarm->sLogical.ulEquipmentNumber;
						break;
					case DEVIO_DATA_COUNTER:
						pCpt = (_PDEVIO_COUNTERS_DATA)buf.get();
						usEquipment = pCpt->ulEquipmentNumber;
						break;
					case DEVIO_DATA_CHRONOMETER:
						pChr = (_PDEVIO_CHRONOMETERS_DATA)buf.get();
						usEquipment = pChr->ulEquipmentNumber;
						break;
					}

					if( usEquipment != DEVIO_UNSIGNIFIANT_S )
					{
						EQUIPMENT_NAME::iterator ii = EquipmentName.find( usEquipment );

						if( ii != EquipmentName.end() )
						{
							std::string name;

							if( ty != DEVIO_DATA_CHRONOMETER )
							{
								name = ii->second + "!" + (char*)ph->aucName;
								PSD_DATA_NAME::iterator jj = PsdDataName.find( name );
								if( jj == PsdDataName.end() )
									PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), 0 ));
								else
									cout << "Erreur insertion equation: " << name << endl;
							}
							else
							{
								name = ii->second + "!" + (char*)ph->aucName + "_1";
								PSD_DATA_NAME::iterator jj = PsdDataName.find( name );
								if( jj == PsdDataName.end() )
								{
									PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), 2 ));

									name = ii->second + "!" + (char*)ph->aucName + "_2";
									jj = PsdDataName.find( name );
									if( jj == PsdDataName.end() )
										PsdDataName.insert( make_pair( _strupr( (char*)name.c_str() ), 2 ));
									else
										cout << "Erreur insertion equation: " << name << endl;
								}
								else
									cout << "Erreur insertion equation: " << name << endl;

							}
						}
					}
				}


				// Verification de coherence avec le dico
				_DEVIO_RECORD_DICTIONNARY record;
				dico.seekg( ph->hHandle * sizeof( _DEVIO_RECORD_DICTIONNARY ) );
				dico.read( (char *)&record, sizeof record );
				if ( !dico.good() ) {
					dico.clear();
					cout << "Probleme d'acces au dictionnaire - handle " << ph->hHandle << endl;

					if (!ro) {
						// Voir s'il ne faut pas etendre le dictionnaire
						cout << "Suppression de l'objet " << (p/len) << " dans le fichier " << n << endl;
						is.seekp( p );
						memset(buf.get(), '\0', len);
						is.write( buf.get(), len );
					}
				} else {
					if ( record.usObjectType != ty || record.ulObjectNumber != (p/len) || record.aucName[0] == 0 ) {
						cout << "Probleme de coherence dico/" << n 
							<< ": Trouve " << record.usObjectType << "," << record.ulObjectNumber << ",'" << record.aucName << "'," << record.hObjectHandle 
							<< " - Attendu " << ty << "," << (p/len) << ",'" << ph->aucName << "'," << ph->hHandle << endl;
						if (!ro) {
							if (record.usObjectType != 0 || record.ulObjectNumber != 0) {
								cout << "Suppression de l'objet " << (p/len) << " dans le fichier " << n << endl;
								is.seekp( p );
								memset(buf.get(), '\0', len);
								is.write( buf.get(), len );
							}
						}
					}
				}
			} else {
				cout << nbRemoved << " " << n << " " << p << "(" << (p/len) << ") " << ph->aucName << " " << ph->hHandle << " duplique ( original en " << ii->second << "(" << (ii->second/len) << ") )"<< endl;

				if ( !ro ) {
					if ( ty <= DEVIO_EQUIPMENT_INTERFACE ) {
						// Effacement de l'enregistrement courant. L'original est le bon.
						is.seekp( p );
						is.write( zero.get(), len );
					} else {
						// Mise a jour de l'enregistrement original
						is.seekp( ii->second );
						is.write( buf.get(), len );

						// Effacement enregistrement courant
						is.seekp( p );
						is.write( zero.get(), len );
					}

					// Positionnement a la fin
					is.seekg( p2 );
				}

				fixDico( dico, ty, p / len, ro, ph->hHandle, ph );

				nbRemoved += 1;
			}
		} else {
			// cout << "trou en " << ty << "/" << (p / len) << endl;
		}
		// Verification qu'il existe bien un "trou" dans le dico
		fixDico( dico, ty, p / len, ro, ph->hHandle, ph );
	}
}


void cleanPseudoCode( const char* pszFolder, bool ro )
{
HANDLE hFile = NULL;
WIN32_FIND_DATA sJobInfos;
CHAR achFile[MAX_PATH + 1];

	sprintf( achFile, "%s\\*.psd", pszFolder );
	hFile = FindFirstFile( achFile, &sJobInfos );

	while ( hFile != INVALID_HANDLE_VALUE )
	{
		BOOL ioTypeIO = false;
		std::string name = sJobInfos.cFileName;
		name.erase( name.length() - 4 );
		PSD_DATA_NAME::iterator ii = PsdDataName.find( _strupr( (char*)name.c_str() ) );

		if( ii == PsdDataName.end() )
		{
			cout << "Equation " << sJobInfos.cFileName << " deleted" << endl;
			if( !ro )
			{
				sprintf( achFile, "%s\\%s", pszFolder, sJobInfos.cFileName );
				DeleteFile( achFile );
			}
		}

		if (FindNextFile( hFile, &sJobInfos ) == false)
		{
			FindClose(hFile);
			hFile = INVALID_HANDLE_VALUE;
		}
	}
}

void truncatePredefinedFileElyo( const char* pszFile, unsigned short usSize, DEVIO_OBJECT_NUMBER usNumber, bool ro )
{
HANDLE hFile = NULL;

	hFile = CreateFile( pszFile, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
	if( hFile )
	{
		DWORD dwSize = GetFileSize( hFile, NULL );
		if( dwSize > ( usSize * usNumber ) )
		{
			cout << "File " << pszFile << " truncated" << endl;

			if( !ro )
			{
				if( SetFilePointer( hFile, usSize * usNumber, NULL, FILE_BEGIN ) != INVALID_SET_FILE_POINTER )
				{
					// tronquer le fichier
					if( SetEndOfFile( hFile ) == 0 )
						DWORD dwError = GetLastError( );
				}
				else
					DWORD dwError = GetLastError( );
			}
		}

		CloseHandle( hFile );
	}

}

void correctOutputPseudoCodeElyo( const char* pszFolder, bool ro )
{
HANDLE hFile = NULL;
WIN32_FIND_DATA sJobInfos;
BOOL bFile;
CHAR achFile[MAX_PATH + 1];
CHAR achBuffer[1024];
PCHAR pch;
FILE* pFile;
CHAR achOld[] = "|30|0|2,";
CHAR achNew[] = "|31|0|2,";

	sprintf( achFile, "%s\\*.psd", pszFolder );
	hFile = FindFirstFile( achFile, &sJobInfos );

	if( hFile != INVALID_HANDLE_VALUE )
	{
		do
		{
			sprintf( achFile, "%s\\%s", pszFolder, sJobInfos.cFileName );
			pFile = fopen( achFile, "r+" );
			if( pFile )
			{
				memset( &achBuffer, 0, 1024 );
				fgets( achBuffer, 1024, pFile );
				pch = strstr( achBuffer, achOld );
				if( pch )
				{
					cout << "Equation " << achBuffer << " " << achFile << " modified" << endl;
					if( !ro )
					{
						strncpy( &achBuffer[pch - achBuffer + 1], achNew, strlen( achNew ));
						fseek( pFile, 0, SEEK_SET );
						fputs( achBuffer, pFile );
					}
				}

				fclose( pFile );
			}

			bFile = FindNextFile( hFile, &sJobInfos );
		
		} while( bFile );
		
		FindClose( hFile);
	}
	
}

struct _DEVIO_DECODE_MEMORY {
	CHAR			aucName[DEVIO_LEN_OBJECT_NAME+1];
	USHORT			usType;
	USHORT			usSizeofStruct;
	void (*fct)( iostream &dico, iostream &is, USHORT len, USHORT ty, const string &n, bool ro, const string& dbPath );
	CHAR *			desc;
} sDevIODb[] = {
	{"-"},
	{DEVIO_DB_FILE_CHANNEL_INTERFACE,	DEVIO_CHANNEL_INTERFACE,	sizeof(_DEVIO_CHANNEL_INTERFACE), dupliObject},
	{DEVIO_DB_FILE_CHANNEL_PARAMETERS,	DEVIO_CHANNEL_PARAMETERS,	sizeof(_DEVIO_CHANNEL_PARAMETERS), dupliObject},
	{DEVIO_DB_FILE_BOARD,				DEVIO_BOARD,				sizeof(_DEVIO_BOARD), dupliObject},
	{DEVIO_DB_FILE_CHANNEL,				DEVIO_CHANNEL,				sizeof(_DEVIO_CHANNEL), dupliObject},
	{DEVIO_DB_FILE_EQUIPMENT_INTERFACE,	DEVIO_EQUIPMENT_INTERFACE,	sizeof(_DEVIO_EQUIPMENT_INTERFACE), dupliObject},
	{DEVIO_DB_FILE_EQUIPMENT,			DEVIO_EQUIPMENT,			sizeof(_DEVIO_EQUIPMENT), dupliObject},

	{DEVIO_DB_FILE_BLOCK,				DEVIO_BLOC,					sizeof(_DEVIO_BLOC)},

	{DEVIO_DB_FILE_DATA_BOOL,			DEVIO_DATA_BOOL,			sizeof(_DEVIO_DATA), dupliObject, "bool"},
	{DEVIO_DB_FILE_DATA_BYTE,			DEVIO_DATA_BYTE,			sizeof(_DEVIO_DATA), dupliObject, "byte"},
	{DEVIO_DB_FILE_DATA_UCHAR,			DEVIO_DATA_UCHAR,			sizeof(_DEVIO_DATA), dupliObject, "uchar"},
	{DEVIO_DB_FILE_DATA_CHAR,			DEVIO_DATA_CHAR,			sizeof(_DEVIO_DATA), dupliObject, "char"},
	{DEVIO_DB_FILE_DATA_USHORT,			DEVIO_DATA_USHORT,			sizeof(_DEVIO_DATA), dupliObject, "ushort"},
	{DEVIO_DB_FILE_DATA_SHORT,			DEVIO_DATA_SHORT,  			sizeof(_DEVIO_DATA), dupliObject, "short"},
	{DEVIO_DB_FILE_DATA_UINT,			DEVIO_DATA_UINT,  			sizeof(_DEVIO_DATA), dupliObject, "uint"},
	{DEVIO_DB_FILE_DATA_INT,			DEVIO_DATA_INT,  			sizeof(_DEVIO_DATA), dupliObject, "int"},
	{DEVIO_DB_FILE_DATA_ULONG,			DEVIO_DATA_ULONG,			sizeof(_DEVIO_DATA), dupliObject, "ulong"},
	{DEVIO_DB_FILE_DATA_LONG,			DEVIO_DATA_LONG,			sizeof(_DEVIO_DATA), dupliObject, "long"},
	{DEVIO_DB_FILE_DATA_FLOAT,			DEVIO_DATA_FLOAT,			sizeof(_DEVIO_DATA), dupliObject, "float"},
	{DEVIO_DB_FILE_DATA_DOUBLE,			DEVIO_DATA_DOUBLE,			sizeof(_DEVIO_DATA), dupliObject, "double"},
	{DEVIO_DB_FILE_DATA_ARRAY,			DEVIO_DATA_ARRAY,			sizeof(_DEVIO_DATA), dupliObject },
	{DEVIO_DB_FILE_DATA_STRUCTURE,		DEVIO_DATA_STRUCTURE,		sizeof(_DEVIO_DATA), dupliObject },
	{DEVIO_DB_FILE_DATA_STRING,			DEVIO_DATA_STRING,			sizeof(_DEVIO_DATA), dupliObject },

	{DEVIO_DB_FILE_DATA_DAY_TIME,		DEVIO_DATA_DAY_TIME,		sizeof(_DEVIO_DAY_TIME_DATA), dupliObject},
	{DEVIO_DB_FILE_DATA_HISTORICAL,		DEVIO_DATA_HISTORICAL,		sizeof(_DEVIO_HISTORICAL_DATA), dupliObject},
	{"-"},
	{DEVIO_DB_FILE_DATA_FILE,			DEVIO_DATA_FILE,			sizeof(_DEVIO_FILE_DATA), dupliObject},

	{DEVIO_DB_FILE_DATA_PHYSICAL,		DEVIO_DATA_PHYSICAL,		sizeof(_DEVIO_PHYSICAL_DATA), dupliObject},
	{DEVIO_DB_FILE_DATA_LOGICAL,		DEVIO_DATA_LOGICAL,			sizeof(_DEVIO_LOGICAL_DATA), dupliObject},
	{DEVIO_DB_FILE_DATA_COUNTER,		DEVIO_DATA_COUNTER,			sizeof(_DEVIO_COUNTERS_DATA), dupliObject},
	{DEVIO_DB_FILE_DATA_CHRONOMETER,	DEVIO_DATA_CHRONOMETER,		sizeof(_DEVIO_CHRONOMETERS_DATA), dupliObject},

	{DEVIO_DB_FILE_TASK,				DEVIO_TASK,					sizeof(_DEVIO_TASK), dupliObject},
	{DEVIO_DB_FILE_GROUP,				DEVIO_GROUP,				sizeof(_DEVIO_GROUP), dupliObject},
	{DEVIO_DB_FILE_SCRIPT,				DEVIO_SCRIPT,				sizeof(_DEVIO_SCRIPT), dupliObject},
	{DEVIO_DB_FILE_CONTEXT,				DEVIO_GROUP_CONTEXT,		sizeof(_DEVIO_GROUP_CONTEXT), dupliObject},
	{DEVIO_DB_FILE_DATA_ALARM,			DEVIO_DATA_ALARM,			sizeof(_DEVIO_ALARM_DATA), dupliObject},
	{""}
};

int main( int argc, char *argv[] ) {
	string dbPath;
	bool readOnly = true, dumpHisto = false, errorElyo = false, errorArchive = false;
	for ( int a = 1; a < argc; ++a ) {
		if ( argv[ a ][0] != '-' ) {
			dbPath = argv[ a ];
			dbPath += "\\";
		} else if ( strcmp( argv[ a ], "-w" ) == 0 ) {
			readOnly = false;
		} else if ( strcmp( argv[ a ], "-h" ) == 0 ) {
			dumpHisto = true;
		} else if ( strcmp( argv[ a ], "-psd" ) == 0 ) {
			errorElyo = true;
		} else if ( strcmp( argv[ a ], "-a" ) == 0 ) {
			errorArchive = true;
		} else if ( strcmp( argv[ a ], "-d" ) == 0 ) {
			errorDupliEq = true;
		}
	}

	cout << "remdupli - version du " __DATE__ << endl;
	if ( readOnly )
		cout << "   en lecture seule" << endl;

	cout << "Verification des donnees..." << endl;
	cerr << "Verification des donnees..." << endl;

	std::map<USHORT, DEVIO_OBJECT_NUMBER> lastNum;
	fstream dictionnary( ( dbPath + DEVIO_DB_FILE_DICTIONNARY ).c_str(), ios_base::in | ios_base::out | ios_base::binary );
	int h = 0;
	while ( dictionnary.good() ) {
		_DEVIO_RECORD_DICTIONNARY record;
		streampos pd1 = dictionnary.tellg();
		dictionnary.read( (char *)&record, sizeof record );
		if ( !dictionnary.good() )
			break;

		memdico.push_back( Dico( record.aucName[0] != 0, record.usObjectType, record.ulObjectNumber, (char*)record.aucName ) );
		IndexDico::key_type idx = ( IndexDico::key_type( record.usObjectType ) << (sizeof record.ulObjectNumber * 8) ) | record.ulObjectNumber;
		std::pair<IndexDico::iterator,bool> res = idxdico.insert( make_pair( idx, h ) );
		if (!res.second && record.usObjectType != 0) {
			cout << "Entree de dico (" << h << ") deja existante pour l'objet " << record.usObjectType << "/" << record.ulObjectNumber << ". Deja reference dans handle " << res.first->second << endl;
		}
		h += 1;
	}
	dictionnary.clear();

	for ( int i = 0; string( sDevIODb[ i ].aucName ) != ""; ++i ) {
		if( errorElyo ) {
			switch( sDevIODb[i].usType ) {
				case DEVIO_CHANNEL_INTERFACE:
					truncatePredefinedFileElyo( (dbPath + sDevIODb[i].aucName ).c_str(), sDevIODb[i].usSizeofStruct, 9, readOnly );
					break;
				case DEVIO_CHANNEL_PARAMETERS:
					truncatePredefinedFileElyo( (dbPath + sDevIODb[i].aucName ).c_str(), sDevIODb[i].usSizeofStruct, 32, readOnly );
					break;
				case DEVIO_BOARD:
					truncatePredefinedFileElyo( (dbPath + sDevIODb[i].aucName ).c_str(), sDevIODb[i].usSizeofStruct, 1, readOnly );
					break;
				case DEVIO_CHANNEL:
					truncatePredefinedFileElyo( (dbPath + sDevIODb[i].aucName ).c_str(), sDevIODb[i].usSizeofStruct, 92, readOnly );
					break;
				case DEVIO_EQUIPMENT_INTERFACE:
					truncatePredefinedFileElyo( (dbPath + sDevIODb[i].aucName ).c_str(), sDevIODb[i].usSizeofStruct, 11, readOnly );
					break;
				default:
					break;
			}
		}

		int j = 0;
		if ( sDevIODb[ i ].fct ) {
			fstream ifs( ( dbPath + sDevIODb[ i ].aucName ).c_str(), ios_base::in | ios_base::out | ios_base::binary );
			if ( ifs.good() ) {
				sDevIODb[ i ].fct( dictionnary, ifs, sDevIODb[ i ].usSizeofStruct, sDevIODb[ i ].usType, sDevIODb[ i ].aucName, readOnly, dbPath );
			}
		}
	}

	cout << "Verification du dictionnaire..." << endl;
	cerr << "Verification du dictionnaire..." << endl;
	FileCache files;
	dictionnary.clear();
	dictionnary.seekg( 0 );
	h = 0;
	while ( dictionnary.good() ) {
		_DEVIO_RECORD_DICTIONNARY record;
		streampos pd1 = dictionnary.tellg();
		dictionnary.read( (char *)&record, sizeof record );
		if ( !dictionnary.good() )
			break;

		if ( strlen((PCSTR) record.aucName) > DEVIO_LEN_OBJECT_NAME ) {
			cout << "Nom trop long (>" << int(DEVIO_LEN_OBJECT_NAME) << ") " << record.hObjectHandle << endl;
		}

		USHORT type = record.usObjectType,
				len = sDevIODb[ type ].usSizeofStruct;
		FileCache::iterator ii = files.find( type );
		if ( ii == files.end() ) {
			ii = files.insert( make_pair( type,
									new fstream( ( dbPath + sDevIODb[ type ].aucName ).c_str(),
													ios_base::in | ios_base::out | ios_base::binary ) ) ).first;
		}

		if ( record.hObjectHandle != h ) {
			if ( readOnly ) {
				cout << "Incoherence de handle dans le dictionnaire : trouve " << record.hObjectHandle << " - attendu " << h << endl;
				iostream &ios = *files[ type ];
				if( ios.good() && type != DEVIO_BLOC ) {
					streampos p = record.ulObjectNumber * len;
					ios.seekg( p );
					auto_ptr<char> buf( new char[ len ] );
					ios.read( buf.get(), len );
					if ( ios.good() ) {
						_PDEVIO_OBJECT_HEADER ph = (_PDEVIO_OBJECT_HEADER)buf.get();
						cout << "    dico name: " << record.aucName << endl;
						cout << "    object name: " << ph->aucName << "." << ph->hHandle << endl;
					}
				}
			} else {
				cout << "Correction du handle dans le dictionnaire : " << record.hObjectHandle << " -> " << h << endl;
				record.hObjectHandle = h;
				dictionnary.seekp( pd1 );
				dictionnary.write( (char *)&record, sizeof record );
			}
		}

		iostream &ios = *files[ type ];
		if( ios.good() )
		{
			streampos p = record.ulObjectNumber * len;
			ios.seekg( p );
			auto_ptr<char> buf( new char[ len ] );
			ios.read( buf.get(), len );
			if ( ios.good() ) {
				_PDEVIO_OBJECT_HEADER ph = (_PDEVIO_OBJECT_HEADER)buf.get();
				if ( record.aucName[0] == 0 && ph->aucName[0] != 0 ) {
					// Incohérence. Mise à zéro de la structure qui devrait être un "trou"
					cout << "Donnee non referencee dans '" << sDevIODb[ type ].aucName << "': '" << ph->aucName << "' " << h << " pos " << p << "(" << (p/len) << ")" << endl;
					if ( !readOnly ) {
						ios.seekp( p );
						for ( int i = 0; i < len; ++i ) ios.put( 0 );
					}
					fixDico( dictionnary, type, p / len, readOnly, ph->hHandle, ph );
				} else if ( record.aucName[0] != 0 && ph->aucName[0] == 0 ) {
					// Incohérence. Le dico pointe sur des data inexistant
					cout << "Donnee dans dico introuvable dans '" << sDevIODb[ type ].aucName << "': '" << record.aucName << "' " << h << " pos " << p << "(" << (p/len) << ")" << endl;
					if ( !readOnly ) {
						dictionnary.seekp( pd1 );
						dictionnary.put( 0 );
						dictionnary.seekg( pd1 + (streampos)sizeof record );
					}
				}
				else if( errorArchive && record.aucName[0] == ph->aucName[0] && ph->aucName[0] != 0 && ph->aucName[0] != '_' ) //DDM7141
				{
					if(!(ph->ulClients & DEVIO_EXCEL) && type >= DEVIO_DATA_BOOL && type <= DEVIO_DATA_STRING)
					{
						cout << "donnee non archivee '" << sDevIODb[ type ].aucName << "': '" << ph->aucName << "' " << h << " pos " << p << "(" << (p/len) << ")" << endl;
						cerr << "donnee non archivee '" << sDevIODb[ type ].aucName << "': '" << ph->aucName << "' " << h << " pos " << p << "(" << (p/len) << ")" << endl;
						if ( ph->hHandle == record.hObjectHandle && !readOnly ) {
							ph->ulClients |= DEVIO_EXCEL;
							ios.seekp( p );
							char* head = (char*) ph;
							for ( int i = 0; i < sizeof(_DEVIO_OBJECT_HEADER); ++i ) ios.put(head[i]);
						}
					}

					if( type == DEVIO_EQUIPMENT )
					{
						_PDEVIO_EQUIPMENT eq = (_PDEVIO_EQUIPMENT)buf.get();
						if( eq->ausChannelNumber[0] == DEVIO_UNSIGNIFIANT || eq->ausChannelParametersNumber[0] == DEVIO_UNSIGNIFIANT)
						{
							cout << "1er canal eronne equipement : " << eq->sHeader.aucName << endl;
							if ( !readOnly ) {
								if (eq->ausChannelNumber[0] == DEVIO_UNSIGNIFIANT)
									eq->ausChannelNumber[0] = 0;
								if (eq->ausChannelParametersNumber[0] == DEVIO_UNSIGNIFIANT)
									eq->ausChannelParametersNumber[0] = 0;

								fstream &equipment = *files[ DEVIO_EQUIPMENT ];
								equipment.clear();
								equipment.seekg( record.ulObjectNumber * sizeof _DEVIO_EQUIPMENT );
								equipment.write((PCSTR)eq, sizeof _DEVIO_EQUIPMENT);
							}
						}
					}

				} else {
					// Incoherence. Le dico pointe en dehors du fichier
				}
			} else {
				// Incohérence. Le dico pointe en dehors du fichier
			}
		}
		h += 1;
	}

	cout << "Verification des liens" << endl;
	cerr << "Verification des liens" << endl;

	FileCache::iterator ii = files.find( DEVIO_DATA_HISTORICAL );
	if ( ii == files.end() ) {
		ii = files.insert( make_pair( DEVIO_DATA_HISTORICAL,
										std::auto_ptr<std::fstream>(new fstream( ( dbPath + DEVIO_DB_FILE_DATA_HISTORICAL ).c_str(),
												ios_base::in | ios_base::out | ios_base::binary ) ) ) ).first;
	}

	fstream &histo = *files[ DEVIO_DATA_HISTORICAL ];

	ULONG ulNbLinkFixed = 0;
	struct stat statFileHisto;
	stat( ( dbPath + DEVIO_DB_FILE_HISTOLINK ).c_str(), &statFileHisto );
	ULONG ulHlinkSize = statFileHisto.st_size;

	fstream hlink( ( dbPath + DEVIO_DB_FILE_HISTOLINK ).c_str(), ios_base::in | ios_base::out | ios_base::binary );
	bool skipRead = false;
	while ( hlink.good() ) {
		streampos p = hlink.tellg();
		_DEVIO_OBJECTHISTO_LINK linkrec;
		if (!skipRead ) {
			hlink.read( (char *)&linkrec, sizeof linkrec );
			if ( !hlink.good() )
				break;
		}
		skipRead = false;

		histo.clear();
		histo.seekg( linkrec.ulHistoNumber * sizeof _DEVIO_HISTORICAL_DATA );
		_DEVIO_HISTORICAL_DATA historec;
		histo.read( (char *)&historec, sizeof historec );
		if ( !histo.good() || historec.sHeader.aucName[0] == '\0' ) {
			cout << "Histo " << linkrec.ulHistoNumber << " absent du fichier " << DEVIO_DB_FILE_DATA_HISTORICAL << endl;
			continue;
		}

		USHORT type = linkrec.usDataType;

		if (type < DEVIO_DATA_BOOL || type > DEVIO_DATA_STRING) {
			cout << "Lien donnee errone (type incoherent) : " << linkrec.usDataType << "/" << linkrec.usDataNumber;
			if (!readOnly) {
				cout << " -> suppression" << std::endl;
				ulHlinkSize -= sizeof( linkrec );
				if (ulHlinkSize == 0)
					break;
				hlink.seekg( ulHlinkSize );
				hlink.read( (char *)&linkrec, sizeof linkrec );
				hlink.seekp( p );
				hlink.seekg( p );
				hlink.write( (char *)&linkrec, sizeof linkrec );
				skipRead = true;
			} else {
				cout << std::endl;
			}
		} else {
			USHORT len = sDevIODb[ type ].usSizeofStruct;
			FileCache::iterator ii = files.find( type );
			if ( ii == files.end() ) {
				ii = files.insert( make_pair( type,
											std::auto_ptr<std::fstream>(new fstream( ( dbPath + sDevIODb[ type ].aucName ).c_str(),
														ios_base::in | ios_base::out | ios_base::binary ) ) ) ).first;
			}

			iostream &ios = *files[ type ];
			_DEVIO_DATA data;
			ios.clear();
			ios.seekg( linkrec.usDataNumber * sizeof _DEVIO_DATA );
			ios.read( (char *)&data, sizeof data );

			if ( ios.good() && type != DEVIO_BLOC ) {
				if ( !ios.good() || data.sHeader.aucName[0] == '\0' ) {
					cout << "Donnee " << linkrec.usDataType << "/" << linkrec.usDataNumber << " absent du fichier " << sDevIODb[ type ].aucName;

					if (!readOnly) {
						cout << " -> suppression" << std::endl;
						ulHlinkSize -= sizeof( linkrec );
						if (ulHlinkSize == 0)
							break;
						hlink.seekg( ulHlinkSize );
						hlink.read( (char *)&linkrec, sizeof linkrec );
						hlink.seekp( p );
						hlink.seekg( p );
						hlink.write( (char *)&linkrec, sizeof linkrec );
						skipRead = true;
					} else {
						cout << std::endl;
					}

					continue;
				}
			}

			if (memdico.size() <= data.sHeader.hHandle || !memdico[data.sHeader.hHandle].used ||
				memdico[data.sHeader.hHandle].type != type || memdico[data.sHeader.hHandle].num != linkrec.usDataNumber) {
				cout << "Probleme de donnee: " << linkrec.usDataType << "/" << linkrec.usDataNumber << " lien incoherent avec le dictionnaire";

				if (!readOnly) {
					cout << " -> suppression" << endl;
					ulHlinkSize -= sizeof(linkrec);
					if (ulHlinkSize == 0)
						break;
					hlink.seekg(ulHlinkSize);
					hlink.read((char *)&linkrec, sizeof linkrec);
					hlink.seekp(p);
					hlink.seekg(p);
					hlink.write((char *)&linkrec, sizeof linkrec);
					skipRead = true;
				}
				else {
					cout << endl;
				}

				continue;
			}

			if ( dumpHisto || historec.sHeaderIO.ulEquipmentNumber != data.sHeaderIO.ulEquipmentNumber ) {
				if (!readOnly) {
					cout << " -> suppression" << endl;
					ulHlinkSize -= sizeof( linkrec );
					if (ulHlinkSize == 0)
						break;
					hlink.seekg( ulHlinkSize );
					hlink.read( (char *)&linkrec, sizeof linkrec );
					hlink.seekp( p );
					hlink.seekg( p );
					hlink.write( (char *)&linkrec, sizeof linkrec );
					skipRead = true;
				} else {
					cout << endl;
				}

				continue;
			}

			if ( dumpHisto || historec.sHeaderIO.ulEquipmentNumber != data.sHeaderIO.ulEquipmentNumber ) {
				FileCache::iterator ii = files.find( DEVIO_EQUIPMENT );
				if ( ii == files.end() ) {
					ii = files.insert( make_pair( DEVIO_EQUIPMENT,
													std::auto_ptr<std::fstream>( new fstream( ( dbPath + sDevIODb[ DEVIO_EQUIPMENT ].aucName ).c_str(),
															ios_base::in | ios_base::out | ios_base::binary ) ) ) ).first;
				}
				iostream &equipf = *files[ DEVIO_EQUIPMENT ];
				_DEVIO_EQUIPMENT equip, equip2;
				equipf.clear();
				equipf.seekg( historec.sHeaderIO.ulEquipmentNumber * sizeof _DEVIO_EQUIPMENT );
				equipf.read( (char *)&equip, sizeof equip );
				equipf.clear();
				equipf.seekg( data.sHeaderIO.ulEquipmentNumber * sizeof _DEVIO_EQUIPMENT );
				equipf.read( (char *)&equip2, sizeof equip2 );

				iostream &interf = *files[ DEVIO_EQUIPMENT_INTERFACE ];
				_DEVIO_EQUIPMENT_INTERFACE inter;
				interf.clear();
				interf.seekg( equip.ulEquipmentInterfaceNumber * sizeof _DEVIO_EQUIPMENT_INTERFACE );
				interf.read( (char *)&inter, sizeof inter );

				bool delLink = false;
				if ( historec.sHeaderIO.ulEquipmentNumber != data.sHeaderIO.ulEquipmentNumber )
				{
					cout << "Lien donnee errone : ";
					delLink = true;
				}
				cout << equip2.sHeader.aucName << ";" << equip2.sHeader.aucName << "." << data.sHeader.aucName << ";" << equip.sHeader.aucName << ";" << equip.sHeader.aucName << "." << linkrec.aucDataAddress << ";" << inter.sHeader.aucName;

				if (delLink && !readOnly) {
					cout << " -> suppression" << std::endl;
					ulHlinkSize -= sizeof( linkrec );
					if (ulHlinkSize == 0)
						break;
					hlink.seekg( ulHlinkSize );
					hlink.read( (char *)&linkrec, sizeof linkrec );
					hlink.seekp( p );
					hlink.seekg( p );
					hlink.write( (char *)&linkrec, sizeof linkrec );
					skipRead = true;
				} else {
					cout << std::endl;
				}

				continue;

			}
		}
	}
	hlink.close();

	if (ulHlinkSize != statFileHisto.st_size) {
		HANDLE hlinkHandle = CreateFile( ( dbPath + DEVIO_DB_FILE_HISTOLINK ).c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 );
		if (hlinkHandle != INVALID_HANDLE_VALUE) {
			if ( SetFilePointer( hlinkHandle, ulHlinkSize, 0, FILE_BEGIN ) == ulHlinkSize ) {
				SetEndOfFile( hlinkHandle );
			}
			CloseHandle( hlinkHandle );
		}
	}

	cout << "Verification des equations" << endl;
	cerr << "Verification des equations" << endl;

	cleanPseudoCode( (dbPath + DEVIO_PATH_PSEUDO).c_str(), readOnly );

	if( errorElyo )
		correctOutputPseudoCodeElyo( (dbPath + DEVIO_PATH_PSEUDO).c_str(), readOnly );


	return 0;
}
