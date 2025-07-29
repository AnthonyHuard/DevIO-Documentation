// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once
#pragma warning(disable:4251 4275)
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

//BOOST
#include <boost/shared_ptr.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/regex.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/foreach.hpp>

//CURL
#include <curl/multi.h>
#include <curl/curl.h>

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
