/***E0***********************************************************************
*																			*
*	TECHNILOG	(c) Technilog - Gif Sur Yvette								*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	DESCRIPTION :															*
*																			*
*																			*
*																			*
*	COMPILATION :															*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#define _DEVIO_ARCHIVES_DB_

#define INCL_BASE

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif


#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#include <sys\types.h>
#include <sys/timeb.h>


#include <map>
#include <fstream>
#include <iostream>
#include <string>
#include <iomanip>
#include <sstream>

extern "C"
{
#include "DevioKit.h"
}

#include "DevIOCreateThread.h"


#include "DevIOArchivesCSV.h"


#define ARG_LOG "-LOG "
#define ARG_PERIOD "-PERIOD "
#define ARG_FOLDER "-FOLDER "
#define ARG_HEAD "-HEAD"
#define ARG_DAILY "-DAILY"
#define ARG_DATE "-DATE "
#define ARG_TIME "-TIME "
#define ARG_STATE "-STATE"
#define ARG_ARGUMENTS "Arguments: "
#define ARG_MNEMO "-M "
#define ARG_HEADER "-H \""
#define ARG_TRUE "-T \""
#define ARG_FALSE "-F \""
#define ARG_DECIMAL "-D "
#define ARG_SEPCOMMA "-SEPCOMMA"

#define SEP_POINT '.'
#define SEP_COMMA ','
#define DEF_SEPDECI SEP_POINT

#define MUTEX_ACCESS_CSV_VALUES "MUTEX_ACCESS_CSV_VALUES"


#define MIN_PERIOD_ARCHIVE 5
#define MIN_PERIOD_READ_MS 5000

#define THREAD_PERIOD 100

#define MAX_CSV_LINES 65536
#define MAX_CSV_COLUMNS 256
#define MAX_CSV_RECORDS 65535

#define MIN_CHAR_FOLDER 2
#define MAX_DECIMAL 15
#define MAX_BUFFER_STRING 308
#define NO_USHORT_PARAM 0xffff

#define LEN_LOG_MSG 255
CHAR achLogMsg[LEN_LOG_MSG];

USHORT usPeriodRead = MIN_PERIOD_ARCHIVE;


typedef struct _sContextCSV {
	USHORT usPeriod;
	std::string strPathCSV;
	std::string strPathBin;
	BOOL bHead;
	BOOL bLog;
	CHAR chSepDeci;
	BOOL bState;
	USHORT usDaily;
	int iDay;
	FILE *hFileLog;
	USHORT usNumberLog;
	HANDLE hMutexAccessValues;
	HANDLE hThreadValuesCSV;
	BOOL bEndThreadValuesCSV;
	USHORT usNumberData;
	ULONG ulRecordsFile;
	ULONG ulRecordsPeriod;
	BOOL bReceivePeriod;
	USHORT usDate;
	USHORT usTime;
	DOUBLE dTimeReference;
} S_CONTEXT_CSV, *PS_CONTEXT_CSV;

S_CONTEXT_CSV sCSV;


#define LEN_STATE_WORD 16

typedef struct _sValueRecord {
	_DEVIO_TIME sTime;
	CHAR achName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
	CHAR achHead[DEVIO_LEN_OBJECT_LONG_NAME + 1];
	_DEVIO_VALUE sValue;
	USHORT usState;
	USHORT usType;
	CHAR achTrue[LEN_STATE_WORD + 1];
	CHAR achFalse[LEN_STATE_WORD + 1];
	USHORT usDecimal;
} S_VALUE_RECORD, *PS_VALUE_RECORD;

PS_VALUE_RECORD psRecord = NULL;


typedef std::map<std::string, ULONG> DATA_NAME_MAP;
DATA_NAME_MAP mapDataName;



/****************************************************************************
	Code des fonctions
****************************************************************************/


std::istream & ProperGetLineChar( std::istream &is, std::string &line )
{
	while( true )
	{
		char c;
		is.get( c );
		if( !is )
			break;

		if(( c == '\r' ) || ( c == '\n' ))
			break;

		line += c;
	}

return is;
}


BOOL ReadArgString( const char* pszString, PSZ pszArg, USHORT usLengthMax, PSZ pszSave )
{
BOOL bReturn = FALSE;
LPCCH pcStr, pcChr;
USHORT usLength;

	if( pcStr = strstr( pszString, pszArg ))
	{
		if(( pcChr = strchr( &pcStr[strlen( pszArg ) + 1], '"' ))
		&& ( strlen( &pcStr[strlen( pszArg )] ) > 0 ))
		{
			usLength = static_cast<USHORT>(pcChr - ( pcStr + strlen( pszArg )));

			if( usLength && ( usLength < usLengthMax ))
			{
				strncpy( pszSave, &pcStr[strlen( pszArg )], usLength );
				bReturn = TRUE;
			}
		}
	}

return( bReturn );
}


VOID CSVWriteDecimalDigits( PSZ pszBuffer, USHORT usDecimal, DOUBLE dValue )
{
PCHAR pcChr;

	if (usDecimal <= 15)
		_snprintf( pszBuffer, MAX_BUFFER_STRING, "%.*f", usDecimal, dValue );
	else
		_snprintf( pszBuffer, MAX_BUFFER_STRING, "%g", dValue );

	if( sCSV.chSepDeci != DEF_SEPDECI )
	{
		pcChr = strchr( pszBuffer, DEF_SEPDECI );
		if( pcChr )
			pcChr[0] = sCSV.chSepDeci;
	}

}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVLogCreate									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVLogCreate( VOID )
{
CHAR achPathLog[MAX_PATH + 1];
CHAR achFileLog[MAX_PATH + 1];
struct timeb sFTime;
struct tm *tmTime;

	ftime( &sFTime );
	tmTime = localtime( &sFTime.time );

	// fermeture precedent fichier
	if( sCSV.hFileLog )
	{
		fprintf( sCSV.hFileLog, "File closed on %s", ctime( &sFTime.time ));
		fflush( sCSV.hFileLog );
		fclose( sCSV.hFileLog );
		sCSV.hFileLog = NULL;
	}

	
	DevioSetGetPathSameLevel( (char*)sCSV.strPathBin.c_str(), DEVIO_PATH_LOG, achPathLog );
	sprintf( achFileLog, "%s\\DevioArchivesCSV%ld.log", achPathLog, static_cast<ULONG>(sFTime.time) );

	sCSV.hFileLog = fopen( achFileLog, "w+t" );
	if( sCSV.hFileLog )
	{
		fprintf( sCSV.hFileLog, "File DevioArchivesCSV%ld.log created on %s", static_cast<ULONG>(sFTime.time), ctime( &sFTime.time ));
		fflush( sCSV.hFileLog );
		sCSV.usNumberLog = 1;
	}

}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVLogMsg										*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVLogMsg( BOOL bLog, INT iSize )
{
	if( sCSV.hFileLog )
	{
		if( bLog || sCSV.bLog )
		{
			if( !sCSV.usNumberLog )
				CSVLogCreate();

			fprintf( sCSV.hFileLog, "%s\n", achLogMsg );
			fflush( sCSV.hFileLog );
			sCSV.usNumberLog++;
		}
	}
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : GetTimeDouble									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DOUBLE GetTimeDouble( tm *tmTime )
{
DOUBLE dTime;
struct timeb sFTime;

	ftime( &sFTime );
	tmTime = localtime( &sFTime.time );

	dTime = sFTime.millitm;
	dTime = dTime /1000;
	dTime = sFTime.time + dTime;

return( dTime );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : TimeRecordAdjust								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DOUBLE TimeRecordAdjust( VOID )
{
DOUBLE dTime = 0L;
struct timeb sFTime;
struct tm *tmTime;
USHORT usPeriodModulo;

	usPeriodModulo = sCSV.usPeriod % 30;

	ftime( &sFTime );
	tmTime = localtime( &sFTime.time );
	
	if( usPeriodModulo == 0 )
	{
		// callage a la demie minute
		while( tmTime->tm_sec % 30 )
		{
			Sleep( 100 );
			ftime( &sFTime );
			tmTime = localtime( &sFTime.time );
		}
	}
	else
	{
		while( tmTime->tm_sec % usPeriodModulo )
		{
			Sleep( 100 );
			ftime( &sFTime );
			tmTime = localtime( &sFTime.time );
		}
	}

	dTime = sFTime.millitm;
	dTime = dTime /1000;
	dTime = sFTime.time + dTime;
	
	CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Time record (modulo %u) adjusted to %02u:%02u:%02u (%.3f)",
								usPeriodModulo,
								tmTime->tm_hour,
								tmTime->tm_min,
								tmTime->tm_sec,
								dTime ));

	// (re)init du nombre de record total pour calcul des intervalles
	sCSV.ulRecordsPeriod = 0;

return( dTime );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVReadLineArg									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVReadLineArg( const char* pchArg, BOOL bInit )
{
LPCCH pcStr, pcChr;
USHORT usLength;

	if( pcStr = strstr( pchArg, ARG_LOG ))
		sCSV.bLog = TRUE;
	else
		sCSV.bLog = FALSE;

	if( pcStr = strstr( pchArg, ARG_PERIOD ))
	{

		if( usPeriodRead != atoi( &pcStr[strlen( ARG_PERIOD )] ))
		{
			usPeriodRead = atoi( &pcStr[strlen( ARG_PERIOD )] );

			if( !bInit && ( sCSV.usPeriod != usPeriodRead ))
				CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Change period to %us", usPeriodRead ));

			if( usPeriodRead < MIN_PERIOD_ARCHIVE )
				CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Period ignored %us (min = %us) => Period = %us", usPeriodRead, MIN_PERIOD_ARCHIVE, sCSV.usPeriod ));
			else
			{
				sCSV.usPeriod = usPeriodRead;
				sCSV.dTimeReference = TimeRecordAdjust();
			}
		}
	}
	
	if( pcStr = strstr( pchArg, ARG_SEPCOMMA ))
		sCSV.chSepDeci = SEP_COMMA;

	if( pcStr = strstr( pchArg, ARG_STATE ))
		sCSV.bState = TRUE;
	else
		sCSV.bState = FALSE;

	if( bInit )
	{
		if( pcStr = strstr( pchArg, ARG_HEAD ))
			sCSV.bHead = TRUE;
		else
			sCSV.bHead = FALSE;

		if( pcStr = strstr( pchArg, ARG_DAILY )) 
		{
			if( strlen( &pcStr[strlen( ARG_DAILY )] ) > 0 )
			{
				sCSV.usDaily = atoi( &pcStr[strlen( ARG_DAILY )] );
				if( sCSV.usDaily >= 24 )
					sCSV.usDaily = 0;
			}
			else
				sCSV.usDaily = 0;
		}
		else
			sCSV.usDaily = NO_USHORT_PARAM;


		if(( pcStr = strstr( pchArg, ARG_DATE )) && ( strlen( &pcStr[strlen( ARG_DATE )] ) > 0 ))
			sCSV.usDate = atoi( &pcStr[strlen( ARG_DATE )] );

		if(( pcStr = strstr( pchArg, ARG_TIME )) && ( strlen( &pcStr[strlen( ARG_TIME )] ) > 0 ))
			sCSV.usTime = atoi( &pcStr[strlen( ARG_TIME )] );

		// reseau ou lecteur: 2 caracteres minimum
		if(( pcStr = strstr( pchArg, ARG_FOLDER )) && ( strlen( &pcStr[strlen( ARG_FOLDER )] ) > MIN_CHAR_FOLDER ))
		{
			if( pcStr[strlen( ARG_FOLDER )] == '"' )
			{
				if( strlen( &pcStr[strlen( ARG_FOLDER )] ) > ( MIN_CHAR_FOLDER + 2 ))
				{
					if( pcChr = strchr( &pcStr[strlen( ARG_FOLDER ) + 1], '"' ))
					{
						usLength = static_cast<USHORT>(pcChr - ( pcStr + strlen( ARG_FOLDER )) - 1);
						if( usLength > MIN_CHAR_FOLDER )
						{
							sCSV.strPathCSV = &pcStr[strlen( ARG_FOLDER ) + 1];
							sCSV.strPathCSV.resize( usLength );
						}
					}
				}
			}
			else
			{
				if( pcChr = strchr( &pcStr[strlen( ARG_FOLDER )], ' ' ))
				{
					usLength = static_cast<USHORT>(pcChr - ( pcStr + strlen( ARG_FOLDER)));
					if( usLength > MIN_CHAR_FOLDER )
					{
						sCSV.strPathCSV = &pcStr[strlen( ARG_FOLDER )];
						sCSV.strPathCSV.resize( usLength );
					}
				}
				else
					sCSV.strPathCSV = &pcStr[strlen( ARG_FOLDER )];
			}
		}
	}
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVReadLineData								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVReadLineData( const char* pchLine, USHORT usLine )
{
LPCCH pcStr, pcChr;
USHORT usLength;

	if( strlen( pchLine ))
	{
		if( strncmp( pchLine, ARG_MNEMO, strlen( ARG_MNEMO )) == 0 )
		{
			if( pcChr = strchr( &pchLine[strlen( ARG_MNEMO )], ' ' ))
				usLength = static_cast<USHORT>(pcChr - ( pchLine + strlen( ARG_MNEMO )));
			else
				// pas d'espace, il n'y aura pas de nom specifique pour la colonne
				usLength = static_cast<USHORT>(strlen( pchLine ) - strlen( ARG_MNEMO ));

			if( usLength )
			{
				if( usLength <= DEVIO_LEN_OBJECT_LONG_NAME )
				{
					CHAR achMnemo[DEVIO_LEN_OBJECT_LONG_NAME + 1];

					strncpy( achMnemo, &pchLine[strlen( ARG_MNEMO )], usLength );
					achMnemo[usLength] = '\0';

					DATA_NAME_MAP::iterator ii = mapDataName.find( achMnemo );

					if( ii == mapDataName.end() )
					{
						mapDataName[achMnemo] = sCSV.usNumberData;

						if( !sCSV.usNumberData )
						{
							psRecord = (PS_VALUE_RECORD)DevIOMemAlloc( sizeof( S_VALUE_RECORD ));
							memset( psRecord, 0, sizeof( S_VALUE_RECORD ));

						}
						else
						{
							psRecord = (PS_VALUE_RECORD)DevIOMemReAlloc( psRecord, ( sCSV.usNumberData + 1 ) * sizeof( S_VALUE_RECORD ));
							memset( &psRecord[sCSV.usNumberData], 0, sizeof( S_VALUE_RECORD ));
						}

						strcpy( psRecord[sCSV.usNumberData].achName, achMnemo );
						psRecord[sCSV.usNumberData].usDecimal = NO_USHORT_PARAM;

						// recherche d'une entete particuliere
						if( !ReadArgString( pchLine, ARG_HEADER, DEVIO_LEN_OBJECT_LONG_NAME, psRecord[sCSV.usNumberData].achHead ))
							strcpy( psRecord[sCSV.usNumberData].achHead, achMnemo );

						// recherche de mots d'etats
						ReadArgString( pchLine, ARG_TRUE, LEN_STATE_WORD, psRecord[sCSV.usNumberData].achTrue );
						ReadArgString( pchLine, ARG_FALSE, LEN_STATE_WORD, psRecord[sCSV.usNumberData].achFalse );

						// recherche des decimales pour les reels
						if(( pcStr = strstr( pchLine, ARG_DECIMAL )) && ( strlen( &pcStr[strlen( ARG_DECIMAL )] ) > 0 ))
						{
							psRecord[sCSV.usNumberData].usDecimal = atoi( &pcStr[strlen( ARG_DECIMAL )] );
							if( psRecord[sCSV.usNumberData].usDecimal > MAX_DECIMAL )
								psRecord[sCSV.usNumberData].usDecimal = NO_USHORT_PARAM;
						}

						CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Added mnemonic \"%s\" at position %u (Header = %s)", achMnemo, sCSV.usNumberData, psRecord[sCSV.usNumberData].achHead ));

						// 1 donnee en +
						sCSV.usNumberData++;

					}
					else
						CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Mnemonic line %u already saved at position %u", usLine, ii->second ));
				}
				else
					CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Mnemonic ignored line %s (too long)", pchLine ));
			}
			else
				CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Mnemonic ignored line %u (no)", usLine ));
		}
		else
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Line %u in file .ini ignored", usLine ));
	}

}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVReadFileIni									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
USHORT CSVReadFileIni( std::string strPath, BOOL bInit )
{
USHORT usError = DEVIO_OK;
std::string strFile;
BOOL bFirstLine = TRUE;
BOOL bAnalyse = FALSE;
USHORT usLine = 0;

	strFile = strPath;
	strFile += "\\DevIOArchivesCSV.ini";

	std::ifstream inputFile( strFile.c_str() );
	if( inputFile)
	{
		std::string line;
		
		while( !inputFile.eof() )
		{
			line.erase();
			ProperGetLineChar( inputFile, line );
			usLine++;

			if( inputFile)
				bAnalyse = TRUE;
			else
			{
				if( inputFile.eof() )
				{
					// fin de fichier mais si pas de LF, la ligne contient peut etre des caracteres
					if( line.size() )
						bAnalyse = TRUE;

				}
			}

			if( bAnalyse )
			{
				if( bFirstLine )
				{
					// arguments pas encore lus: c'est la 1ere ligne
					if( strncmp( line.c_str(), ARG_ARGUMENTS, strlen( ARG_ARGUMENTS )) == 0 )
						CSVReadLineArg( line.c_str(), bInit ); 

					bFirstLine = FALSE;

					// initialisation: lecture de tout le fichier
					if( !bInit )
						break;
				}
				else
					CSVReadLineData( line.c_str(), usLine );

				bAnalyse = FALSE;
			}
		}
	}
	else
	{
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Impossible to open file %s", strFile.c_str() ));
		usError = DEVIO_SYSTEM_ERROR;
	}

return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVReadFileIni									*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVFileWriteValues( std::ofstream &osFile, struct tm *tmTime, unsigned long ulIncrementPeriod )
{
USHORT usIndex;
CHAR achBuffer[MAX_BUFFER_STRING + 1];

	if( osFile )
	{
		if( sCSV.bReceivePeriod )
		{
			if( sCSV.usNumberData )
			{
				for( usIndex = 0; usIndex < sCSV.usNumberData; usIndex++ )
				{
					memset( achBuffer, 0, MAX_BUFFER_STRING + 1 );

					if( psRecord[usIndex].usState == DEVIO_OK )
					{
						if( psRecord[usIndex].usType & DEVIO_DATA_TYPE_2_DOUBLE )
							// valeur convertie => double
							sprintf( achBuffer, "%g", psRecord[usIndex].sValue.d );
						else
						{
							switch( psRecord[usIndex].usType )
							{
							case DEVIO_DATA_BOOL:
								if( psRecord[usIndex].sValue.b )
								{
									if( psRecord[usIndex].achTrue[0] )
										sprintf( achBuffer, "%s", psRecord[usIndex].achTrue );
									else
										sprintf( achBuffer, "%u", psRecord[usIndex].sValue.b );
								}
								else
								{
									if( psRecord[usIndex].achFalse[0] )
										sprintf( achBuffer, "%s", psRecord[usIndex].achTrue );
									else
										sprintf( achBuffer, "%u", psRecord[usIndex].sValue.b );
								}
								break;

							case DEVIO_DATA_BYTE:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.by );
								else
									sprintf( achBuffer, "%u", psRecord[usIndex].sValue.by );
								break;

							case DEVIO_DATA_UCHAR:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.uc );
								else
									sprintf( achBuffer, "%hu", psRecord[usIndex].sValue.uc );
								break;

							case DEVIO_DATA_CHAR:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.c );
								else
									sprintf( achBuffer, "%hi", psRecord[usIndex].sValue.c );
								break;

							case DEVIO_DATA_USHORT:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.us );
								else
									sprintf( achBuffer, "%hu", psRecord[usIndex].sValue.us );
								break;

							case DEVIO_DATA_SHORT:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.s );
								else
									sprintf( achBuffer, "%hi", psRecord[usIndex].sValue.s );
								break;

							case DEVIO_DATA_UINT:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.ui );
								else
									sprintf( achBuffer, "%u", psRecord[usIndex].sValue.ui );
								break;

							case DEVIO_DATA_INT:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.i );
								else
									sprintf( achBuffer, "%i", psRecord[usIndex].sValue.i );
								break;

							case DEVIO_DATA_ULONG:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.ul );
								else
									sprintf( achBuffer, "%lu", psRecord[usIndex].sValue.ul );
								break;

							case DEVIO_DATA_LONG:
								if(( psRecord[usIndex].usDecimal != NO_USHORT_PARAM ) && ( psRecord[usIndex].usDecimal != 0 ))
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.l );
								else
									sprintf( achBuffer, "%li", psRecord[usIndex].sValue.l );
								break;

							case DEVIO_DATA_FLOAT:
								if( psRecord[usIndex].usDecimal != NO_USHORT_PARAM )
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.f );
								else
								{
									PCHAR pcChr;
									_snprintf( achBuffer, MAX_BUFFER_STRING, "%g", psRecord[usIndex].sValue.f );

									pcChr = strchr( achBuffer, '.' );
									if( pcChr )
										pcChr[0] = ',';
								}
								break;

							case DEVIO_DATA_DOUBLE:
								if( psRecord[usIndex].usDecimal != NO_USHORT_PARAM )
									CSVWriteDecimalDigits( achBuffer, psRecord[usIndex].usDecimal, psRecord[usIndex].sValue.d );
								else
								{
									PCHAR pcChr;
									_snprintf( achBuffer, MAX_BUFFER_STRING, "%g", psRecord[usIndex].sValue.d );

									pcChr = strchr( achBuffer, '.' );
									if( pcChr )
										pcChr[0] = ',';
								}
								break;

							case DEVIO_DATA_STRING:
								if( psRecord[usIndex].sValue.sBuffer.usLength )
								{
									USHORT usCmp;
									PVOID pvAddress;
									CHAR achString[2];

									pvAddress = &((PUSHORT)(psRecord[usIndex].sValue.sBuffer.pvData))[0];
									sprintf( achBuffer, "%c", *((PUSHORT)pvAddress) );

									for( usCmp = 1; usCmp < ( psRecord[usIndex].sValue.sBuffer.usLength / sizeof( USHORT )); usCmp++ )
									{
										pvAddress = &((PUSHORT)(psRecord[usIndex].sValue.sBuffer.pvData))[usCmp];
										sprintf( achString, "%c", *((PUSHORT)pvAddress) );
										strcat( achBuffer, achString );
									}
								}
								break;

							case 0:
								// type inconnu: pas de valeurs recues
								if( sCSV.bState )
									sprintf( achBuffer, "%s", DevIOStatus2Text( DEVIO_NO_BD_REFRESH ));

								break;

							default:
								// type inconnu:
								if( sCSV.bState )
									sprintf( achBuffer, "%s", DevIOStatus2Text( DEVIO_NO_DATA ));

								break;
							}
						}
					}
					else
					{
						if( sCSV.bState )
							sprintf( achBuffer, "%s", DevIOStatus2Text( (e_DEVIO_Status)psRecord[usIndex].usState ));
					}

					if((( usIndex ) == ( sCSV.usDate - 1 ))
					&& (( usIndex ) == ( sCSV.usTime - 1 )))
					{
						osFile	<< std::setw(2) << std::setfill('0') << tmTime->tm_mday << "/" 
								<< std::setw(2) << std::setfill('0') << (tmTime->tm_mon + 1) << "/" 
								<< std::setw(4) << std::setfill('0') << (tmTime->tm_year + 1900)
								<< " "
								<< std::setw(2) << std::setfill('0') << tmTime->tm_hour << ":" 
								<< std::setw(2) << std::setfill('0') << tmTime->tm_min << ":" 
								<< std::setw(2) << std::setfill('0') << tmTime->tm_sec;
					}
					else if(( usIndex ) == ( sCSV.usDate - 1 ))
					{
						osFile	<< std::setw(2) << std::setfill('0') << tmTime->tm_mday << "/" 
								<< std::setw(2) << std::setfill('0') << (tmTime->tm_mon + 1) << "/" 
								<< std::setw(4) << std::setfill('0') << (tmTime->tm_year + 1900);
					}
					else if(( usIndex ) == ( sCSV.usTime - 1 ))
					{
						osFile	<< std::setw(2) << std::setfill('0') << tmTime->tm_hour << ":" 
								<< std::setw(2) << std::setfill('0') << tmTime->tm_min << ":" 
								<< std::setw(2) << std::setfill('0') << tmTime->tm_sec;
					}
					else
					{
						osFile << achBuffer;
					}

					osFile << ";";

				}

				osFile << std::endl;

				sCSV.ulRecordsFile++;
				sCSV.ulRecordsPeriod += ulIncrementPeriod;
				if( sCSV.ulRecordsFile == MAX_CSV_RECORDS )
					sCSV.ulRecordsFile = 0;

				sCSV.bReceivePeriod = FALSE;

			}
		}
		else
		{
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "No record receive during period" ));
			sCSV.ulRecordsPeriod += ulIncrementPeriod;
		}
	}
	else
	{
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Output file CSV error" ));
		sCSV.ulRecordsPeriod += ulIncrementPeriod;
	}


}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : CSVFileWriteHeader								*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
VOID CSVFileWriteHeader( std::ofstream &osFile )
{

	if( osFile)
	{
		if( sCSV.usNumberData )
		{
			std::string strValues;
			USHORT usIndex;

			for( usIndex = 0; usIndex < sCSV.usNumberData; usIndex++ )
			{
				strValues += psRecord[usIndex].achHead;
				strValues += ";";
			}

			osFile	<< strValues.c_str() << std::endl;

			sCSV.ulRecordsFile++;
		}
	}
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : ThreadWriteValuesCSV							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DWORD WINAPI ThreadWriteValuesCSV( LPVOID unused )
{
DOUBLE dOverTime;
std::ofstream osFile;
BOOL bClose = FALSE;
struct timeb sFTime;
struct tm *tmTime;
DOUBLE dTime;
ULONG ulCycle = 1; // ne relie pas le fichier .ini lors du 1er passage


	ftime( &sFTime );
	tmTime = localtime( &sFTime.time );

	CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Starting thread at %02d:%02d:%02d.%03d (and waiting minimum DevIO read period: %u ms",
								tmTime->tm_hour,
								tmTime->tm_min,
								tmTime->tm_sec,
								sFTime.millitm,
								MIN_PERIOD_READ_MS ));

	// attente d' 1 periode minimum de lecture DEVIO:
	// la 1ere lecture après la connexion risque d'etre incomplete
	Sleep( 2 * MIN_PERIOD_READ_MS );

	sCSV.dTimeReference = TimeRecordAdjust();

	while( !sCSV.bEndThreadValuesCSV )
	{
		dTime = GetTimeDouble( tmTime );

		// calcul du depassement de la periode (1er archivage des le debut)
		dOverTime = dTime - sCSV.dTimeReference - ( sCSV.usPeriod * sCSV.ulRecordsPeriod );

		if( dOverTime > sCSV.usPeriod )
		{
			// heure de PC a avance de + d'une periode: reajustement
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "PC clock has changed (forward): adjusting ..." ));
			sCSV.dTimeReference = TimeRecordAdjust();
		}
		else if ( dOverTime < -(sCSV.usPeriod) )
		{
			// heure du PC a reculer de + de 1 periode: reajustement
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "PC has changed (backward): adjusting ..." ));
			sCSV.dTimeReference = TimeRecordAdjust();
		}
		else
		{
			if( dOverTime >= 0 )
			{
				if( WaitForSingleObject( sCSV.hMutexAccessValues, INFINITE) != WAIT_FAILED )
				{
					CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Recording OverTime %f at %02d:%02d:%02d (%.3f)",
												dOverTime,
												tmTime->tm_hour,
												tmTime->tm_min,
												tmTime->tm_sec,
												dTime ));

					// fichier journalier
					if( sCSV.usDaily != NO_USHORT_PARAM )
					{
						// si changement de jour ou debut de session
						if((( tmTime->tm_mday != sCSV.iDay ) && ( tmTime->tm_hour == sCSV.usDaily ))
						|| ( !bClose ))
						{
							CHAR achTime[11];
							std::string strFileCSV;
							BOOL bHead = FALSE;

							// fermeture eventuelle fichier precedent
							if( bClose )
							{
								osFile.close();
								bClose = FALSE;
							}

							if( tmTime->tm_hour < sCSV.usDaily )
							{
								time_t lTimeFile;
								struct tm *tmTimeFile;

								lTimeFile = sFTime.time - ( 24 * 3600 );
								tmTimeFile = localtime( &lTimeFile );

								sprintf( achTime, "%04u%02u%02u%02u",
													tmTimeFile->tm_year + 1900,
													tmTimeFile->tm_mon + 1,
													tmTimeFile->tm_mday,
													sCSV.usDaily );
							}
							else
							{
								sprintf( achTime, "%04u%02u%02u%02u",
													tmTime->tm_year + 1900,
													tmTime->tm_mon + 1,
													tmTime->tm_mday,
													sCSV.usDaily );
							}

							strFileCSV = sCSV.strPathCSV.c_str();
							strFileCSV += "\\CSV";
							strFileCSV += achTime;
							strFileCSV += ".csv";

							osFile.clear();
							osFile.open( strFileCSV.c_str(), std::ios_base::in );
							if( osFile )
								osFile.close();
							else
								bHead = TRUE;

							osFile.clear();
							osFile.open( strFileCSV.c_str(), std::ios_base::app );
							if( osFile )
								bClose = TRUE;
							else
							{
								// le fichier est peut-etre deja ouvert
								// cree un fichier intermediaire unique pour memorisation des valeurs
								CHAR achTemp[11];
								std::ofstream osTemp;

								sprintf( achTemp, "%.0f", dTime );

								strFileCSV = sCSV.strPathCSV.c_str();
								strFileCSV += "\\CSV";
								strFileCSV += achTime;
								strFileCSV += "_";
								strFileCSV += achTemp;
								strFileCSV += ".csv";

								osTemp.clear();
								osTemp.open( strFileCSV.c_str(), std::ios_base::app );
								if( osTemp )
								{
									// entete forcee
									CSVFileWriteHeader( osTemp );
									CSVFileWriteValues( osTemp, tmTime, 0 );
									osTemp.close();

									// rebouclage sur possibilite d'ouverture du fichier initial
									bClose = FALSE;
									CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Values written in temporary file: %s", strFileCSV.c_str() ));
								}
								else
									CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Impossible to write in temporary file: %s", strFileCSV.c_str() ));

							}

							if( sCSV.bHead && bHead )
								CSVFileWriteHeader( osFile );
							
							sCSV.iDay = tmTime->tm_mday;
						}

					}
					else // fichier par session ou par nb d'enregistrement
					{
						if( !sCSV.ulRecordsFile )
						{
							CHAR achTime[15];
							std::string strFileCSV;
							
							// fermeture eventuelle fichier precedent
							if( bClose )
							{
								osFile.close();
								bClose = FALSE;
							}

							sprintf( achTime, "%04u%02u%02u%02u%02u%02u",
												tmTime->tm_year + 1900,
												tmTime->tm_mon + 1,
												tmTime->tm_mday,
												tmTime->tm_hour,
												tmTime->tm_min,
												tmTime->tm_sec );

							strFileCSV = sCSV.strPathCSV.c_str();
							strFileCSV += "\\CSV";
							strFileCSV += achTime;
							strFileCSV += ".csv";

							osFile.open( strFileCSV.c_str() );
							if( osFile )
								bClose = TRUE;

							if( sCSV.bHead )
								CSVFileWriteHeader( osFile );
						}
					}


					// ecriture des valeurs
					CSVFileWriteValues( osFile, tmTime, 1 );
					
					ReleaseMutex( sCSV.hMutexAccessValues );
				}
			}
		}

		Sleep( THREAD_PERIOD );
		ulCycle++;

		if( ulCycle % ( MIN_PERIOD_ARCHIVE * 1000 / THREAD_PERIOD ) == 0)
			CSVReadFileIni( sCSV.strPathBin.c_str(), FALSE );
	}

	if( bClose )
		osFile.close();

	// thread arrete
	CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Thread for writing CSV values stopped" ));
	sCSV.bEndThreadValuesCSV = FALSE;

return( 0 );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : DevIOArchivesDBOpen							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen( PSZ pszDevIOPathFileBin, PSZ pszDevIOPathFileDvo, PSZ pcArguments )
{
USHORT usError = DEVIO_OK;
DWORD dwThreadID;

	memset( &sCSV, 0, sizeof( _sContextCSV ));
	// arguments par defaut
	sCSV.usPeriod = MIN_PERIOD_ARCHIVE;
	sCSV.strPathCSV = pszDevIOPathFileDvo;
	sCSV.strPathCSV += "\\History";
	sCSV.chSepDeci = DEF_SEPDECI;

	sCSV.strPathBin = pszDevIOPathFileBin;

	// fichier de log
	CSVLogCreate();

	usError = CSVReadFileIni( sCSV.strPathBin.c_str(), TRUE );

	if( !usError )
	{
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Period to archive: %us", sCSV.usPeriod ));
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Storage folder: %s", sCSV.strPathCSV.c_str() ));

		if( !sCSV.bLog )
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "No detailled logs" ));

		if( sCSV.usNumberData )
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "%u data to archive", sCSV.usNumberData ));
		else
		{
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "NO Data to archive" ));
			usError = DEVIO_NO_DATA;
		}
	}

	if( !usError )
	{
		// creation d'un mutex d'acces aux valeurs des donnees
		sCSV.hMutexAccessValues = CreateMutex( NULL, FALSE, MUTEX_ACCESS_CSV_VALUES );
		if( sCSV.hMutexAccessValues )
			CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Create Mutex %s success", MUTEX_ACCESS_CSV_VALUES ));
		else
		{
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Create Mutex %s ERROR", MUTEX_ACCESS_CSV_VALUES ));
			usError = DEVIO_SYSTEM_ERROR;
		}

		// creation d'un thread d'archivage
		sCSV.hThreadValuesCSV = DevIOCreateThread( (LPSECURITY_ATTRIBUTES)NULL,
														0, 
														ThreadWriteValuesCSV,
														NULL,
														0,
														&dwThreadID);

		if( sCSV.hThreadValuesCSV )
			CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Create Thread for writing CSV values success" ));
		else
		{
			CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Create Thread for writing CSV values ERROR" ));
			usError = DEVIO_SYSTEM_ERROR;
		}
	}

	if( usError == DEVIO_OK )
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Init DLL CSV archives success" ));
	else
		CSVLogMsg( TRUE, _snprintf( achLogMsg, LEN_LOG_MSG, "Init DLL CSV archives ERROR %u", usError ));


return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : DevIOArchivesDBClose							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose( VOID )
{
USHORT usError = DEVIO_OK;


	// arret du thread
	if( sCSV.hThreadValuesCSV )
		sCSV.bEndThreadValuesCSV = TRUE;

	// attente que le thread s'arrete
	while( sCSV.bEndThreadValuesCSV )
		Sleep( 500 );

	mapDataName.clear();

	if( WaitForSingleObject( sCSV.hMutexAccessValues, INFINITE) != WAIT_FAILED )
	{
		if( psRecord )
			DevIOMemFree( (PCHAR)psRecord );

		ReleaseMutex( sCSV.hMutexAccessValues );
	}

	if( sCSV.hFileLog )
	{
		fprintf( sCSV.hFileLog, "CSV archive ended");
		fflush( sCSV.hFileLog );
		fclose( sCSV.hFileLog );
	}
	
return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : DevIOArchivesDBRecord							*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord( _DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
												_DEVIO_TIME sDevioTime,
												ULONG ulHandle,
												PSZ pszName,
												PSZ pszDescription,
												_DEVIO_VALUE sPhysicalValue,
												USHORT usState,
												USHORT usType,
												PSZ pszOthersParameters,
												USHORT usTypeRecord )
{
USHORT usError = DEVIO_OK;

	// reception de valeurs ?
	if((( usType >= DEVIO_DATA_BOOL ) && ( usType <= DEVIO_DATA_DOUBLE )) ||
		( usType >= ( DEVIO_DATA_BOOL + DEVIO_DATA_TYPE_2_DOUBLE )) && ( usType <= ( DEVIO_DATA_DOUBLE + DEVIO_DATA_TYPE_2_DOUBLE )) ||
		( usType == DEVIO_DATA_STRING ))
	{
		// memo de ce qui est recu
		DATA_NAME_MAP::iterator ii = mapDataName.find( pszName );

		if( ii == mapDataName.end() )
			CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Record ignored %s", pszName ));
		else
		{
			if( !sCSV.bReceivePeriod )
			{
				sCSV.bReceivePeriod = TRUE;
				CSVLogMsg( FALSE, _snprintf( achLogMsg, LEN_LOG_MSG, "Receive 1st record during period" ));
			}

			if( WaitForSingleObject( sCSV.hMutexAccessValues, INFINITE) != WAIT_FAILED )
			{
				psRecord[ii->second].usState = usState;
				psRecord[ii->second].usType = usType;
				memcpy( &psRecord[ii->second].sTime, &sDevioTime, sizeof( _DEVIO_TIME ));

				if( usType != DEVIO_DATA_STRING )
					memcpy( &psRecord[ii->second].sValue, &sPhysicalValue, sizeof( _DEVIO_VALUE ));
				else
				{
					if( sPhysicalValue.sBuffer.usLengthMax)
					{
						if( !psRecord[ii->second].sValue.sBuffer.pvData )
						{
							psRecord[ii->second].sValue.sBuffer.usLengthMax = sPhysicalValue.sBuffer.usLengthMax;
							psRecord[ii->second].sValue.sBuffer.pvData = DevIOMemAlloc( sPhysicalValue.sBuffer.usLengthMax );
							memset( psRecord[ii->second].sValue.sBuffer.pvData, 0, sPhysicalValue.sBuffer.usLengthMax );
						}

						memset( psRecord[ii->second].sValue.sBuffer.pvData, 0, sPhysicalValue.sBuffer.usLengthMax );

						if(( sPhysicalValue.sBuffer.usLength <= psRecord[ii->second].sValue.sBuffer.usLengthMax )
						&& ( sPhysicalValue.sBuffer.usLength ))
						{
							psRecord[ii->second].sValue.sBuffer.usLength = sPhysicalValue.sBuffer.usLength;
							memcpy( psRecord[ii->second].sValue.sBuffer.pvData, sPhysicalValue.sBuffer.pvData, sPhysicalValue.sBuffer.usLength );
						}
						else
							memset( psRecord[ii->second].sValue.sBuffer.pvData, 0, sPhysicalValue.sBuffer.usLengthMax );
					}
				}

				ReleaseMutex( sCSV.hMutexAccessValues );
			}
		}
	}

return( usError );
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : DevIOArchivesDBRealTime						*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
****F2**********************************************************************/
DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(	_DEVIO_TIME sDevioTime,
													ULONG ulHandle,
													PSZ pszName,
													PSZ pszDescription,
													_DEVIO_VALUE sValue,
													USHORT usState,
													USHORT usType,
													PSZ pszOthersParameters )
{
USHORT usError = DEVIO_OK;


return( usError );
}