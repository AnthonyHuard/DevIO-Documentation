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
#include <float.h>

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
#include "DevioArchivesWebIO.h"

#include <boost/regex.hpp>
#include <boost/regex/pattern_except.hpp>

#define MAX_BYTE_LINE 1024

#define TAG_SERVER_NAME		"SERVER_NAME:"
#define TAG_BASE			"BASE:"
#define TAG_USER			"USER:"
#define TAG_PWD				"PWD:"
#define TAG_HISTO_TABLE		"HISTO_TABLE:"
#define TAG_REAL_TIME_TABLE	"REAL_TIME_TABLE:"	
#define TAG_VAR_FILTER		"VAR_FILTER:"	

#define OBJ_DATA_LEN 255

BOOL G_bclose = FALSE;
HSYSSEM hDevIOAccesWebIO;

HSYSSEM hDevIOAccesMultiWriteWebIO;

USHORT G_usNbErrorWrite = 0;
FILE  *hFILEDevIoSQLAnalyseur;
CHAR  achRepDevIoSQLAnalyser[MAX_PATH];

char		G_aucTableRealTime[LEN_TABLE_NAME + 1] = "";
char		G_aucTableHisto[LEN_TABLE_NAME + 1] = "";
char		G_aucServerName[MAX_PATH] = "";

typedef std::vector<boost::regex> FilterList;
FilterList	G_filterList;


char		aucDSN[512 + 1] = CST_DSN;
char		aucUID[129 + 1] = CST_UID;
char		aucPWD[129 + 1] = CST_PWD;

/****************************************************************************
	Declarations globales
****************************************************************************/

ADODB::_ConnectionPtr connection;

/****************************************************************************
	Code des fonctions
****************************************************************************/
USHORT DevioGetArchiveDataBase(PSZ pszRepBin, PSZ pszBase,PSZ pszUser,PSZ pszPwd)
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

	// Modif CF 27/02/07
	// pszRepBin remplace GetCurrentDirectory 
	// correctif bug sur fopen
	/*
	if(GetCurrentDirectory(MAX_PATH,pszCurrentDirectory))
		sprintf(pszPathFileIni,"%s\\DevioArchivesWebIO.INI",pszCurrentDirectory );
	else
		sprintf(pszPathFileIni,"DevioArchivesWebIO.INI");

	hFileIni = fopen("DevioArchivesWebIO.INI","r+t" );
	*/

	time( &lTime );
	
	if (pszRepBin)
	{
		DevioSetGetPathSameLevel( pszRepBin, DEVIO_PATH_LOG, achPathLog );
		sprintf(achRepDevIoSQLAnalyser,"%s\\DevioArchivesWebIO%ld.log", achPathLog, static_cast<ULONG>(lTime) );
	}
	else
		sprintf(achRepDevIoSQLAnalyser,"DevioArchivesWebIO%ld.log", static_cast<ULONG>(lTime));

	hFILEDevIoSQLAnalyseur = fopen(achRepDevIoSQLAnalyser,"w+t");
	if( hFILEDevIoSQLAnalyseur )
	{
		fprintf( hFILEDevIoSQLAnalyseur, "File DevioArchivesWebIO%ld.log created on %s\n", static_cast<ULONG>(lTime), ctime (&lTime) );
		fflush( hFILEDevIoSQLAnalyseur );

	}

	if (pszRepBin)
		sprintf(pszPathFileIni,"%s\\DevioArchivesWebIO.INI",pszRepBin );
	else
		sprintf(pszPathFileIni,"DevioArchivesWebIO.INI");

	hFileIni = fopen(pszPathFileIni,"r+t" );

	if(!hFileIni)
	{
		if (pszRepBin)
			sprintf(pszPathFileIni,"%s\\DevioArchivesVigilia.INI",pszRepBin );
		else
			sprintf(pszPathFileIni,"DevioArchivesVigilia.INI");

		hFileIni = fopen(pszPathFileIni,"r+t" );
	}

	if(hFileIni)
	{
		fprintf( hFILEDevIoSQLAnalyseur, "The file %s is opened :\n", pszPathFileIni);
		fflush( hFILEDevIoSQLAnalyseur );

		do{
			pcLine = fgets(abyLine,MAX_BYTE_LINE,hFileIni);
			if(pcLine)
			{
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
					strcpy(pszPwd, &pcTag[strlen(TAG_PWD)]);
					for (i=0; i < strlen(pszPwd); i++)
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
				pcTag = strstr(abyLine,TAG_SERVER_NAME);
				if(pcTag)
				{
					strcpy(G_aucServerName,&pcTag[strlen(TAG_SERVER_NAME)]);
					for(i=0;i<strlen(G_aucServerName);i++)
					{
						if(G_aucServerName[i] == 0x0A)
							G_aucServerName[i] = 0;
					}
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s\n", TAG_SERVER_NAME, G_aucServerName);
					fflush( hFILEDevIoSQLAnalyseur );
				}

				pcTag = strstr(abyLine,TAG_VAR_FILTER);
				if(pcTag)
				{
					std::string filter = &pcTag[strlen(TAG_VAR_FILTER)];
					while (filter.length() > 0 && filter[filter.length()-1] == '\n') filter.erase(filter.length()-1);
					fprintf( hFILEDevIoSQLAnalyseur, "\t%s %s", TAG_VAR_FILTER, filter.c_str());

					boost::regex re;
					try {
						re.assign(filter);
					}
					catch (boost::regex_error& e)
					{
						fprintf( hFILEDevIoSQLAnalyseur, ": %s\n", e.what());
						fflush( hFILEDevIoSQLAnalyseur );
						continue;
					}
					G_filterList.push_back(re);
					fprintf( hFILEDevIoSQLAnalyseur, "\n");
					fflush( hFILEDevIoSQLAnalyseur );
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
		fclose(hFILEDevIoSQLAnalyseur);
	}

	// le fichier n'existe pas: on le crée avec un entête.
	// Modif CF 27/02/07
	// pszRepBin remplace GetCurrentDirectory 
	/*	if(GetCurrentDirectory(MAX_PATH,pszCurrentDirectory))
		sprintf(achRepDevIoSQLAnalyser,"%s\\DevioArchivesWebIOAnalyser.txt",pszCurrentDirectory );
	else
		sprintf(achRepDevIoSQLAnalyser,"DevioArchivesWebIOAnalyser.txt");
	*/

	//ftime (&sFTime);
	//psTime = localtime (&sFTime.time);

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

USHORT DevIOBaseWebIODBClose(VOID);
USHORT DevioBaseWebIOreOpen(VOID);


DWORD WINAPI DevIOThreadWebIO(LPVOID unused)
{
	//JR on reverifie la connection WebIO si on est en erreur
	USHORT usError;
	while(!G_bclose)
	{
		Sleep(10000); //attente 10 secondes
		if(G_usNbErrorWrite)
		{
			//
			usError = DosSemRequest(hDevIOAccesWebIO,SEM_INDEFINITE_WAIT);
			if(!usError)
			{
				fprintf(hFILEDevIoSQLAnalyseur,"DevioThreadWebIO reinit connection WebIO\n");
				fflush(hFILEDevIoSQLAnalyseur);
				DevIOBaseWebIODBClose();
				usError = DevioBaseWebIOreOpen();
				if(!usError)
				{			
					G_usNbErrorWrite = 0;
					if(G_bclose)
					{
						DevIOBaseWebIODBClose();
					}
				}

				usError = DosSemClear(hDevIOAccesWebIO);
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


	usError = DevioGetArchiveDataBase(pszDevIOPathFileBin,aucDSN,aucUID,aucPWD);
	if (usError != DEVIO_OK)
		return usError;

	usError = DevioBaseWebIOreOpen();
	if (usError != DEVIO_OK)
		G_usNbErrorWrite++;

	usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesWebIO,"WEBIO_REOPEN"); 

	// sémaphore de partage des accès multi applications clientes
	if(!usError && hDevIOAccesWebIO)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesWebIO);
	}
	else
	{
		fprintf(hFILEDevIoSQLAnalyseur,"DosCreateSem Error %d for WEBIO_REOPEN\n", usError);
		fflush(hFILEDevIoSQLAnalyseur);
	}

	usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesMultiWriteWebIO,"WEBIO_MULTIWRITE"); 

	// sémaphore de partage des accès multi applications clientes
	if(!usError && hDevIOAccesMultiWriteWebIO)
	{
		// libérer le sémaphore
		DosSemClear(hDevIOAccesMultiWriteWebIO);
	}
	else
	{
		fprintf(hFILEDevIoSQLAnalyseur,"DosCreateSem Error %d for WEBIO_MULTIWRITE\n", usError);
		fflush(hFILEDevIoSQLAnalyseur);
	}

	// Lancement du thread de gestion des taches
	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
									0, 
									DevIOThreadWebIO,
									NULL,				// paramètres du thread
									0,	
									&dwDevIOThreadID);

	return (usError);
}

USHORT DevioBaseWebIOreOpen(VOID)
{
USHORT		usError = DEVIO_OK;

	try {
		HRESULT hr = connection.CreateInstance( __uuidof(ADODB::Connection) );
		if ( FAILED( hr ) )
		{
			fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseWebIOreOpen CreateInstance Error %ld\n", hr);
			fflush(hFILEDevIoSQLAnalyseur);
			return DEVIO_SYSTEM_ERROR;
		}

		connection->CursorLocation = ADODB::adUseClient;

		hr = connection->Open( bstr_t(aucDSN), bstr_t(aucUID),
				bstr_t(aucPWD), ADODB::adConnectUnspecified );
		if ( FAILED( hr ) )
		{
			fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseWebIOreOpen Open Error %ld\n", hr);
			fflush(hFILEDevIoSQLAnalyseur);
			return DEVIO_SYSTEM_ERROR;
		}

		fprintf(hFILEDevIoSQLAnalyseur,"Data Base is opened\n");
		fflush(hFILEDevIoSQLAnalyseur);

	} catch( _com_error & e ) {
		fprintf(hFILEDevIoSQLAnalyseur,"DevioBaseWebIOreOpen Open Error %ld \"%s\"\n", e.Error(), e.ErrorMessage());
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

	usError = DosSemRequest(hDevIOAccesWebIO,SEM_INDEFINITE_WAIT);
	if(!usError)
	{
		G_usNbErrorWrite = 0;
		G_bclose = TRUE;

		usError = DevIOBaseWebIODBClose();

		if(hFILEDevIoSQLAnalyseur)
		{
			time( &lTime );
			fprintf( hFILEDevIoSQLAnalyseur, "File closed on %s\n", ctime (&lTime) );
			fflush( hFILEDevIoSQLAnalyseur );
			fclose(hFILEDevIoSQLAnalyseur);
		}

		usError = DosSemClear(hDevIOAccesWebIO);
	}

	return usError;
}

USHORT DevIOBaseWebIODBClose(VOID)
{
USHORT		usError = DEVIO_OK;

	connection = 0;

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
USHORT DevioBaseWebIOWrite(DEVIO_ARCHIVE_WEBIO sArchiveWebIO, PSZ pszTable, BOOL reconnectPending)
{
	USHORT		usError = DEVIO_OK;
	CHAR		szRequest[LEN_REQUEST + 1];
	CHAR		szTableName[LEN_TABLE_NAME + 1] = TABLE_HISTO;

	if(strcmp(pszTable,"") != 0)
		strcpy(szTableName,pszTable);

	memset (szRequest, 0, LEN_REQUEST + 1);


	// A partir du nom long, on récupère le nom de l'équipement et le nom de la variable
	CHAR szName[DEVIO_LEN_OBJECT_LONG_NAME+1];
	strcpy(szName,sArchiveWebIO.szName);

	PCHAR p = szName;
	while (p = strchr( p, ':' ))
		*p = '.';

	bool pass = G_filterList.empty();
	for (std::vector<boost::regex>::iterator it = G_filterList.begin(); it != G_filterList.end() && !pass; ++it)
	{
		boost::cmatch matchResult;
		pass = boost::regex_match( szName, matchResult, *it );
	}

	if (!pass)
		return DEVIO_OK;

	PCHAR pszEquipmentName = szName;
	PCHAR pszBlocName;
	PCHAR pszVarName;
	pszBlocName = strchr( szName, '.' );
	if ( pszBlocName == 0 )
	{
		if (sArchiveWebIO.usType != DEVIO_EQUIPMENT)
		{
			// Nom au format VAR
			pszEquipmentName = "";
			pszBlocName = "";
			pszVarName = szName;
		}
		else
		{
			pszVarName = "_State";
		}
	}
	else
	{
		*pszBlocName = '\0';
		pszBlocName += 1;

		pszVarName = strchr( pszBlocName, '.' );
		if ( pszVarName == 0 )
		{
			// Nom au format EQUIPEMENT.VAR
			pszVarName = pszBlocName;
			pszBlocName = "";
		}
		else
		{
			// Nom au format EQUIPEMENT.BLOC.VAR
			*pszVarName = '\0';
			pszVarName += 1;
		}
	}


	CHAR szAcquHorodate[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
	if (sArchiveWebIO.psAcquHorodate)
		sprintf(szAcquHorodate, "'%04u/%02u/%02u %02u:%02u:%02u.%03u'",
			                      sArchiveWebIO.psAcquHorodate->tm_year + 1900, 
								  sArchiveWebIO.psAcquHorodate->tm_mon + 1, 
								  sArchiveWebIO.psAcquHorodate->tm_mday, 
								  sArchiveWebIO.psAcquHorodate->tm_hour, 
								  sArchiveWebIO.psAcquHorodate->tm_min, 
								  sArchiveWebIO.psAcquHorodate->tm_sec, 
								  sArchiveWebIO.usMilliSeconds);
	else
		strcpy(szAcquHorodate, "null");

	sprintf( szRequest,	ARCHIVE_REQUEST,
			szTableName,
			
			COL_SERVEUR_SOURCE, COL_MNEMO_EQ, COL_NOM_VAR,
			COL_DATE_ACQU,
			COL_VAL_NUMERIC,
			COL_STATUT,

			G_aucServerName, pszEquipmentName, pszVarName,
			szAcquHorodate,
			sArchiveWebIO.szNumericValue,
			sArchiveWebIO.usState
			);

	if ( !reconnectPending && connection != 0 )
	{
		try 
		{
			connection->Execute( bstr_t( szRequest ), NULL, 1 );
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
		fprintf( hFILEDevIoSQLAnalyseur, " Request skipped: %s\n", szRequest );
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
USHORT DevioBaseWebIOUpdate (DEVIO_ARCHIVE_WEBIO sArchiveWebIO, PSZ pszTable)
{
	USHORT		usError = DEVIO_OK;
	CHAR		szRequest[LEN_REQUEST + 1];
	CHAR		szTableName[LEN_TABLE_NAME + 1] = TABLE_REAL_TIME;

	try
	{
		if(strstr(pszTable,"") != 0)
			strcpy(szTableName,pszTable);

		// quel que soient les problemes qui surviendront, preparation de la requete pour traces
		memset (szRequest, 0, LEN_REQUEST + 1);

		// A partir du nom long, on récupère le nom de l'équipement et le nom de la variable
		CHAR szName[DEVIO_LEN_OBJECT_LONG_NAME+1];
		strcpy(szName,sArchiveWebIO.szName);

		PCHAR p = szName;
		while (p = strchr( p, ':' ))
			*p = '.';

		PCHAR pszEquipmentName = szName;
		PCHAR pszBlocName;
		PCHAR pszVarName;
		pszBlocName = strchr( szName, '.' );
		if ( pszBlocName == 0 )
		{
			if (sArchiveWebIO.usType != DEVIO_EQUIPMENT)
			{
				// Nom au format VAR
				pszEquipmentName = "";
				pszBlocName = "";
				pszVarName = szName;
			}
			else
			{
				pszVarName = "_State";
			}
		}
		else
		{
			*pszBlocName = '\0';
			pszBlocName += 1;

			pszVarName = strchr( pszBlocName, '.' );
			if ( pszVarName == 0 )
			{
				// Nom au format EQUIPEMENT.VAR
				pszVarName = pszBlocName;
				pszBlocName = "";
			}
			else
			{
				// Nom au format EQUIPEMENT.BLOC.VAR
				*pszVarName = '\0';
				pszVarName += 1;
			}
		}


		CHAR szAcquHorodate[DEVIO_LEN_ARCHIVE_MEMBER_ASCII+1];
		if (sArchiveWebIO.psAcquHorodate)
			sprintf(szAcquHorodate, "'%04u/%02u/%02u %02u:%02u:%02u.%03u'",
			                          sArchiveWebIO.psAcquHorodate->tm_year + 1900, 
									  sArchiveWebIO.psAcquHorodate->tm_mon + 1, 
									  sArchiveWebIO.psAcquHorodate->tm_mday, 
									  sArchiveWebIO.psAcquHorodate->tm_hour, 
									  sArchiveWebIO.psAcquHorodate->tm_min, 
									  sArchiveWebIO.psAcquHorodate->tm_sec, 
									  sArchiveWebIO.usMilliSeconds);
		else
			strcpy(szAcquHorodate, "null");

		sprintf (szRequest,	
				UPDATE_REQUEST,
				szTableName,

				COL_DATE_ACQU,
				szAcquHorodate,

				COL_VAL_NUMERIC,
				sArchiveWebIO.szNumericValue,

				COL_STATUT,
				sArchiveWebIO.usState, 

				COL_SERVEUR_SOURCE, 
				G_aucServerName,

				COL_MNEMO_EQ,
				pszEquipmentName,

				COL_NOM_VAR,
				pszVarName
				);

		fprintf( hFILEDevIoSQLAnalyseur, " Request traced: %s\n", szRequest );
		fflush( hFILEDevIoSQLAnalyseur );

		if ( connection )
		{
			_variant_t affected;
			connection->Execute( bstr_t( szRequest ), &affected, 1 );
			if ( (LONG)affected == 0 )
			{
				sprintf( szRequest,	ARCHIVE_REQUEST,
						szTableName,
						
						COL_SERVEUR_SOURCE, COL_MNEMO_EQ, COL_NOM_VAR,
						COL_DATE_ACQU,
						COL_VAL_NUMERIC,
						COL_STATUT,

						G_aucServerName, pszEquipmentName, pszVarName,
						szAcquHorodate,
						sArchiveWebIO.szNumericValue,
						sArchiveWebIO.usState
						);
				connection->Execute( bstr_t( szRequest ), &affected, 1 );
			}
		}

	}
	
	catch (_com_error &e) 
	{
		fprintf( hFILEDevIoSQLAnalyseur, "%s\n Request skipped: %s\n", (const char *)e.Description(), szRequest );
		fflush( hFILEDevIoSQLAnalyseur );

		usError = DEVIO_DISCONNECTION;
	}

	return (usError);
}


VOID DevIOValue2TextWebIO(PSZ pszValue,ULONG ulengthbuffer,USHORT usObjectType,_DEVIO_VALUE sValue)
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
				sprintf(pszValeur,"%.20g",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur,"%.20g",sValue.d);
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
				sprintf(pszValeur,"%.20g",sValue.d);
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur,"?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur,"%.20g",sValue.d);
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

	if(pszValue)
		memcpy(pszValue,pszValeur,min(strlen(pszValeur),ulengthbuffer));
}

int DevIOValueDouble2Sql(char *buffer, const char *format, double value)
{
	switch (_fpclass(value))
	{
	case _FPCLASS_SNAN:
	case _FPCLASS_QNAN:
		return sprintf(buffer, "'NaN'");
	case _FPCLASS_NINF:
		return sprintf(buffer, "'-Infinity'");
	case _FPCLASS_PINF:
		return sprintf(buffer, "'Infinity'");
	default:
		return sprintf(buffer, format, value);
	}
}

VOID DevIOValue2NumericWebIO(PSZ pszValue, ULONG ulengthbuffer, USHORT usObjectType, _DEVIO_VALUE sValue)
{
CHAR pszValeur[512];

	memset(pszValeur,0,512);
    memset(pszValue,0,ulengthbuffer);

	sprintf(pszValeur,"NULL");

	if(usObjectType != DEVIO_UNSIGNIFIANT_S)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			DevIOValueDouble2Sql(pszValeur,"'%.20g'",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_BOARD:
				sprintf(pszValeur,"'%u'",sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur,"'%u'",sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur,"'%u'",sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				// a t'on un buffer
				if(( sValue.sBuffer.pvData ) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR )
				&& ( sValue.sBuffer.usLength > 0 ) && ( sValue.sBuffer.usLength <= 511 )) // secu supplementaire a cause des memset pas faits
				{
					// Non numérique
				}
				else
					sprintf(pszValeur,"'%u'",sValue.us);
				break;

			case DEVIO_BLOC:
				sprintf(pszValeur,"'%u'",sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur,"'%u'",sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur,"'%u'",sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur,"'%u'",sValue.c);
				
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur,"'%i'",sValue.c);
				
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur,"'%hu'",sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur,"'%hi'",sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur,"'%u'",sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur,"'%i'",sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur,"'%lu'",sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur,"'%li'",sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				DevIOValueDouble2Sql(pszValeur,"'%.20g'",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				DevIOValueDouble2Sql(pszValeur,"'%.20g'",sValue.d);
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				//sprintf(pszValeur,"?HistoricalRecords");
				// lorsque le type de donnee issu d'un historique n'est pas connu,
				// on se permet de recuperer la valeur passee sous forme de double
				DevIOValueDouble2Sql(pszValeur,"'%.20g'",sValue.d);
				break;
			case DEVIO_DATA_PHYSICAL:
				DevIOValueDouble2Sql(pszValeur,"'%.20g'",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur,"'%u'",sValue.b);
				break;
			}
		}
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
	USHORT				usError = DEVIO_OK;
	DEVIO_ARCHIVE_WEBIO	sArchiveWebIO;
	struct tm*			psTime;
	BOOL				reconnectPending;
	
	if (strcmp(G_aucTableHisto,"") != 0 &&
		usTypeRecord != HISTO_RECORD_TYPE_EQUIPMENT_CNX &&
		usTypeRecord != HISTO_RECORD_TYPE_EQUIPMENT_DCNX &&
		usTypeRecord != HISTO_RECORD_TYPE_EQUIPMENT_UNKNOWN &&
		usTypeRecord != HISTO_RECORD_TYPE_UNKNOWN)
	{
		usError = DosSemRequest(hDevIOAccesMultiWriteWebIO,SEM_INDEFINITE_WAIT);
		if(!usError)
		{
			usError = DosSemRequest(hDevIOAccesWebIO,SEM_IMMEDIATE_RETURN);
			reconnectPending = ( usError != DEVIO_OK );

			// preparation de la structure
			memset (&sArchiveWebIO, 0, sizeof(DEVIO_ARCHIVE_WEBIO));

			// Nom de l'entité (nom long)
			strcpy(sArchiveWebIO.szName, pszName);

			// l'horodatage en UTC
			time_t ulTimeT = sDevioTime.ulTimeT;
			psTime = gmtime(&ulTimeT);
			if ( !psTime )
			{
				time_t now;
				time( &now );
				psTime = gmtime( &now );
			}
			sArchiveWebIO.psAcquHorodate = psTime;
			sArchiveWebIO.usMilliSeconds = sDevioTime.usMs;

			// La valeur
			DevIOValue2NumericWebIO(sArchiveWebIO.szNumericValue,sizeof(sArchiveWebIO.szNumericValue),usType,sPhysicalValue);
			
			// L'état
			sArchiveWebIO.usState = usState;

			// Le type
			sArchiveWebIO.usType = usType;

			usError = DevioBaseWebIOWrite(sArchiveWebIO, G_aucTableHisto, reconnectPending);
				
			//JR il faut peu etre réinitialisé la connection WebIO 
			if(usError)
			{
				G_usNbErrorWrite++;
				if(G_usNbErrorWrite == 1 && !reconnectPending)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"FirstError Retry connect\n");
					fflush(hFILEDevIoSQLAnalyseur);
					DevIOBaseWebIODBClose();
					usError = DevioBaseWebIOreOpen();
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
				DosSemClear(hDevIOAccesWebIO);
			}
			else
			{
				usError = DEVIO_DISCONNECTION;
			}

			DosSemClear(hDevIOAccesMultiWriteWebIO);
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
	USHORT				usError = DEVIO_OK;
	DEVIO_ARCHIVE_WEBIO	sArchiveWebIO;

	if(strcmp(G_aucTableRealTime, "") != 0)
	{
		// preparation de la structure
		memset (&sArchiveWebIO, 0, sizeof(DEVIO_ARCHIVE_WEBIO));

		// Nom de l'entité (nom long)
		strcpy(sArchiveWebIO.szName, pszName);

		// l'horodatage en UTC
		time_t ulTimeT = sDevioTime.ulTimeT;
		sArchiveWebIO.psAcquHorodate = gmtime(&ulTimeT);
		if ( !sArchiveWebIO.psAcquHorodate )
		{
			time_t now;
			time( &now );
			sArchiveWebIO.psAcquHorodate =  gmtime( &now );
		}
		sArchiveWebIO.usMilliSeconds = sDevioTime.usMs;

		// La valeur
		DevIOValue2NumericWebIO(sArchiveWebIO.szNumericValue,sizeof(sArchiveWebIO.szNumericValue),usType,sValue);
		
		// L'état
		sArchiveWebIO.usState = usState;

		// Le type
		sArchiveWebIO.usType = usType;

		// envoie a la base
		usError = DevioBaseWebIOUpdate (sArchiveWebIO, G_aucTableRealTime);
	}

	return (usError);
}
