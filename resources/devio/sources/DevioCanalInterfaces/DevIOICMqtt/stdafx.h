// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once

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
#include <sstream>

//BOOST
#include <boost/regex.hpp>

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
#include <DevIoKitMemory.h>
#include "DevIoKitNonCopiable.h"
#include "DevIOKitFormat.h"

//APERIC
#include <ServError.h>

//PAHO-MQTT
#include <mqtt/async_client.h>

//XML
#include "libxml/tree.h"
