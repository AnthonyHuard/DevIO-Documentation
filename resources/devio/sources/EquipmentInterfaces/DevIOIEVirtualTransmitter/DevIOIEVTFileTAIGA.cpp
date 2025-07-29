//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTFileTAIGA.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>

namespace DevIO { namespace IEVT {
//-----------------------------------------------------------------------------
// DevIOIEVTFileTAIGA class
//-----------------------------------------------------------------------------
/*	Exemple du fichier .INI:
Le fichier de paramétrage peut contenir 0 ou plusieurs requêtes. Il est préférable que le fichier soit toujours présent/déclaré.
;Pression 1
[PRS1]
TDHI=20.5
TDLW=15.5
TDHS=0.2

;Serveur NTP
[NTP]
ADDR=ntp.sevme.com:123

;Serveur FTP1
[FTP1]
ADDR=ftp1.sevme.com:21
LGIN=Taiga1
PSWD=Taiga111!

;Serveur FTP2
[FTP2]
ADDR=ftp2.sevme.com:210
LGIN=Taiga2
PSWD=Taiga222!

;Serveur de mise à jour FTP
[FOTA]
ADDR= fota.sevme.com:220
LGIN=TaigaFota
PSWD=Fota123!

;Téléordre
[FOTA]
RQST=1	
*/
//*************************** INIT REQUEST TAG MAP ************************************************************************
typedef std::map<int, RequestTagDesc> RequestTagMap;
typedef RequestTagMap::value_type Pair;

Pair elements[] = {
    Pair(1, RequestTagDesc("PRS1", 3)),
	Pair(2, RequestTagDesc("NTP", 1)),
	Pair(3, RequestTagDesc("FTP1", 3)),
	Pair(4, RequestTagDesc("FTP2", 3)),
	Pair(5, RequestTagDesc("FOTA", 3)),
	Pair(6, RequestTagDesc("FOTA", 1)),
};
const std::size_t length = sizeof(elements)/sizeof(*elements);
RequestTagMap requestTagMap(elements, elements + length);

//*************************** INIT REQUEST DATA DESC MAP ************************************************************************
RequestDataDescPair requestDataElements[] = {
	// Thresholds and hysteresis configuration
    RequestDataDescPair("TDHI",RequestDataDesc(1, "TDHI")),
	RequestDataDescPair("TDLW",RequestDataDesc(1, "TDLW")),
	RequestDataDescPair("TDHS",RequestDataDesc(1, "TDHS")),
	// Server configuration
	// NTP server
	RequestDataDescPair("ADDR_NTP",RequestDataDesc(2, "ADDR")),
	// FTP1 server
	RequestDataDescPair("ADDR_FTP1",RequestDataDesc(3, "ADDR")),
	RequestDataDescPair("LGIN_FTP1",RequestDataDesc(3, "LGIN")),
	RequestDataDescPair("PSWD_FTP1",RequestDataDesc(3, "PSWD")),
	// FTP2 server
	RequestDataDescPair("ADDR_FTP2",RequestDataDesc(4, "ADDR")),
	RequestDataDescPair("LGIN_FTP2",RequestDataDesc(4, "LGIN")),
	RequestDataDescPair("PSWD_FTP2",RequestDataDesc(4, "PSWD")),
	// FTP update server
	RequestDataDescPair("ADDR_FOTA",RequestDataDesc(5, "ADDR")),
	RequestDataDescPair("LGIN_FOTA",RequestDataDesc(5, "LGIN")),
	RequestDataDescPair("PSWD_FOTA",RequestDataDesc(5, "PSWD")),
	// Code distribution
	RequestDataDescPair("RQST",RequestDataDesc(6, "RQST")),
};
const std::size_t requestDataLength = sizeof(requestDataElements)/sizeof(*requestDataElements);
RequestDataDescMap requestDataDescMap(requestDataElements, requestDataElements + requestDataLength);

//*************************** WRITE FILE .INI ************************************************************************
void DevIOIEVTFileTAIGA::writeConfigurationFile(const std::string& equipmentAddress, DevIOAutoRequest<DEVIO_SRV_READWRITE> writeRequest)
{
	std::string fileName = "STP_";
	fileName += equipmentAddress;
	fileName += ".ini";

	std::string destPath = DevIOIEVTInterface::global().pathConsigne().empty()? DevIOIEVTInterface::global().pathXML():DevIOIEVTInterface::global().pathConsigne();
	destPath += "\\";
	destPath += fileName;

	std::ofstream outputFile( destPath.c_str(), std::ios::out | std::ios::trunc);
	if(!outputFile.good())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n writeConfigurationFile : write configuration file Error in(%s)") % destPath.c_str();
		return;
	}
			
	// Write conf in file
	RequestDataMap requestDataMap;
	writeConfigurationParamValue(writeRequest, requestDataMap);
	for ( RequestDataMap::iterator it = requestDataMap.begin(); it != requestDataMap.end(); ++it )
	{
		int paramCount = requestTagMap[it->first].paramCount;
		std::string tag = requestTagMap[it->first].tag;
		if(it->second.size() != paramCount)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n writeConfigurationFile : the configuration parameters of %s are not all found") 
				% tag;
			continue;
		}

		outputFile << "[" << tag << "]" << std::endl;
		writeConfigurationParam(it->second, outputFile);
	}

	// Close file after write
	outputFile.close();
}

//*************************** WRITE CONFIGURATION PARAM IN FILE *****************************************************************
void DevIOIEVTFileTAIGA::writeConfigurationParam(RequestDataVect& requestData, std::ofstream& outputFile)
{
	 for (RequestDataVect::iterator it = requestData.begin() ; it != requestData.end(); ++it)
	 {
		 RequestData rd = *it;
		 outputFile << rd.paramAddress << "=" << rd.paramValue << std::endl;
	 }
}
//*************************** WRITE CONFIGURATION PARAM VALUE *********************************************************************
void DevIOIEVTFileTAIGA::writeConfigurationParamValue(DevIOAutoRequest<DEVIO_SRV_READWRITE> writeRequest, RequestDataMap& requestDataMap)
{
	for (int i = 0; i < writeRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = writeRequest->sObject[i];
		std::string dataAddress((PSZ)object.aucAddress);
		std::string value = "";

		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		USHORT status = devioValue >> value;
		if (status != DEVIO_OK)
			continue;

		if(value.empty())
			continue;

		RequestData rd;
		RequestDataDescMap::const_iterator it = requestDataDescMap.find(dataAddress);
		if(it == requestDataDescMap.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n writeConfigurationFile : data address not supported(%s)") 
				% dataAddress.c_str();
			continue;
		}

		rd.paramAddress = it->second.paramAddress;
		rd.paramValue = value;

		RequestDataMap::iterator it1 = requestDataMap.find(it->second.tagNumber);
		if(it1 != requestDataMap.end())
		{
			it1->second.push_back(rd);
		}
		else
		{
			RequestDataVect requestData;
			requestData.push_back(rd);
			requestDataMap.insert(RequestDataPair(it->second.tagNumber, requestData));
			requestData.clear();
		}
	}
}
}}