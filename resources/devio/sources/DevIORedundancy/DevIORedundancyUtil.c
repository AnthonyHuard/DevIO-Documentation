


#include <windows.h>	      
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h>
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>
#include <sys/timeb.h>

#if defined(HAS_DYNAZIP)
// Dynazip
#include "dzipdll.h"	// Fonction de compression d'un fichier
#include "dunzdll.h"	// Fonction de décompression d'un fichier
#endif

#include "servren.h"
//#include "serv.h"
#include "lnk.h"

#include "DevIOKit.h"

#include "DevIORedundancy.h"


extern S_DEVIO_REDUNDANCY sRedundancy;		// context global de fonctionnement


USHORT DevIORDLog (BOOL bOn)
{
USHORT	usErreur = DEVIO_OK;
CHAR	achPath[MAX_PATH + 1];
struct timeb sFTime;
struct tm *psTime;

	sRedundancy.bLogOn = bOn;

	if (sRedundancy.bLogOn)
	{
		if (sRedundancy.hFileLog)
		{
			fclose (sRedundancy.hFileLog);
		}

		ftime (&sFTime);
		psTime = localtime (&sFTime.time);

		sprintf (achPath, "%s\\%s%02u%02u%02u%02u%02u%s", sRedundancy.achLog,
														DEVIO_FILE_LOG_ROOT_RD,
														psTime->tm_mon + 1,
														psTime->tm_mday,
														psTime->tm_hour,
														psTime->tm_min,
														psTime->tm_sec,
														DEVIO_FILE_LOG_EXT);
		
		sRedundancy.hFileLog = fopen (achPath, "w+t");

		if (!sRedundancy.hFileLog )
		{
			usErreur = DEVIO_SYSTEM_ERROR ;
			sRedundancy.bLogOn = FALSE ;
		}
	}
	else
	{
		if (sRedundancy.hFileLog)
		{
			sRedundancy.bLogOn = FALSE ;
			fclose (sRedundancy.hFileLog);
		}
	}

return (usErreur);
}


#define DEVIO_MAX_LOG_LINE	512


USHORT DevIORDLogMsg (PSZ pszFunction, PSZ pszFormat,...)
{
USHORT	usErreur = DEVIO_OK;
va_list	argp;
CHAR	acMsg[DEVIO_MAX_LOG_LINE+1];
CHAR	achTime[50];
struct timeb sFTime;
struct tm *psTime;

	if (sRedundancy.bLogOn)
	{
		ftime (&sFTime);
		psTime = localtime (&sFTime.time);

		sprintf(achTime, "\n%02u/%02u %02u:%02u:%02u %03u |",
				psTime->tm_mday,
				psTime->tm_mon + 1,
				psTime->tm_hour,
				psTime->tm_min,
				psTime->tm_sec,
				sFTime.millitm);

		va_start (argp, pszFormat);

		// Oui.. faut-il tourner..
		if (sRedundancy.usLogNbMsg++ == 0)
		{
			DevIORDLog (TRUE);
		}

		if (sRedundancy.hFileLog)
		{
			vsprintf (acMsg, pszFormat, argp);
			fprintf (sRedundancy.hFileLog, "%s %s -> %s", achTime, pszFunction, acMsg);
			fflush (sRedundancy.hFileLog);
		}
	}

return (usErreur);
}


USHORT DevioRedundancyDBFlagVersion( LONG lVersionTime, PSZ pszDestination )
{
USHORT usError = DEVIO_OK;
FILE *pFile;
CHAR achFile[MAX_PATH + 1];


	sprintf( achFile, "%s\\%s", pszDestination, DEVIO_DB_FILE_VERSION );

	pFile = fopen( achFile, "wt" );

	if( pFile )
	{
		CHAR achLine[11];

		sprintf( achLine, "%ld", lVersionTime );
		fwrite( &achLine, strlen(achLine), 1, pFile );
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\nFlag file version time done" );
		DevIORDLogMsg ("DevioRedundancyDBFlagVersion", "File %s wrote", achFile );
		fclose( pFile );
	}
	else
	{
		usError = DEVIO_SYSTEM_ERROR;
		DevIORDLogMsg ("DevioRedundancyDBFlagVersion", "Error writing file %s", achFile );
	}

return( usError );
}

int DevioRedundancyFileZipEXternal(PSZ pszZipFolder, PSZ pszZipFile, PSZ pszFolderSourceFile)
{
	int error = -1;

	// la commande externe est elle parametree ?
	if (sRedundancy.achCmdExternalZip[0])
	{
		STARTUPINFO si;
		PROCESS_INFORMATION pi;
		CHAR achCmd[1000];
		DWORD dw;
		DWORD dwTickCount;

		sprintf(achCmd, sRedundancy.achCmdExternalZip, pszZipFolder, pszZipFile, pszFolderSourceFile);
		DevIORDLogMsg("DevioRedundancyFileZipEXternal", "Command line: '%s'", achCmd);

		memset(&si, 0, sizeof(STARTUPINFO));
		si.cb = sizeof(STARTUPINFO);

		DevIORDLogMsg("DevioRedundancyFileZipEXternal", "Start UNZipping files %s", pszZipFile);
		dwTickCount = GetTickCount();
		if (CreateProcess(NULL, achCmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi))
		{
			DWORD dwReturn = WaitForSingleObject(pi.hProcess, INFINITE);
			dwTickCount = GetTickCount() - dwTickCount;

			switch (dwReturn)
			{
			case WAIT_OBJECT_0:
				if (GetExitCodeProcess(pi.hProcess, &dw))
				{
					error = dw;
					DevIORDLogMsg("DevioRedundancyFileZipEXternal", "Exit Code Process OK code %lu", dw);
				}
				else
				{
					dw = GetLastError();
					DevIORDLogMsg("DevioRedundancyFileZipEXternal", "Exit Code Process error %lu", dw);
				}
				break;

			case WAIT_ABANDONED:
			default:
				DevIORDLogMsg("DevioRedundancyFileZipEXternal", "WaitForSingleObject exit %lu", dwReturn);
				dw = dwReturn;
				break;
			}

			if (error)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\nERROR Zipping files %lu (EXternal)", dw);
				DevIORDLogMsg("DevioRedundancyFileZipEXternal", "ERROR %lu Zipping files in %lu ms %s", dw, dwTickCount, pszZipFile);
			}
			else
				DevIORDLogMsg("DevioRedundancyFileZipEXternal", "NZipping files in %lu ms %s", dwTickCount, pszZipFile);

		}
		else
		{
			dw = GetLastError();
			DevIORDLogMsg("DevioRedundancyFileZipEXternal", "Create Process error: %lu", dw);
		}
	}

	return error;
}

#if defined(HAS_DYNAZIP)
USHORT DevioRedundancyFileZipINternal( PSZ pszZipFolder, PSZ pszZipFile, PSZ pszFolderSourceFile )
{
USHORT usError = DEVIO_OK;
ZIPCMDSTRUCT	zcs;
int result;
CHAR achItemList[MAX_PATH + 1];
CHAR achExcludeFiles[MAX_PATH + 1];
DWORD dwTickCount;

	// liste des fichier a zipper
	sprintf( achItemList, "\"%s\\*.*\"", pszFolderSourceFile );
	// liste des fichiers a exclure (repertoire history propre a la machine)
	sprintf( achExcludeFiles, "\"History\\*\" \"%s\"", DEVIO_DB_FILE_VERSION );

	zcs.zipStructSize = sizeof(ZIPCMDSTRUCT);	//(int)  Size of the ZIPCMDSTRUCT structure, in bytes.
	zcs.function = ZIP_ADD;	//(int)  Operation you want dzip() to perform. Values can be:
							// 0 - NO_OPERATION - No operation is performed.
							// 1 - ZIP_FRESHEN - Replaces existing item in a ZIP file only if it has been modified more recently than the version in the ZIP file.
							// 2 - ZIP_DELETE - Removes one or more items from a ZIP file. (May not be used with multi-volume operation.)
							// 3 - ZIP_UPDATE - Adds any new files to the ZIP file and replaces any existing items that have been modified more recently than their corresponding version in the ZIP file.
							// 4 - ZIP_ADD - Adds the specified files to a ZIP file.  If the ZIP file does not already exist, it is created.
							// 5 - ZIP_MEMTOFILE - Zips the contents of a block of memory to an item in a ZIP file.
							// 6 - ZIP_MEMTOMEM – Zips data from a stream in memory to another data stream in memory.  Utilizes the Memory to Memory Callback Procedure. 
							// 7 - ZIP_MEMTOFILE_STREAM - Zips a stream of data in memory to an item in a ZIP file.  Utilizes the Memory to Memory Callback Procedure. 
	zcs.lpszZIPFile = (LPSTR)pszZipFile;	//(LPSTR)  Points to string containing full file specification of ZIP file, (eg., C:\SPORT\RUN.ZIP).
	zcs.lpszItemList = (LPSTR)achItemList;	 //(LPSTR)  Points to zero-terminated string containing list of drive and directory specs of items to zip.  Can include wildcards.  Separate by a space (for example,  C:\*.HLP D:\ABC\DEF.* "D:\SPORTS FANS\BASKETBALL?.TIF").  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	zcs.lpMajorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Major Status Callback procedure which DLL calls as zipping of each item begins.   Allows progress indicator during multiple item zipping.
	zcs.lpMajorUserData = (void FAR *)NULL;	//(void FAR *)  User-defined pointer passed unmodified to Major Status Callback procedure.
	zcs.lpMinorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Minor Status Callback procedure which DLL calls at regular intervals during zipping of each item.  Allows progress indicator for each item.
	zcs.lpMinorUserData = (void FAR *)NULL;	//(void FAR *)  User-defined pointer passed unmodified to Minor Status Callback procedure.
	zcs.dosifyFlag = (BOOL)FALSE;	//(BOOL)  True - store item names in all caps;  False -  don't.
	zcs.recurseFlag = (BOOL)TRUE;	//(BOOL)  True - recurse down directory path; False - no recurse.
	zcs.compFactor = 5;	//(int)  Ranges from 0 (no compression - fastest) to 9 (max compression - slowest). 
	zcs.quietFlag = (BOOL)TRUE;	//(BOOL)  True - suppress most messages displayed by DLL;  False - show messages.
	zcs.pathForTempFlag = (BOOL)TRUE;	//(BOOL)  True - use lpszTempPath for temporary ZIP file;  False - use ZIP directory.
	zcs.lpszTempPath = (LPSTR)pszZipFolder;	//(LPSTR)  Far pointer to a zero-terminated string containing the drive and directory of path used for temporary ZIP file if pathForTempFlag = True (e.g.,   C:\RUN\).
	zcs.fixFlag = (BOOL)FALSE;	//(BOOL)  True - try to fix ZIP file by rebuilding internal ZIP header;  False - don't fix.
	zcs.fixHarderFlag = (BOOL)FALSE;	//(BOOL)  True - try harder to fix ZIP file;  False - don't fix.
	zcs.includeVolumeFlag = (BOOL)FALSE;	//(BOOL)  True - include volume label of drive containing first item in item list (pointed to by lpszItemList);  False - don't store volume label.
	zcs.deleteOriginalFlag = (BOOL)FALSE;	//(BOOL)  True - delete all original items after adding to the ZIP file;  False - original items are not deleted.  USE WITH CAUTION!
	zcs.growExistingFlag = (BOOL)FALSE;	//(BOOL)  True - append ZIP file without creating a temporary file followed by a copy operation; False - create temporary file followed by a copy operation.
	zcs.noDirectoryNamesFlag = (BOOL)FALSE;	//(BOOL)  True - don't store path info for each item;  False - do store path for each item.
	zcs.convertLFtoCRLFFlag = (BOOL)FALSE;	//(BOOL)  True - each lone line feed character (LF) is changed to a carriage return/line feed (CRLF) during zipping;  False - no changes made during zipping.
	zcs.addCommentFlag = (BOOL)FALSE;	//(BOOL)  True - store comment (pointed to by lpszComment) in ZIP file; False - don't.
	zcs.lpszComment = (LPSTR)NULL;	//(LPSTR)  Points to a string to be associated with ZIP file if addCommentFlag = True.
	zcs.afterDateFlag = (BOOL)FALSE;	//(BOOL)  True - only zip items with date on or after date pointed to by lpszDate; False-zip all.
	zcs.lpszDate = (LPSTR)NULL;	//(LPSTR)  Points to string containing date to compare if afterDateFlag = True (mmddyy). 
	zcs.oldAsLatestFlag = (BOOL)FALSE;	//(BOOL)  True - make ZIP file same date and time as latest (most recent) item. 
	zcs.includeOnlyFollowingFlag = (BOOL)FALSE;	//(BOOL)  True - only include in the operation those items that match one of the file specs pointed to by lpszIncludeFollowing;  False - include all selected items.
	zcs.lpszIncludeFollowing = (LPSTR)NULL;	//(LPSTR)  Points to string containing list of filespecs (directory path optional) to match if includeOnlyFollowingFlag = True,  each separated by a space.  You can include wildcards (e.g.,  JOG.* RUNNING.PCX ABC\DEF\*.HLP).  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	zcs.excludeFollowingFlag = (BOOL)TRUE;	//(BOOL)  True - don't include in the operation any item that matches one of the file specs pointed to by lpszExcludeFollowing;  False - include all selected items.
	zcs.lpszExcludeFollowing = (LPSTR)achExcludeFiles;	//(LPSTR)  Points to string containing list of filespecs (directory path optional) to match if excludeFollowingFlag = True, each separated by a space.  Can include wildcards (for example, JOG.* RUNNING.PCX ABC\DEF\*.HLP).  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	zcs.noDirectoryEntriesFlag = (BOOL)FALSE;	//(BOOL)  True - don't add directories as ZIP items;  False - add any selected items.
	zcs.includeSysHiddenFlag = (BOOL)FALSE;	//(BOOL)  True - zip any selected system or hidden files;  False - don't zip them.
	zcs.dontCompressTheseSuffixesFlag = (BOOL)FALSE;	//(BOOL)  True - just store (don't compress) items with extensions that match those pointed to by lpszStoreSuffixes;  Fal se - compress all items (except .ZIP files).
	zcs.lpszStoreSuffixes = (LPSTR)NULL;	//(LPSTR)  Points to string of list of extensions to match if dontCompresTheseSuffixesFlag  = True.  Separate extensions by a colon,(e.g.,  .TIF:.JPG:.HLP).
	zcs.bDiagnostic = (BOOL)FALSE;	//(BOOL)  True - record operations to log file (DYNAZIP.LOG);  False - no log file.
	zcs.encryptFlag = (BOOL)FALSE;	//(BOOL)  True - encrypt selected items with password pointed to by lpszEncryptCode;  False - items not encrypted.
	zcs.lpszEncryptCode = (LPSTR)NULL;	//(LPSTR)  Points to string containing password associated with items if encryptFlag = True. Password can be up to 65 characters plus a NULL terminator.  If not using encryption, set pointer to (LPSTR) NULL (0000:0000).
	zcs.lpMessageDisplay = (FARPROC)NULL;	//(FARPR)  Far address of Message Display callback procedure that DLL calls when a message will be displayed or an event requires operator intervention.
	zcs.lpMessageDisplayData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Message Display callback procedure.
	zcs.wMultiVolControl = (WORD)NULL;	//(WORD)  MV_USEMULTI   "OR"ed with any of the following:
										// MV_FORMAT 
										// MV_WIPE 
										// MV_SYSHIDE 
										// MV_LOWDENSE 
										// MV_SUBDIR 
										// MV_CDFIRST 
	zcs.wZipSubOptions = ZSO_RELATIVEPATHFLAG;	//(WORD)  "OR" any of : 
												// ZSO_RELATIVEPATHFLAG 
												// ZSO_MINORCANCEL 
												// ZSO_EXTERNALPROG 
												// ZSO _EXTPROGCANCEL 
												// ZSO_IGNORELONGNAMES 
												// ZSO_MANGLELONGNAMES 
												// ZSO_SKIPLOCKEDFILES 
												// ZSO_FORCEREMOVEABLE 
												// ZSO_LOGZIPRESULTS
												// ZSO_JUST_ARCHIVED 
												// ZSO_RESET_ARCHIVED 
	zcs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;	//(long)  Points to an instance of a CALLBACKSTRUCT structure, which contains information necessary for using the Memory to Memory Callback Procedure.
	zcs.lResv2 = 0;	//(long)  Reserved for future use.  Set to zero (0).
	zcs.lpRenameProc = (FARPROC)NULL;	//(FARPROC)  Far address of Rename callback procedure that DLL calls when it is about to add an item to a ZIP file.  Allows changes to filename, date, time, & attributes.
	zcs.lpRenameUserData = (void FAR *)NULL;	//(void FAR *)  Long value to be passed unmodified to Rename callback procedure.
	zcs.lpszExtProgTitle = (LPSTR)NULL;	//(LPSTR)  Points to string containing custom title for external progress monitor window.
	zcs.lpMemBlock = (void FAR *)NULL;	//(void FAR *)  Points to beginning location of block of memory to be zipped.
	zcs.lMemBlockSize = 0;	//(long)  Size of block of memory (starting at lpMemBlock) from which item is zipped.

	DevIORDLogMsg( "DevioRedundancyFileZipINternal", "Start Zipping files %s", achItemList );
	dwTickCount = GetTickCount();
	result = dzip( (ZIPCMDSTRUCT FAR *)&zcs );
	dwTickCount = GetTickCount() - dwTickCount;

	if( result )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nERROR %d Zipping file", result );
		DevIORDLogMsg( "DevioRedundancyFileZipINternal", "ERROR %d Zipping files in %lu ms %s", result, dwTickCount, achItemList );
		usError = DEVIO_SYSTEM_ERROR;
	}
	else
		DevIORDLogMsg( "DevioRedundancyFileZipINternal", "Zipping files in %lu ms %s", dwTickCount, achItemList );

return( usError );
}
#endif

USHORT DevioRedundancyFileZip (PSZ pszZipFolder, PSZ pszZipFile, PSZ pszFolderSourceFile, BOOL bDelete)
{
USHORT			usError = DEVIO_OK;
CHAR			achZipFile[MAX_PATH + 1];
DWORD			dwError;

	sprintf( achZipFile, "%s", pszZipFile);

	if (bDelete)
	{
		if (!DeleteFile (achZipFile))
		{
			dwError = GetLastError ();
			DevIOScreenMsg (DEVIO_SCR_RED, "\nERROR DeleteFile %s", achZipFile);
			DevIORDLogMsg ("DevioRedundancyFileZip", "ERROR DeleteFile %lu: %s", dwError, achZipFile);
		}
	}

	DevIOScreenMsg (DEVIO_SCR_BLACK, "\nWait Mutex for %s", achZipFile);
	DevIORDLogMsg ("DevioRedundancyFileZip", "Wait Mutex for %s", achZipFile);

	// avant de recuperer le mutex et de zipper: suspension de la surveillance eventuelle de DevIO

	// attente de la liberation de la fonction de (UN)Zip
	if (WaitForSingleObject (sRedundancy.hMutexUNZip, INFINITE) != WAIT_FAILED)
	{
		// suspension de la surveillance eventuelle de DevIO
		if( sRedundancy.bTimerLife && sRedundancy.bServerStarted && !sRedundancy.bConnectSynchroInProgress )
		{
			StopTimer (sRedundancy.usIdxTimerLife);
			DevIORDLogMsg( "DevioRedundancyFileZip", "WatchDog DevIO temporary stopped" );
		}

		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nTake Mutex for %s", achZipFile);
		DevIORDLogMsg ("DevioRedundancyFileZip", "Take Mutex for %s", achZipFile);

		if (DevioRedundancyFileZipEXternal(pszZipFolder, achZipFile, pszFolderSourceFile))
#if defined(HAS_DYNAZIP)
			usError = DevioRedundancyFileZipINternal( pszZipFolder, achZipFile, pszFolderSourceFile );
#else
			usError = DEVIO_SYSTEM_ERROR;
#endif
		
		// reprise de surveillance
		if (sRedundancy.bTimerLife && sRedundancy.bServerStarted)
		{
			if (StartTimer (sRedundancy.usIdxTimerLife, FALSE, sRedundancy.ulRDWatchdogDevio))
			{
				DevIOScreenMsg (DEVIO_SCR_RED, "\nError Start Timer: %hu", sRedundancy.usIdxTimerLife);
			}
		}

		// rendre mutex
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRelease Mutex for %s", achZipFile);
		DevIORDLogMsg ("DevioRedundancyFileZip", "Release Mutex for %s", achZipFile);
		ReleaseMutex (sRedundancy.hMutexUNZip);
	}
	else
		usError = DEVIO_SYSTEM_ERROR;

return (usError);
}

#if defined(HAS_DYNAZIP)
USHORT DevioRedundancyFileUNZipINternal( PSZ pszZipFile, PSZ pszDestination )
{
USHORT usError = DEVIO_OK;
UNZIPCMDSTRUCT  ucs;
int result = 0;
DWORD dwTickCount;

	ucs.unzipStructSize = sizeof(UNZIPCMDSTRUCT);	//(int) Size of the UNZIPCMDSTRUCT structure, in bytes.
	ucs.function = UNZIP_EXTRACT;	//(int) Operation you want dunzip() to perform. Values can be:
									// 0 - NO_OPERATION - No operation performed. 	
									// 1 - UNZIP_COUNTALLZIPMEMBERS  - Returns total number of items in the ZIP file.                    
									// 2 - UNZIP_GETNEXTZIPINFO - Retrieves information about the next item in a ZIP file and places it in a ZIPINFO structure.     
									// 3 - UNZIP_COUNTNAMEDZIPMEMBERS -  Retrieves the number of items in a ZIP file that match one of the file specifications in lpszFilespec.
									// 4 - UNZIP_GETNEXTNAMEDZIPINFO - Retrieves information about the next item in a ZIP file that matches lpszFilespec and places it in a ZIPINFO structure.       
									// 5 - UNZIP_GETCOMMENTSIZE - Retrieves the number of characters in the comment of a ZIP file.  
									// 6 - UNZIP_GETCOMMENT - Retrieves a comment string from a ZIP file.            
									// 7 - UNZIP_GETINDEXEDZIPINFO - Retrieves information about an item in a ZIP file.
									// 8 - UNZIP_EXTRACT - Extracts selected items from a ZIP file to the directory specified by lpszDestination.
									// 9 - UNZIP_FILETOMEM - Extracts a portion of the selected item and writes it to memory.
									// 10 - UNZIP_MEMTOMEM – Uncompresses a stream of data in memory and provides the uncompress data to your application as a stream in memory.
									// 11 - UNZIP_FILETOMEM_STREAM - Extracts an item (or portion of an item) from a ZIP file and provides the uncompressed data to your application as a stream in memory. 
	ucs.lpszZIPFile = (LPSTR)pszZipFile;	//(LPSTR)  Points to string containing full file spec of ZIP file (eg. C:\SPORTS\RUN.ZIP).
	ucs.zInfo = (ZIPINFO FAR *)NULL;	//(FAR *)  Application-provided far pointer to an instance of a ZIPINFO structure. 
	ucs.lpszFilespec = (LPSTR)"*.*";	//(LPSTR)  Points to zero-terminated string containing list of filespecs to match for extraction, each separated by one space.  You can include wildcards in filename or extension,  eg., ABC\JOG.* "SPORTS FANS\RUN.PCX" *.HLP. (Don't use with index.)  Be sure to use double quote characters (") to surround any item containing an embedded space character. 
	ucs.index = -1;	//(int) Integer identifying unique item in ZIP file (0  to n-1).  (Don't use with lpszFilespec.)
	ucs.lpszDestination = (LPSTR)pszDestination;	//(LPSTR)  Points to zero-terminated string specifying the destination drive and path for extraction   (eg. C:\SPORTS\). 
	ucs.freshenFlag = (BOOL)FALSE;	//(BOOL)  True - only select items modified more recently than their corresponding files in  destination directory (lpszDestination); False - select any item.  (Don't use with updateFlag.)
	ucs.updateFlag = (BOOL)FALSE;	//(BOOL)  True - only select new items or items more recent than their corresponding files in the destination directory (lpszDestination).   False - select any item.  (Don't use with freshenFlag.)
	ucs.overWriteFlag = (BOOL)TRUE;	//(BOOL)  True - OK to overwrite files w/o warning;   False - confirm before overwriting. 
	ucs.quietFlag = (BOOL)TRUE;	//(BOOL)  True - suppress most messages displayed by DLL; False  - show messages.
	ucs.testFlag = (BOOL)FALSE;	//(BOOL)  True - test mode (like extraction, but files not written);  False  - normal mode.
	ucs.noDirectoryNamesFlag = (BOOL)FALSE;	//(BOOL)  True - ignore stored path information;   False - append any stored path information to the destination subdirectory, followed by the filename.
	ucs.recurseFlag = (BOOL)TRUE;	//(BOOL)  True - recurse down directory path;  False - no recurse.
	ucs.noDirectoryItemsFlag = (BOOL)FALSE;	//(BOOL)  True - if an item is a directory (instead of a file), don't select it,   False - can select any item, even directory items.
	ucs.lpMinorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Minor Status Callback procedure which DLL calls at regular intervals during extraction of each item.  Allows progress indicator for each item.
	ucs.lpMinorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Minor Status Callback procedure.
	ucs.lpMajorStatus = (FARPROC)NULL;	//(FARPROC)  Far address of Major Status Callback Procedure which DLL calls as extraction of each item begins.   Allows progress indicator during multiple item extraction.
	ucs.lpMajorUserData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Major Status Callback procedure.
	ucs.returnCount = 0;	//(int)  Value returned corresponds to counted number of zip items or string chars.
	ucs.lpszReturnString = (LPSTR)NULL;	//(LPSTR)  Application provided pointer to string in which DLL will place ZIP file comment.
	ucs.bDiagnostic = (BOOL)FALSE;	//(BOOL)  True - record operations to log file (DYNAZIP.LOG ); False - no log file. 
	ucs.bLF2CRLFFlag = (BOOL)FALSE;	//(BOOL)  True - each lone line feed character (LF) is changed to a carriage return/line feed (CRLF) when file is extracted;  False - no changes made during extraction.
	ucs.decryptFlag = (BOOL)FALSE;	//(BOOL)  True - Decrypt selected items using password pointed to by lpszDecryptCode;  False -  no decryption attempted. 
	ucs.lpszDecryptCode = (LPSTR)NULL;	//(LPSTR)  Points to string containing password (up to 65 chars) used if decryptFlag is True.
	ucs.lpMessageDisplay = (FARPROC)NULL;	//(FARPROC)  Far address of Message Display callback procedure that DLL calls when a message will be displayed or an event requires operator intervention.  
	ucs.lpMessageDisplayData = (void FAR *)NULL;	//(void FAR *)  Pointer to be passed unmodified to Message Display callback procedure.
	ucs.wUnzipSubOptions = USO_OVERWRITE_RO;	//(WORD) "OR" any of the following suboptions:
												// USO_OVERWRITE_RO
												// USO_MINORCANCEL
												// USO_EXTERNALPROG
												// USO_EXTPROGCANCEL
												// USO_IGNORELONGNAMES
												// USO_MANGLELONGNAMES
												// USO_FORCEREMOVEABLE 
												// USO_LOGZIPRESULTS 
	ucs.lpCallbackStruct = (CALLBACKSTRUCT FAR *)NULL;	//
	ucs.lResv2 = 0;	//(long)  Reserved for future use.  Set to zero (0).
	ucs.lpRenameProc = (FARPROC)NULL;	//(FARPROC)  Far address of Rename callback procedure that DLL calls when it is about to unzip an item to a file.  Allows changes to filename, date, time, & attributes.
	ucs.lpRenameUserData = (void FAR *)NULL;	//(void FAR *)  Long value to be passed unmodified to Rename callback procedure.
	ucs.lpszExtProgTitle = (LPSTR)NULL;	//(LPSTR)  Points to string containing custom title for external progress monitor window.
	ucs.lpMemBlock = (void FAR *)NULL;	//(void FAR *)  Points to beginning location of block of memory for extracting item to memory.
	ucs.lMemBlockSize = 0;	//(long)  Size of block of memory (starting at lpMemBlock) to which an item is extracted.
	ucs.lStartingOffset = 0;	//(long)  Offset, in bytes, within ZIP file item from which file-to-memory extract begins.

	DevIORDLogMsg( "DevioRedundancyFileUNZipINternal", "Start UNZipping files %s", pszZipFile );
	dwTickCount = GetTickCount();
	result = dunzip( (UNZIPCMDSTRUCT FAR *)&ucs );
	dwTickCount = GetTickCount() - dwTickCount;
	if( result)
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nERROR UNZipping files %d (INternal)", result );
		DevIORDLogMsg( "DevioRedundancyFileUNZipINternal", "ERROR %d UNZipping files in %lu ms %s", result, dwTickCount, pszZipFile );
		usError = DEVIO_SYSTEM_ERROR;
	}
	else
		DevIORDLogMsg( "DevioRedundancyFileUNZipINternal", "UNZipping files in %lu ms %s", dwTickCount, pszZipFile );

return( usError );
}
#endif

int DevioRedundancyFileUNZipEXternal( PSZ pszZipFile, PSZ pszDestination )
{
int error = -1;

	// la commande externe est elle parametree ?
	if( sRedundancy.achCmdExternalUNZip[0] )
	{
		STARTUPINFO si;
		PROCESS_INFORMATION pi;
		CHAR achCmd[1000];
		DWORD dw;
		DWORD dwTickCount;

		sprintf( achCmd, sRedundancy.achCmdExternalUNZip, pszZipFile, pszDestination );
		DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "Command line: '%s'", achCmd );

		memset( &si, 0, sizeof( STARTUPINFO ));
		si.cb = sizeof( STARTUPINFO );

		DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "Start UNZipping files %s", pszZipFile );
		dwTickCount = GetTickCount();
		if( CreateProcess( NULL, achCmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi ))
		{
			DWORD dwReturn = WaitForSingleObject( pi.hProcess, INFINITE );
			dwTickCount = GetTickCount() - dwTickCount;

			switch( dwReturn )
			{
				case WAIT_OBJECT_0:
					if( GetExitCodeProcess( pi.hProcess, &dw ))
					{
						error = dw;
						DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "Exit Code Process OK code %lu", dw );
					}
					else
					{
						dw = GetLastError();
						DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "Exit Code Process error %lu", dw );
					}
					break;

				case WAIT_ABANDONED:
				default:
					DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "WaitForSingleObject exit %lu", dwReturn );
					dw = dwReturn;
					break;
			}

			if( error)
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\nERROR UNZipping files %lu (EXternal)", dw );
				DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "ERROR %lu UNZipping files in %lu ms %s", dw, dwTickCount, pszZipFile );
			}
			else
				DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "UNZipping files in %lu ms %s", dwTickCount, pszZipFile );

		}
		else
		{
			dw = GetLastError();
			DevIORDLogMsg( "DevioRedundancyFileUNZipEXternal", "Create Process error: %lu", dw );
		}
	}

return error;
}

USHORT DevioRedundancyFileUNZip( PSZ pszZipFile, PSZ pszDestination, LONG lVersionTime )
{
USHORT usError = DEVIO_OK;

	// attente de la liberation de la fonction de (UN)Zip
	DevIOScreenMsg (DEVIO_SCR_BLACK, "\nWait Mutex for %s", pszZipFile);
	DevIORDLogMsg ("DevioRedundancyFileUNZip", "Wait Mutex for %s", pszZipFile);

	// avant de recuperer le mutex et de dezipper: suspension de la surveillance eventuelle de DevIO

	if (WaitForSingleObject (sRedundancy.hMutexUNZip, INFINITE) != WAIT_FAILED)
	{
		if (sRedundancy.bTimerLife && sRedundancy.bServerStarted)
		{
			StopTimer (sRedundancy.usIdxTimerLife);
		}

		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nTake Mutex for %s", pszZipFile);
		DevIORDLogMsg ("DevioRedundancyFileUNZip", "Take Mutex for %s", pszZipFile);

		if (DevioRedundancyFileUNZipEXternal(pszZipFile, pszDestination))
#if defined(HAS_DYNAZIP)
			usError = DevioRedundancyFileUNZipINternal(pszZipFile, pszDestination);
#else
			usError = DEVIO_SYSTEM_ERROR;
#endif

		if( usError == DEVIO_OK )
			DevioRedundancyDBFlagVersion( lVersionTime, pszDestination );

		// reprise de surveillance
		// attention sur le secours, il se peut qu'a la fin d'un dezippage, une autre base DevIO
		// soit en cours de chargement et l'envoie de message de vie pas encore en place
		// le StartTimer sera refait lors de la reception du prochain message de vie.
		if( sRedundancy.bBackupServer == FALSE )
		{
			if (sRedundancy.bTimerLife && sRedundancy.bServerStarted)
			{
				if (StartTimer (sRedundancy.usIdxTimerLife, FALSE, sRedundancy.ulRDWatchdogDevio))
				{
					DevIOScreenMsg (DEVIO_SCR_RED, "\nError Start Timer: %hu", sRedundancy.usIdxTimerLife);
				}
			}
		}

		// rendre mutex
		DevIOScreenMsg (DEVIO_SCR_BLACK, "\nRelease Mutex for %s", pszZipFile);
		DevIORDLogMsg ("DevioRedundancyFileUNZip", "Release Mutex for %s", pszZipFile);
		ReleaseMutex (sRedundancy.hMutexUNZip);
	}
	else
		usError = DEVIO_SYSTEM_ERROR;


return (usError);
}


BOOL DevIOLoadProcess(PSZ pszProcess,PSZ pszArguments,BOOL bConsole,HANDLE *pHandle)
{
USHORT      usErreur = DEVIO_OK;
STARTUPINFO si;
PROCESS_INFORMATION pi;
BOOL		bRetour;
PCHAR		pchTache;
DWORD dwError;

	pchTache = DevIOMemAlloc ((3 * sizeof(CHAR)) + strlen(pszProcess) + strlen(pszArguments) + 1);
	if (pchTache)
	{
		memset(&si,0,sizeof(STARTUPINFO));
		si.cb = sizeof(STARTUPINFO);

		// création de l'exécutable + arguments de lancements..
		sprintf(pchTache,"\"%s\" %s",pszProcess,pszArguments);

		if(!bConsole)
			// on ne demande pas de lancement d'une console de debug
			bRetour = CreateProcess(NULL,pchTache,NULL,NULL,FALSE,DETACHED_PROCESS,
												NULL,NULL,&si,&pi);
		else
			// on demande le lancement d'une console de debug
			bRetour = CreateProcess(NULL,pchTache,NULL,NULL,FALSE,
												CREATE_NEW_CONSOLE,
												NULL,NULL,&si,&pi);

		// on retourne le handle NT du processus lancé
		if(bRetour)
		{
			*pHandle = 	pi.hProcess ;	
		}
		else
		{
			*pHandle = NULL;
			dwError = GetLastError();
		}

		DevIOMemFree (pchTache);
	}
	else
	{
		bRetour = FALSE;
	}

return(bRetour);
}


USHORT DevioRedundancyDeleteFileAllFolder (PSZ pszFolder, PSZ pszFile, BOOL bSubFolder)
{
USHORT				usError = DEVIO_OK;
CHAR				achFile[MAX_PATH + 1];
WIN32_FIND_DATA		sJobInfos;
HANDLE				hFileFind;
BOOL				bFileFind;
DWORD				dwError;
DWORD				dwAttrib;
CHAR				achSubFolder[MAX_PATH + 1];

	sprintf (achFile, "%s\\%s", pszFolder, pszFile);
	hFileFind = FindFirstFile (achFile, &sJobInfos);
	if (hFileFind != INVALID_HANDLE_VALUE)
	{
		do
		{	
			sprintf (achFile, "%s\\%s", pszFolder, sJobInfos.cFileName);
			if (!DeleteFile (achFile))
			{
				dwAttrib = GetFileAttributes (achFile);
				if (dwAttrib & FILE_ATTRIBUTE_DIRECTORY)
				{
					if ((strcmp (&achFile[strlen(achFile) - strlen("\\.")], "\\.")) &&
						(strcmp (&achFile[strlen(achFile) - strlen("\\..")], "\\..")))
					{
						if (bSubFolder)
						{
							sprintf (achSubFolder, "%s", achFile);
							DevioRedundancyDeleteFileAllFolder (achSubFolder, pszFile, bSubFolder);
						}
					}
				}
				else
				{
					dwError = GetLastError ();
					DevIORDLogMsg ("DevioRedundancyDeleteFileAllFolder", "Error DeleteFile %lu: %s",
									dwError, achFile);
				}
			}
			bFileFind = FindNextFile (hFileFind, &sJobInfos);
		} while (bFileFind);
	}

return (usError);
}


BOOL DevioRedundancyCreateFileFirst (PSZ pszFile)
{
FILE *pFile = NULL;
BOOL bReturn = FALSE;

	// ouverture pour creation sans effacement s'il existe deja
	pFile = fopen (pszFile, "a");

	if (pFile)
	{
		bReturn = TRUE;
		fclose (pFile);
	}

return (bReturn);
}

