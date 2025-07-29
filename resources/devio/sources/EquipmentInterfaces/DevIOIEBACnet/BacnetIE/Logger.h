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

#ifndef _bacnetie_Logger_h_
#define _bacnetie_Logger_h_

#include "DevIOKitTrace.h"

namespace DevIO { namespace BACnetIE
{

	class Logger
	{
		public:
			enum Level
			{
				DevIO,
				BACnet,
				ApplicationLayer,
				NetworkLayer,
				DataLinkLayer
			};

			Logger(Level level, USHORT usAttributes, const char * format);
			~Logger();

			template <class T>
			Logger & operator%(const T & rhs)
			{
				if ( m_screenMsg )
					*m_screenMsg % rhs;
				return *this;
			}

			static Level maxLevel;

		private:
			DevIO::kit::ScreenMsg * m_screenMsg;
	};

	class LoggerDevIO : public Logger
	{
		public:
			LoggerDevIO(USHORT usAttributes, const char * format)
				: Logger(DevIO, usAttributes, format)
				{
				}
	};

	class LoggerBACnet : public Logger
	{
		public:
			LoggerBACnet(USHORT usAttributes, const char * format)
				: Logger(BACnet, usAttributes, format)
				{
				}
	};

	class LoggerApplicationLayer : public Logger
	{
		public:
			LoggerApplicationLayer(USHORT usAttributes, const char * format)
				: Logger(ApplicationLayer, usAttributes, format)
				{
				}
	};

	class LoggerNetworkLayer : public Logger
	{
		public:
			LoggerNetworkLayer(USHORT usAttributes, const char * format)
				: Logger(NetworkLayer, usAttributes, format)
				{
				}
	};

	class LoggerDataLinkLayer : public Logger
	{
		public:
			LoggerDataLinkLayer(USHORT usAttributes, const char * format)
				: Logger(DataLinkLayer, usAttributes, format)
				{
				}
	};

} }

#endif // _bacnetie_Logger_h_
