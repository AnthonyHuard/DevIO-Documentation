//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "DevIOIENapbusChannelId.h"


//-----------------------------------------------------------------------------
// class DevIOIENapbusChannelId
//-----------------------------------------------------------------------------

DevIOIENapbusChannelId::DevIOIENapbusChannelId(
	const std::string & szChannelInterface,
	const std::string & szChannelAddress,
	const std::string & szCallAddress
	)
	: channelInterface( szChannelInterface )
	, channelAddress( szChannelAddress )
	, callAddress( szCallAddress )
{
	if(callAddress.empty())
		useCallAdd = false;
	else if(callAddress.find(std::string("-PSTN"))!= std::string::npos )
		useCallAdd = false;
	else
		useCallAdd = true;
}

DevIOIENapbusChannelId::DevIOIENapbusChannelId(
	const unsigned char * pszChannelInterface,
	const unsigned char * pszChannelAddress,
	const unsigned char * pszCallAddress
	)
	: channelInterface( (const char *) pszChannelInterface )
	, channelAddress( (const char *) pszChannelAddress )
	, callAddress( (const char *) pszCallAddress )

{
	if(callAddress.empty())
		useCallAdd = false;
	else if(callAddress.find(std::string("-PSTN"))!= std::string::npos )
		useCallAdd = false;
	else
		useCallAdd = true;
}

DevIOIENapbusChannelId::DevIOIENapbusChannelId(
	const char * pszChannelInterface,
	const unsigned char * pszChannelAddress,
	const unsigned char * pszCallAddress
	)
	: channelInterface( pszChannelInterface )
	, channelAddress( (const char *) pszChannelAddress )
	, callAddress( (const char *) pszCallAddress )
{
	if(callAddress.empty())
		useCallAdd = false;
	else if(callAddress.find(std::string("-PSTN"))!= std::string::npos )
		useCallAdd = false;
	else
		useCallAdd = true;
}

bool DevIOIENapbusChannelId::operator<(const DevIOIENapbusChannelId & rhs) const
{
	int compare = channelInterface.compare( rhs.channelInterface );
	if ( compare < 0 ) return true;
	if ( compare > 0 ) return false;

	compare = channelAddress.compare( rhs.channelAddress );
	if ( compare < 0 ) return true;
	if( useCallAdd && rhs.useCallAdd)
	{
		if ( compare > 0 ) return false;

		compare = callAddress.compare( rhs.callAddress );
		if ( compare < 0 ) return true;
	}
	return false;
}
