/***E0***********************************************************************
*																			*
*	TECHNILOG																*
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
*	Description :															*
*																			*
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

#pragma warning( disable: 4786 )

#define _WIN32_WINNT 0x0400

#define _DEVIO_ARCHIVES_DB_

#define INCL_BASE


/****************************************************************************
	Liste des includes
****************************************************************************/

// includes Windows
#include <windows.h>
#include <stdio.h>
#include <io.h>
#include <time.h>
#include <objbase.h>

// includes des produits
#include "DevIOCreateThread.h"
extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
}
#include "DevIO.h"		// DEVIO

//#import "C:\Program Files\Common Files\System\ADO\msado28.tlb" rename("EOF", "EndOfFile")
#import "..\..\..\vendors\Microsoft\redist\ado\msado60_Backcompat.tlb" rename("EOF", "EndOfFile")

#include "DevioArchives.h"
#include "DevIOKitScrambleText.h"

// include propres au projet
#include "DevioArchiveADO.h"

#include <boost/format.hpp>

#define MAX_BYTE_LINE 1024

#define TAG_BASE			"BASE:"
#define TAG_USER			"USER:"
#define TAG_PWD				"PWD:"
#define TAG_HISTO_TABLE		"HISTO_TABLE:"
#define TAG_REAL_TIME_TABLE	"REAL_TIME_TABLE:"	
#define TAG_RT_LIVE_TABLE	"RT_LIVE_TABLE:"
#define TAG_DATE_FORMAT		"DATE_FORMAT:"	
#define TAG_INSERT_REQUEST	"INSERT_REQUEST:"
#define TAG_UPDATE_REQUEST	"UPDATE_REQUEST:"
#define TAG_ARGUMENT		"ARGUMENT:"

#define OBJ_DATA_LEN 255

BOOL G_bclose = FALSE;
HSYSSEM hDevIOAccesADO;

HSYSSEM hDevIOAccesMultiWriteADO;

USHORT G_usNbErrorWrite = 0;
FILE  *hFILEDevIoSQLAnalyseur;
CHAR  achRepDevIoSQLAnalyser[MAX_PATH];

char		G_aucTableRealTime[LEN_TABLE_NAME + 1] = "";
char		G_aucTableHisto[LEN_TABLE_NAME + 1] = "";
char		G_aucTableRTLive[LEN_TABLE_NAME + 1] = "";
/**
	%1%		Year
	%2%		Month
	%3%		Day
	%4%		Hours
	%5%		Minutes
	%6%		Seconds
	%7%		Millisecs
 */
char		G_aucDateFormat[OBJ_DATA_LEN + 1] = "%1$04u/%2$02u/%3$02u %4$02u:%5$02u:%6$02u.%7%";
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
 */
char		G_aucInsertRequestFormat[1024] = "insert into %1% (szDate,szType,szEqName,szVarName,ulHandle,szState,szValue,usState,usTypeRecord) \
values('%2%','%3%','%4%','%6%',%7%,'%8%','%10%','%9%','%11%')";
char		G_aucUpdateRequestFormat[1024] = "update %1% set szDate='%2%',szType='%3%',ulHandle=%7%,szState='%8%',szValue='%10%',usState=%9% WHERE szEqName='%4%' and szVarName='%6%' and usTypeRecord=%11%";

char		G_aucArgument[OBJ_DATA_LEN + 1];
char		G_aucServerName[OBJ_DATA_LEN + 1];
char		G_aucComputerName[OBJ_DATA_LEN + 1];

char		G_aucNameStart[OBJ_DATA_LEN + 1] = "";
char		G_aucNameEnd[OBJ_DATA_LEN + 1] = "";


char		aucDSN[512 + 1] = CST_DSN;
char		aucUID[129 + 1] = CST_UID;
char		aucPWD[129 + 1] = CST_PWD;


struct ADO_ARCHIVE_RECORD {
	DEVIO_ARCHIVE_RECORD r;
	CHAR achFinalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achFinalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achOriginalTypeTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achOriginalType[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achTypeRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	CHAR achFamilyRecordTxt[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
};

/****************************************************************************
	Declarations globales
****************************************************************************/

ADODB::_ConnectionPtr connection;

/****************************************************************************
	Code des fonctions
****************************************************************************/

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

USHORT DevioGetArchiveDataBase(PSZ pszRepBin,PSZ pszBase,PSZ pszUser,PSZ pszPwd)
{
USHORT usError = DEVIO_OK;
FILE *hFileIni;
PCHAR   pcLine,pcTag;
char	abyLine[MAX_BYTE_LINE];
UINT i;
//CHAR  pszCurrentDirectory[MAX_PATH];
CHAR pszPathFileIni[MAX_PATH];
CHAR	achPathLog[MAX_PATH + 1];
time_t	lTime;

	time( &lTime );
	
	if (pszRepBin)
	{
		DevioSetGetPathSameLevel( pszRepBin, DEVIO_PATH_LOG, achPathLog );
		sprintf(achRepDevIoSQLAnalyser,"%s\\DevioArchivesADO%ld.log", achPathLog, static_cast<ULONG>(lTime) );
	}
	else
		sprintf(achRepDevIoSQLAnalyser,"DevioArchivesADO%ld.log", static_cast<ULONG>(lTime));

	hFILEDevIoSQLAnalyseur = fopen(achRepDevIoSQLAnalyser,"w+t");

	// Modif CF 27/02/07
	// pszRepBin remplace GetCurrentDirectory 
	// correctif bug sur fopen
	/*
	if(GetCurrentDirectory(MAX_PATH,pszCurrentDirectory))
		sprintf(pszPathFileIni,"%s\\DevioArchivesADO.INI",pszCurrentDirectory );
	else
		sprintf(pszPathFileIni,"DevioArchivesADO.INI");

	hFileIni = fopen("DevioArchivesADO.INI","r+t" );
	*/
	if (pszRepBin)
		sprintf(pszPathFileIni,"%s\\DevioArchivesADO.INI",pszRepBin );
	else
		sprintf(pszPathFileIni,"DevioArchivesADO.INI");

	hFileIni = fopen(pszPathFileIni,"r+t" );

	if(hFileIni)
	{

		fprintf( hFILEDevIoSQLAnalyseur, "The file %s is opened :\n", pszPathFileIni);
		fflush( hFILEDevIoSQLAnalyseur );

		do{
			pcLine = fgets(abyLine,MAX_BYTE_LINE,hFileIni);
			if(pcLine)
			{
				if (pcLine[0] == ';')
					continue;

				pcTag = strstr(abyLine,TAG_BASE);
				if(pcTag)
				{
					strcpy(pszBase,&pcTag[strlen(TAG_BASE)]);
					for(i=0;i<strlen(pszBase);i++)
					{
						if(pszBase[i] == 0x0A)
							pszBase[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_BASE, pszBase);
					fflush( hFILEDevIoSQLAnalyseur );
				}

				pcTag = strstr(abyLine,TAG_USER);
				if(pcTag)
				{
					strcpy(pszUser,&pcTag[strlen(TAG_USER)]);
					for(i=0;i<strlen(pszUser);i++)
					{
						if(pszUser[i] == 0x0A)
							pszUser[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_USER, pszUser);
					fflush( hFILEDevIoSQLAnalyseur );
				}
				pcTag = strstr(abyLine,TAG_PWD);
				if(pcTag)
				{
					strcpy(pszPwd,&pcTag[strlen(TAG_PWD)]);
					for(i=0;i<strlen(pszPwd);i++)
					{
						if(pszPwd[i] == 0x0A)
							pszPwd[i] = 0;
					}

					char pwd[256];
					if (DevIOKitUnscrambleText64(pszPwd, pwd, 256) == DEVIO_OK)
						strcpy( pszPwd, pwd );

					fprintf( hFILEDevIoSQLAnalyseur, "\t%s *************\n", TAG_PWD);
					fflush( hFILEDevIoSQLAnalyseur );
				}
				pcTag = strstr(abyLine,TAG_HISTO_TABLE);
				if(pcTag)
				{
					strcpy(G_aucTableHisto,&pcTag[strlen(TAG_HISTO_TABLE)]);
					for(i=0;i<strlen(G_aucTableHisto);i++)
					{
						if(G_aucTableHisto[i] == 0x0A)
							G_aucTableHisto[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_HISTO_TABLE, G_aucTableHisto);
					fflush( hFILEDevIoSQLAnalyseur );
				}
				pcTag = strstr(abyLine,TAG_REAL_TIME_TABLE);
				if(pcTag)
				{
					strcpy(G_aucTableRealTime,&pcTag[strlen(TAG_REAL_TIME_TABLE)]);
					for(i=0;i<strlen(G_aucTableRealTime);i++)
					{
						if(G_aucTableRealTime[i] == 0x0A)
							G_aucTableRealTime[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_REAL_TIME_TABLE, G_aucTableRealTime);
					fflush( hFILEDevIoSQLAnalyseur );
				}
				pcTag = strstr(abyLine,TAG_RT_LIVE_TABLE);
				if(pcTag)
				{
					strcpy(G_aucTableRTLive,&pcTag[strlen(TAG_RT_LIVE_TABLE)]);
					for(i=0;i<strlen(G_aucTableRTLive);i++)
					{
						if(G_aucTableRTLive[i] == 0x0A)
							G_aucTableRTLive[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_RT_LIVE_TABLE, G_aucTableRTLive);
					fflush( hFILEDevIoSQLAnalyseur );
				}
				pcTag = strstr(abyLine,TAG_DATE_FORMAT);
				if(pcTag)
				{
					strcpy(G_aucDateFormat,&pcTag[strlen(TAG_DATE_FORMAT)]);
					for(i=0;i<strlen(G_aucDateFormat);i++)
					{
						if(G_aucDateFormat[i] == 0x0A)
							G_aucDateFormat[i] = 0;
					}

				}
				pcTag = strstr(abyLine,TAG_INSERT_REQUEST);
				if(pcTag)
				{
					strncpy(G_aucInsertRequestFormat,&pcTag[strlen(TAG_INSERT_REQUEST)],sizeof G_aucInsertRequestFormat);
					for(i=0;i<strlen(G_aucInsertRequestFormat);i++)
					{
						if(G_aucInsertRequestFormat[i] == 0x0A)
							G_aucInsertRequestFormat[i] = 0;
					}
				}
				pcTag = strstr(abyLine,TAG_UPDATE_REQUEST);
				if(pcTag)
				{
					strncpy(G_aucUpdateRequestFormat,&pcTag[strlen(TAG_UPDATE_REQUEST)],sizeof G_aucUpdateRequestFormat);
					for(i=0;i<strlen(G_aucUpdateRequestFormat);i++)
					{
						if(G_aucUpdateRequestFormat[i] == 0x0A)
							G_aucUpdateRequestFormat[i] = 0;
					}
				}
				pcTag = strstr(abyLine,TAG_ARGUMENT);
				if(pcTag)
				{
					char argument[2 * OBJ_DATA_LEN + 1];

					strcpy(argument,&pcTag[strlen(TAG_ARGUMENT)]);
					for(i=0;i<strlen(argument);i++)
					{
						if(argument[i] == 0x0A)
							argument[i] = 0;
					}

					escapeQuote( G_aucArgument, argument );
				}
			}

		}while(pcLine);
		fclose(hFileIni);
	}
	else
	{
		fprintf( hFILEDevIoSQLAnalyseur, "Opening the file %s failed\n", pszPathFileIni);
		fflush( hFILEDevIoSQLAnalyseur );
		usError = DEVIO_NOT_FOUND;
	}

	if( hFILEDevIoSQLAnalyseur )
	{
		try {
			std::string formattedDate = (boost::format(G_aucDateFormat) % 
							2012 %
							6 %
							14 %
							14 %
							54 %
							25 %
							"145").str();
		} catch (...) {
			fprintf( hFILEDevIoSQLAnalyseur, "\t%s format <%s> incorrect\n", TAG_DATE_FORMAT, G_aucDateFormat);
			fflush( hFILEDevIoSQLAnalyseur );
		}

		fprintf( hFILEDevIoSQLAnalyseur, "File DevioArchivesADO%ld.log created on %s\n", static_cast<ULONG>(lTime), ctime (&lTime) );
		fprintf( hFILEDevIoSQLAnalyseur, "  BASE:%s\n", pszBase );
		fprintf( hFILEDevIoSQLAnalyseur, "  USER:%s\n", pszUser );
		fprintf( hFILEDevIoSQLAnalyseur, "  PWD:%s\n", pszPwd );
		fprintf( hFILEDevIoSQLAnalyseur, "  HISTO_TABLE:%s\n", G_aucTableHisto );
		fprintf( hFILEDevIoSQLAnalyseur, "  REAL_TIME_TABLE:%s\n", G_aucTableRealTime );
		fprintf( hFILEDevIoSQLAnalyseur, "  DATE_FORMAT:%s\n", G_aucDateFormat );
		fprintf( hFILEDevIoSQLAnalyseur, "  NAME_START:%s\n", G_aucNameStart );
		fprintf( hFILEDevIoSQLAnalyseur, "  NAME_END:%s\n", G_aucNameEnd );

		fflush( hFILEDevIoSQLAnalyseur );
		if (usError == DEVIO_NOT_FOUND)
			fclose(hFILEDevIoSQLAnalyseur);
	}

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

USHORT DevIOBaseADODBClose(VOID);
USHORT DevioBaseADOreOpen(VOID);


DWORD WINAPI DevIOThreadADO(LPVOID unused)
{
	//JR on reverifie la connection ADO si on est en erreur
	USHORT usError;
	while(!G_bclose)
	{
		Sleep(10000); //attente 10 secondes
		if(G_usNbErrorWrite)
		{
			//
			usError = DosSemRequest(hDevIOAccesADO,SEM_INDEFINITE_WAIT);
			if(!usError)
			{
				fprintf(hFILEDevIoSQLAnalyseur,"DevioThreadADO reinit connection ADO\n");
				fflush(hFILEDevIoSQLAnalyseur);
				DevIOBaseADODBClose();
				usError = DevioBaseADOreOpen();
				if(!usError)
				{			
					G_usNbErrorWrite = 0;
					if(G_bclose)
					{
						DevIOBaseADODBClose();
					}
				}

				usError = DosSemClear(hDevIOAccesADO);
			}

		}
	}

	return 0;
}


extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin,
											 PSZ pszDevIOPathFileDvo,
											 PSZ pcArguments)
{
USHORT		usError = DEVIO_OK;
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread

	// On attend "servername computername" (cf DevIOArchiveStart)
	std::string args( pcArguments );
	if (!args.empty())
	{
		size_t pos = args.find(' ');
		strcpy( G_aucServerName, args.substr(0, pos).c_str() );
		strcpy( G_aucComputerName, args.substr(pos + 1).c_str() );
	}

	usError = DevioGetArchiveDataBase(pszDevIOPathFileBin,aucDSN,aucUID,aucPWD);
	if ( usError != DEVIO_OK )
		return usError;

	usError = DevioBaseADOreOpen( );

	if (usError != DEVIO_OK)
		G_usNbErrorWrite += 1;

	usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesADO,"ADO_REOPEN"); 

	// sémaphore de partage des accès multi applications clientes
	if(!usError && hDevIOAccesADO)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesADO);
	}
	else
	{
		fprintf(hFILEDevIoSQLAnalyseur,"DosCreateSem Error %d for ADO_REOPEN\n", usError);
		fflush(hFILEDevIoSQLAnalyseur);
	}

	usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesMultiWriteADO,"ADO_MULTIWRITE"); 

	// sémaphore de partage des accès multi applications clientes
	if(!usError && hDevIOAccesMultiWriteADO)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesMultiWriteADO);
	}
	else
	{
		fprintf(hFILEDevIoSQLAnalyseur,"DosCreateSem Error %d for ADO_MULTIWRITE\n", usError);
		fflush(hFILEDevIoSQLAnalyseur);
	}

	// Lancement du thread de gestion des taches
	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
									0, 
									DevIOThreadADO,
									NULL,				// paramètres du thread
									0,	
									&dwDevIOThreadID);

	return (usError);
}

USHORT DevioBaseADOreOpen(VOID)
{
USHORT		usError = DEVIO_OK;

	try {
		HRESULT hr = connection.CreateInstance( __uuidof(ADODB::Connection) );
		if (hr == CO_E_NOTINITIALIZED)
		{
			::CoInitializeEx(NULL, COINIT_MULTITHREADED);
			hr = connection.CreateInstance( __uuidof(ADODB::Connection) );
		}
		if ( FAILED( hr ) )
		{
			fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseADOreOpen CreateInstance Error %ld\n", hr);
			fflush(hFILEDevIoSQLAnalyseur);
			return DEVIO_SYSTEM_ERROR;
		}

		connection->CursorLocation = ADODB::adUseClient;

		hr = connection->Open( bstr_t(aucDSN), bstr_t(aucUID),
				bstr_t(aucPWD), ADODB::adConnectUnspecified );
		if ( FAILED( hr ) )
		{
			fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseADOreOpen Open Error %ld\n", hr);
			fflush(hFILEDevIoSQLAnalyseur);
			return DEVIO_SYSTEM_ERROR;
		}

		fprintf(hFILEDevIoSQLAnalyseur,"Data Base is opened\n");
		fflush(hFILEDevIoSQLAnalyseur);

	} catch( _com_error & e ) {
		fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseADOreOpen Open Error %ld \"%s\"\n", e.Error(), e.ErrorMessage());
		fflush(hFILEDevIoSQLAnalyseur);
		return DEVIO_SYSTEM_ERROR;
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
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
USHORT		usError = DEVIO_OK;
time_t		lTime;

	usError = DosSemRequest(hDevIOAccesADO,SEM_INDEFINITE_WAIT);
	if(!usError)
	{
		G_usNbErrorWrite = 0;
		G_bclose = TRUE;

		usError = DevIOBaseADODBClose();

		if(hFILEDevIoSQLAnalyseur)
		{
			time( &lTime );
			fprintf( hFILEDevIoSQLAnalyseur, "File closed on %s\n", ctime (&lTime) );
			fflush( hFILEDevIoSQLAnalyseur );
			fclose(hFILEDevIoSQLAnalyseur);
		}

		usError = DosSemClear(hDevIOAccesADO);
	}

	return usError;
}

USHORT DevIOBaseADODBClose(VOID)
{
USHORT		usError = DEVIO_OK;

	connection = 0;

	return (usError);
}


std::string FormatRequest( ADO_ARCHIVE_RECORD* psRecord, struct tm* psTime, PSZ pszTable, PSZ pszRequest, BOOL& connectError )
{
CHAR		aucEscapedName[ 2 * DEVIO_LEN_OBJECT_LONG_NAME + 2 ];
CHAR		achEscapedValueTxt[ 2*DEVIO_LEN_ARCHIVE_VALUE_ASCII+2 ];
PCHAR		pchSeparator = "";

	// quel que soient les problemes qui surviendront, preparation de la requete pour traces
	escapeQuote( aucEscapedName, psRecord->r.aucName );
	escapeQuote( achEscapedValueTxt, psRecord->r.achValueTxt );

	CHAR aucName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	strcpy(aucName,psRecord->r.aucName);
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

	std::string formattedDate;
	try {
		boost::format fmter(G_aucDateFormat);
		fmter.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );

		formattedDate = (fmter % 
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->r.achMilliSeconds).str();
	} catch (std::exception& e) {
		formattedDate = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>") % 
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->r.achMilliSeconds).str();
		fprintf(hFILEDevIoSQLAnalyseur,"ERROR Bad date format <%s>\n", e.what());
		fflush(hFILEDevIoSQLAnalyseur);
	}

	std::string formattedRequest;
	try {
		boost::format fmter(pszRequest);
		fmter.exceptions( boost::io::all_error_bits ^ ( boost::io::too_many_args_bit )  );

		formattedRequest = (fmter %
					pszTable %
					formattedDate %
					psRecord->r.achObjectTypeTxt %
					aucName %
					pchSeparator %
					p %
					psRecord->r.achHandle %
					psRecord->r.achStateTxt %
					psRecord->r.achState %
					achEscapedValueTxt %
					psRecord->r.achTypeRecord %
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->r.achMilliSeconds %
					G_aucArgument %
					G_aucServerName %
					G_aucComputerName %
					psRecord->achOriginalTypeTxt %
					psRecord->achFinalTypeTxt %
					psRecord->achTypeRecordTxt %
					psRecord->achFamilyRecordTxt).str();
	} catch (std::exception& e) {
		fprintf(hFILEDevIoSQLAnalyseur,"ERROR Bad insert request format <%s>\n", e.what());
		fflush(hFILEDevIoSQLAnalyseur);

		formattedRequest = (boost::format("<%1%>,<%2%>,<%3%>,<%4%>,<%5%>,<%6%>,<%7%>,<%8%>,<%9%>,<%10%>,<%11%>,<%12%>,<%13%>,<%14%>,<%15%>,<%16%>,<%17%>,<%18%>,<%19%>,<%20%>,<%21%>") %
					pszTable %
					formattedDate %
					psRecord->r.achObjectTypeTxt %
					aucName %
					pchSeparator %
					p %
					psRecord->r.achHandle %
					psRecord->r.achStateTxt %
					psRecord->r.achState %
					achEscapedValueTxt %
					psRecord->r.achTypeRecord %
					(psTime->tm_year + 1900) %
					(psTime->tm_mon + 1) %
					psTime->tm_mday %
					psTime->tm_hour %
					psTime->tm_min %
					psTime->tm_sec %
					psRecord->r.achMilliSeconds %
					G_aucArgument %
					G_aucServerName %
					G_aucComputerName %
					psRecord->achOriginalTypeTxt %
					psRecord->achFinalTypeTxt %
					psRecord->achTypeRecordTxt %
					psRecord->achFamilyRecordTxt).str();
		connectError = true;
	}

	return formattedRequest;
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
USHORT DevioBaseADOWrite (ADO_ARCHIVE_RECORD* psRecord, struct tm* psTime,PSZ pszTable, BOOL reconnectPending)
{
USHORT		usError = DEVIO_OK;

	std::string formattedRequest = FormatRequest( psRecord, psTime, pszTable, G_aucInsertRequestFormat, reconnectPending );

	if ( !reconnectPending && connection != 0 )
	{
		try {
			connection->Execute( bstr_t( formattedRequest.c_str() ), NULL, 1 );
		}
		catch (_com_error &e) 
		{
			fprintf( hFILEDevIoSQLAnalyseur, "%s (%ld = %s)\n", (const char *)e.Description(), e.Error(), e.ErrorMessage() );
			fflush( hFILEDevIoSQLAnalyseur );

			usError = DEVIO_DISCONNECTION;
		}
	}
	else
	{
		usError = DEVIO_DISCONNECTION;
	}

	if( usError )
	{
		fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", formattedRequest.c_str() );
		fflush( hFILEDevIoSQLAnalyseur );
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
USHORT DevioBaseADOUpdate (ADO_ARCHIVE_RECORD* psRecord, struct tm* psTime, PSZ pszTable, BOOL reconnectPending)
{
USHORT		usError = DEVIO_OK;
CHAR		acTableName[LEN_TABLE_NAME + 1] = TABLE_NAME;
PCHAR		pchSeparator = "";
CHAR		achEscapedValueTxt[ 2*DEVIO_LEN_ARCHIVE_VALUE_ASCII+2 ];


	std::string insertRequest = FormatRequest( psRecord, psTime, pszTable, G_aucInsertRequestFormat, reconnectPending );
	std::string updateRequest = FormatRequest( psRecord, psTime, pszTable, G_aucUpdateRequestFormat, reconnectPending );

	try {

		if ( connection )
		{
			_variant_t affected;
			connection->Execute( bstr_t( updateRequest.c_str() ), &affected, 1 );
			if ( (LONG)affected == 0 )
			{
				connection->Execute( bstr_t( insertRequest.c_str() ), &affected, 1 );
			}
		}

	} catch (_com_error &e) {
		fprintf( hFILEDevIoSQLAnalyseur, "%s\n Request skipped: %s\n", (const char *)e.Description(), updateRequest.c_str() );
		fflush( hFILEDevIoSQLAnalyseur );

		usError = DEVIO_DISCONNECTION;
	}

return (usError);
}


VOID DevIOValue2TextADO(PSZ pszValue,ULONG ulengthbuffer,USHORT usObjectType,_DEVIO_VALUE sValue)
{
CHAR pszValeur[512];
CHAR pszValeurArray[10];
USHORT usCmp;
PUSHORT pusString;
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
				strcpy(pszValeur,"Server");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur,"ChannelInterface");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur,"ChannelParameters");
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
				if(( sValue.sBuffer.pvData ) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR )
				&& ( sValue.sBuffer.usLength > 0 ) && ( sValue.sBuffer.usLength <= 511 )) // secu supplementaire a cause des memset pas faits
				{
					memset(pszValeur,0,255);
					memcpy(pszValeur,sValue.sBuffer.pvData,min(sValue.sBuffer.usLength,511));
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
				sprintf(pszValeur,"%f",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur,"%e",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur,"DayTime");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur,"structure <%u><%u>	",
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
				pusString = (PUSHORT) sValue.sBuffer.pvData;
				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength/2 ; usCmp++)
				{
					pszValeur[usCmp]= (CHAR) pusString[usCmp];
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

	if(pszValue)
		memcpy(pszValue,pszValeur,min(strlen(pszValeur),ulengthbuffer));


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
USHORT					usError = DEVIO_OK;
ADO_ARCHIVE_RECORD		sArchiveRecord;
struct tm*				psTime;
PSZ						pszTable;
BOOL					reconnectPending;
bool					bSkip = false;
	
	// Table des Historiques ou des Temps Réel
	pszTable = G_aucTableHisto;
	if(pszDescription && strcmp(pszDescription,"REAL_TIME")==0)
	{
		pszTable = G_aucTableRealTime;
	}
	else
	{
		if(strcmp(G_aucTableHisto,"") == 0)
			bSkip = true;
	}

	if (!bSkip)
	{
		usError = DosSemRequest(hDevIOAccesMultiWriteADO,SEM_INDEFINITE_WAIT);
		if(!usError)
		{
		
			usError = DosSemRequest(hDevIOAccesADO,SEM_IMMEDIATE_RETURN);
			reconnectPending = ( usError != DEVIO_OK );

			// preparation de la structure
			memset (&sArchiveRecord, 0, sizeof sArchiveRecord);

			// formatage de l'heure
			time_t ulTime = sDevioTime.ulTimeT;
			psTime = localtime (&ulTime);
			if ( !psTime )
			{
				time_t now;
				time( &now );
				psTime = localtime( &now );
			}

			if(psTime)
			{
				sprintf( sArchiveRecord.r.achMinutes, "%02u", psTime->tm_min );
				sprintf( sArchiveRecord.r.achSeconds, "%02u", psTime->tm_sec );
				sprintf( sArchiveRecord.r.achMilliSeconds, "%03u", sDevioTime.usMs );
			}

			sprintf (sArchiveRecord.r.achHandle, "%lu", ulHandle);

			strcpy (sArchiveRecord.r.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
			strcpy (sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
			strcpy (sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
			strcpy (sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(usTypeRecord) );
			strcpy (sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(usTypeRecord) );
			strcpy( sArchiveRecord.r.aucName, pszName );
			strcpy (sArchiveRecord.r.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));
			
			sprintf (sArchiveRecord.r.achState, "%u", usState);
			sprintf (sArchiveRecord.r.achTypeRecord, "%u", usTypeRecord);
			sprintf (sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
			sprintf (sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

			DevIOValue2TextADO(sArchiveRecord.r.achValueTxt,DEVIO_LEN_ARCHIVE_VALUE_ASCII+1,usType,sPhysicalValue);
			
			pszTable = G_aucTableHisto;
			if(pszDescription)
			{
				if(strcmp(pszDescription,"REAL_TIME")==0)
					pszTable = G_aucTableRealTime;
			}
			usError = DevioBaseADOWrite (&sArchiveRecord, psTime, pszTable, reconnectPending);
				
			//JR il faut peu etre réinitialisé la connection ADO 
			if(usError)
			{
				
				G_usNbErrorWrite++;
				if(G_usNbErrorWrite == 1 && !reconnectPending)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"FirstError Retry connect");
					fflush(hFILEDevIoSQLAnalyseur);
					DevIOBaseADODBClose();
					usError = DevioBaseADOreOpen();
					if(!usError)
						G_usNbErrorWrite = 0;
				}
			}
			else
			{
				G_usNbErrorWrite = 0;
			}

			if (!reconnectPending)
			{
				DosSemClear(hDevIOAccesADO);
			}
			else
			{
				usError = DEVIO_DISCONNECTION;
			}

			DosSemClear(hDevIOAccesMultiWriteADO);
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
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters)
{
USHORT					usError = DEVIO_OK;
ADO_ARCHIVE_RECORD		sArchiveRecord;
struct tm*				psTime;
BOOL					reconnectPending;

	usError = DosSemRequest(hDevIOAccesMultiWriteADO,SEM_INDEFINITE_WAIT);
	if(!usError)
	{
		usError = DosSemRequest(hDevIOAccesADO,SEM_IMMEDIATE_RETURN);
		reconnectPending = ( usError != DEVIO_OK );

		// preparation de la structure
		memset (&sArchiveRecord, 0, sizeof sArchiveRecord);

		// formatage de l'heure
		time_t ulTime = sDevioTime.ulTimeT;
		psTime = localtime (&ulTime);
		if ( !psTime )
		{
			time_t now;
			time( &now );
			psTime = localtime( &now );
		}

		if(psTime)
		{
			sprintf( sArchiveRecord.r.achMinutes, "%02u", psTime->tm_min );
			sprintf( sArchiveRecord.r.achSeconds, "%02u", psTime->tm_sec );
			sprintf( sArchiveRecord.r.achMilliSeconds, "%03u", sDevioTime.usMs );
		}

		sprintf (sArchiveRecord.r.achHandle, "%lu", ulHandle);

		strcpy (sArchiveRecord.r.achObjectTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)usType));
		strcpy (sArchiveRecord.achOriginalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType & ~DEVIO_DATA_TYPE_2_DOUBLE)));
		strcpy (sArchiveRecord.achFinalTypeTxt, DevIOObjectType2Text((e_DEVIO_Objects)(usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType)));
		strcpy (sArchiveRecord.achTypeRecordTxt, DevIORecordType2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM) );
		strcpy (sArchiveRecord.achFamilyRecordTxt, DevIORecordFamily2Text(HISTO_RECORD_TYPE_MEASURE_STATE_ALARM) );
		strcpy( sArchiveRecord.r.aucName, pszName );
		strcpy (sArchiveRecord.r.achStateTxt, DevIOStatus2Text((e_DEVIO_Status)usState));

		sprintf (sArchiveRecord.r.achState, "%u", usState);
		sprintf (sArchiveRecord.r.achTypeRecord, "%u", HISTO_RECORD_TYPE_MEASURE_STATE_ALARM);
		sprintf (sArchiveRecord.achOriginalType, "%u", usType & ~DEVIO_DATA_TYPE_2_DOUBLE);
		sprintf (sArchiveRecord.achFinalType, "%u", usType&DEVIO_DATA_TYPE_2_DOUBLE ? DEVIO_DATA_DOUBLE : usType);

	//JR modif
		DevIOValue2TextADO(sArchiveRecord.r.achValueTxt,DEVIO_LEN_ARCHIVE_VALUE_ASCII+1,usType,sValue);

		// envoie a la base
		usError = DevioBaseADOUpdate (&sArchiveRecord, psTime,G_aucTableRTLive, reconnectPending);

		if (!reconnectPending)
		{
			DosSemClear(hDevIOAccesADO);
		}
		else
		{
			usError = DEVIO_DISCONNECTION;
		}

		DosSemClear(hDevIOAccesMultiWriteADO);
	}

return (usError);
}