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

#ifndef IESintonyFrame_h
#define IESintonyFrame_h

#include "IESintonyData.h"

struct IESintonyFrame
{
	static IESintonyWORD checksum(const std::string & data);
	static std::string dump(const std::string & frame, const char * indent = "");
	
	static const unsigned short MaxSize = 250;
	
	static const char STX	= '\x02';
	static const char ACK	= '\x06';
	static const char NACK	= '\x15';
	
	static const char OpenSessionCommand	= '\x00';
	static const char CloseSessionCommand	= '\x01';
	
	enum TypeTag
	{
		DataTag		= '\x00',
		CommandTag	= '\x80'
	};
};

#endif // IESintonyFrame_h
