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

#ifndef DevIOIEVTFileTAIGA_h
#define DevIOIEVTFileTAIGA_h

#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitAutoRequest.h"

#include <fstream>
#include <map>


//ADDRESS
#define ADR_BLOC_PARAMETRAGE "PARAMETRAGE"

namespace DevIO { namespace IEVT 
{
	struct RequestTagDesc 
	{
		RequestTagDesc() : tag(""), paramCount(1) {}
		RequestTagDesc(std::string t, int p) : tag(t), paramCount(p) {}

		std::string tag;
		int paramCount;
	};

	struct RequestDataDesc 
	{
		RequestDataDesc() : tagNumber(1), paramAddress("") {}
		RequestDataDesc(int t, std::string a) : tagNumber(t), paramAddress(a) {}

		std::string paramAddress;
		int tagNumber;
	};
	typedef std::map<std::string, RequestDataDesc> RequestDataDescMap;
	typedef RequestDataDescMap::value_type RequestDataDescPair;

	class DevIOIEVTEquipment;
	//-----------------------------------------------------------------------------
	/// @brief décodage du fichier TIAGA
	class DevIOIEVTFileTAIGA
	{
		public:
			struct RequestData
			{
				std::string paramValue;
				std::string paramAddress;
			};
			typedef std::vector<RequestData> RequestDataVect;
			typedef std::map<int, RequestDataVect> RequestDataMap;
			typedef std::pair<int, RequestDataVect> RequestDataPair;

			static void writeConfigurationFile(const std::string& equipmentAddress, DevIOAutoRequest<DEVIO_SRV_READWRITE> writeRequest);

		private:
			static void writeConfigurationParam(RequestDataVect& requestData, std::ofstream& outputFile);
			static void writeConfigurationParamValue(DevIOAutoRequest<DEVIO_SRV_READWRITE> writeRequest, RequestDataMap& requestDataMap);
	};
}}
#endif // DevIOIEVTFileTAIGA_h

