
#include <windows.h>
#include <fstream>

#include "DevIOCreateThread.h"
#include "devio.h"
#include "SOClient.h"

USHORT lHeadSize;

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

class MyDWORD {
public:
	MyDWORD( DWORD d ) : dw( d ) {}
private:
	DWORD dw;
	friend std::ostream &operator<<( std::ostream &outputFile, MyDWORD dw );
};

std::ostream &operator<<( std::ostream &outputFile, MyDWORD dw )
{
	outputFile.write( (char *)&dw.dw, sizeof dw.dw );

return outputFile;
}

class MyUS {
public:
	MyUS( USHORT u ) : us( u ) {}
private:
	USHORT us;
	friend std::ostream &operator<<( std::ostream &outputFile, MyUS us );
};

std::ostream &operator<<( std::ostream &outputFile, MyUS us )
{
	outputFile.write( (char *)&us.us, sizeof us.us );

return outputFile;
}

class MyFLOAT {
public:
	MyFLOAT( FLOAT fl ) : f( fl ) {}
private:
	FLOAT f;
	friend std::ostream &operator<<( std::ostream &outputFile, MyFLOAT f );
};

std::ostream &operator<<( std::ostream &outputFile, MyFLOAT f )
{
	outputFile.write( (char *)&f.f, sizeof f.f );

return outputFile;
}

std::ostream &operator<<( std::ostream &outputFile, const char* Name )
{
	DWORD dw = strlen( Name );
	outputFile << 's' << MyDWORD(dw);
	outputFile.write( Name, dw );

return outputFile;
}

//std::ostream &operator<<( std::ostream &outputFile, const S_ITEM &sItem )
void printSOClientItem( std::ostream &outputFile, const S_ITEM &sItem )
{
	outputFile	<< sItem.AccessPath.c_str()
				<< sItem.Name.c_str()
				<< MyDWORD(sItem.usReqDatatype);

}

//std::ostream &operator<<( std::ostream &outputFile, const S_GROUP &sGroup )
void printSOClientGroup( std::ostream &outputFile, const S_GROUP &sGroup )
{
	outputFile	<< MyDWORD(sGroup.ulValidParameters)
				<< MyDWORD(sGroup.ConnectionType)
				<< MyDWORD(sGroup.DataRetrieval)
				<< sGroup.Name.c_str()
				<< MyDWORD(sGroup.ulUpdateRate)
				<< MyDWORD(sGroup.lTimeBias)
				<< MyFLOAT(sGroup.fDeadBand)
				<< MyDWORD(sGroup.ulLCID)
				<< MyDWORD(sGroup.ulNbItem);

}


void printSOClientHead( std::ostream &outputFile, const S_HEAD &sHead )
{
	outputFile	<< MyDWORD(sHead.ulFileVersion)
				<< MyDWORD(sHead.ulFileVersion)
				<< MyDWORD(sHead.ulServerCount)
				<< MyDWORD(sHead.ulValidParameters)
				<< sHead.ServerName.c_str()
				<< sHead.NodeName.c_str()
				<< MyDWORD(sHead.guid.Data1)
				<< MyUS(sHead.guid.Data2)
				<< MyUS(sHead.guid.Data3)
				<< sHead.guid.Data4[0]
				<< sHead.guid.Data4[1]
				<< sHead.guid.Data4[2]
				<< sHead.guid.Data4[3]
				<< sHead.guid.Data4[4]
				<< sHead.guid.Data4[5]
				<< sHead.guid.Data4[6]
				<< sHead.guid.Data4[7]
				<< MyDWORD(sHead.ulClsctx)
				<< sHead.ClientName.c_str()
				<< MyDWORD(sHead.ulLCID)
				<< MyDWORD(sHead.ulNbGroup);
}

long DevioSOClientHead( LPSTR pszFolder )
{
long lReturn = 0;
CHAR achOutputFile[MAX_PATH + 1];
S_HEAD sHead;

	sprintf( achOutputFile, "%s\\soclient.soc", pszFolder );

	std::fstream outputFile( achOutputFile, std::ios_base::binary | std::ios_base::out );
	
	if( outputFile.good() )
	{
		memset( &sHead, 0, sizeof( sHead ));
		sHead.ulFileVersion= 0x03000A;
		sHead.ulServerCount = 1;
		sHead.ulValidParameters = 1;
		sHead.ServerName = "DEVIO DEVIOSRV.OPCServer";
		sHead.NodeName = "";
		sHead.guid.Data1 = 0x89e02a72;
		sHead.guid.Data2 = 0x282a;
		sHead.guid.Data3 = 0x11d9;
		sHead.guid.Data4[0] = 0x9b;
		sHead.guid.Data4[1] = 0x7a;
		sHead.guid.Data4[2] = 0x0;
		sHead.guid.Data4[3] = 0x80;
		sHead.guid.Data4[4] = 0xc8;
		sHead.guid.Data4[5] = 0xc1;
		sHead.guid.Data4[6] = 0xa4;
		sHead.guid.Data4[7] = 0x6c;
		sHead.ulClsctx = 23;
		sHead.ClientName = "Softing OPC Client";
		sHead.ulLCID = 0x040C;
		sHead.ulNbGroup = 0; // pour l'instant

		printSOClientHead( outputFile, sHead );

		// memo de la taille reelle de la structure pour repositionnement du nombre reel de groupes
		lHeadSize = outputFile.tellp();
		lReturn = lHeadSize;
	}
	else
		lReturn = -1;

return lReturn;
}

// appel VB
long __stdcall DevioSOClientHeadVB( LPSTR pszFolder )
{
	__try
	{
		return( DevioSOClientHead( pszFolder ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}

void printSOClientEnd( std::ostream &outputFile, const S_END &sEnd )
{
	outputFile	<< sEnd.ProgID.c_str()
				<< sEnd.ServerName.c_str();
}

long DevioSOClientEnd( LPSTR pszFolder, long lNbGroup )
{
long lReturn = 0;
CHAR achOutputFile[MAX_PATH + 1];
S_END sEnd;

	sprintf( achOutputFile, "%s\\soclient.soc", pszFolder );

	std::fstream outputFile( achOutputFile, std::ios_base::binary | std::ios_base::out | std::ios_base::in | std::ios::app );
	
	if( outputFile.good() )
	{
		memset( &sEnd, 0, sizeof( sEnd ));
		sEnd.ProgID = "DEVIOSRV.OPCServer.58";
		sEnd.ServerName = "DEVIO DEVIOSRV.OPCServer";

		printSOClientEnd( outputFile, sEnd );

		// maj du nombre reel de groupes
		outputFile.close();
		std::fstream outputFile( achOutputFile, std::ios_base::binary | std::ios_base::out | std::ios_base::in );
		outputFile.seekp( lHeadSize - sizeof( unsigned long ), std::ios::beg );
		outputFile << MyDWORD( lNbGroup );
	}
	else
		lReturn = -1;

return lReturn;
}

// appel VB
long __stdcall DevioSOClientEndVB( LPSTR pszFolder, long lNbGroup )
{
	__try
	{
		return( DevioSOClientEnd( pszFolder, lNbGroup ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}


long DevioSOClientGroup( LPSTR pszFolder, long lNbItem, S_OPC_GROUP *sGroupOPC, S_OPC_ITEM *sItemOPC )
{
long lReturn = 0;
CHAR achOutputFile[MAX_PATH + 1];


	sprintf( achOutputFile, "%s\\soclient.soc", pszFolder );

	std::fstream outputFile( achOutputFile, std::ios_base::binary | std::ios_base::out | std::ios_base::in | std::ios::app );
	
	if( outputFile.good() )
	{
		S_GROUP sGroup;
		S_ITEM sItem;
		CHAR achName[MAX_PATH + 1];

		ConvertStringVB2C( sGroupOPC->Name, MAX_PATH + 1, achName );

		memset( &sGroup, 0, sizeof( S_GROUP ));
		sGroup.ulValidParameters = 2;
		sGroup.ConnectionType = 1; // SODAC_CFG_CONNECTION_TYPE_ADDGROUP
		sGroup.DataRetrieval = 1; // SODAC_CFG_DATA_RETRIEVAL_ASYNCADVISE
		sGroup.Name = achName;
		sGroup.ulUpdateRate = 500;
		sGroup.lTimeBias = -60;
		sGroup.fDeadBand = 0;
		sGroup.ulLCID = 0;
		sGroup.ulNbItem = (unsigned long)lNbItem;

		printSOClientGroup( outputFile, sGroup );

		memset( &sItem, 0, sizeof( S_ITEM ));
		sItem.AccessPath = "";
		sItem.usReqDatatype = 0;

		for( int i = 0; i < lNbItem; i++ )
		{
			ConvertStringVB2C( sItemOPC[i].Name, MAX_PATH + 1, achName );
			sItem.Name = achName;
			printSOClientItem( outputFile, sItem );
		}
	}
	else
		lReturn = -1;

return lReturn;
}

// appel VB
long __stdcall DevioSOClientGroupVB( LPSTR pszFolder, long lNbItem, S_OPC_GROUP *sGroupOPC, S_OPC_ITEM *sItemOPC )
{
	__try
	{
		return( DevioSOClientGroup( pszFolder, lNbItem, sGroupOPC, sItemOPC ));
	}
	__except( DevIOCreateMiniDumpAndContinue( GetExceptionInformation() ) )
	{
	}

	return DEVIO_SYSTEM_ERROR;
}