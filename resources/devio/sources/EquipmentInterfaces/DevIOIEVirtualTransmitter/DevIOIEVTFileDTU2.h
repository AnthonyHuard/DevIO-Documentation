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

#ifndef DevIOIEVTFileDTU2_h
#define DevIOIEVTFileDTU2_h

#include "DevIOKitTrace.h"
#include "DevIOIEVT.h"
#include "DevIO.h"
#include "DevIOKit.h"
#include <fstream>

#include <boost/shared_array.hpp>
namespace DevIO { namespace IEVT 
{

	class DevIOIEVTEquipment;
	//-----------------------------------------------------------------------------
	/// @brief décodage du fichier DTU2 Hydreka
	class DevIOIEVTFileDTU2
	{
		public:
			struct fileData
			{
				time_t ulTimeT;
				std::string value;
				std::string address;
			};
			typedef std::vector<fileData> vfileData;

			static void renameFile(const std::string &filePath, std::string extension);
			static bool decodeFileName(const std::string& filePath, std::string& equipmentAddress, std::string& siteName);
			static bool readCSVFile(const std::string &filePath, vfileData& historicalData,std::string& equipmentAdress, std::string& siteName);
			static bool stringToDevioValue(const std::string&value, USHORT& typeDevio, USHORT usLengthMax, USHORT usObjectType, _DEVIO_VALUE& devioValue, USHORT& usState, boost::shared_array<BYTE>& arrayMemory);
		
		private:
			static bool getData(IN const std::vector<std::string>& vDataName, IN const std::vector<std::string>& vData, IN size_t numLine, vfileData& historicalData);
			static time_t dateToTime_t(IN const std::string &dateTime);
	};
}}
#endif // DevIOIEVTFileDTU2_h
