
#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventReceive.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "devio.h"
#include "ActionConnect.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventReceive::EventReceive(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingSmsRequest,USHORT iTouche)
	: m_incomingSmsRequest( incomingSmsRequest) 
	,m_iTouche(iTouche)
{
}

void EventReceive::process()
{
	if( Interface::global().smsSmulation() )
	{
		_DEVIO_STATUS sDevioStatus;
		sDevioStatus.usChannel = DEVIO_OK;
		sDevioStatus.usChannelInterface = DEVIO_OK;
		std::vector<std::string> tramesVector = Interface::global().getTrameToReceiveSms();
		std::string stringTrame;

		if( tramesVector.size() != 0)
		{
			stringTrame = tramesVector.at(0);
			tramesVector.erase(tramesVector.begin());
			Interface::global().setTrameToReceiveSms(tramesVector);
		}
		else
		{
			return;
		}

		DevIOAnalyserMsg( DevIO::kit::FormatedString( "RECEIVE: %s") %stringTrame);
		DevIOAnalyserLines(
			DEVIO_ANALYSER_RECEIVE,
			(PSTR) stringTrame.c_str(),
			static_cast<USHORT>(stringTrame.size()),
			false,
			false,
			false,
			false,
			false,
			false
			);


		DevIOLnkEvent((PSTR)(m_incomingSmsRequest->aucEquipmentInterface[0]), // l'interface IESMS
								const_cast<char *>( Interface::global().channelAddress().c_str() ),	// canal
								"",
								(ULONG)stringTrame.size(),
								reinterpret_cast<unsigned char *>(const_cast<char *>(stringTrame.c_str())),// données
								0L, // flag control
								sDevioStatus);
	}
	return ;
}

}}