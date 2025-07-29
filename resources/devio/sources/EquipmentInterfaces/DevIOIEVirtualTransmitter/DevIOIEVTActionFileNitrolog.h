//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTActionFileNitrolog_h
#define DevIOIEVTActionFileNitrolog_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIOIEVTEvents.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>

namespace DevIO { namespace IEVT {

class DevIOIEVTEquipment;

//-----------------------------------------------------------------------------
/// @brief décodage du fichier Nitrolog
	class DevIOIEVTActionFileNitrolog : public DevIOIEVTAction
	{
		public:
			struct sHistoricalData
			{
				ULONG ulTimeT;
				USHORT usMs;
				std::string value;
				std::string address;
				USHORT usObjectType;
			};
			typedef std::vector<sHistoricalData> vHistoricalData;

			DevIOIEVTActionFileNitrolog(std::string nitrologFile, std::string& equipmentAdresse);
			DevIOIEVTActionFileNitrolog(std::map<std::string, std::string> query);
			virtual BOOL active();
			virtual VOID start(DevIOIEVTEquipment& equipment);
			virtual VOID processEvent(DevIOIEVTEquipment& equipment);

		private:
			bool readCSVFile();
			void unsolicitedSendHistory();
			void renameFile(std::string extension);

			BOOL m_active;
			bool m_http;
			HTTP_REQUEST_ID m_requestId;
			std::string m_nitrologFile;
			std::string	m_equipmentAdress;
			vHistoricalData m_vHistoricalData;

			std::map<std::string, std::string> m_query;
	};
}}
#endif // DevIOIEVTActionFileNitrolog_h
