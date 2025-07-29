// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once

#include <vortex.h>



#include "targetver.h"
#include <winsock2.h> // must be included before windows.h

//STL
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>
#include <io.h>
#include <time.h> 
#include <conio.h>
#include <memory>
#include <sys\types.h>
#include <sys\stat.h>
#include <vector>
#include <queue>
#include <list>
#include <map>
#include <set>
#include <exception>
#include <stdexcept>

#include <boost/regex.hpp>
#include <boost/lexical_cast.hpp>

// KIT
#include <DevIOKitThreads.h>
#include <DevIOCreateThread.h>
#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevioIdParameters.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitDiscovery.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>
#include <DevIOKitBase64.h>
#include <DevIoKitMemory.h>
#include <DevIOKitXmlTimeZone.h>

//APERIC
#include <ServError.h>


//FR1000 and Down Protocol 
#include "Address.h"
#include "Error.h"
#include "EventWriteData.h"
#include "EventVortex.h"
#include "Equipment.h"
#include "LacbusPCMsg.h"
#include "LacbusPCParser.h"
#include "UISerializer.h"
#include "UIParser.h"
#include "FR1000.h"
#include "sms.h"
#include "Vortex.h"
#include "pduiterator.h"
#include "EventReadLacbusPCBloc.h"
#include "EventReadUIBloc.h"
#include "EventReadSms.h"


//ACTION
#include "ActionFr1000.h"
#include "ActionConnectFr1000.h"
#include "ActionSendMsgsFr1000.h"
