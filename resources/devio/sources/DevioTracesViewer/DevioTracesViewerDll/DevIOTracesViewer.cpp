
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include <math.h>

#include <fstream>
#include <string>

#include <sys\stat.h>

#include "DevIO.h"

#include "DevIOTracesViewer.h"


typedef struct _sLogFile
{
	CHAR	achFile[MAX_PATH + 1];
	long	lTimeStop;
} S_LOG_FILE, *PS_LOG_FILE;

void ConvertStringVB2C( BSTR bstrInput, int iBufferSize, char* achOutput )
{

	if( bstrInput )
	{
		WideCharToMultiByte(	CP_ACP,
								0,
								bstrInput,
								wcslen( bstrInput ) + 1,
								achOutput,
								iBufferSize,
								NULL,
								NULL );
	}
	else
	{
		memset( achOutput, 0, iBufferSize );
	}
}


long ConvertTimeTM2Long( PVB_TRACE_DATETIME pFieldTM )
{
tm		tmTime;
time_t	lTime;

	memset( &tmTime, 0, sizeof( tm ));
	tmTime.tm_isdst = -1;
	tmTime.tm_year = pFieldTM->lYear - 1900;
	tmTime.tm_mon = pFieldTM->lMonth - 1;
	tmTime.tm_mday = pFieldTM->lDay;
	tmTime.tm_hour = pFieldTM->lHour;
	tmTime.tm_min = pFieldTM->lMinute;
	tmTime.tm_sec = pFieldTM->lSecond;

	lTime = mktime( &tmTime);

return( lTime );
}


long OffsetLongTime( long lYear, long lMonth, long lDay, long lHour, long lMinute, long lSecond )
{
VB_TRACE_DATETIME sDate;

	sDate.lYear = lYear;
	sDate.lMonth = lMonth;
	sDate.lDay = lDay;
	sDate.lHour = lHour;
	sDate.lYear = lYear;
	sDate.lSecond = lSecond;

return( ConvertTimeTM2Long( &sDate ));
}


long TraceViewerGetFileLTimes( char* achFileName, PDEVIO_TRACE_VIEWER pTrace, long* plFileTimeStart, long* plFileTimeStop, bool bOrder )
{
long		lReturnTimeStart;
FILE*		pFile;
int			iFileno;
char		achFile[MAX_PATH + 1];
struct stat	statFile;
struct tm	*tmTime;
long		lLastTimeStart;
long		lLastTimeStop;

	// memo des valeurs du precedent fichier
	lLastTimeStart = *plFileTimeStart;
	lLastTimeStop = *plFileTimeStop;
	lReturnTimeStart = lLastTimeStart;


	*plFileTimeStop = 0;
	*plFileTimeStart = 0;

	// recup de la date de fin qui correspond à la date de derniere modification
	sprintf( achFile, "%s\\%s", pTrace->achPathInput, achFileName );
	pFile = fopen( achFile, "rt");

	if( pFile )
	{
		iFileno = fileno( pFile );
		fstat( iFileno, &statFile );

		//*plFileTimeStop = mktime( localtime( &(statFile.st_mtime) ));
		tmTime = localtime( &(statFile.st_mtime));
		*plFileTimeStop = mktime( tmTime );

		fclose( pFile );
	}

	if( *plFileTimeStop > 0 )
	{
		VB_TRACE_DATETIME sDate;

		switch( pTrace->lTraceType )
		{
		case TRACE_TYPE_SERVER:
			// DevioLog<date creation en ltime>
			*plFileTimeStart = atol( &achFileName[strlen( pTrace->achFilePrefix )] );
			break;

		case TRACE_TYPE_CNX:
			// DevioLogCNX<mois creation><jour creation> a minuit dans l'annee
			sDate.lYear = tmTime->tm_year + 1900;
			sDate.lMonth = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_CNX_MONTH] ) / pow( 10, (2 - OFFSET_FILE_CNX_MONTH) );
			sDate.lDay = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_CNX_DAY] ) / pow( 10, (2 - OFFSET_FILE_CNX_DAY) );
			sDate.lHour = 0;
			sDate.lMinute = 0;
			sDate.lSecond = 0;

			*plFileTimeStart = ConvertTimeTM2Long( &sDate );
			break;

		case TRACE_TYPE_RD:
			// DevioLogRD<mois><jour><heure><minute><seconde> dans l'annee
			sDate.lYear = tmTime->tm_year + 1900;
			sDate.lMonth = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_RD_MONTH] ) / pow( 10, (OFFSET_FILE_RD - OFFSET_FILE_RD_MONTH) );
			sDate.lDay = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_RD_DAY] ) / pow( 10, (OFFSET_FILE_RD - OFFSET_FILE_RD_DAY) );
			sDate.lHour = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_RD_HOUR] ) / pow( 10, (OFFSET_FILE_RD - OFFSET_FILE_RD_HOUR) );
			sDate.lMinute = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_RD_MINUTE] ) / pow( 10, (OFFSET_FILE_RD - OFFSET_FILE_RD_MINUTE) );
			sDate.lSecond = atol( &achFileName[strlen( pTrace->achFilePrefix ) + OFFSET_FILE_RD_SECOND] ) / pow( 10, (OFFSET_FILE_RD - OFFSET_FILE_RD_SECOND) );;

			*plFileTimeStart = ConvertTimeTM2Long( &sDate );
			break;

		case TRACE_TYPE_IE:
			// <nom DevIO><nom IE>_<date creation au lancement en ltime>_log<n° fichier>
			*plFileTimeStart = atol( &achFileName[strlen( pTrace->achFilePrefix )] );
			break;

		case TRACE_TYPE_CHANNEL:
			// <nom DevIO><nom canal>_<date creation au lancement en ltime>_log<n° fichier>
			*plFileTimeStart = atol( &achFileName[strlen( pTrace->achFilePrefix )] );
			break;

		}

		// cas du franchissement d'une annee: revient a l'annee precedente
		if(( pTrace->lTraceType == TRACE_TYPE_CNX ) || ( pTrace->lTraceType == TRACE_TYPE_RD ))
		{
			if( *plFileTimeStart > *plFileTimeStop )
			{
				sDate.lYear = sDate.lYear - 1;
				*plFileTimeStart = ConvertTimeTM2Long( &sDate );
			}
		}

		// si le TimeStart du fichier est egal au TimeStart du precedent: on est dans le cas de fichier s'incrementant par numeros
		if( *plFileTimeStart == lLastTimeStart )
		{
			//le TimeStart du fichier est egal au TimeStop du precedent s'il sont dans l'ordre
			if( bOrder )
				*plFileTimeStart = lLastTimeStop;
		}
		else
		{
			// retourne le nouveau TimeStart
			lReturnTimeStart = *plFileTimeStart;
		}
	}

return( lReturnTimeStart );
}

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

BOOL TraceViewerReadFile( PDEVIO_TRACE_VIEWER pTrace, const char* filename, std::ofstream &outputFile, long lStartTime )
{
BOOL				bError = FALSE;
long				lLineTime;
BOOL				bWrite = FALSE;
BOOL				bStop = FALSE;
struct tm			*tmTime;
unsigned short		usIndex;
VB_TRACE_DATETIME	sDate;

	std::ifstream inputFile( filename );
	if( inputFile)
	{
		std::string line;
		
		tmTime = localtime( &lStartTime );

		while( !inputFile.eof() && !bStop )
		{
			line.erase();
			ProperGetLineChar( inputFile, line );
			//std::getline( inputFile, line );
			if( inputFile)
			{
				lLineTime = 0;
				sDate.lYear = tmTime->tm_year + 1900;

				// analyse de la ligne
				switch( pTrace->lTraceType )
				{
				case TRACE_TYPE_SERVER:
					// format: DD/MM HH:MM:SS ms
					if( line.size() >= OFFSET_LINE_SERVER_TRACE )
					{
						sDate.lMonth = atol( &line.c_str()[OFFSET_LINE_SERVER_MONTH] );
						sDate.lDay = atol( &line.c_str()[OFFSET_LINE_SERVER_DAY] );
						sDate.lHour = atol( &line.c_str()[OFFSET_LINE_SERVER_HOUR] );
						sDate.lMinute = atol( &line.c_str()[OFFSET_LINE_SERVER_MINUTE] );
						sDate.lSecond = atol( &line.c_str()[OFFSET_LINE_SERVER_SECOND] );
						lLineTime = ConvertTimeTM2Long( &sDate );
					}
					break;

				case TRACE_TYPE_CNX:
					// format: HH:MM:SS ms
					if( line.size() >= OFFSET_LINE_CNX_TRACE )
					{
						sDate.lMonth = tmTime->tm_mon + 1;
						sDate.lDay = tmTime->tm_mday;
						sDate.lHour = atol( &line.c_str()[OFFSET_LINE_CNX_HOUR] );
						sDate.lMinute = atol( &line.c_str()[OFFSET_LINE_CNX_MINUTE] );
						sDate.lSecond = atol( &line.c_str()[OFFSET_LINE_CNX_SECOND] );
						lLineTime = ConvertTimeTM2Long( &sDate );
					}
					break;

				case TRACE_TYPE_RD:
					// format: DD/MM HH:MM:SS ms
					if( line.size() >= OFFSET_LINE_RD_TRACE )
					{
						sDate.lMonth = atol( &line.c_str()[OFFSET_LINE_RD_MONTH] );
						sDate.lDay = atol( &line.c_str()[OFFSET_LINE_RD_DAY] );
						sDate.lHour = atol( &line.c_str()[OFFSET_LINE_RD_HOUR] );
						sDate.lMinute = atol( &line.c_str()[OFFSET_LINE_RD_MINUTE] );
						sDate.lSecond = atol( &line.c_str()[OFFSET_LINE_RD_SECOND] );
						lLineTime = ConvertTimeTM2Long( &sDate );
					}
					break;

				case TRACE_TYPE_IE:
					if( line.size() >= OFFSET_LINE_IE_TRACE )
					{
						for( usIndex = 0; usIndex < MAX_IDENTIFIED_CHAR_LINE_IE; usIndex++ )
						{
							if( line.c_str()[sIentifiedCharLineIE[usIndex].usPosition] != sIentifiedCharLineIE[usIndex].chChar )
								break;
						}

						if( usIndex >= MAX_IDENTIFIED_CHAR_LINE_IE )
						{
							sDate.lMonth = atol( &line.c_str()[OFFSET_LINE_IE_MONTH] );
							sDate.lDay = atol( &line.c_str()[OFFSET_LINE_IE_DAY] );
							sDate.lHour = atol( &line.c_str()[OFFSET_LINE_IE_HOUR] );
							sDate.lMinute = atol( &line.c_str()[OFFSET_LINE_IE_MINUTE] );
							sDate.lSecond = atol( &line.c_str()[OFFSET_LINE_IE_SECOND] );
							lLineTime = ConvertTimeTM2Long( &sDate );
						}
					}
					break;

				case TRACE_TYPE_CHANNEL:
					if( line.size() >= OFFSET_LINE_CHANNEL_TRACE )
					{
						for( usIndex = 0; usIndex < MAX_IDENTIFIED_CHAR_LINE_CHANNEL; usIndex++ )
						{
							if( line.c_str()[sIentifiedCharLineChannel[usIndex].usPosition] != sIentifiedCharLineChannel[usIndex].chChar )
								break;
						}

						if( usIndex >= MAX_IDENTIFIED_CHAR_LINE_CHANNEL )
						{
							sDate.lMonth = atol( &line.c_str()[OFFSET_LINE_CHANNEL_MONTH] );
							sDate.lDay = atol( &line.c_str()[OFFSET_LINE_CHANNEL_DAY] );
							sDate.lHour = atol( &line.c_str()[OFFSET_LINE_CHANNEL_HOUR] );
							sDate.lMinute = atol( &line.c_str()[OFFSET_LINE_CHANNEL_MINUTE] );
							sDate.lSecond = atol( &line.c_str()[OFFSET_LINE_CHANNEL_SECOND] );
							lLineTime = ConvertTimeTM2Long( &sDate );
						}
					}
					break;

				}

				// ecriture si ligne horodatee correcte ou si horodatage impossible( multiligne ) et ecriture en cours
				if(	(( lLineTime >= pTrace->lLocalTimeStart ) && ( lLineTime <= pTrace->lLocalTimeStop )) || 
					(( lLineTime == 0 ) && bWrite ) )
				{
					outputFile << line << std::endl;
					bWrite = TRUE;
				}
				else
				{
					// si les lignes precedentes etaient valides: on va pas plus loin
					if( bWrite )
						bStop = TRUE;
				}
			}
			else
			{
				if( !inputFile.eof() )
				{
					bError = TRUE;
					break;
				}
				else
				{
					// fin de fichier mais si pas de LF, la ligne contient peut etre des caracteres
					if( line.size() )
					{
						outputFile << line << std::endl;
					}
				}
			}
		}
	}
	else
		bError = TRUE;


return( bError );
}


BOOL TraceViewerCheckFile( PDEVIO_TRACE_VIEWER pTrace, const char* achFileName, std::ofstream &outputFile, long lStartTime )
{
BOOL	bError = FALSE;
char	achInputFile[MAX_PATH + 1];
//char	achOutputFile[MAX_PATH + 1];

	sprintf( achInputFile, "%s\\%s", pTrace->achPathInput, achFileName );

	/*sprintf( achOutputFile, "%s\\%s", pTrace->achPathOutput, achFileName );

	//std::ofstream outputFile( achOutputFile );
	
	if( !outputFile)
		bError = TRUE;
	else*/
		bError = TraceViewerReadFile( pTrace, achInputFile, outputFile, lStartTime );

return( bError );
}


BOOL TraceViewerFileFind( PDEVIO_TRACE_VIEWER pTrace )
{
BOOL				bError = FALSE;
WIN32_FIND_DATA		sJobInfos;
BOOL				bFound;
HANDLE				hFileFind;
char				achFile[MAX_PATH + 1];
long				lFileTimeStart;
long				lFileTimeStop = 0;
BOOL				bFirst = FALSE;
BOOL				bStop = FALSE;
char				achOutputFile[MAX_PATH + 1];
long				lMemTimeStart = 0;
unsigned short		usFiles = 0;
unsigned short		usIndex;
PS_LOG_FILE			psLogFile;
long				lTimeMini;
unsigned short		usIndexMini;
bool				bFree = false;

	sprintf( achOutputFile, "%s\\%s%s", pTrace->achPathOutput, pTrace->achFilePrefix, pTrace->achFileExtension );

	std::ofstream outputFile( achOutputFile );
	
	if( outputFile)
	{
		sprintf( achFile, "%s\\%s*%s%s", pTrace->achPathInput, pTrace->achFilePrefix, pTrace->achFileSuffix, pTrace->achFileExtension );

		// préselection des fichiers entrant dans la période voulue
		// non traitement du fichier dans les cas suivants:
		// date de fin anterieure au debut de la periode,
		// date de debut posterieure a la fin de la periode
		// les fichier ne sont pas forcement trouves dans l'ordre
		hFileFind = FindFirstFile( achFile, &sJobInfos );

		if( hFileFind != INVALID_HANDLE_VALUE )
		{
			do
			{
				lFileTimeStart = lMemTimeStart;
				lMemTimeStart = TraceViewerGetFileLTimes( sJobInfos.cFileName, pTrace, &lFileTimeStart, &lFileTimeStop, false );

				if(( lFileTimeStop > pTrace->lLocalTimeStart ) && ( lFileTimeStart < pTrace->lLocalTimeStop ))
				{
					if( usFiles )
						psLogFile = (PS_LOG_FILE)realloc( psLogFile, (usFiles + 1) * sizeof( S_LOG_FILE ));
					else
					{
						bFree = TRUE;
						psLogFile = (PS_LOG_FILE)malloc( sizeof( S_LOG_FILE ));
					}

					if( psLogFile )
					{
						psLogFile[usFiles].lTimeStop = lFileTimeStop;
						strcpy( psLogFile[usFiles].achFile, sJobInfos.cFileName );
						usFiles++;
					}
				}
				bFound = FindNextFile( hFileFind, &sJobInfos );

			} while( bFound );
		}

		// re init
		lMemTimeStart = 0;

		// traitement des fichiers du plus vieux au plus ancien
		while( usFiles && !bStop )
		{
			lTimeMini = psLogFile[0].lTimeStop;
			usIndexMini = 0;

			for( usIndex = 0; usIndex < usFiles; usIndex++ )
			{
				if( psLogFile[usIndex].lTimeStop < lTimeMini )
				{
					lTimeMini = psLogFile[usIndex].lTimeStop;
					usIndexMini = usIndex;
				}
			}

			// traite le fichier (ils sont dans l'ordre)
			lFileTimeStart = lMemTimeStart;
			lMemTimeStart = TraceViewerGetFileLTimes( psLogFile[usIndexMini].achFile, pTrace, &lFileTimeStart, &lFileTimeStop, true );

			// non traitement du fichier dans les cas suivants:
			// date de fin anterieure au debut de la periode,
			// date de debut posterieure a la fin de la periode
			if( ( lFileTimeStop > pTrace->lLocalTimeStart ) && ( lFileTimeStart < pTrace->lLocalTimeStop ) )
			{
				bError = TraceViewerCheckFile( pTrace, psLogFile[usIndexMini].achFile, outputFile, lFileTimeStart );
				// memo fichier traite
				bFirst = TRUE;
			}
			else
			{
				// si il y a eu au moins 1 fichier traite, ne va pas plus loin
				// car tous les suivants seront postérieurs à la période en raison de l'ordonnancement
				if( bFirst )
					bStop = TRUE;

			}

			// si le fichier n'est pas au dernier emplacement
			if( usIndexMini < ( usFiles - 1) )
				// recopie du dernier  a la place de celui traite
				memcpy( &psLogFile[usIndexMini], &psLogFile[usFiles - 1], sizeof( S_LOG_FILE ));

			usFiles--;

		}

		if( bFree )
			free( psLogFile );

	}
	else
		bError = TRUE;

return( bError );
}


long DevioTraceViewer( PVB_TRACE_VIEWER pTraceVB )
{
LONG				lReturn = -1;
DEVIO_TRACE_VIEWER	sTrace;

	// convertion de la structure recue
	ConvertStringVB2C( pTraceVB->bstrPathInput, MAX_PATH + 1, sTrace.achPathInput );
	ConvertStringVB2C( pTraceVB->bstrPathOutput, MAX_PATH + 1, sTrace.achPathOutput );
	ConvertStringVB2C( pTraceVB->bstrFilePrefix, MAX_PATH + 1, sTrace.achFilePrefix );
	ConvertStringVB2C( pTraceVB->bstrFileSuffix, MAX_PATH + 1, sTrace.achFileSuffix );
	ConvertStringVB2C( pTraceVB->bstrFileExtension, MAX_PATH + 1, sTrace.achFileExtension );
	sTrace.bOrder = pTraceVB->bOrder;
	sTrace.lTraceType = pTraceVB->lTraceType;
	sTrace.lLocalTimeStop = ConvertTimeTM2Long( &(pTraceVB->svbLocalTimeStop) );
	//sTrace.lLocalTimeStart = ConvertTimeTM2Long( &(pTraceVB->svbLocalTimeStart) );
	sTrace.lLocalTimeStart = sTrace.lLocalTimeStop - pTraceVB->lDuration;

	if( !TraceViewerFileFind( &sTrace ))
		lReturn = 0;

return( lReturn );
}
// appel VB
long __stdcall DevioTraceViewerVB( PVB_TRACE_VIEWER pTraceVB )
{
	return( DevioTraceViewer( pTraceVB ));
}


BOOL TraceViewerReadEquipmentIE( char* achPath, _PDEVIO_EQUIPMENT_INTERFACE psDevioStruct, unsigned short usMax )
{
BOOL				bSuccess = TRUE;
char				achFile[MAX_PATH + 1];
FILE*				pFile;
unsigned short		usFileno;
struct stat			StatFile;
unsigned short		usNumber;
unsigned short		usIndex;
_PDEVIO_EQUIPMENT	psEquipment;

	sprintf( achFile, "%s\\%s", achPath, DEVIO_DB_FILE_EQUIPMENT );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );

		if( StatFile.st_size )
		{
			usNumber = StatFile.st_size / sizeof( _DEVIO_EQUIPMENT );
			psEquipment = (_PDEVIO_EQUIPMENT)malloc( usNumber * sizeof( _DEVIO_EQUIPMENT ));

			if( psEquipment )
			{
				fread( psEquipment, sizeof( _DEVIO_EQUIPMENT ), usNumber, pFile );

				// recherche des IE utilisees
				for( usIndex = 0; usIndex < usNumber; usIndex++ )
				{
					if(( &psEquipment[usIndex].sHeader.aucName[0] != 0 ) && ( psEquipment[usIndex].usEquipmentInterfaceNumber < usMax ))
						psDevioStruct[psEquipment[usIndex].usEquipmentInterfaceNumber].bScreen = TRUE;
				}

				free( psEquipment );
			}
			else
				bSuccess = FALSE;
		}

		fclose( pFile);
	}
	else
		bSuccess = FALSE;

return( bSuccess );
}

BOOL TraceViewerReadIE( char* achPath )
{
BOOL			bSuccess = TRUE;
char			achFile[MAX_PATH + 1];
FILE*			pFile;
unsigned short	usFileno;
struct stat		StatFile;
unsigned short	usNumber = 0;
unsigned short	usIndex;
_PDEVIO_EQUIPMENT_INTERFACE	psDevioStruct;

	sprintf( achFile, "%s\\%s", achPath, DEVIO_DB_FILE_EQUIPMENT_INTERFACE );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );

		if( StatFile.st_size )
		{
			usNumber = StatFile.st_size / sizeof( _DEVIO_EQUIPMENT_INTERFACE );
			psDevioStruct = (_PDEVIO_EQUIPMENT_INTERFACE)malloc( usNumber * sizeof( _DEVIO_EQUIPMENT_INTERFACE ));

			if( psDevioStruct )
			{
				fread( psDevioStruct, sizeof( _DEVIO_EQUIPMENT_INTERFACE ), usNumber, pFile );

				// memorisation dans un champ quelconque de l'utilisation ou non de l'IE par un equipement
				for( usIndex = 0; usIndex < usNumber; usIndex++ )
					psDevioStruct[usIndex].bScreen = FALSE;

				bSuccess = TraceViewerReadEquipmentIE( achPath, psDevioStruct, usNumber );
			}
			else
				bSuccess = FALSE;
		}

		fclose( pFile);

		sprintf( achFile, "%s\\%s", achPath, FILE_LIST_IE );
		std::ofstream outputFile( achFile );

		if( outputFile )
		{
			for( usIndex = 0; usIndex < usNumber; usIndex++ )
			{
				if( psDevioStruct[usIndex].bScreen && ( &psDevioStruct[usIndex].sHeader.aucName[0] != 0 ))
					outputFile << usIndex << " " << psDevioStruct[usIndex].sHeader.aucName <<std::endl;	
			}
		}
	}
	else
		bSuccess = FALSE;

	if( psDevioStruct )
		free( psDevioStruct );

return( bSuccess );
}

long TraceViewerExtractIE( char* achPathWork, char* achPathDB )
{
long	lReturn = -1;
char	achSourceFile[MAX_PATH + 1];
char	achNewFile[MAX_PATH + 1];

	sprintf( achSourceFile, "%s\\%s", achPathDB, DEVIO_DB_FILE_CHANNEL );
	sprintf( achNewFile, "%s\\%s", achPathWork, DEVIO_DB_FILE_CHANNEL );
	if( CopyFile( achSourceFile, achNewFile, FALSE ))
	{
		sprintf( achSourceFile, "%s\\%s", achPathDB, DEVIO_DB_FILE_EQUIPMENT );
		sprintf( achNewFile, "%s\\%s", achPathWork, DEVIO_DB_FILE_EQUIPMENT );
		if( CopyFile( achSourceFile, achNewFile, FALSE ))
		{
			sprintf( achSourceFile, "%s\\%s", achPathDB, DEVIO_DB_FILE_EQUIPMENT_INTERFACE );
			sprintf( achNewFile, "%s\\%s", achPathWork, DEVIO_DB_FILE_EQUIPMENT_INTERFACE );
			if( CopyFile( achSourceFile, achNewFile, FALSE ))
			{
				if( TraceViewerReadIE( achPathWork ))
					lReturn = 0;
			}
		}
	}

return( lReturn );
}
// appel VB
long __stdcall TraceViewerExtractIEVB( PCHAR pchPathWork, PCHAR pchPathDB )
{
	return( TraceViewerExtractIE( pchPathWork, pchPathDB ));
}


BOOL TraceViewerReadEquipmentChannel( char* achPath, _PDEVIO_CHANNEL psDevioStruct, unsigned short usMax, long lIdIE )
{
BOOL				bSuccess = TRUE;
char				achFile[MAX_PATH + 1];
FILE*				pFile;
unsigned short		usFileno;
struct stat			StatFile;
unsigned short		usNumber;
unsigned short		usIndex;
unsigned short		usChannel;
_PDEVIO_EQUIPMENT	psEquipment;

	sprintf( achFile, "%s\\%s", achPath, DEVIO_DB_FILE_EQUIPMENT );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );

		if( StatFile.st_size )
		{
			usNumber = StatFile.st_size / sizeof( _DEVIO_EQUIPMENT );
			psEquipment = (_PDEVIO_EQUIPMENT)malloc( usNumber * sizeof( _DEVIO_EQUIPMENT ));

			if( psEquipment )
			{
				fread( psEquipment, sizeof( _DEVIO_EQUIPMENT ), usNumber, pFile );

				// recherche des canaux utilisees
				for( usIndex = 0; usIndex < usNumber; usIndex++ )
				{
					if(( &psEquipment[usIndex].sHeader.aucName[0] != 0 ) && ( psEquipment[usIndex].usEquipmentInterfaceNumber == lIdIE ))
					{
						for( usChannel = 0; usChannel < DEVIO_MAX_CHANNEL_EQ; usChannel++ )
						{
							if( psEquipment[usIndex].ausChannelNumber[usChannel] < usMax )
								psDevioStruct[psEquipment[usIndex].ausChannelNumber[usChannel]].bScreen = TRUE;
							else
							{
								if( psEquipment[usIndex].ausChannelNumber[usChannel] == DEVIO_UNSIGNIFIANT )
									break; // ne va pa plus loin pour les canaux de l'equipement considerer car impossible en conf
							}
						}
					}
				}

				free( psEquipment );
			}
			else
				bSuccess = FALSE;
		}

		fclose( pFile);
	}
	else
		bSuccess = FALSE;

return( bSuccess );
}

BOOL TraceViewerReadChannel( char* achPath, long lIdIE )
{
BOOL			bSuccess = TRUE;
char			achFile[MAX_PATH + 1];
FILE*			pFile;
unsigned short	usFileno;
struct stat		StatFile;
unsigned short	usNumber = 0;
unsigned short	usIndex;
_PDEVIO_CHANNEL	psDevioStruct;

	sprintf( achFile, "%s\\%s", achPath, DEVIO_DB_FILE_CHANNEL );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );

		if( StatFile.st_size )
		{
			usNumber = StatFile.st_size / sizeof( _DEVIO_CHANNEL );
			psDevioStruct = (_PDEVIO_CHANNEL)malloc( usNumber * sizeof( _DEVIO_CHANNEL ));

			if( psDevioStruct )
			{
				fread( psDevioStruct, sizeof( _DEVIO_CHANNEL ), usNumber, pFile );

				// memorisation dans un champ quelconque de l'utilisation ou non de l'IE par un equipement
				for( usIndex = 0; usIndex < usNumber; usIndex++ )
					psDevioStruct[usIndex].bScreen = FALSE;

				TraceViewerReadEquipmentChannel( achPath, psDevioStruct, usNumber, lIdIE );
			}
			else
				bSuccess = FALSE;
		}

		fclose( pFile);

		sprintf( achFile, "%s\\%s", achPath, FILE_LIST_CHANNEL );
		std::ofstream outputFile( achFile );

		if( outputFile )
		{
			for( usIndex = 0; usIndex < usNumber; usIndex++ )
			{
				if( psDevioStruct[usIndex].bScreen && ( &psDevioStruct[usIndex].sHeader.aucName[0] != 0 ))
					outputFile << psDevioStruct[usIndex].sHeader.aucName <<std::endl;	
			}
		}
	}
	else
		bSuccess = FALSE;

	if( psDevioStruct )
		free( psDevioStruct );

return( bSuccess );
}

long TraceViewerExtractChannel( char* achPathWork, long lIdIE )
{
long	lReturn = -1;

	if( TraceViewerReadChannel( achPathWork, lIdIE ))
		lReturn = 0;

return( lReturn );
}
// appel VB
long __stdcall TraceViewerExtractChannelVB( PCHAR pchPathWork, long lIdIE )
{
	return( TraceViewerExtractChannel( pchPathWork, lIdIE ));
}
