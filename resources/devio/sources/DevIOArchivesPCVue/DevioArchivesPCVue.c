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
//#include <stdlib.h>
#include <stdio.h>
//#include <string.h>
#include <io.h>
#include <time.h>

//#include <sys\types.h>
//#include <sys\stat.h>

// includes des produits
#include "DevIOCreateThread.h"
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
#include "DevIO.h"		// DEVIO
//#include "DevIoKit.h"
//#include "DevIO_srv.h"


// includes globals du projet
#include <Odbcinst.h>
#include <Odbcss.h>

#if (_MSC_VER < 1600)
#include <Odbcver.h>
#endif

#include <sql.h>
#include <sqlext.h>


#include "DevioArchives.h"

// include propres au projet
#include "DevioArchivesPCVue.h"

#define MAX_BYTE_LINE 1024

#define TAG_BASE			"BASE:"
#define TAG_USER			"USER:"
#define TAG_PWD				"PWD:"
#define TAG_EVENT_TABLE		"EVENT_TABLE:"
#define TAG_TREND_TABLE		"TREND_TABLE:"	

#define OBJ_DATA_LEN 255

BOOL G_bclose = FALSE;
HSYSSEM hDevIOAccesPCVue;

HSYSSEM hDevIOAccesMultiWritePCVue;

USHORT G_usNbErrorWrite = 0;
FILE  *hFILEDevIoSQLAnalyseur;
CHAR  achRepDevIoSQLAnalyser[MAX_PATH];

UCHAR		G_aucTableTrend[LEN_TABLE_NAME + 1] = "";
UCHAR		G_aucTableEvent[LEN_TABLE_NAME + 1] = "";


UCHAR		aucDSN[SQL_MAX_DSN_LENGTH + 1] = CST_DSN;
UCHAR		aucUID[MAXNAME + 1] = CST_UID;
UCHAR		aucPWD[MAXNAME + 1] = CST_PWD;

/****************************************************************************
	Declarations globales
****************************************************************************/

// Handle SQL
SQLHENV		henv = NULL;	// environment	
SQLHDBC		hdbc = NULL;	// connection
SQLHSTMT	hstmt = NULL;	// statement



/****************************************************************************
	Code des fonctions
****************************************************************************/
USHORT DevioGetArchiveDataBase(PSZ pszRepBin, PSZ pszBase,PSZ pszUser,PSZ pszPwd)
{
USHORT usError = DEVIO_OK;
FILE *hFileIni;
PCHAR   pcLine,pcTag;
BYTE	abyLine[MAX_BYTE_LINE];
UINT i;
CHAR pszPathFileIni[MAX_PATH];
time_t	lTime;

	if (pszRepBin)
		sprintf(pszPathFileIni,"%s\\DevioArchivesPCVue.INI",pszRepBin );
	else
		sprintf(pszPathFileIni,"DevioArchivesPCVue.INI");

	hFileIni = fopen( pszPathFileIni, "r+t" );

	if(hFileIni)
	{
		do {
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
				}
				pcTag = strstr(abyLine,TAG_EVENT_TABLE);
				if(pcTag)
				{
					strcpy(G_aucTableEvent,&pcTag[strlen(TAG_EVENT_TABLE)]);
					for(i=0;i<strlen(G_aucTableEvent);i++)
					{
						if(G_aucTableEvent[i] == 0x0A)
							G_aucTableEvent[i] = 0;
					}
				}
				pcTag = strstr(abyLine,TAG_TREND_TABLE);
				if(pcTag)
				{
					strcpy(G_aucTableTrend,&pcTag[strlen(TAG_TREND_TABLE)]);
					for(i=0;i<strlen(G_aucTableTrend);i++)
					{
						if(G_aucTableTrend[i] == 0x0A)
							G_aucTableTrend[i] = 0;
					}
				}
				
			}

		} while( pcLine );
		fclose(hFileIni);
	}
	else
		usError = DEVIO_NOT_FOUND;

	if (pszRepBin)
		sprintf(achRepDevIoSQLAnalyser,"%s\\DevioArchivesPCVueAnalyser.txt",pszRepBin );
	else
		sprintf(achRepDevIoSQLAnalyser,"DevioArchivesPCVueAnalyser.txt");

	hFILEDevIoSQLAnalyseur = fopen(achRepDevIoSQLAnalyser,"w+t");	

	if( hFILEDevIoSQLAnalyseur )
	{
		fprintf( hFILEDevIoSQLAnalyseur, "File DevioArchivesODBC%ld.log created on %s\n", (ULONG)lTime, ctime (&lTime) );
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

USHORT DevIOBasePCVueDBClose(VOID);
USHORT DevioBasePCVuereOpen(VOID);


DWORD WINAPI DevIOThreadPCVue(LPVOID unused)
{
	//JR on reverifie la connection ODBC si on est en erreur
	USHORT usError;
	while(!G_bclose)
	{
		Sleep(10000); //attente 10 secondes
		if(G_usNbErrorWrite)
		{
			//
			usError = DosSemRequest(hDevIOAccesPCVue,SEM_INDEFINITE_WAIT);
			if(!usError)
			{
				fprintf(hFILEDevIoSQLAnalyseur,"DevioThreadPCVue reinit connection ODBC");
				fflush(hFILEDevIoSQLAnalyseur);
				DevIOBasePCVueDBClose();
				usError = DevioBasePCVuereOpen();
				if(!usError)
				{			
					G_usNbErrorWrite = 0;
					if(G_bclose)
					{
						DevIOBasePCVueDBClose();
					}
				}

				usError = DosSemClear(hDevIOAccesPCVue);
			}

		}
	}

	return 0;
}



DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin,
											 PSZ pszDevIOPathFileDvo,
											 PSZ pcArguments)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200];
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
DWORD	dwDevIOThreadID;	// ID du thread 
HANDLE  hDevIOThread;		// Handle du thread

	usError = DevioGetArchiveDataBase(pszDevIOPathFileBin,aucDSN,aucUID,aucPWD);
	if (usError != DEVIO_OK)
		return usError;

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
			printf ("\n Error SQLAllocHandle (environment). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLSetEnvAttr. Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLSetEnvAttr <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLAllocHandle (connection). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur de connexion à la bd
			usError = DEVIO_DISCONNECTION;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			printf ("\n Error SQLConnect. (DSN=%s, UID=%s, PWD=%s).\n Message: %s",
					aucDSN, aucUID, aucPWD, aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLConnect <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLAllocHandle (statement). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
				printf ("\n Error SQLAllocHandle (statement). Message:\n%s", aucSQLErrorMessage);

				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLDisconnect <%s>\n",aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			sprintf(aucSQLErrorFullMessage,"DevIOArchivesDBOpen OK BASE<%s> USER<%s> PASSWORD<%s>\n",aucDSN,aucUID,aucPWD);
			fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
			fflush(hFILEDevIoSQLAnalyseur);
		}
		usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesPCVue,"PCVUE_REOPEN"); 

		// sémaphore de partage des accès multi applications clientes
		if(!usError && hDevIOAccesPCVue)
		{
			// libérer le sémaphore
			DosSemClear(hDevIOAccesPCVue);
		}

		usError = DosCreateSem(CSEM_PUBLIC,&hDevIOAccesMultiWritePCVue,"PCVUE_MULTIWRITE"); 

		// sémaphore de partage des accès multi applications clientes
		if(!usError && hDevIOAccesMultiWritePCVue)
		{
			// libérer le sémaphore
			DosSemClear(hDevIOAccesMultiWritePCVue);
		}
		// Lancement du thread de gestion des taches
		hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
										0, 
										DevIOThreadPCVue,
										NULL,				// paramètres du thread
										0,	
										&dwDevIOThreadID);
	}




	return (usError);
}

USHORT DevioBasePCVuereOpen(VOID)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200];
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
			printf ("\n Error SQLAllocHandle (environment). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLSetEnvAttr. Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLSetEnvAttr <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLAllocHandle (connection). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			// erreur de connexion à la bd
			usError = DEVIO_DISCONNECTION;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			printf ("\n Error SQLConnect. (DSN=%s, UID=%s, PWD=%s).\n Message: %s",
					aucDSN, aucUID, aucPWD, aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLConnect <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLAllocHandle (statement). Message:\n%s", aucSQLErrorMessage);

			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLAllocHandle <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
				printf ("\n Error SQLAllocHandle (statement). Message:\n%s", aucSQLErrorMessage);

				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBOpen SQLDisconnect <%s>\n",aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			sprintf(aucSQLErrorFullMessage,"DevIOArchivesDBOpen OK BASE<%s> USER<%s> PASSWORD<%s>\n",aucDSN,aucUID,aucPWD);
			fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200];

	usError = DosSemRequest(hDevIOAccesPCVue,SEM_INDEFINITE_WAIT);
	if(!usError)
	{
		G_usNbErrorWrite = 0;
		G_bclose = TRUE;
		// liberations des handles
		if (hstmt != NULL)
		{
			sqlReturn = SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
			if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
			{
				usError = DEVIO_SYSTEM_ERROR;
				printf ("\n Error SQLFreeHandle (statement). Message:\n%s", "");
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle\n");
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
				printf ("\n Error SQLDisconnect. Message:\n%s", aucSQLErrorMessage);
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLDisconnect <%s>\n",aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

			sqlReturn = SQLFreeHandle (SQL_HANDLE_DBC, hdbc); 
			if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
			{
				usError = DEVIO_SYSTEM_ERROR;
				printf ("\n Error SQLFreeHandle (connection). Message:\n%s", "");
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle \n");
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
				printf ("\n Error SQLFreeHandle (environment). Message:\n%s", "");
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle \n");
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

			henv = NULL;
		}

		if(hFILEDevIoSQLAnalyseur)
		{
			fclose(hFILEDevIoSQLAnalyseur);
		}
		usError = DosSemClear(hDevIOAccesPCVue);
	}	

	return (usError);
}

USHORT DevIOBasePCVueDBClose(VOID)
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200];

	// liberations des handles
	if (hstmt != NULL)
	{
		sqlReturn = SQLFreeHandle (SQL_HANDLE_STMT, hstmt);
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			printf ("\n Error SQLFreeHandle (statement). Message:\n%s", "");
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle\n");
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLDisconnect. Message:\n%s", aucSQLErrorMessage);
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLDisconnect <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		sqlReturn = SQLFreeHandle (SQL_HANDLE_DBC, hdbc); 
		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;
			printf ("\n Error SQLFreeHandle (connection). Message:\n%s", "");
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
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
			printf ("\n Error SQLFreeHandle (environment). Message:\n%s", "");
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevIOArchivesDBClose SQLFreeHandle \n");
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}

		henv = NULL;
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
USHORT DevioBasePCVueWrite( struct ArchPCVue *psRecord, struct tm* psTime, PSZ pszTable, USHORT usTypeRecord )
{
USHORT		usError = DEVIO_OK;
SQLRETURN	sqlReturn;
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
UCHAR		aucRequest[LEN_REQUEST + 1];
UCHAR		aucTableName[LEN_TABLE_NAME + 1] = TABLE_NAME;
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200 + LEN_REQUEST];


	if( strcmp(pszTable,"") != 0 )
		strcpy(aucTableName,pszTable);

	// si handle d'instruction OK
	if (hstmt != NULL)
	{
		// nettoyage du handle d'instruction
		sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			printf ("\n Error SQLFreeStmt. Message:\n%s", aucSQLErrorMessage);
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueWrite SQLFreeStmt <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}
		else
		{
			// preparation de la requete
			memset (aucRequest, 0, LEN_REQUEST + 1);
			if ( usTypeRecord == 2 )
			{
				sprintf( aucRequest,									// requete
						EVENT_REQUEST,									// trame de la requete
						aucTableName,									// table
						(((ULONGLONG) psRecord->Chrono.dwHighDateTime) << 32) + psRecord->Chrono.dwLowDateTime,
						psRecord->Name,
						psRecord->Value,
						psRecord->ValueT,
						psRecord->AlarmState
						);
			}
			else
			{
				sprintf( aucRequest,									// requete
						TREND_REQUEST,									// trame de la requete
						aucTableName,									// table
						(((ULONGLONG) psRecord->Chrono.dwHighDateTime) << 32) + psRecord->Chrono.dwLowDateTime,
						psRecord->Name,
						psRecord->Value
						);
			}

			// execution de la requete
			sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

			if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
			{
				usError = DEVIO_ILLEGAL;

				// recup msg d'erreur SQL ODBC
				SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueWrite SQLExecDirect(%s) <%s>\n",aucRequest,aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

		}
	}
	else
	{
		usError = DEVIO_DISCONNECTION;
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
USHORT DevioBasePCVueUpdate (PDEVIO_ARCHIVE_RECORD psRecord, struct tm* psTime,PSZ pszTable)
{
USHORT		usError = DEVIO_OK;
#if 0
SQLRETURN	sqlReturn;
UCHAR       aucSQLErrorFullMessage[LEN_SQL_ERROR_MESSAGE + 1 + 200 + LEN_REQUEST];
UCHAR		aucSQLErrorMessage[LEN_SQL_ERROR_MESSAGE + 1];
UCHAR		aucRequest[LEN_REQUEST + 1];
UCHAR		aucTableName[LEN_TABLE_NAME + 1] = TABLE_REAL_TIME;
SQLINTEGER		lRowCount=0;
SQLCHAR			aucTargetValue[OBJ_DATA_LEN + 1];
SQLINTEGER		lStrLenOrInd;

	if(strstr(pszTable,"") != 0);
		strcpy(aucTableName,pszTable);
	// si handle d'instruction OK
	if (hstmt != NULL)
	{
		// nettoyage du handle d'instruction
		sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

		if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
		{
			usError = DEVIO_SYSTEM_ERROR;

			// recup msg d'erreur SQL ODBC
			SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
			printf ("\n Error SQLFreeStmt. Message:\n%s", aucSQLErrorMessage);
			if(hFILEDevIoSQLAnalyseur)
			{
				sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLFreeStmt <%s>\n",aucSQLErrorMessage);
				fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
				fflush(hFILEDevIoSQLAnalyseur);
			}
		}
		else
		{
			// preparation de la requete
			memset (aucRequest, 0, LEN_REQUEST + 1);
			
			sprintf (aucRequest,									// requete
					 SELECT_REQUEST,								// trame de la requete
					 COL_NAME,								
					 aucTableName,
					 COL_NAME,
					 psRecord->aucName);

			// execution de la requete
			sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

			if((sqlReturn == SQL_SUCCESS)||(sqlReturn == SQL_SUCCESS_WITH_INFO))
			{
				// Get the query properties (Records)
				sqlReturn = SQLRowCount (hstmt, &lRowCount);
				if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
				{
					usError = DEVIO_ILLEGAL;

					// recup msg d'erreur SQL ODBC
					SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
					printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
					if(hFILEDevIoSQLAnalyseur)
					{
						sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLRowCount <%s>\n",aucSQLErrorMessage);
						fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
						fflush(hFILEDevIoSQLAnalyseur);
					}
				}	
				else
				{	
					if(lRowCount < 0) 
					{
						//On est dans la merde! 
						//SQLRowCount n'est pas supporté
						// prend le 1er enregistrement
						sqlReturn = SQLFetch (hstmt);
							
						if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
						{
							//usError = DEVIO_ERROR_LOAD; // erreur récupération données
							lRowCount = 0; // on avait rien finalement
							// recup msg d'erreur SQL ODBC
							//SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
							//printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
							
						}
						else // données trouvées: voir differents RecordCount
						{	
							//on cherche dans le resultat,
							//la valeur du premier champs de la première colonne
							// si c vide alors on saura que l'on avait rien!
							lStrLenOrInd = 0;
							sqlReturn = SQLGetData (	hstmt,
														1,	//
														SQL_C_CHAR,
														aucTargetValue,
														OBJ_DATA_LEN,
														&lStrLenOrInd );
							if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
							{
								usError = DEVIO_ERROR_LOAD; // erreur récupération données
								// recup msg d'erreur SQL ODBC
								SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
								printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
								if(hFILEDevIoSQLAnalyseur)
								{
									sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLGetData <%s>\n",aucSQLErrorMessage);
									fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
									fflush(hFILEDevIoSQLAnalyseur);
								}

							}
							else // données trouvées: voir differents RecordCount
							{
								if(lStrLenOrInd == 0)
								{
									lRowCount = 0; // on avait rien finalement
								}
								else
								{
									lRowCount = 1; // on a minimum 1 enregistrement
								}
							}	

						}
					}
				}

			}
			else
			{
				usError = DEVIO_ILLEGAL;

				// recup msg d'erreur SQL ODBC
				SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLExecDirect(%s) <%s>\n",aucRequest,aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

			if(!usError)
			{
				if(lRowCount <= 0)
				{
					//on n'a pas trouver le mnémo!
					sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

					if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
					{
						usError = DEVIO_SYSTEM_ERROR;

						// recup msg d'erreur SQL ODBC
						SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
						printf ("\n Error SQLFreeStmt. Message:\n%s", aucSQLErrorMessage);
						if(hFILEDevIoSQLAnalyseur)
						{
							sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLFreeStmt <%s>\n",aucSQLErrorMessage);
							fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
							fflush(hFILEDevIoSQLAnalyseur);
						}
					}
					else
					{
						// preparation de la requete
						memset (aucRequest, 0, LEN_REQUEST + 1);
						
						sprintf (aucRequest,									// requete
								ARCHIVE_REQUEST,								// trame de la requete
								aucTableName,									// table
								COL_DATE, COL_M_SECONDES, COL_TYPE, COL_NAME, COL_HANDLE, COL_STATE, COL_VALUE, COL_STATUS, COL_TYPE_RECORD,
								psTime->tm_mday, psTime->tm_mon + 1, psTime->tm_year + 1900, psTime->tm_hour, psRecord->achMinutes, psRecord->achSeconds,
								psRecord->achMilliSeconds,
								psRecord->achObjectTypeTxt,
								psRecord->aucName,
								psRecord->achHandle,
								psRecord->achStateTxt,
								psRecord->achValueTxt,
								psRecord->achState,
								psRecord->achTypeRecord
								);

						// execution de la requete
						sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

						if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
						{
							usError = DEVIO_ILLEGAL;

							// recup msg d'erreur SQL ODBC
							SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
							printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
							if(hFILEDevIoSQLAnalyseur)
							{
								sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLExecDirect(%s) <%s>\n",aucRequest,aucSQLErrorMessage);
								fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
								fflush(hFILEDevIoSQLAnalyseur);
							}
						}
					}
				}
				else
				{

					//on a trouvé ,on met à jour!
					sqlReturn = SQLFreeStmt (hstmt, SQL_CLOSE);

					if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
					{
						usError = DEVIO_SYSTEM_ERROR;

						// recup msg d'erreur SQL ODBC
						SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
						printf ("\n Error SQLFreeStmt. Message:\n%s", aucSQLErrorMessage);
						if(hFILEDevIoSQLAnalyseur)
						{
							sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLFreeStmt <%s>\n",aucSQLErrorMessage);
							fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
							fflush(hFILEDevIoSQLAnalyseur);
						}
					}
					else
					{
						memset (aucRequest, 0, LEN_REQUEST + 1);
						
						sprintf (aucRequest,									// requete
								UPDATE_REQUEST,								// trame de la requete
								aucTableName,									// table
								COL_DATE,
								psTime->tm_mday, psTime->tm_mon + 1, psTime->tm_year + 1900, psTime->tm_hour, psRecord->achMinutes, psRecord->achSeconds,
								COL_M_SECONDES,
								psRecord->achMilliSeconds,
								COL_TYPE,
								psRecord->achObjectTypeTxt,
								COL_NAME,
								psRecord->aucName,
								COL_HANDLE,
								psRecord->achHandle,
								COL_STATE,
								psRecord->achStateTxt,
								COL_VALUE,
								psRecord->achValueTxt,
								COL_NAME,
								psRecord->aucName,
								COL_STATUS,
								psRecord->achState);
								

						// execution de la requete
						sqlReturn = SQLExecDirect (hstmt, (SQLCHAR*)aucRequest, SQL_NTS);

						if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
						{
							usError = DEVIO_ILLEGAL;

							// recup msg d'erreur SQL ODBC
							SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
							printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
							if(hFILEDevIoSQLAnalyseur)
							{
								sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate SQLExecDirect(%s) <%s>\n",aucRequest,aucSQLErrorMessage);
								fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
								fflush(hFILEDevIoSQLAnalyseur);
							}
						}
					}

				}
			}

			if ((sqlReturn != SQL_SUCCESS) && (sqlReturn != SQL_SUCCESS_WITH_INFO))
			{
				usError = DEVIO_ILLEGAL;

				// recup msg d'erreur SQL ODBC
				SQLError (henv, hdbc, hstmt, NULL, NULL, aucSQLErrorMessage, sizeof(aucSQLErrorMessage), NULL);
				printf ("\n Error SQLExecDirect. Message:\n%s \n(request: %s)", aucSQLErrorMessage, aucRequest);
				if(hFILEDevIoSQLAnalyseur)
				{
					sprintf(aucSQLErrorFullMessage,"ERROR DevioBasePCVueUpdate <%s>\n",aucSQLErrorMessage);
					fprintf(hFILEDevIoSQLAnalyseur,"%s",aucSQLErrorFullMessage);
					fflush(hFILEDevIoSQLAnalyseur);
				}
			}

		}
	}
	else
	{
		usError = DEVIO_DISCONNECTION;
	}
#endif
return (usError);
}

VOID DevIOValue2TextODBC(PSZ pszValue,ULONG ulengthbuffer,USHORT usObjectType,_DEVIO_VALUE sValue, float *pFloatValue)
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
			sprintf(pszValeur,"%e",sValue.d);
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
				*pFloatValue = sValue.us;
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur,"%u",sValue.us);
				*pFloatValue = sValue.us;
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur,"%u",sValue.us);
				*pFloatValue = sValue.us;
				break;
			case DEVIO_EQUIPMENT:
				sprintf(pszValeur,"%u",sValue.us);
				*pFloatValue = sValue.us;
				break;
			case DEVIO_BLOC:
				sprintf(pszValeur,"%u",sValue.us);
				*pFloatValue = sValue.us;
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur,"%u",sValue.b);
				*pFloatValue = (float)sValue.b;
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur,"%u",sValue.by);
				*pFloatValue = sValue.by;
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur,"%c",sValue.c);
				*pFloatValue = sValue.c;
				
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur,"%c",sValue.c);
				*pFloatValue = sValue.c;
				
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur,"%hu",sValue.us);
				*pFloatValue = sValue.us;
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur,"%hi",sValue.s);
				*pFloatValue = sValue.s;
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur,"%u",sValue.ui);
				*pFloatValue = (float)sValue.ui;
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur,"%i",sValue.i);
				*pFloatValue = (float)sValue.i;
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur,"%lu",sValue.ul);
				*pFloatValue = (float)sValue.ul;
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur,"%li",sValue.l);
				*pFloatValue = (float)sValue.l;
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur,"%f",sValue.f);
				*pFloatValue = sValue.f;
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur,"%e",sValue.d);
				*pFloatValue = (float)sValue.d;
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
				sprintf(pszValeur,"?HistoricalRecords");
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur,"?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur,"%e",sValue.d);
				*pFloatValue = (float)sValue.d;
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur,"%u",sValue.b);
				*pFloatValue = (float)sValue.b;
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

static
void splitMnemo( PCHAR mnemonic, size_t nb ) {
	PCHAR newMnemo = mnemonic;
	while ( strlen( newMnemo ) > nb ) {
		PCHAR p = strchr( newMnemo, '_' );
		if ( p != 0 ) {
			if ( newMnemo != mnemonic ) {
				*p = '.';
			}
			newMnemo = p + 1;
		} else {
			break;
		}
	}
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
struct tm*				psTime;
PSZ						pszTable, pt;
struct ArchPCVue		sArchiveRecord;
time_t ulTimeT = 0;
	
	usError = DosSemRequest(hDevIOAccesMultiWritePCVue,SEM_INDEFINITE_WAIT);
	if(!usError)
	{
		usError = DosSemRequest(hDevIOAccesPCVue,SEM_IMMEDIATE_RETURN);

		if(!usError)
		{
			// preparation de la structure
			memset (&sArchiveRecord, 0, sizeof sArchiveRecord);
			sArchiveRecord.usTypeRecord = usTypeRecord;
			sArchiveRecord.AlarmState = 0;

			// formatage de l'heure
			ulTimeT = sDevioTime.ulTimeT;
			psTime = gmtime( &ulTimeT);
			if ( !psTime )
			{
				time_t now;
				time( &now );
				psTime = localtime( &now );
			}

			if(psTime)
			{
				SYSTEMTIME systemTime;

				systemTime.wYear = psTime->tm_year + 1900;
				systemTime.wMonth = psTime->tm_mon + 1;
				systemTime.wDayOfWeek = psTime->tm_wday;
				systemTime.wDay = psTime->tm_mday;
				systemTime.wHour = psTime->tm_hour;
				systemTime.wMinute = psTime->tm_min;
				systemTime.wSecond = psTime->tm_sec;
				systemTime.wMilliseconds = sDevioTime.usMs;

				SystemTimeToFileTime( &systemTime, &sArchiveRecord.Chrono );
			}

			pt = strchr( pszName, '.' );

			if ( pt != 0 )
			{
				if (	_stricmp( pt + 1, "_CNX" ) == 0 || _stricmp( pt + 1, "_CNX_CMD" ) == 0 ||
						_stricmp( pt + 1, "_CNX_IN" ) == 0 || _stricmp( pt + 1, "_CNX_OUT" ) == 0 ||
						_stricmp( pt + 1, "_Polling" ) == 0 || _stricmp( pt + 1, "_IOCTRL" ) == 0 ||
						_stricmp( pt + 1, "_IOCTRL_STATE" ) == 0 || _stricmp( pt + 1, "_State" ) == 0 )
				{
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.BUILTIN.%s",
								(int)(pt - pszName), (int)(pt - pszName), pszName, pt + 1 );
				}
				else if ( strncmp( pt + 1, "A_", 2 ) == 0 )
				{
					splitMnemo( pt + 3, 20 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.%s",
						(int)(pt - pszName), (int)(pt - pszName), pszName, pt + 3 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else if ( strncmp( pt + 1, "AL_", 3 ) == 0 )
				{
					splitMnemo( pt + 4, 20 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.%s",
						(int)(pt - pszName), (int)(pt - pszName), pszName, pt + 4 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else if ( strncmp( pt + 1, "HA_", 3 ) == 0 )
				{
					splitMnemo( pt + 4, 18 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.H_%s",
						(int)(pt - pszName), (int)(pt - pszName), pszName, pt + 4 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else if ( strncmp( pt + 1, "ALARM_", 6 ) == 0 )
				{
					splitMnemo( pt + 7, 20 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.%s",
						(int)(pt - pszName), (int)(pt - pszName), pszName, pt + 7 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else if ( strstr( pszName, "_ALM" ) != 0 )
				{
					splitMnemo( pt + 1, 24 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.%*.*s",
						(int)(pt - pszName), (int)(pt - pszName), pszName, (int)(strlen( pt ) - 5), (int)(strlen( pt ) - 5), pt + 1 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else if ( strstr( pszName, "_A_H" ) != 0 )
				{
					splitMnemo( pt + 1, 22 );
					_snprintf( sArchiveRecord.Name, sizeof sArchiveRecord.Name - 1, "%*.*s.ALARM.%*.*s_H",
						(int)(pt - pszName), (int)(pt - pszName), pszName, (int)(strlen( pt ) - 5), (int)(strlen( pt ) - 5), pt + 1 );
					if ( usType == DEVIO_DATA_BOOL )
						sArchiveRecord.AlarmState = sPhysicalValue.b;
				}
				else
				{
					splitMnemo( pt + 1, 20 );
					strcpy( sArchiveRecord.Name, pszName );
				}
			}
			else
				strcpy (sArchiveRecord.Name, pszName);
			
			DevIOValue2TextODBC(sArchiveRecord.ValueT,256,usType,sPhysicalValue,&sArchiveRecord.Value);

			pszTable = G_aucTableEvent;
			if ( usTypeRecord == 1 )
				pszTable = G_aucTableTrend;

			usError = DevioBasePCVueWrite( &sArchiveRecord, psTime, pszTable, usTypeRecord );
				
			//JR il faut peu etre réinitialisé la connection ODBC 
			if(usError)
			{
				
				G_usNbErrorWrite++;
				if(G_usNbErrorWrite = 1)
				{
					fprintf(hFILEDevIoSQLAnalyseur,"FirstError Retry connect");
					fflush(hFILEDevIoSQLAnalyseur);
					DevIOBasePCVueDBClose();
					usError = DevioBasePCVuereOpen();
					if(!usError)
						G_usNbErrorWrite = 0;
				}
			}
			else
			{
				G_usNbErrorWrite = 0;
			}
		
			usError = DosSemClear(hDevIOAccesPCVue);
		}
		else
		{
			usError = DEVIO_DISCONNECTION;
		}
		DosSemClear(hDevIOAccesMultiWritePCVue);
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
DEVIO_ARCHIVE_RECORD	sArchiveRecord;
struct tm*				psTime;
float					value;
time_t					ulTimeT = 0;
	// preparation de la structure
	memset (&sArchiveRecord, 0, sizeof(DEVIO_ARCHIVE_RECORD));

	// formatage de l'heure
	ulTimeT = sDevioTime.ulTimeT;
	psTime = localtime (&ulTimeT);
	if ( !psTime )
	{
		time_t now;
		time( &now );
		psTime = localtime( &now );
	}

	if(psTime)
	{
		// Ed le 22/12/2006 !! test pointeur NULL
		sprintf (sArchiveRecord.achMinutes, "%d", psTime->tm_min);
		sprintf (sArchiveRecord.achSeconds, "%d", psTime->tm_sec);
		sprintf (sArchiveRecord.achMilliSeconds, "%d", sDevioTime.usMs);
	}

	sprintf (sArchiveRecord.achHandle, "%lu", ulHandle);

	strcpy (sArchiveRecord.achObjectTypeTxt, DevIOObjectType2Text(usType));
	strcpy (sArchiveRecord.aucName, pszName);
	strcpy (sArchiveRecord.achStateTxt, DevIOStatus2Text(usState));

	sprintf (sArchiveRecord.achState, "%u", usState);
	sprintf (sArchiveRecord.achTypeRecord, "%d", HISTO_RECORD_TYPE_MEASURE_STATE_ALARM);

//JR modif
	DevIOValue2TextODBC(sArchiveRecord.achValueTxt,DEVIO_LEN_ARCHIVE_VALUE_ASCII+1,usType,sValue,&value);

	// envoie a la base
	usError = DevioBasePCVueUpdate (&sArchiveRecord, psTime,G_aucTableTrend);


return (usError);
}