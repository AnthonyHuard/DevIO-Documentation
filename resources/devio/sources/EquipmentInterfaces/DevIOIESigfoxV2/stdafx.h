// stdafx.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets qui sont utilisés fréquemment,
// et sont rarement modifiés
//

#pragma once
#pragma unmanaged 
#pragma warning( disable : 4800)
#include "targetver.h"
#include <winsock2.h> // must be included before windows.h

//STL
#include <stdlib.h>
#include <stdio.h>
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

#define BOOST_ASIO_DISABLE_STD_FUTURE // <future> incompatible avec /clr
#include <boost/shared_ptr.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/regex.hpp>
#include <boost/lexical_cast.hpp>

//CURL
#include <curl/multi.h>
#include <curl/curl.h>


// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// KIT
#include <DevIOKitThreads.h>
#include <DevIOCreateThread.h>
#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitParameter.h>
#include <DevIOKitAutoRequest.h>
#include <DevIOKitDiscovery.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>
#include <DevIOKitBase64.h>
#include <DevIoKitMemory.h>


//IOT Decoder
#include <IInterface.h>
#include <IDecoder.h>
#include <DecoderFactory.h>
#include <DownlinkEncoder.h>

//APERIC
#include <ServError.h>
