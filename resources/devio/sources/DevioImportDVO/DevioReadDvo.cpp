#define _DEVIOIMPORTDVO_

#include <windows.h>
#include <stdio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <string>
using std::string;

#include "DevIoKit.h"

#include "DevioImportDvo.h"



extern S_IMPORTDVO_CONTEXT sContext;

extern S_DEVIO_DICO_MDB sDicoMDB;
extern S_DEVIO_DICO_TYPE sDicoType[DEVIO_MAX_OBJECTS];
extern S_DEVIO_ICPC sDevioICPC;

string DevIOPsdDecompile(string compiled);

BOOL DevioReadDvoDescriptionSingle( PSZ pszPath, _DEVIO_OBJECT_HANDLE hHandle, PSZ pszDescription )
{
BOOL				bSuccess = FALSE;
CHAR				achFile[MAX_PATH + 1];
FILE*				pFile;

	memset( pszDescription, 0, DEVIO_LEN_OBJECT_DESCRIPTION + 1 );

	sprintf( achFile, "%s\\%s", pszPath, DEVIO_DB_FILE_DESCRIPTION );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		if( !fseek( pFile, hHandle * DEVIO_LEN_OBJECT_DESCRIPTION, SEEK_SET ))
		{
			if( fread( pszDescription, DEVIO_LEN_OBJECT_DESCRIPTION, 1, pFile ))
			{
				bSuccess = TRUE;
			}
			else
			{
				printf( "\nError fread position %lu file %d", hHandle * DEVIO_LEN_OBJECT_DESCRIPTION, achFile );
			}
		}
		else
		{
			printf( "\nError fseek position %lu file %s", hHandle * DEVIO_LEN_OBJECT_DESCRIPTION, achFile );
		}
		
		fclose( pFile );
	}
	else
	{
		printf( "\nError open file %s", achFile );
	}


return( bSuccess );
}


BOOL DevioReadDvoDescription( VOID )
{
BOOL		bSuccess = FALSE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;
ULONG		ulNumRecords;
BOOL		bIgnore = FALSE;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DESCRIPTION );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );
		ulFileSize = StatFile.st_size;

		if( ulFileSize )
		{
			if( ulFileSize % (sizeof( S_DEVIO_DESCRIPTION )) == 0 )
			{
				ulNumRecords = ulFileSize / sizeof( S_DEVIO_DESCRIPTION );

				if( ulNumRecords == sDicoMDB.ulNumRecords )
				{
					fread( sDicoMDB.psDicoDescription, sizeof( S_DEVIO_DESCRIPTION ), sDicoMDB.ulNumRecords, pFile );
					bSuccess = TRUE;
				}
				else
				{
					sprintf( sReportDvo.achMessage, "Divergence dictionnaire-description" );
					DevioImportReport( sReportDvo.achMessage );
					bIgnore = TRUE;
				}
			}
			else
			{
				sprintf( sReportDvo.achMessage, "Erreur cohérence taille ficher (modulo %lu): %s", sizeof( S_DEVIO_DESCRIPTION ), achFile );
				DevioImportReport( sReportDvo.achMessage );
				bIgnore = TRUE;
			}
		}
		else
		{
			sprintf( sReportDvo.achMessage, "Erreur fichier vide: %s", achFile );
			DevioImportReport( sReportDvo.achMessage );
			bIgnore = TRUE;
		}
		
		fclose( pFile );
	}
	else
	{
		sprintf( sReportDvo.achMessage, "Erreur ouverture fichier: %s", achFile );
		DevioImportReport( sReportDvo.achMessage );
		bIgnore = TRUE;
	}

	if( !bSuccess && bIgnore )
	{
		bSuccess = TRUE;
		sprintf( sReportDvo.achMessage, "LES DESCRIPTIONS SONT IGNOREES", achFile );
		DevioImportReport( sReportDvo.achMessage );
	}

return( bSuccess );
}


BOOL DevioReadDvoDictionnary( VOID )
{
BOOL		bSuccess = FALSE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_DICTIONNARY );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );
		ulFileSize = StatFile.st_size;

		if( ulFileSize )
		{
			if( ulFileSize % (sizeof( _DEVIO_RECORD_DICTIONNARY )) == 0 )
			{
				sDicoMDB.ulNumRecords = ulFileSize / sizeof( _DEVIO_RECORD_DICTIONNARY );

				sprintf( sReportDvo.achMessage, "Dictionnaire: %lu enregistrements", sDicoMDB.ulNumRecords );
				DevioImportReport( sReportDvo.achMessage );

				sDicoMDB.psDicoDvo = (_PDEVIO_RECORD_DICTIONNARY)DevIOMemAlloc( ulFileSize );
				sDicoMDB.psDevioID = (_PDEVIO_ID)DevIOMemAlloc( sDicoMDB.ulNumRecords * sizeof( _DEVIO_ID ));

				if (sDicoMDB.psDicoDvo && sDicoMDB.psDevioID )
				{
					fread( sDicoMDB.psDicoDvo, sizeof( _DEVIO_RECORD_DICTIONNARY ), sDicoMDB.ulNumRecords, pFile );

					bSuccess = DevioAllocDicoExtension( sDicoMDB.ulNumRecords );
				}
				else
				{
					sprintf( sReportDvo.achMessage, "Erreur allocation mémoire ficher: %s", achFile );
					DevioImportReport( sReportDvo.achMessage );
				}
			}
			else
			{
				sprintf( sReportDvo.achMessage, "Erreur cohérence taille ficher (modulo %lu): %s", sizeof( _DEVIO_RECORD_DICTIONNARY ), achFile );
				DevioImportReport( sReportDvo.achMessage );
			}
		}
		else
		{
			sprintf( sReportDvo.achMessage, "Erreur fichier vide: %s", achFile );
			DevioImportReport( sReportDvo.achMessage );
		}
		
		fclose( pFile );
	}
	else
	{
		sprintf( sReportDvo.achMessage, "Erreur ouverture fichier: %s", achFile );
		DevioImportReport( sReportDvo.achMessage );
	}

return( bSuccess );
}


BOOL DevioReadDvoEntity( PS_ENTITY_PARAMETERS psEntityParameters )
{
BOOL		bSuccess = FALSE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;
_PDEVIO_PSTRUCT	psEntity;
ULONG		ulIndex;
ULONG		ulEntity = 0;
BOOL		bDicoType = TRUE;
	
	sprintf( achFile, "%s\\%s", sContext.achPathDB, psEntityParameters->achFileName );

	sprintf( sReportDvo.achMessage, "Traitement du fichier %s", psEntityParameters->achFileName );
	DevioImportReport( sReportDvo.achMessage );

	pFile = fopen( achFile, "rb" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );
		ulFileSize = StatFile.st_size;

		if( ulFileSize )
		{
			if( ulFileSize % (psEntityParameters->usSizeofStruct) == 0 )
			{
				ulEntity = ulFileSize / psEntityParameters->usSizeofStruct;

				psEntity = (_PDEVIO_PSTRUCT)DevIOMemAlloc( ulFileSize );

				if( psEntity )
				{
					if( psEntityParameters->bDictionnary )
					{
						// ces entites ont ete preallablement traites
						if( psEntityParameters->usOrder != ORDER_PC_2 )
						{
							sDicoType[psEntityParameters->usType].ulNumRecords = ulEntity;
							sDicoType[psEntityParameters->usType].pulHandle = (PULONG)DevIOMemAlloc( sDicoType[psEntityParameters->usType].ulNumRecords * sizeof( ULONG ));
							
							if( !sDicoType[psEntityParameters->usType].pulHandle )
								bDicoType = FALSE;
						}
					}

					if( bDicoType )
					{
						// traitements particuliers
						switch( psEntityParameters->usOrder )
						{
						case ORDER_PC:
							// memo du nombre d'enregistrements
							sDevioICPC.ulNumRecords = ulEntity;
							sDevioICPC.pusICIndexMDB = NULL;
							break;

						case ORDER_CHANNEL:
							// si il y a plus que les entite null
							if( ulEntity > 1 && sDevioICPC.ulNumRecords > 1)
							{
								// allocation et init pour liens IC-PC
								sDevioICPC.pusICIndexMDB = (PUSHORT)DevIOMemAlloc (sDevioICPC.ulNumRecords * sizeof( USHORT ));

								if( sDevioICPC.pusICIndexMDB )
								{
									for( ulIndex = 0; ulIndex < sDevioICPC.ulNumRecords; ulIndex++ )
									{
										sDevioICPC.pusICIndexMDB[ulIndex] = ID_MDB_IC_NULL;
									}
								}
								else
								{
									sprintf( sReportDvo.achMessage, "Erreur allocation mémoire liens PC-IC" );
									DevioImportReport( sReportDvo.achMessage );
								}
							}
							break;

						default:
							break;
						}


						fread( psEntity, psEntityParameters->usSizeofStruct, ulEntity, pFile );

						bSuccess = TRUE;

						for( ulIndex = 0; ulIndex < ulEntity; ulIndex++ )
						{
							if( !DevioMDBUpdateEntity( psEntityParameters, ulIndex, psEntity ))
							{
								sprintf( sReportDvo.achMessage, "Erreur insertion enregistrement n° %lu (type %u)", ulIndex, psEntityParameters->usType );
								DevioImportReport( sReportDvo.achMessage );
								bSuccess = FALSE;
							}
							else
							{
								psEntityParameters->ulElements = ulEntity;
							}
						}

					}
					else
					{
						sprintf( sReportDvo.achMessage, "Erreur allocation mémoire dictionnaire par type" );
						DevioImportReport( sReportDvo.achMessage );
					}

					DevIOMemFree( (PCHAR)psEntity );
				}
				else
				{
					sprintf( sReportDvo.achMessage, "Erreur allocation mémoire structures" );
					DevioImportReport( sReportDvo.achMessage );
				}
			}
			else
			{
				sprintf( sReportDvo.achMessage, "Erreur cohérence taille ficher (modulo %lu)", psEntityParameters->usSizeofStruct );
				DevioImportReport( sReportDvo.achMessage );
			}
		}
		else
		{
				sprintf( sReportDvo.achMessage, "Fichier vide" );
				DevioImportReport( sReportDvo.achMessage );
			// fichier vide : pas d'elements (pas une erreur a priori)
			bSuccess = TRUE;
		}
		
		fclose( pFile );
	}
	else
	{
		sprintf( sReportDvo.achMessage, "Erreur ouverture fichier" );
		DevioImportReport( sReportDvo.achMessage );
		// fichier inexistant : pas d'elements (pas une erreur a priori)
		bSuccess = TRUE;
	}

	sprintf( sReportDvo.achMessage, "%lu enregistrements de type %s", ulEntity, DevIOObjectType2Text( (e_DEVIO_Objects)psEntityParameters->usType ));
	DevioImportReport( sReportDvo.achMessage );

return( bSuccess );
}


BOOL DevioReadDvoBloc( PS_ENTITY_PARAMETERS psEntityParameters )
{
BOOL		bSuccess = FALSE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;
_PDEVIO_PSTRUCT	psEntity;
ULONG		ulIndex = 0;
PCHAR		pchBloc;

	sprintf( sReportDvo.achMessage, "Traitement du fichier %s", psEntityParameters->achFileName );
	DevioImportReport( sReportDvo.achMessage );

	psEntity = (_PDEVIO_PSTRUCT)DevIOMemAlloc( sizeof( _DEVIO_BLOC ));

	if( psEntity )
	{
		// pour tout les ID bloc possible, ouverture de chaques fichier dans l'ordre jusqu'au 1er echec
		// il n'y a pas de trous en termes de fichier
		while( TRUE )
		{
			pFile = NULL;
			sprintf( achFile, "%s\\%s\\%s%lu.dvo",	sContext.achPathDB,
													DEVIO_PATH_BLOCSINGLE,
													DEVIO_FILE_BLOCSINGLE,
													ulIndex );

			pFile = fopen( achFile, "rb" );
			if( pFile )
			{
				usFileno = fileno( pFile );
				fstat( usFileno, &StatFile );
				ulFileSize = StatFile.st_size;
				
				if( ulFileSize >= sizeof( _DEVIO_BLOC ))
				{
					pchBloc = DevIOMemAlloc( ulFileSize );

					if( pchBloc )
					{
						if( !sDicoType[psEntityParameters->usType].pulHandle )
						{
							sDicoType[psEntityParameters->usType].ulNumRecords = 1;
							sDicoType[psEntityParameters->usType].pulHandle = (PULONG)DevIOMemAlloc( sizeof( ULONG ));
						}
						else
						{
							sDicoType[psEntityParameters->usType].ulNumRecords++;
							sDicoType[psEntityParameters->usType].pulHandle = (PULONG)DevIOMemReAlloc(
								sDicoType[psEntityParameters->usType].pulHandle,
								sDicoType[psEntityParameters->usType].ulNumRecords * sizeof( ULONG ));
						}

						if( sDicoType[psEntityParameters->usType].pulHandle )
						{
							fread( pchBloc, ulFileSize, 1, pFile );

							memcpy( psEntity, pchBloc, sizeof( _DEVIO_BLOC ));

							if( !DevioMDBUpdateEntity( psEntityParameters, ulIndex, psEntity ))
							{
								sprintf( sReportDvo.achMessage, "Erreur insertion enregistrement n° %lu", ulIndex );
								DevioImportReport( sReportDvo.achMessage );
								bSuccess = FALSE;
								fclose( pFile );
								break;
							}

							DevIOMemFree( pchBloc );
						}
						else
						{
							sprintf( sReportDvo.achMessage, "Erreur allocation mémoire dictionnaire par type" );
							DevioImportReport( sReportDvo.achMessage );
							fclose( pFile );
							break;
						}
					}
					else
					{
						sprintf( sReportDvo.achMessage, "Erreur allocation mémoire bloc %lu", ulIndex );
						DevioImportReport( sReportDvo.achMessage );
					}
				}
				else
				{
					sprintf( sReportDvo.achMessage, "Erreur cohérence taille ficher (modulo %lu)", psEntityParameters->usSizeofStruct );
					DevioImportReport( sReportDvo.achMessage );
					fclose( pFile );
					break;
				}

				fclose( pFile );
			}
			else
			{
				// erreur ou plus de fichier: sortie
				bSuccess = TRUE;
				break;
			}

			// suivant
			ulIndex++;
		}

		DevIOMemFree( (PCHAR)psEntity );
	}
	else
	{
		sprintf( sReportDvo.achMessage, "Erreur allocation mémoire des blocs" );
		DevioImportReport( sReportDvo.achMessage );
	}

	sprintf( sReportDvo.achMessage, "%lu enregistrements de type %s", ulIndex, DevIOObjectType2Text( (e_DEVIO_Objects)psEntityParameters->usType ));
	DevioImportReport( sReportDvo.achMessage );

return( bSuccess );
}


BOOL DevioReadDvoBlocElements( VOID )
{
BOOL		bSuccess = TRUE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;
PCHAR		pchBloc;
ULONG		ulIndex;
USHORT		usElement;
_DEVIO_BLOC			sBloc;
_PDEVIO_ELT_BLOC	psElements;


	for( ulIndex = 0; ulIndex < sDicoType[DEVIO_BLOC].ulNumRecords && bSuccess; ulIndex++ )
	{
		pFile = NULL;
		sprintf( achFile, "%s\\%s\\%s%lu.dvo",	sContext.achPathDB,
												DEVIO_PATH_BLOCSINGLE,
												DEVIO_FILE_BLOCSINGLE,
												ulIndex );

		pFile = fopen( achFile, "rb" );
		if( pFile )
		{
			usFileno = fileno( pFile );
			fstat( usFileno, &StatFile );
			ulFileSize = StatFile.st_size;
			
			if( ulFileSize >= sizeof( _DEVIO_BLOC ))
			{
				pchBloc = DevIOMemAlloc( ulFileSize );

				if( pchBloc )
				{
					fread( pchBloc, ulFileSize, 1, pFile );

					memcpy( &sBloc, pchBloc, sizeof( _DEVIO_BLOC ));

					if( ( sBloc.usNumberOfObjects && ( ulFileSize == (sizeof( _DEVIO_BLOC ) + ((sBloc.usNumberOfObjects - 1) * sizeof( _DEVIO_ELT_BLOC ))) ) ) ||
						( !sBloc.usNumberOfObjects && ( ulFileSize == sizeof( _DEVIO_BLOC ) ) ))
					{
						psElements = (_PDEVIO_ELT_BLOC)DevIOMemAlloc( sBloc.usNumberOfObjects * sizeof( _DEVIO_ELT_BLOC ));

						if( psElements )
						{
							memcpy( psElements, &pchBloc[sizeof( _DEVIO_BLOC) - sizeof( _DEVIO_ELT_BLOC )], sBloc.usNumberOfObjects * sizeof( _DEVIO_ELT_BLOC ));

							for( usElement = 0; usElement < sBloc.usNumberOfObjects && bSuccess; usElement++)
							{
								bSuccess = DevioCheckElementBlocExist( &psElements[usElement] );
								if( !bSuccess )
								{
									sprintf( sReportDvo.achMessage, "Erreur élément %u du bloc ID %lu", usElement + 1, ulIndex );
									DevioImportReport( sReportDvo.achMessage );
									break;
								}
							}

							DevIOMemFree( (PCHAR)psElements );
						}
						else
						{
							sprintf( sReportDvo.achMessage, "Erreur allocation mémoire des éléments de bloc" );
							DevioImportReport( sReportDvo.achMessage );
							bSuccess = FALSE;
						}
					}
					else
					{
						sprintf( sReportDvo.achMessage, "Erreur cohérence taille ficher des élément du bloc %lu", ulIndex );
						DevioImportReport( sReportDvo.achMessage );
					}

					DevIOMemFree( pchBloc );
				}
				else
				{
					sprintf( sReportDvo.achMessage, "Erreur allocation mémoire bloc %lu", ulIndex );
					DevioImportReport( sReportDvo.achMessage );
					bSuccess = FALSE;
				}
			}

			fclose( pFile );
		}
		else
		{
			// erreur ou plus de fichier: sortie
			sprintf( sReportDvo.achMessage, "Erreur ouverture fichier %s", achFile );
			DevioImportReport( sReportDvo.achMessage );
			bSuccess = FALSE;
		}
	}


return( bSuccess );
}


BOOL DevioReadPsdEquationCast( PSZ pszEquation, PCHAR pEquipment, PUCHAR pucMnemo, PSZ pszTypeIO )
{
BOOL	bSuccess = TRUE;
CHAR	achFile[MAX_PATH + 1];
CHAR	achPath[MAX_PATH + 1];
CHAR	achFullFile[2 * MAX_PATH + 1];
FILE*	pFile;

	//init
	memset( pszEquation, 0, LEN_EQUATION + 1);

	sprintf( achPath, "%s\\%s\\", sContext.achPathDB, DEVIO_PATH_PSEUDO );

	if( strlen( pEquipment ))
		sprintf( achFile, "%s!%s%s", pEquipment, pucMnemo, pszTypeIO );
	else
		sprintf( achFile, "%s%s", pucMnemo, pszTypeIO );
	
	sprintf( achFullFile, "%s%s.%s", achPath, achFile, DEVIO_FILE_PSEUDO_EXT );

	pFile = fopen( achFullFile, "rt" );

	if( pFile )
	{
		struct stat	StatFile;
		USHORT usFileno = fileno( pFile );

		fstat( usFileno, &StatFile );

		// lecture du pseudo code
		PCHAR pchBuffer = DevIOMemAlloc( StatFile.st_size + 1 );
		if( pchBuffer )
		{
			fgets( pchBuffer, StatFile.st_size + 1, pFile );

			string equation = DevIOPsdDecompile( pchBuffer );
			if (!equation.empty())
			{
				if( equation.length() <=  LEN_EQUATION )
					sprintf( pszEquation, "%s", equation.c_str() );
			}
			
			DevIOMemFree( pchBuffer );
		}

		fclose( pFile );
	}
	
	if( !strlen( pszEquation ) )
	{
		sprintf( sReportDvo.achMessage, "Equation absente %s", achFile );
		DevioImportReport( sReportDvo.achMessage );
		bSuccess = FALSE;
	}

return( bSuccess );
}

BOOL DevioReadPsdEquation( PSZ pszEquation, PUCHAR pucEquipment, PUCHAR pucMnemo, PSZ pszTypeIO )
{
return( DevioReadPsdEquationCast( pszEquation, (PCHAR)pucEquipment, pucMnemo, pszTypeIO ));
}

BOOL DevioReadPsdEquation( PSZ pszEquation, PCHAR pchEquipment, PUCHAR pucMnemo, PSZ pszTypeIO )
{
return( DevioReadPsdEquationCast( pszEquation, pchEquipment, pucMnemo, pszTypeIO ));
}


BOOL DevioReadFicSNMP( PSZ pszMibOid, PULONG pulOidMax )
{
BOOL		bSuccess = TRUE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
CHAR		achBuffer[2 * MAX_PATH + 1];
PCHAR		pchResult;
USHORT		usIndex;
ULONG		ulIndex;
BOOL		bError;
PCHAR		pchSearch;
CHAR		achToken[MAX_PATH + 1];
PCHAR		pchToken;
ULONG		ulSearch;
ULONG		ulOid;
S_DEVIO_TABLE_SNMP	sTableSnmp;
S_DEVIO_OBJECT_SNMP	sObjectSnmp;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_FICSNMP );

	memset( &sTableSnmp, 0, sizeof( S_DEVIO_TABLE_SNMP ));

	pFile = fopen( achFile, "rt" );
	if( pFile )
	{
		// lecture du fichier ligne par ligne

		// 1ere ligne: OID racine
		pchResult = fgets( achBuffer, sizeof( achBuffer ), pFile );

		if( pchResult )
		{
			if( achBuffer[strlen( achBuffer ) - 1] == 0x0A )
				achBuffer[strlen( achBuffer ) - 1] = '\0';

			if( (!strncmp( achBuffer, CLE_MIB_OID, strlen( CLE_MIB_OID ))) &&
				(strlen( achBuffer ) <= (DEVIO_LEN_OBJECT_DESCRIPTION + strlen( CLE_MIB_OID ) )))
			{
				strcpy( pszMibOid, &achBuffer[strlen( CLE_MIB_OID )] );
				sTableSnmp.ulRecords = 0;

				pchResult = fgets( achBuffer, sizeof( achBuffer ), pFile );

				if( pchResult )
				{
					if( achBuffer[strlen( achBuffer ) - 1] == 0x0A )
						achBuffer[strlen( achBuffer ) - 1] = '\0';

					if( strlen( achBuffer ) == 0 )
					{

						// lecture des blocs d'objets (6 lignes)
						do
						{
							memset( &sObjectSnmp, 0, sizeof( S_DEVIO_OBJECT_SNMP ));

							bError = TRUE;

							for( usIndex = 0; usIndex < KEY_SNMP_MAX && pchResult; usIndex++ )
							{
								pchResult = fgets( achBuffer, sizeof( achBuffer ), pFile );
								if( pchResult )
								{
									if( achBuffer[strlen( achBuffer ) - 1] == 0x0A )
										achBuffer[strlen( achBuffer ) - 1] = '\0';

									switch( usIndex )
									{
									case KEY_SNMP_MNEMO:
										if( (achBuffer[0] == CHAR_OBJECT_MNEMO_START) &&
											(achBuffer[strlen( achBuffer ) - 1] == CHAR_OBJECT_MNEMO_END) ) 
										{
											strncpy( sObjectSnmp.achMnemo, &achBuffer[1], strlen( achBuffer ) - 2 );
											bError = FALSE;
										}
										break;

									case KEY_SNMP_OID:
										if( (!strncmp( achBuffer, CLE_OBJECT_OID, strlen( CLE_OBJECT_OID ))) && 
											(strlen( achBuffer ) <= (DEVIO_LEN_OBJECT_NAME + strlen( CLE_OBJECT_OID ) )))
										{
											strcpy( sObjectSnmp.achOID, &achBuffer[strlen( CLE_OBJECT_OID )] );
											bError = FALSE;
										}
										break;

									case KEY_SNMP_ASN:
										if( !strncmp( achBuffer, CLE_OBJECT_TYPE, strlen( CLE_OBJECT_TYPE )))
										{
											bError = FALSE;
										}
										break;

									case KEY_SNMP_VAL:
										if( !strncmp( achBuffer, CLE_OBJECT_VAL, strlen( CLE_OBJECT_VAL )))
										{
											bError = FALSE;
										}
										break;

									case KEY_SNMP_DESC:
										if( !strncmp( achBuffer, CLE_OBJECT_DESC, strlen( CLE_OBJECT_DESC )))
										{
											bError = FALSE;
										}
										break;

									case KEY_SNMP_SEP:
										if( !strlen( achBuffer ))
										{
											bError = FALSE;
										}
										break;

									default:
										break;
									}
								}
								else
								{
									if( usIndex == 0 )
									{
										// fichier termine
										bSuccess = TRUE;
									}
								}
							}

							if( bError )
								bSuccess = FALSE;
							else
							{
								// si OID: pas fin de fichier
								if( strlen( sObjectSnmp.achOID ))
								{
									if( !sTableSnmp.ulRecords )
										sTableSnmp.psObjectSNMP = (PS_DEVIO_OBJECT_SNMP)DevIOMemAlloc( (sTableSnmp.ulRecords + 1) * sizeof( S_DEVIO_OBJECT_SNMP ));
									else
										sTableSnmp.psObjectSNMP = (PS_DEVIO_OBJECT_SNMP)DevIOMemReAlloc( sTableSnmp.psObjectSNMP, (sTableSnmp.ulRecords + 1) * sizeof( S_DEVIO_OBJECT_SNMP ));

									if( sTableSnmp.psObjectSNMP )
									{
										memcpy( &sTableSnmp.psObjectSNMP[sTableSnmp.ulRecords], &sObjectSnmp, sizeof( S_DEVIO_OBJECT_SNMP ));
										sTableSnmp.ulRecords++;
									}
									else
										bSuccess = FALSE;
								}
							}

						} while( pchResult );

						if( bSuccess )
						{
							if( sTableSnmp.ulRecords )
							{
								for( ulIndex = 0; ulIndex < sTableSnmp.ulRecords && bSuccess; ulIndex++ )
								{
									if( pchSearch = strrchr( sTableSnmp.psObjectSNMP[ulIndex].achOID, '.' ))
									{
										sTableSnmp.psObjectSNMP[ulIndex].usType = atoi( pchSearch + 1 );

										// par defaut
										sTableSnmp.psObjectSNMP[ulIndex].ulIndexEquipent = ulIndex;

										ulOid = 0;

										//suivant le type:
										switch( sTableSnmp.psObjectSNMP[ulIndex].usType )
										{
										case DEVIO_CHANNEL_INTERFACE:
										case DEVIO_CHANNEL_PARAMETERS:
										case DEVIO_BOARD:
										case DEVIO_CHANNEL:
										case DEVIO_EQUIPMENT_INTERFACE:
										case DEVIO_EQUIPMENT:
										case DEVIO_TASK:
										case DEVIO_SCRIPT:
										case DEVIO_GROUP_CONTEXT:
											// adresse de type: .adr.type

											strncpy( sTableSnmp.psObjectSNMP[ulIndex].achAddress,
													 &sTableSnmp.psObjectSNMP[ulIndex].achOID[1],
													 pchSearch - sTableSnmp.psObjectSNMP[ulIndex].achOID - 1 );

											ulOid = atol( sTableSnmp.psObjectSNMP[ulIndex].achAddress );

											bSuccess = DevioMDBUpdateSnmp( ulIndex, &sTableSnmp );

											break;

										case DEVIO_DATA_BOOL:
										case DEVIO_DATA_BYTE:
										case DEVIO_DATA_UCHAR:
										case DEVIO_DATA_CHAR:
										case DEVIO_DATA_USHORT:
										case DEVIO_DATA_SHORT:
										case DEVIO_DATA_UINT:
										case DEVIO_DATA_INT:
										case DEVIO_DATA_ULONG:
										case DEVIO_DATA_LONG:
										case DEVIO_DATA_FLOAT:
										case DEVIO_DATA_DOUBLE:
										case DEVIO_DATA_ARRAY:
										case DEVIO_DATA_STRUCTURE:
										case DEVIO_DATA_STRING:
										case DEVIO_DATA_DAY_TIME:
										case DEVIO_DATA_FILE:
											//adresse de type: .adr.6.adreq.7.0 ou adrbloc .type

										case DEVIO_BLOC:
										case DEVIO_DATA_HISTORICAL:
											//adresse de type: .adr.6.adreq.type

											strcpy( achToken, &sTableSnmp.psObjectSNMP[ulIndex].achOID[1] );
											pchToken = strtok( achToken, SEP_SNMP_ADDRESS );
											// adresse
											if( pchToken )
											{
												strcpy( sTableSnmp.psObjectSNMP[ulIndex].achAddress, pchToken );
												ulOid = atol( sTableSnmp.psObjectSNMP[ulIndex].achAddress );

												pchToken = strtok( NULL, SEP_SNMP_ADDRESS );
												// type equipement
												if( pchToken )
												{
													pchToken = strtok( NULL, SEP_SNMP_ADDRESS );
													// adresse equipement
													if( pchToken )
													{
														strcpy( sTableSnmp.psObjectSNMP[ulIndex].achAddressEquipment, pchToken );
														for( ulSearch = 0; ulSearch < ulIndex; ulSearch++ )
														{
															if( (sTableSnmp.psObjectSNMP[ulSearch].usType == DEVIO_EQUIPMENT) &&
																(!strcmp( sTableSnmp.psObjectSNMP[ulSearch].achAddress, sTableSnmp.psObjectSNMP[ulIndex].achAddressEquipment )))
															{
																sTableSnmp.psObjectSNMP[ulIndex].ulIndexEquipent = ulSearch;
																break;
															}
														}
														if( ulSearch < ulIndex )
														{
															bSuccess = DevioMDBUpdateSnmp( ulIndex, &sTableSnmp );
														}
														else
														{
															bSuccess = FALSE;
														}
													}
													else
														bSuccess = FALSE;
												}
												else
													bSuccess = FALSE;
											}
											else
												bSuccess = FALSE;
											break;

										case DEVIO_DATA_PHYSICAL:
										case DEVIO_DATA_LOGICAL:
										case DEVIO_DATA_ALARM:
										case DEVIO_DATA_COUNTER:
										case DEVIO_DATA_CHRONOMETER:
										case DEVIO_GROUP:
											//adresse de type: .adr.6.0 ou adreq.type

											strcpy( achToken, &sTableSnmp.psObjectSNMP[ulIndex].achOID[1] );
											pchToken = strtok( achToken, SEP_SNMP_ADDRESS );
											// adresse
											if( pchToken )
											{
												strcpy( sTableSnmp.psObjectSNMP[ulIndex].achAddress, pchToken );
												ulOid = atol( sTableSnmp.psObjectSNMP[ulIndex].achAddress );

												pchToken = strtok( NULL, SEP_SNMP_ADDRESS );
												// type equipement
												if( pchToken )
												{
													pchToken = strtok( NULL, SEP_SNMP_ADDRESS );
													// adresse equipement
													if( pchToken )
													{
														strcpy( sTableSnmp.psObjectSNMP[ulIndex].achAddressEquipment, pchToken );
														if( atoi( sTableSnmp.psObjectSNMP[ulIndex].achAddressEquipment ) != 0 )
														{
															for( ulSearch = 0; ulSearch < ulIndex; ulSearch++ )
															{
																if( (sTableSnmp.psObjectSNMP[ulSearch].usType == DEVIO_EQUIPMENT) &&
																	(!strcmp( sTableSnmp.psObjectSNMP[ulSearch].achAddress, sTableSnmp.psObjectSNMP[ulIndex].achAddressEquipment )))
																{
																	sTableSnmp.psObjectSNMP[ulIndex].ulIndexEquipent = ulSearch;
																	break;
																}
															}
															if( ulSearch < ulIndex )
															{
																bSuccess = DevioMDBUpdateSnmp( ulIndex, &sTableSnmp );
															}
															else
															{
																bSuccess = FALSE;
															}
														}
														else
														{
															bSuccess = DevioMDBUpdateSnmp( ulIndex, &sTableSnmp );
														}
													}
													else
														bSuccess = FALSE;
												}
												else
													bSuccess = FALSE;
											}
											else
												bSuccess = FALSE;
											break;

										default:
											break;
										}

										if( *pulOidMax < ulOid )
											*pulOidMax = ulOid;
									}
								}
							}
						}

						if( sTableSnmp.psObjectSNMP )
							DevIOMemFree( (PCHAR)sTableSnmp.psObjectSNMP );
					}
					else
						bSuccess = FALSE;
				}
				else
				{
					// pas d'erreur: il n y a pas d'abonnes SNMP
					//bSuccess = FALSE;
				}
			}
			else
				bSuccess = FALSE;
		}
		else
			bSuccess = FALSE;

		fclose( pFile );
	}

	if( !bSuccess )
	{
		sprintf( sReportDvo.achMessage, "Abonnements SNMP incorrects" );
		DevioImportReport( sReportDvo.achMessage );
	}

return( bSuccess );
}


BOOL DevioReadStartArg( PS_DEVIO_EXPLOIT_SERVER psExploitServer )
{
BOOL		bSuccess = FALSE;
CHAR		achFile[MAX_PATH + 1];
FILE*		pFile;
USHORT		usFileno;
struct stat	StatFile;
ULONG		ulFileSize;
PCHAR		pchBuffer;
USHORT		usIndex;
PCHAR		pchToken;
BOOL		bCotes = FALSE;
S_DEVIO_START_ARG	sStartArg;

	sprintf( achFile, "%s\\%s", sContext.achPathDB, DEVIO_DB_FILE_STARTARG );

	memset( &sStartArg, 0, sizeof( S_DEVIO_START_ARG ));

	pFile = fopen( achFile, "rt" );
	if( pFile )
	{
		usFileno = fileno( pFile );
		fstat( usFileno, &StatFile );
		ulFileSize = StatFile.st_size;

		if( ulFileSize )
		{
			pchBuffer = DevIOMemAlloc( ulFileSize );

			if( pchBuffer )
			{
				fread( pchBuffer, ulFileSize, 1, pFile );

				if( pchBuffer[strlen( pchBuffer ) - 1] == 0x0A )
					pchBuffer[strlen( pchBuffer ) - 1] = '\0';

				pchToken = strtok( pchBuffer, SEP_ARGUMENT );
				
				while( pchToken )
				{
					if( pchToken[0] == '\"' )
					{
						if( pchToken[strlen(pchToken) - 1] != '\"' )
							bCotes = TRUE;
					}
					
					// si pas de cotes en cours ou 1ere partie entre cotes
					if( !bCotes || pchToken[0] == '\"')
					{
						if( sStartArg.usRecords )
							sStartArg.psOption = (PS_DEVIO_ARG_OPTIONS)DevIOMemReAlloc( sStartArg.psOption, (sStartArg.usRecords + 1) * sizeof( S_DEVIO_ARG_OPTIONS ));
						else
							sStartArg.psOption = (PS_DEVIO_ARG_OPTIONS)DevIOMemAlloc( (sStartArg.usRecords + 1) * sizeof( S_DEVIO_ARG_OPTIONS ));

						if( sStartArg.psOption )
						{
							if( strlen( pchToken ) < LEN_ARGUMENT )
							{
								sStartArg.psOption[sStartArg.usRecords].bUsed = FALSE;
								strcpy( sStartArg.psOption[sStartArg.usRecords].achArgument, pchToken );
								sStartArg.usRecords++;
							}
							else
								break;
						}
						else
							break;
					}
					else
					{
						// cotes en cours mais pas en 1ere position
						/*// trouve un espace avant la fin des cotes
						// si 1ere partie: alloc a faire !
						if( pchToken[0] == '\"' )
						{
							if( sStartArg.usRecords )
								sStartArg.psOption = (PS_DEVIO_ARG_OPTIONS)DevIOMemReAlloc( sStartArg.psOption, (sStartArg.usRecords + 1) * sizeof( S_DEVIO_ARG_OPTIONS ));
							else
								sStartArg.psOption = (PS_DEVIO_ARG_OPTIONS)DevIOMemAlloc( (sStartArg.usRecords + 1) * sizeof( S_DEVIO_ARG_OPTIONS ));

							if( sStartArg.psOption )
							{
								if( strlen( pchToken ) < LEN_ARGUMENT )
								{
									sStartArg.psOption[sStartArg.usRecords].bUsed = FALSE;
									strcpy( sStartArg.psOption[sStartArg.usRecords].achArgument, pchToken );
									sStartArg.usRecords++;
								}
								else
									break;
							}
							else
								break;
						}
						else
						{*/
							// pas d'alloc; concatene avec le precedent
							strcat( sStartArg.psOption[sStartArg.usRecords - 1].achArgument, SEP_ARGUMENT );
							strcat( sStartArg.psOption[sStartArg.usRecords - 1].achArgument, pchToken );

							if( pchToken[strlen(pchToken) - 1] == '\"' )
								bCotes = FALSE;
						//}
					}

					pchToken = strtok( NULL, SEP_ARGUMENT );
				}

				for( usIndex = ARGID_FIRST; usIndex < ARGID_MAX; usIndex++ )
				{
					if( !(bSuccess = DevioMDBUpdateExploitOption( (eDevioArgID)usIndex, &sStartArg )))
						break;
				}

				if( bSuccess )
				{
					// autres arguments identifies et non traites

					// par defaut
					psExploitServer->usStart = START_COLD; 

					// OID par defaut
					if( !strcmp( psExploitServer->achMibOID, DEF_OID_ROOT ))
						psExploitServer->achMibOID[0] = 0;

					for( usIndex = 0; usIndex < sStartArg.usRecords; usIndex++ )
					{
						if( !sStartArg.psOption[usIndex].bUsed )
						{
							if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_SERVER ))
							{
								if( (usIndex + 1) < sStartArg.usRecords )
								{
									if( strlen( sStartArg.psOption[usIndex + 1].achArgument ) <= DEVIO_NAME_LAYER )
										strcpy( psExploitServer->achServer, sStartArg.psOption[usIndex + 1].achArgument );
									else
										break;

									sStartArg.psOption[usIndex + 1].bUsed = TRUE;
								}
								else
									break;

								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_HOT ))
							{
								psExploitServer->usStart = START_HOT;
								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_COLD ))
							{
								psExploitServer->usStart = START_COLD;
								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_DEFAULT ))
							{
								psExploitServer->usStart = START_DEFAULT;
								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_CONFIG ))
							{
								psExploitServer->usStart = START_CONFIG;
								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_SERVICE_ALL ))
							{
								if( (usIndex + 1) < sStartArg.usRecords )
								{
									psExploitServer->usService = atoi( sStartArg.psOption[usIndex + 1].achArgument );

									sStartArg.psOption[usIndex + 1].bUsed = TRUE;
								}
								else
									break;

								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
							else if( !strcmp( sStartArg.psOption[usIndex].achArgument, DEVIO_ARG_SERVICE_ONE ))
							{
								if( (usIndex + 2) < sStartArg.usRecords )
								{
									psExploitServer->usService = atoi( sStartArg.psOption[usIndex + 1].achArgument );
									
									if( strlen( sStartArg.psOption[usIndex + 2].achArgument ) <= DEVIO_LEN_ARGUMENTS )
									{
										strcpy( psExploitServer->achInterface, sStartArg.psOption[usIndex + 2].achArgument );
										sStartArg.psOption[usIndex + 2].bUsed = TRUE;
									}
									else
										break;

									sStartArg.psOption[usIndex + 1].bUsed = TRUE;
								}
								else
									break;

								sStartArg.psOption[usIndex].bUsed = TRUE;
							}
						}
					}
				}

				if( usIndex < sStartArg.usRecords )
					// sortie en erreur
					bSuccess = FALSE;

				// arguments supplementaires
				if( bSuccess )
				{
					memset( pchBuffer, 0, ulFileSize );
					for( usIndex = 0; usIndex < sStartArg.usRecords; usIndex++ )
					{
						if( !sStartArg.psOption[usIndex].bUsed )
						{
							if( strlen( pchBuffer ))
							{
								strcat( pchBuffer, SEP_ARGUMENT );
								strcat( pchBuffer, sStartArg.psOption[usIndex].achArgument ); 
							}
							else
							{
								strcpy( pchBuffer, sStartArg.psOption[usIndex].achArgument ); 
							}
						}
					}

					if( strlen( pchBuffer ) <= DEVIO_LEN_ARGUMENTS )
						strcpy( psExploitServer->achArguments, pchBuffer );
					else
						bSuccess = FALSE;
				}

				if( bSuccess )
				{
					bSuccess = DevioMDBUpdateExploitServer( psExploitServer );
				}

				DevIOMemFree( (PCHAR)pchBuffer );

				if( sStartArg.psOption )
					DevIOMemFree( (PCHAR)sStartArg.psOption );
			}
		}
		fclose( pFile );
	}

	if( !bSuccess )
	{
		sprintf( sReportDvo.achMessage, "Arguments de lancement incorrects" );
		DevioImportReport( sReportDvo.achMessage );
	}

return( bSuccess );
}