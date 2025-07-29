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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif


#include "EventTimerInterface.h"
#include "ActionDisconnect.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include <map>
#include <boost/tokenizer.hpp>
#include <algorithm>

namespace DevIO { namespace IENull {

EventTimerInterface::EventTimerInterface(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
	m_test=true;
}

void EventTimerInterface::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerInterface ");

	std::multimap<time_t, class InfoIncomingCall> mapInfos;
	InfoIncomingCall infos;
	
	time_t timeNow;
	time (&timeNow);
	std::multimap<time_t, class InfoIncomingCall>::iterator it;
	
	m_mapIncomingcall = Interface::global().getInfosICall();
	
	it=m_mapIncomingcall.begin();

	if(it == m_mapIncomingcall.end())
		return;
	

	for(it = m_mapIncomingcall.begin(); it != m_mapIncomingcall.end() ; ++it)
	{
		if(timeNow >= (*it).first)
		{	
			EquipmentId equipmentId((*it).second.channelAdress, CALL_ADR_INCOMING_CALL, (*it).second.ChannelInterface, EQU_ADR_INCOMING_CALL);
			EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate(equipmentId);
			
			if ( !equipment )
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n IncomingCall not possible" );
				clean();
				return;
			}

			infos = (*it).second;
			time_t i= rand()%infos.Gamme +infos.MinGamme  ; // temps à attendre pour le prochain appels entart
			infos.Periode=infos.Periode-1;

			if(infos.Periode != -1)
			{
				mapInfos.insert(std::pair<time_t, class InfoIncomingCall>(timeNow + i, infos)); //Sauvegarder l'heure du prochain InComingCall
			}
			
			if(equipment->connected())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) Already Connected ") %equipment->id;
				equipment->startAction( new ActionIncomingCall(*equipment, infos, true) );
			}
			else
			{
				equipment->startAction( new ActionIncomingCall(*equipment, infos, false) );
			}
		}
		else
		{
			mapInfos.insert(std::pair<time_t, class InfoIncomingCall>((*it).first, (*it).second));	
			
		}
	}
	

	Interface::global().setInfosICall(mapInfos);

	

	Interface::global().setTimeToWait(resetTimeToWait(mapInfos));
	if( ! m_test)
		return;
	Interface::global().startTimer(static_cast<unsigned long>(Interface::global().getTimeToWait()*1000));

}

time_t EventTimerInterface::resetTimeToWait(std::multimap<time_t, class InfoIncomingCall> mapIncomingcall)
{
	std::multimap<time_t, class InfoIncomingCall>::iterator it;
	time_t timeNow = 0;
	time (&timeNow);

	it=mapIncomingcall.begin();

	if(it == mapIncomingcall.end())
		m_test=false;

	return(static_cast<time_t>((*it).first-timeNow));

}

} }
