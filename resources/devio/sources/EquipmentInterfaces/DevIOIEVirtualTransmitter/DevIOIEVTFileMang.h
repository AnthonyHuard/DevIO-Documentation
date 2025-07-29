//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIOIEVTFileMang_h
#define DevIOIEVTFileMang_h

#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>

#include <boost/shared_array.hpp>
namespace DevIO { namespace IEVT {

	class DevIOIEVTEquipment;

	//-----------------------------------------------------------------------------
	/// @brief décodage du fichier Mang
	class DevIOIEVTFileMang
	{
		public:

			struct fileData
			{
				time_t ulTimeT;
				std::string value;
				std::string address;
				USHORT type;
			};
			typedef std::vector<fileData> vfileData;

			static void renameFile(const std::string &filePath, std::string extension);
			static bool readCSVFile(const std::string &filePath, vfileData& historicalData, DevIOIEVTEquipment & equipment);
			static bool decodeFileName(const std::string& filePath, std::string& equipmentAddress);
			static bool stringToDevioValue(const std::string&value, USHORT& typeDevio, USHORT usLengthMax, USHORT usObjectType, _DEVIO_VALUE& devioValue, USHORT& usState, boost::shared_array<BYTE>& arrayMemory);

		private:
			static bool getData(IN const std::vector<std::string>& vDataName, IN const std::vector<std::string>& vData, IN size_t numLine, vfileData& historicalData, DevIOIEVTEquipment & equipment);
			static time_t dateToTime(IN const std::string &date, IN const std::string &hour);
	};

	template<typename T>
	bool StringToValueMang(const char* string, T& value)
	{
		std::istringstream ss(string);
		ss.imbue(std::locale::classic());
		if (ss >> value)
			return true;
		return false;
	}

}}
#endif // DevIOIEVTFileMang_h
