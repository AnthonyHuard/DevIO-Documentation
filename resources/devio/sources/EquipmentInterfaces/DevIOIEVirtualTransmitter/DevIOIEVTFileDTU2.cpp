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
#include "DevIOIEVTFileDTU2.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>

#include <time.h>
#include <boost/regex.hpp>

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTFileDTU2 class
//-----------------------------------------------------------------------------
/*	Exemple du fichier CSV Format 1:
Linge 1 20181010224116,22,12302,120
Linge 2 1,DTU2,Hydrins2,190110_1,00000003,2.01.0148,DTUHYDAPN,,09,17ca36ae0ea742ec93d1392060a6a9e5

Linge 3 SP01,HydrINS 2,51923,20170718,VER 0804718C 05/08/2016 14:55,200,1,1,1.060478925705,0.8495490550995,8,1,8,60
Linge 4 AN01,PR_RATIO,SN,CALDATE,1000,10,100000,?,?

Linge 5 CH01,SP01,Q|Flowrate,4|m3/s
Linge 6 CH02,SP01,VEL|Velocity,7|m/s
Linge 7 CH03,SP01,TP|Temperature,27|°C
Linge 8 CH04,SP01,ToT|TotalNet,1|m3
Linge 9 CH05,SP01,ToTp|Totalpositive,1|m3
Linge 10 CH06,SP01,ToTn|Totalnegative,1|m3
Linge 11 CH07,SP01,Alarm|Alarms,
Linge 12 CH08,SP01,EA|Water_AirDetect,
Linge 13 CH09,AN01,Press|Pressure,8|mbar

Linge 14 Date/time,CH01_Flowrate [m3/s],CH02_Velocity [m/s],CH03_Temperature [°C],CH04_TotalNet [m3],CH05_Totalpositive [m3],CH06_Totalnegative [m3],CH07_Alarms,CH08_Water_AirDetect,CH09_Pressure [mbar]
Linge 15 20181010224204,0.675,0,12,23.2,545,545,0,0,0,209
Linge 16 20181010224404,0.730,0.13,23.2,547,547,0,0,0,215
Linge 17 20181010224605,0.737,0.13,23.2,549,549,0,0,0,215
Linge 18 20181010224805,0.688,0.12,23.2,551,551,0,0,0,210
Linge 19 20181010225005,0.768,.013,23.2,553,553,0,0,0,217

Linge 20 1d:f8:a5:f1:e4:2f:78:0e:af:c5:a2:4d:b7:ec:9f:85*/

/*	Exemple du fichier CSV Format 2(Each bloc is started by a tag):
Linge 1 [param]
Linge 2 2,20181010224116,22,12302,120
Linge 3 DTU2,generic,180323_01,02000428,1.10.0121,site,Config DVP generic

Linge 4 [main]
Linge 5 3,c861c29725914bd0a4bf3d340867cd8f

Linge 6 [funct]
Linge 7 AN01,slvratio,1,350,10,50000,52291,0,10801685,0
Linge 8 SP01,sdvp,1,1,19200E8,232,2,1,62070,5223,0810706C5

Linge 9 [channels]
Linge 10 CH01,AN01,1,0,LV|level,13|mm
Linge 11 CH02,SP01,1,0,VEL|Velocity,07|m/s
Linge 12 CH03,SP01,1,0,TP|Temperature,27|°C

Linge 13 [data]
Linge 14 Date/time,CH01_Level [mm],CH02_Velocity [m/s],CH03_Temperature [°C]
Linge 15 20181010224204,183.5,0.675,20.5
Linge 16 20181010224404,185.61,0.730,20.5
Linge 17 20181010224605,185.61,0.737,20.5
Linge 18 20181010224805,177.66,0.688,20.5
Linge 19 20181010225005, 177.66,0.768,20.5

Linge 20 1d:f8:a5:f1:e4:2f:78:0e:af:c5:a2:4d:b7:ec:9f:85
	
[affe]& [affi] : optional blocs */
//*************************** READ FILE CSV ************************************************************************
bool DevIOIEVTFileDTU2::readCSVFile(const std::string &filePath, vfileData& historicalData, std::string& equipmentAdress, std::string& siteName)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Read CSV file: %s", filePath.c_str());
	if(filePath.empty())
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n readCSVFile : Error read csv file -> file name not found");
		return false;
	}

	std::ifstream inputFile( filePath.c_str(),std::ifstream::in);	
	if(!inputFile.good())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n readCSVFile : Read CSV file Error in(%s)") % filePath.c_str();
		return false;
	}

	bool isFlag = false;
	size_t numLine = 0;
	size_t dataNumLine = 0;
	std::vector<std::string> vDataName;
	while (inputFile.good() )
	{
		std::string line;
		std::getline(inputFile, line);
		numLine += 1;

		if (!inputFile.good())
			return false;

		// Le numéro de série et le nom du site doivent être les mêmes que ceux du nom de fichier.
		if(numLine == 1 && line.find("[param]") == 0)
			isFlag = true;

		if((numLine == 2 && !isFlag) || (numLine == 3 && isFlag))
		{
			std::vector<std::string> vParamName;
			DevIOIEVTInterface::global().tokenize( vParamName, line, "," );

			std::string serialNumber = "";
			if(isFlag)
				serialNumber = vParamName[3].c_str();
			else 
				serialNumber = vParamName[4].c_str();

			if (_stricmp(serialNumber.c_str(), equipmentAdress.c_str()) != 0)
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\nreadCSVFile : Serial number error(%s!=%s)", equipmentAdress.c_str(), serialNumber.c_str() );
				return false;			
			}

			std::string site =  "";
			if(isFlag)
				site = vParamName[5].c_str();
			else 
				site = vParamName[6].c_str();

			if (_stricmp(site.c_str(), siteName.c_str()) != 0)
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n readCSVFile : Site name error(%s!=%s)", siteName.c_str(), site.c_str() );
				return false;			
			}
		}

		// Date/heure" dans la première colonne du bloc Data.
		if(line.find("Date/time") == 0)
		{
			//	Ligne avec les noms des données. 
			DevIOIEVTInterface::global().tokenize( vDataName, line, "," );
			dataNumLine = numLine + 1;
		}

		if(dataNumLine == 0)
			continue;

		if(numLine >= dataNumLine)
		{
			// Fin du bloc Data
			if( line.empty())
				return true;

			std::vector<std::string> vData;
			DevIOIEVTInterface::global().tokenize( vData, line, "," );
			if(!getData(vDataName, vData, numLine, historicalData))
				return false;
		}
	}
	return true;
}
//*************************** Get data************************************************************************
bool DevIOIEVTFileDTU2::getData(IN const std::vector<std::string>& vDataName, IN const std::vector<std::string>& vData, IN size_t numLine, vfileData& historicalData)
{
	// data address : CH<channel number>_<unit type> [<unit label>].
	if( vDataName.size() != vData.size() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n getData: Header size error in line (%d)(Header size = %d/ Data size =%d)") 
			% numLine
			% vDataName.size()
			% vData.size();
		return false;
	}

	time_t ulTimeT = 0;
	std::string dateTime = "";
	for( size_t i = 0; i<vData.size(); ++i )
	{
		//colonne de la data YYYYMMJJHHMMSS
		if( i == 0 )
			dateTime = vData[i].c_str();

		if(!dateTime.empty())
			ulTimeT = dateToTime_t(dateTime);

		// 0-Date/time,1-CH01_Flowrate [m3/s],2-CH02_Velocity [m/s],3-CH03_Temperature [°C],4-CH04_TotalNet [m3],5-CH05_Totalpositive [m3],
		// 6-CH06_Totalnegative [m3],7-CH07_Alarms,8-CH08_Water_AirDetect,9-CH09_Pressure [mbar]
		if( i >= 1)
		{
			std::string dataAddress = vDataName[i];
			fileData data;
			data.ulTimeT = ulTimeT;
			data.address = dataAddress;
			data.value = vData[i];
			historicalData.push_back(data);
			continue;
		}
	}

	return true;
}
// ************************ string to devio value ***************************************
bool DevIOIEVTFileDTU2::stringToDevioValue(const std::string&value, USHORT& typeDevio, USHORT usLengthMax, USHORT usObjectType, _DEVIO_VALUE& devioValue, USHORT& usState, boost::shared_array<BYTE>& arrayMemory)
{
	switch (typeDevio)
	{
		case DEVIO_DATA_BOOL:
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
			{
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(typeDevio), devioValue);
				usState = devioValue << value;
			}
			break;
		case DEVIO_DATA_STRING:
			{	
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(typeDevio), devioValue);
				arrayMemory.reset(new BYTE[usLengthMax]);
				devioValue.value().sBuffer.pvData = arrayMemory.get();
				memset(devioValue.value().sBuffer.pvData, 0, usLengthMax);
				devioValue.value().sBuffer.usObjectType = usObjectType;
				devioValue.value().sBuffer.usLength = 0;
				devioValue.value().sBuffer.usLengthMax = usLengthMax;
				usState = devioValue << value;
			}
			break;
		default:
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\nstringToDevioValue Error");
				usState = DEVIO_NO_OK;
				return false;
			}
	}

	return true;
}
// ************************ rename file ***************************************
void DevIOIEVTFileDTU2::renameFile(const std::string &filePath, std::string extension)
{
	if(filePath.empty())
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file -> file name not found");
		return;
	}
	
	std::string renameFile;
	renameFile = filePath;
	renameFile.erase( filePath.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(filePath.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError rename file: %s -> %s", filePath.c_str(), renameFile.c_str() );
	else
	{
		if( extension == EXT_END )
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\nRename file: %s -> %s", filePath.c_str(), renameFile.c_str() );
		else if(extension != EXT_BUSY)
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRename file: %s -> %s", filePath.c_str(), renameFile.c_str() );
	}
}

time_t DevIOIEVTFileDTU2::dateToTime_t(IN const std::string &dateTime)
{
	time_t ulTime = 0;
	//Time stamp format: YYYYMMJJHHMMSS
	if( dateTime.length() < 14)
		return ulTime;

	struct tm when = {0};
	int year = atoi(dateTime.substr(0,4).c_str());	when.tm_year = year-1900;
	int month = atoi(dateTime.substr(4,2).c_str());	when.tm_mon = month-1;
	int day = atoi(dateTime.substr(6,2).c_str());	when.tm_mday = day;
	int hh = atoi(dateTime.substr(8,2).c_str());	when.tm_hour = hh;
	int mm = atoi(dateTime.substr(10,2).c_str());	when.tm_min = mm;
	int ss = atoi(dateTime.substr(12,2).c_str());	when.tm_sec = ss;
	when.tm_isdst	= -1;
	ulTime = mktime(&when);
	return ulTime;
}

// ************************ decode file name ***************************************
bool DevIOIEVTFileDTU2::decodeFileName(const std::string& filePath, std::string& equipmentAddress, std::string& siteName)
{
	if(filePath.empty())
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n decodeFileName : Error decode file name -> file name not found");
		return false;
	}

	std::size_t found = filePath.rfind("\\");
	if( found == std::string::npos )
		return false;

	std::string fileName = filePath.substr(found+1);
	// <Date/hour of the closure of the file>_<serial number>_<site name>.csv
	boost::smatch mr;
	if (boost::regex_match(fileName, mr, boost::regex("[0-9]+_([A-Za-z0-9]+)_([A-Za-z0-9]+).*")))
	{
		// Le numéro de série.
		equipmentAddress = mr[1].str();
		// Le nom du site.
		siteName = mr[2].str();
		return true;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n decodeFileName: File name Error in: (%s)") % fileName.c_str();
	return  false;
}
}}