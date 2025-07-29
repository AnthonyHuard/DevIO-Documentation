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

#include "stdafx.h"
#include "IESintonyFrame.h"
#include <iomanip>

IESintonyWORD IESintonyFrame::checksum(const std::string & data)
{
	unsigned short result = 0;
	
	for ( std::string::const_iterator it = data.begin(); it != data.end(); ++it )
	{
		result += static_cast<unsigned char>(*it);
	}
	
	return result;
}

std::string IESintonyFrame::dump(const std::string & frame, const char * indent)
{
	std::ostringstream result;
	size_t column = 0;
	
	result << std::setfill('0') << std::hex << indent;
	
	for ( std::string::const_iterator it = frame.begin(); it != frame.end(); ++it )
	{
		if ( column == 10 )
		{
			result << std::endl << indent;
			column = 0;
		}
		
		result << std::setw(2) << static_cast<unsigned short>( static_cast<unsigned char>(*it) ) << " ";
		++column;
	}
	
	return result.str();
}
