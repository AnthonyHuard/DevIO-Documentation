//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTActionFileSchneider_h
#define DevIOIEVTActionFileSchneider_h

#include "DevIOIEVTAction.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIOIEVTEvents.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>


namespace DevIO { namespace IEVT {

	DEFINE_ERROR_MESSAGE_EXCEPTION( ReadFileError )
	DEFINE_ERROR_MESSAGE_EXCEPTION( DecodeError )

	struct Data
	{
		USHORT error;
		time_t ulTimeT;
		std::string value;
		std::string address;
	};
	//-----------------------------------------------------------------------------
	/// @brief Représente une action de décodage du fichier Schneider
	class DevIOIEVTActionFileSchneider : public DevIOIEVTAction
	{
		public:
			DevIOIEVTActionFileSchneider(const std::string& zipFile, const std::string& csvFile, const std::string &equipmentAdresse);
			virtual BOOL active();
			virtual VOID start( DevIOIEVTEquipment & equipment );
			virtual VOID processEvent( DevIOIEVTEquipment & equipment );

			void unsolicitedSendHistory();
			void renameFile(const std::string &pathFile, std::string extension);
			void trace();
			void readCSVFile(const std::string &filePath);
			time_t dateToTime(IN const std::string &date, IN int localOffset);
			void getData(IN const std::vector<std::string>& vTopicId, IN const std::vector<std::string>& Fields, OUT std::map<std::string, Data>& mapData);

		private:
			BOOL						m_active;
			std::string					m_zipFile;
			std::string					m_csvFile;
			std::string					m_equipmentAdress;
			std::vector< std::map<std::string, Data> >			m_histData;
			
	};

	template<typename T>
	bool StringToValue(const char* string, T& value)
	{
		std::istringstream ss(string);
		ss.imbue(std::locale::classic());
		if (ss >> value)
			return true;
		return false;
	}

}}
#endif // DevIOIEVTActionConnect_h
