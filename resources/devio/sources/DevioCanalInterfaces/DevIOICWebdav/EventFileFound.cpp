
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif
#include "WebDrv.h"
#include "Interface.h"
#include "EventFileFound.h"
#include "DevIOKit.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {



EventFileFound::EventFileFound(const std::string& webdrvId, const std::string& flname)
	: m_webdrvId(webdrvId)
	, m_flName(flname)
{
}
void EventFileFound::clean()
{
}
void EventFileFound::process()
{

	WebDrvInListPtr webdrv = Interface::global().webdrvs.findOrCreate(m_webdrvId);

	if(webdrv.get())

	{
		webdrv->notifyReceivedFile(m_flName);
			
	}else{

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> Webdrive %s notification fail \n")% m_webdrvId;
	}

}

}}