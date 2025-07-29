
#define _DEVIOIMPORTDVO_


#include <windows.h>
#include <stdio.h>

#include "DevIoKit.h"

#include "DevIOCreateThread.h"

#include "DevioDefineDB.h"
#include "DevioImportDvo.h"

#pragma warning( push )
#pragma warning( disable : 4146 )
#import "..\..\Vendors\Microsoft\redist\ado\msado15.tlb" \
	no_namespace rename("EOF","ADOEOF")
#pragma warning( pop )


S_IMPORTDVO_CONTEXT sContext;
S_DEVIO_IMPORT_REPORT sReportDvo;

S_DEVIO_DICO_MDB sDicoMDB;
S_DEVIO_DICO_TYPE sDicoType[DEVIO_MAX_OBJECTS];
S_DEVIO_ICPC sDevioICPC;


#define LEN_REQUEST 2048
#define REQUEST_FIELDS_LIST_BEGIN	"("
#define REQUEST_FIELDS_LIST_END		")"
#define REQUEST_FIELDS_SEPARATOR	","
#define REQUEST_VALUES_LIST_BEGIN	"('"
#define REQUEST_VALUES_LIST_END		"')"
#define REQUEST_VALUES_SEPARATOR	"','"
#define REQUEST_INSERT_VALUES		"INSERT INTO %s %s VALUES %s"


USHORT DevioFormatRequest( PSZ pszBuffer, PSZ pszBegin, PSZ pszEnd, PSZ pszSeparator, PSZ pszFirst, ... )
{
USHORT	usLength = 0;
va_list	argp;
PSZ		pszArg;
USHORT	usIndex;

	// debut liste de champs
	strcpy( pszBuffer, pszBegin );

	// init
	pszArg = pszFirst;
	va_start( argp, pszFirst );

	// le prochain argument a copier ne depassera pas MAX_PATH
	while( (strcmp (pszArg, pszEnd)) && strlen(pszBuffer) < LEN_REQUEST )
	{
		strcat( pszBuffer, pszArg );
		strcat( pszBuffer, pszSeparator );
		pszArg = va_arg( argp, PSZ );
	}

	if( (usLength = strlen( pszBuffer )) < LEN_REQUEST )
	{
		// remplace le dernier separateur
		for( usIndex = 0; usIndex < strlen( pszSeparator ); usIndex++ )
		{
			pszBuffer[strlen(pszBuffer) - 1] = '\0';
		}

		// termine par le dernier argument (qui est la fin de la chaine)
		strcat( pszBuffer, pszArg );
	}
	else
	{
		printf( "DEBUG: Request too long" );
		usLength = 0;
	}

	// fin
	va_end( argp );

return( usLength );
}


USHORT DevioFormatFieldsRequestEquipmentTest( PSZ pszFields )
{
USHORT usSize;

	usSize = DevioFormatRequest( pszFields, REQUEST_FIELDS_LIST_BEGIN, REQUEST_FIELDS_LIST_END, REQUEST_FIELDS_SEPARATOR,
								COL_ID_EQ ,
								COL_MNEMO_EQ ,
								COL_IDINTERFEQ_EQ ,
								COL_TYPELINK_EQ ,
								COL_PARAMETER_EQ ,
								COL_INACTIVITE_EQ ,
								COL_TIMEOUTSESSION_EQ ,
								COL_TIMEOUT_EQ ,
								COL_MAXTENTATIVE_EQ ,
								COL_ADRESSE_EQ ,
								COL_CONNECTPHYSI_EQ ,
								COL_IDCANAL1_EQ ,
								COL_IDCANAL2_EQ ,
								COL_IDCANAL3_EQ ,
								COL_IDCANAL4_EQ ,
								COL_IDCANAL5_EQ ,
								COL_IDCANAL6_EQ ,
								COL_IDCANAL7_EQ ,
								COL_IDCANAL8_EQ ,
								COL_IDPARAMCANAL1_EQ ,
								COL_IDPARAMCANAL2_EQ ,
								COL_IDPARAMCANAL3_EQ ,
								COL_IDPARAMCANAL4_EQ ,
								COL_IDPARAMCANAL5_EQ ,
								COL_IDPARAMCANAL6_EQ ,
								COL_IDPARAMCANAL7_EQ ,
								COL_IDPARAMCANAL8_EQ ,
								COL_CONNECTION1_EQ ,
								COL_CONNECTION2_EQ ,
								COL_CONNECTION3_EQ ,
								COL_CONNECTION4_EQ ,
								COL_CONNECTION5_EQ ,
								COL_CONNECTION6_EQ ,
								COL_CONNECTION7_EQ ,
								COL_CONNECTION8_EQ ,
								COL_OPC_EQ ,
								COL_DDE_EQ ,
								COL_ARCHIVE_EQ ,
								COL_SNMP_EQ ,
								COL_EVT_EQ ,
								COL_INTERV_EQ ,
								COL_DOC_EQ ,
								COL_DESCRIPTION_EQ ,
								COL_MODELE_EQ ,
								COL_DEM_EQ ,
								COL_DEMVALINIT_EQ,
								REQUEST_FIELDS_LIST_END );

return( usSize );
}


BOOL DevioUpdateEquipmentTest( PSZ pszFields, ULONG ulIndex, _PDEVIO_EQUIPMENT psStruct )
{
BOOL	bSuccess = FALSE;
CHAR	achValues[LEN_REQUEST + MAX_PATH + 1]; // laisse une marge de MAX_PATH pour copier la liste
CHAR	achRequest[(2 * LEN_REQUEST) + MAX_PATH + 1]; // utilise MAX_PATH pour completer la requete


	DevioFormatRequest( achValues, REQUEST_VALUES_LIST_BEGIN, REQUEST_VALUES_LIST_END, REQUEST_VALUES_SEPARATOR,
						"1",
						"nom eqpt",
						"1",
						"1",
						"parameters",
						"5000",
						"3600",
						"10000",
						"3",
						"Adresse",
						"1",
						"1",
						"0",
						"0",
						"0",
						"0",
						"0",
						"0",
						"0",
						"1",
						"0",
						"0",
						"0",
						"0",
						"0",
						"0",
						"0",
						"Connection",
						"",
						"",
						"",
						"",
						"",
						"",
						"",
						"1",
						"0",
						"1",
						"0",
						"6",
						"1",
						"1",
						"Description",
						"NomModele",
						"0",
						"0",
						REQUEST_VALUES_LIST_END );
	
	sprintf( achRequest, REQUEST_INSERT_VALUES, TABLE_EQ, pszFields, achValues );

	bSuccess = DevioDBExecute( achRequest, adCmdText );

return( bSuccess );
}

BOOL DevioImportDvoReport (PSZ pszPath)
{
BOOL bSuccess = FALSE;

	sReportDvo.pFile = NULL;
	sprintf( sReportDvo.achFile, "%s\\%s", pszPath, DEVIO_IMPORT_REPORT_FILE );
	
	sReportDvo.pFile = fopen( sReportDvo.achFile, "wt" );

	if( sReportDvo.pFile )
	{
		bSuccess = TRUE;
		sprintf( sReportDvo.achMessage, "Importation de la base binaire: %s", pszPath );
		DevioImportReport( sReportDvo.achMessage );
	}

return( bSuccess );
}


long DevioImportDvoMain( PSZ pszPathDB, PSZ pszFileDB, BOOL bReport )
{
USHORT	usIndex;
BOOL	bSuccess;
USHORT	usErrorTruncate = 0;
S_ENTITY_PARAMETERS sEntityParameters;
S_DEVIO_EXPLOIT_SERVER	sExploitServer;

	strcpy( sContext.achPathDB, pszPathDB );

	memset( &sDicoMDB, 0, sizeof( S_DEVIO_DICO_MDB ));
	memset( &sDicoType, 0, DEVIO_MAX_OBJECTS * sizeof( S_DEVIO_DICO_TYPE ));

	if( bReport )
	{
		DevioImportDvoReport( sContext.achPathDB );
	}

	if( DevioDBInitialise( sContext.achPathDB, pszFileDB ))
	{
		if( DevioTruncateTable( TABLE_DICO, TRUE ))
		{
			// effacement complet de toutes les tables au preallable,
			// dans l'ordre inverse a cause des liens
			for( usIndex = ORDER_MAX - 1; usIndex > ORDER_FIRST; usIndex-- )
			{
				if( DevioEntityParameters( (e_DEVIO_IMPORT_DVO_ORDER)usIndex, &sEntityParameters ))
				{
					if( !(bSuccess = DevioTruncateTable( sEntityParameters.achTable, sEntityParameters.bTruncate )))
					{
						usErrorTruncate++;
						sprintf( sReportDvo.achMessage, "Echec préparation table %s", sEntityParameters.achTable );
						DevioImportReport( sReportDvo.achMessage );
					}
				}
			}

			if( bSuccess && !usErrorTruncate)
			{
				if( DevioReadDvoDictionnary( ))
				{
					bSuccess = DevioDictionnaryGetLongName();

					DevioReadDvoDescription( );
					// si echec (divergence de taille de fichiers), les descriptions seront ignorees

					for( usIndex = ORDER_FIRST + 1; usIndex < ORDER_MAX && bSuccess; usIndex++ )
					{
						if( DevioEntityParameters( (e_DEVIO_IMPORT_DVO_ORDER)usIndex, &sEntityParameters ))
						{
							printf( "\n\nWorking ..." );
							printf( "\n\tOrder %u", sEntityParameters.usOrder );
							printf( "\n\tFile  %s", sEntityParameters.achFileName );
							printf( "\n\tTable %s", sEntityParameters.achTable );
							printf( "\n\tSize  %u", sEntityParameters.usSizeofStruct );
							printf( "\n\tType  %u", sEntityParameters.usType );

							bSuccess = DevioTruncateTable( sEntityParameters.achTable, sEntityParameters.bEraseTable );

							if( bSuccess )
							{
								switch( sEntityParameters.usType )
								{
								case DEVIO_BLOC:
									// cas particulier: blocs
									bSuccess = DevioReadDvoBloc( &sEntityParameters );
									break;

								case DEVIO_SERVER:
									// non entites Devio (SNMP, arguments, ...): rien
									// routages traites en 1 fois
									break;

								default:
									// entites normales
									bSuccess = DevioReadDvoEntity( &sEntityParameters );
									break;
								}

								printf( "\n\tNumber of elements %lu", sEntityParameters.ulElements );
							}

							if( !bSuccess )
							{
								sprintf( sReportDvo.achMessage, "ERREUR IRREVERSIBLE: IMPORTATION STOPPEE" );
								DevioImportReport( sReportDvo.achMessage );
								printf( "\nSTOPPING due to an irreversible ERROR");
								break;
							}
						}
					}
				}

				// reconstruction complète du fichier dictionnaire utile à la vérification des équations
				if( bSuccess )
					bSuccess = DevioUpdateDictionnaryEquation();

				// traitement des non entites
				memset( &sExploitServer, 0, sizeof( S_DEVIO_EXPLOIT_SERVER ));

				// SNMP
				if( bSuccess )
					bSuccess = DevioReadFicSNMP( sExploitServer.achMibOID, &sExploitServer.ulCountSnmp );

				// arguments
				if( bSuccess )
					bSuccess = DevioReadStartArg( &sExploitServer );

				// elements des blocs
				if( bSuccess )
					bSuccess = DevioReadDvoBlocElements( );
				//bSuccess = DevioReadFicSNMP( sExploitServer.achMibOID, &sExploitServer.ulCountSnmp );
			}
			else
			{
				bSuccess = FALSE;
			}
		}
		else
		{
			sprintf( sReportDvo.achMessage, "Echec préparation table %s", TABLE_DICO );
			DevioImportReport( sReportDvo.achMessage );
		}
		
		if( sDicoMDB.ulNumRecords)
		{
			if( sDicoMDB.psDicoLink )
				DevIOMemFree( (PCHAR)sDicoMDB.psDicoLink );
			if( sDicoMDB.psDicoDescription )
				DevIOMemFree( (PCHAR)sDicoMDB.psDicoDescription );
			if( sDicoMDB.psDicoDvo )
				DevIOMemFree( (PCHAR)sDicoMDB.psDicoDvo );
			if( sDicoMDB.psDevioID )
				DevIOMemFree( (PCHAR)sDicoMDB.psDevioID );
		}

		for( usIndex = 0; usIndex < DEVIO_MAX_OBJECTS; usIndex++ )
		{
			if( sDicoType[usIndex].pulHandle )
			{
				DevIOMemFree( (PCHAR)sDicoType[usIndex].pulHandle );
			}
		}

		if( sDevioICPC.pusICIndexMDB )
			DevIOMemFree( (PCHAR)sDevioICPC.pusICIndexMDB );


	}

	DevioDBUninitialise( );


	if( bSuccess )
	{
		sprintf( sReportDvo.achMessage, "IMPORTATION TERMINEE" );
		DevioImportReport( sReportDvo.achMessage );
		printf( "\nIMPORTATION OK" );
	}
	else
	{
		sprintf( sReportDvo.achMessage, "ECHEC IMPORTATION" );
		DevioImportReport( sReportDvo.achMessage );
		printf( "\nIMPORTATION FAILURE !");
	}

	if( bReport && sReportDvo.pFile )
	{
		fclose( sReportDvo.pFile );
	}

	if( bSuccess )
		return( 0 );
	else
		return( 1 );

}


long __stdcall VBDevioImportDvoMain( PSZ pszPathDB, PSZ pszFileDB, BOOL bReport )
{
	__try
	{
		return (DevioImportDvoMain( pszPathDB, pszFileDB, bReport ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

DEVIOIMPORTDVO LONG CDevioImportDvoMain( PSZ pszPathDB, PSZ pszFileDB, BOOL bReport )
{
	return (DevioImportDvoMain( pszPathDB, pszFileDB, bReport ));
}