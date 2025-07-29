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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 )
#endif

#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


//-----------------------------------------------------------------------------
// class Logger
Logger::Level Logger::maxLevel = DevIO;

Logger::Logger(Level level, USHORT usAttributes, const char * format)
{
	if ( level > maxLevel && usAttributes != (DEVIO_SCR_RED) )
	{
		m_screenMsg = 0;
	}
	else
	{
		m_screenMsg = new DevIO::kit::ScreenMsg(usAttributes, format);
	}
}

Logger::~Logger()
{
	if ( m_screenMsg )
		delete m_screenMsg;
}


} }
