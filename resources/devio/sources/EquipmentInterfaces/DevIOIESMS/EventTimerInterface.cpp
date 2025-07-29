//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif


#include "EventTimerInterface.h"
#include "ActionDisconnect.h"
#include "DevIOKitTrace.h"
#include <map>
#include <boost/tokenizer.hpp>
#include <algorithm>

namespace DevIO { namespace IESMS {

EventTimerInterface::EventTimerInterface(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}
//********** Recherche si le Sms attendu existe dans la fil d'attente ******************
void rechercheNextSms(std::map<std::string, waitSMS> &waitSmsMap)
{
	std::map<std::string, waitSMS>::iterator it;
	std::ostringstream oss;
	std::string strPdu;

	for( it= waitSmsMap.begin(); it != waitSmsMap.end(); it++)
	{
		std::ostringstream oss;
		oss << (*it).second.getNextSms();

		if( (*it).second.rechercheSms(oss.str(), false) )
		{
			(*it).second.setSmsAttente((*it).second.getNextSms());
			(*it).second += 1;
			rechercheNextSms(waitSmsMap);
		}
		else 
		{
			while( (*it).second.getListSms().size() > 0 )
			{
				if( !Interface::global().isSetSendLateSms() )
				{
					(*it).second.setSmsAttente((*it).second.getNextSms());
					(*it).second.supprimSmsV3((*it).second.getNextSms());
				}
				else
				{
					(*it).second.setSmsAttente((*it).second.getNextSms());
					(*it).second.sendLateSms((*it).second.getNextSms());
				}
					//Supprimer les Sms avec des timeOut			
				(*it).second.setSmsAttente((*it).second.getFirstSmsToSend());
				oss.str("");
				oss << (*it).second.getNextSms();

				while( (*it).second.rechercheSms(oss.str(), false) )
				{
					(*it).second.setSmsAttente((*it).second.getNextSms());
					(*it).second += 1;
					oss.str("");
					oss << (*it).second.getNextSms();
				}
			}
		}		
	}
}
//***************************************************************************************
void EventTimerInterface::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerInterface ");
	std::map<std::string, waitSMS> waitSmsMap = Interface::global().getWaitingSMS();
	rechercheNextSms(waitSmsMap);
	Interface::global().setWaitingSMS(waitSmsMap);
	Interface::global().writeFileSavedSMS(PATH_FILE_BACKUP_SAVE_SMS);
}

}}
