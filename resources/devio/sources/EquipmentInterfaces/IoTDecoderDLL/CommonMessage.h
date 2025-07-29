//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _CommonMessage_h
#define _CommonMessage_h

#include "IDecoder.h"

namespace DevIO { namespace IoT
{
	class CommonMsg
	{
		public:
			virtual ~CommonMsg(){}
			virtual void setSnr(double aSnr,unsigned long aTime){}
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime){}
			virtual void setRssi(double aRssiValue,unsigned long aTime){}
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime){}
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime){}
			virtual void setPort(unsigned int aPortValue,unsigned long aTime){}
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime){}
			virtual void setDownlinkAllowed(std::string aDownlinkAllowed, unsigned long aTime) {}
	};
}}
#endif