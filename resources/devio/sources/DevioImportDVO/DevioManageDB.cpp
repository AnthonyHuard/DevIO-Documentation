#define _DEVIOIMPORTDVO_

#include <windows.h>
#include <stdio.h>

#include "devio.h"

#include "DevioImportDvo.h"


#pragma warning( push )
#pragma warning( disable : 4146 )
#import "..\..\Vendors\Microsoft\redist\ado\msado15.tlb" \
	no_namespace rename("EOF","ADOEOF")
#pragma warning( pop )


_ConnectionPtr	ptrConnection = NULL; //pointeur pour la base de donnee
_RecordsetPtr	ptrRecordset = NULL; //pointeur pour les recordset


extern S_IMPORTDVO_CONTEXT sContext;


BOOL DevioDBInitialisePtrRecordset( VOID )
{
BOOL bSuccess = FALSE;
HRESULT hr;

	try
	{
		hr = ptrRecordset.CreateInstance( __uuidof( Recordset ));

		if( FAILED( hr ))
		{
			throw _com_error( hr );
		}

		bSuccess = TRUE;
	}	
	catch( _com_error &e )
	{
		printf( "\nError ptrRecordset CreateInstance.\nError Message: %s\n", e.ErrorMessage() );
	}
	catch( ... )
	{
		printf( "\nError ptrRecordset CreateInstance\n" );
	}

return( bSuccess );
}


BOOL DevioDBInitialisePtrConnection( VOID )
{
BOOL bSuccess = FALSE;
HRESULT hr;

	try
	{
		hr = ptrConnection.CreateInstance( __uuidof( Connection ));

		if( FAILED( hr ))
		{
			throw _com_error( hr );
		}

		bSuccess = TRUE;
	}	
	catch( _com_error &e )
	{
		printf( "\nError ptrConnection CreateInstance.\nError Message: %s\n", e.ErrorMessage() );
	}
	catch( ... )
	{
		printf( "\nError ptrConnection CreateInstance\n" );
	}

return( bSuccess );
}


BOOL DevioDBInitialisePtr( VOID )
{
BOOL bSuccess = FALSE;

	//initialise la connection
	if( sContext.bPtrConnection = DevioDBInitialisePtrConnection() )
	{
		if( sContext.bPtrRecordset = DevioDBInitialisePtrRecordset() )
		{
			bSuccess = TRUE;
		}
	}

return( bSuccess );
}


BOOL DevioDBConnect( PSZ pszConnectionString, PSZ pszUser, PSZ pszPassword )
{
BOOL	bSuccess = FALSE;
HRESULT hr;
	
	try
	{
		ptrConnection->CursorLocation = adUseClient;

		hr = ptrConnection->Open( (_bstr_t)pszConnectionString, (_bstr_t)pszUser, (_bstr_t)pszPassword, adConnectUnspecified );
		printf( "\nCONNECTED : %s\n", pszConnectionString );
		bSuccess = TRUE;
	}	
	catch( _com_error &e )
	{
		printf( "\nNOT CONNECTED : %s\nError Message: %s\n", pszConnectionString, e.ErrorMessage() );
	}
	catch( ... )
	{
		printf( "\nNOT CONNECTED : %s\n", pszConnectionString );
	}

return( bSuccess );
}


BOOL DevioDBDisconnect( VOID )
{
BOOL bSuccess = FALSE;
HRESULT hr;

	if( sContext.bDBConnect )
	{
		try
		{
			hr = ptrConnection->Close();
			if( FAILED (hr) )
			{
				throw _com_error( hr );
			}
			printf( "\nDISCONNECTED" );
			bSuccess = TRUE;
		}
		catch( _com_error &e )
		{
			printf( "\nNOT DISCONNECTED \nError Message: %s\n", e.ErrorMessage() );
		}
		catch( ... )
		{
			printf( "\nNOT DISCONNECTED\n" );
		}
	}

return( bSuccess );
}


BOOL DevioDBInitialise( PSZ pszPathDB, PSZ pszFileDB )
{
BOOL bSuccess = FALSE;
CHAR achConnectionString[2 * MAX_PATH + 1];

	//initialise les variables
	HRESULT hr = CoInitialize( NULL );
	
	if( FAILED (hr) )
	{
		bSuccess = FALSE;
		printf( "\nERROR CoInitialise" );
	}
	else
	{
		if( DevioDBInitialisePtr() )
		{
			sprintf( achConnectionString, CONNECTION_STRING, pszPathDB, pszFileDB );
			if( sContext.bDBConnect = DevioDBConnect( achConnectionString, "", "") )
			{
				bSuccess = TRUE;
			}
		}
	}

return( bSuccess );
}


VOID DevioDBUninitialise( VOID )
{

	// fermeture d'un eventuel recordset ouvert
	if( sContext.bRecordsetOpen == TRUE )
	{
		ptrRecordset->Close();
		sContext.bRecordsetOpen = FALSE;
	}

	// liberation du recordset
	if( sContext.bPtrRecordset == TRUE )
	{
		ptrRecordset = 0;
		sContext.bPtrRecordset = FALSE;
	}

	// deconnexion de la db
	if( DevioDBDisconnect () )
	{
	}

	// liberation de la connexion
	if( sContext.bPtrConnection == TRUE )
	{
		// liberation
		ptrConnection = 0;
		sContext.bPtrConnection = FALSE;
	}

}


BOOL DevioDBOpenRecordset( PSZ pszRequest, CursorTypeEnum CursorType, LockTypeEnum LockType, LONG Options )
{
BOOL bSuccess = FALSE;

	try
	{
		if( sContext.bRecordsetOpen == TRUE )
		{
			ptrRecordset->Close();
			sContext.bRecordsetOpen = FALSE;
		}

		ptrRecordset->Open( pszRequest,
							ptrConnection.GetInterfacePtr(),
							CursorType,
							LockType,
							Options);

		sContext.bRecordsetOpen = TRUE;
		bSuccess = TRUE;

	}
	catch( _com_error &e )
	{
		printf( "\nError Recordset Open request: %s\nError Message: %s\n", pszRequest, e.ErrorMessage() );
	}
	catch( ... )
	{
		printf( "\nError Recordset Open request: %s\n", pszRequest );
	}

return( bSuccess );
}


BOOL DevioDBExecute( PSZ pszRequest, LONG Options )
{
BOOL bSuccess = FALSE;

	try
	{
		ptrConnection->Execute( pszRequest,
								NULL,
								Options);

		bSuccess = TRUE;
		//ptrConnection->CommitTrans();
	}
	catch( _com_error &e )
	{
		printf ("\nError Execute request: %s\nError Message: %s\n", pszRequest, e.ErrorMessage() );

	}
	catch( ... )
	{
		printf( "\nError Execute request: %s\n", pszRequest );
	}
		
return( bSuccess );
}