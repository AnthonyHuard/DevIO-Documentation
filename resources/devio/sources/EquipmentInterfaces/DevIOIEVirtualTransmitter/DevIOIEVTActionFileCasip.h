//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2025					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTActionFileCasip_h
#define DevIOIEVTActionFileCasip_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIOIEVTEvents.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>

namespace DevIO { namespace IEVT {

	//-----------------------------------------------------------------------------
	/// @brief décodage du fichier Casip
	class DevIOIEVTActionFileCasip : public DevIOIEVTAction
	{
		public:
			struct sData
			{
				ULONG ulTimeT;
				USHORT usMs;
				double value;
				UINT address;
				USHORT usStatus;
			};
			typedef std::map < UINT, std::vector<sData> > mData;

			DevIOIEVTActionFileCasip(const std::string& casipFile, const std::string& equipmentAdresse);
			DevIOIEVTActionFileCasip(std::map<std::string, std::string> query);
			virtual BOOL active();
			virtual VOID start(DevIOIEVTEquipment& equipment);
			virtual VOID processEvent(DevIOIEVTEquipment& equipment);

		private:
			void renameFile(std::string extension);
			void unsolicitedSend();

			BOOL m_active;
			bool m_http;
			bool m_noDataFound;
			HTTP_REQUEST_ID m_requestId;
			std::string m_casipFile;
			std::string	m_equipmentAddress;
			mData m_mapOfData;

			std::map<std::string, std::string> m_query;
	};
}}
#endif // DevIOIEVTActionFileCasip_h
