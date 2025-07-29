// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once
#pragma warning( disable : 4800 4091 4275 4251)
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
#include <unordered_map>
#include <set>
#include <exception>
#include <stdexcept>

// KIT
#include <DevIOKitThreads.h>
#include <DevIOCreateThread.h>
#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>
#include <DevIOKitBase64.h>
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
#include <DevIoKitMutex.h>
#include <DevIOIdParameters.h>
#include "DevIOKitDiscovery.h"
#include <DevIOKitScrambleText.h>

//BOOST
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/regex.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/assign/list_of.hpp>

//APERIC
#include <ServError.h>


