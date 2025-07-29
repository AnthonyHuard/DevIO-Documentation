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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTFileMang.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>
#include <time.h>

// booos
#include <boost/regex.hpp>

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTFileMang class
//-----------------------------------------------------------------------------
//*************************** READ FILE CSV ************************************************************************
bool DevIOIEVTFileMang::readCSVFile(const std::string &filePath, vfileData& historicalData, DevIOIEVTEquipment & equipment)
{
/*	Exemple du fichier CSV:
Ligne 1 Date;Heure;Identifiant;Resultat_automatique;Resultat_inspection;pt01_Face1_Position;pt02_Face1_Fil Frein;pt03_Face1_Fil Frein;pt04_Face1_Fil Frein;pt05_Face1_Fil Frein;pt06_Face1_Rondelle;pt07_Face1_Rondelle;pt08_Face1_Rondelle;pt09_Face1_Rondelle;pt10_Face1_Rondelle;pt11_Face1_Rondelle;pt12_Face1_Rondelle;pt13_Face1_Rondelle;pt14_Face1_Rondelle;pt15_Face1_Rondelle;pt16_Face1_Rondelle;pt17_Face1_Rondelle;pt18_Face1_Rondelle;pt19_Face1_Rondelle;pt20_Face1_Rondelle;pt21_Face1_Rondelle Centre;pt22_Face1_aspect;pt23_Face1_Rondelle;pt24_Face1_Croisillons		 
Ligne 2	29/06/2020;11:08:33;34567865;0;0;0;1;1;0;1;0;1;1;1;1;1;0;1;1;0;0;1;0;1;0;1;1;0;0
Ligne 3	29/06/2020;12:01:58;34567865;0;1;1;1;1;0;1;0;1;1;1;1;0;0;1;1;0;0;1;0;1;0;1;1;0;0
Ligne 4	29/06/2020;12:20:52;34567865;0;1;1;1;1;0;0;0;1;1;1;1;0;0;1;1;0;0;1;0;1;0;1;1;0;0
...*/

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nRead CSV file: %s", filePath.c_str());
	if(filePath.empty())
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError read csv file -> file name not found");
		return false;
	}

	size_t numLine = 0;
	std::vector<std::string> vDataName;
	std::ifstream inputFile( filePath.c_str(),std::ifstream::in);
	
	if(!inputFile.good())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nRead CSV file Error in: (%s)") % filePath.c_str();
		return false;
	}

	while (inputFile.good() )
	{
		std::string line;
		std::getline(inputFile, line);
		numLine += 1;

		if (!inputFile.good())
			break;

		//	Ligne avec les noms des données 
		if( numLine == 1 )
			DevIOIEVTInterface::global().tokenize( vDataName, line, ";" );

		//Lignes des données 
		if( numLine >= 2 )
		{
			std::vector<std::string> vData;
			DevIOIEVTInterface::global().tokenize( vData, line, ";" );
			if(!getData(vDataName, vData, numLine, historicalData, equipment))
				return false;
		}
	}
	return true;
}

bool DevIOIEVTFileMang::getData(IN const std::vector<std::string>& vDataName, IN const std::vector<std::string>& vData, IN size_t numLine, vfileData& historicalData, DevIOIEVTEquipment & equipment)
{
	if( vDataName.size() != vData.size() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nSize headers Error in line: (%d)") % numLine;
		return false;
	}

	time_t ulTimeT = 0;
	std::string date, id, defaults;
	bool autResult = false;
	bool inspResult = false;
	std::string dataAddress;

	for( size_t i = 0; i<vData.size(); ++i )
	{
		//colonne de la data dd/mm/yyyy
		if( i == 0 )
		{
			date = vData[i].c_str();
			//continue;
		}

		// colonne de l'heure hh:mm:ss
		else if( i == 1 )
		{
			std::string hour = vData[i].c_str();
			if(!date.empty())
				ulTimeT = dateToTime(date, hour);

			fileData data;
			if (historicalData.size() == 0)
			{
				data.ulTimeT = ulTimeT;
				data.address = "Nom_Diversite";
				data.value = equipment.equipmentCallAddress();
				data.type = DEVIO_DATA_STRING;
				historicalData.push_back(data);
			}

			// Empiler la date avec le bon horodate
			data.ulTimeT = ulTimeT;
			data.address = dataAddress;
			data.value = vData[0];
			data.type = DEVIO_DATA_STRING;
			historicalData.push_back(data);

			//continue;
		}
		dataAddress = vDataName[i];

		// 0-Date 1-Heure 2-colonne de l'identifiant 3-colonnes de resultat_automatique 4-colonnes de resultat_inspection
		if( i >= 1 && i < 5)
		{
			fileData data;
			data.ulTimeT = ulTimeT;
			data.address = dataAddress;
			data.value = vData[i];
			
			if(i <= 2)
				data.type = DEVIO_DATA_STRING;
			else
				data.type = DEVIO_DATA_BOOL;
		
			historicalData.push_back(data);
			continue;
		}

		// colonnes des  points de contrôle 
		if( i >= 5 )
		{	
			bool controle  = true;
			if(!StringToValueMang<bool>(vData[i].c_str(), controle))
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nImpossible to get controle value for (%s) in line: (%d)") %dataAddress % numLine;
				return false;
			}

			boost::smatch mr;
			if (!controle && boost::regex_match(dataAddress, mr, boost::regex("pt([0-9]+)_.*")))
			{
				if(!defaults.empty())
					defaults += '_';

				defaults+= mr[1].str();
			}
		}
	}

	fileData data;
	data.ulTimeT = ulTimeT;
	data.address = "Defauts";
	data.value = defaults;
	data.type = DEVIO_DATA_STRING;
	historicalData.push_back(data);
	return true;
}

void DevIOIEVTFileMang::renameFile(const std::string &filePath, std::string extension)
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

time_t DevIOIEVTFileMang::dateToTime(IN const std::string &date, IN const std::string &hour)
{
	struct tm when = {0};
	// Date	format: dd/mm/yyyy  
	if( date.substr( 2, 1 ) == "/" && date.substr( 5, 1 ) == "/" && date.length() == 10)
	{
		int day = atoi(date.substr(0,2).c_str());	when.tm_mday = day;
		int month = atoi(date.substr(3,2).c_str());	when.tm_mon = month-1;
		int year = atoi(date.substr(6,4).c_str());	when.tm_year = year-1900;
	}

	// Hour format: hh:mm:ss
	if( hour.substr( 2, 1 ) == ":" && hour.substr( 5, 1 ) == ":" && hour.length() == 8)
	{
		int hh = atoi(hour.substr(0,2).c_str());	when.tm_hour = hh;
		int mm = atoi(hour.substr(3,2).c_str());	when.tm_min = mm;
		int ss = atoi(hour.substr(6,2).c_str());	when.tm_sec = ss;
	}
	
	time_t ulTime = 0;
	when.tm_isdst	= -1;
	ulTime = mktime(&when);
	return ulTime;
}

// ************************ string to devio value ***************************************
bool DevIOIEVTFileMang::stringToDevioValue(const std::string&value, USHORT& typeDevio, USHORT usLengthMax, USHORT usObjectType, _DEVIO_VALUE& devioValue, USHORT& usState, boost::shared_array<BYTE>& arrayMemory)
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
// ************************ decode file name ***************************************
bool DevIOIEVTFileMang::decodeFileName(const std::string& filePath, std::string& equipmentAddress)
{
	if(filePath.empty())
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\nError decode file name -> file name not found");
		return false;
	}

	std::size_t found = filePath.rfind("\\");
	if( found == std::string::npos )
		return false;

	std::string fileName = filePath.substr(found+1);
	// 1TDP000383841_XXF000517_Mang_L_Bord.csv 
	boost::smatch mr;
	if (boost::regex_match(fileName, mr, boost::regex("([A-Za-z0-9]+_[A-Za-z0-9]+)_.*")))
	{
		equipmentAddress = mr[1].str();
		return true;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n File name Error in: (%s)") % fileName.c_str();
	return  false;
}
}}