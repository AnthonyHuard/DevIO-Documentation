/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#pragma warning( disable: 4786 4503 )

#define _WIN32_WINNT 0x0400

/****************************************************************************
	Liste des includes
****************************************************************************/

// includes Windows
#include <windows.h>
#include <stdio.h>
#include <io.h>
#include <time.h>
#include <objbase.h>
#include <sstream>
#include <fstream>
#include <iostream>
#include <iomanip> 
#include <set>
#include <map>
#include <boost/format.hpp>

#define _DEVIO_ARCHIVES_DB_
// includes des produits
#include "DevIOCreateThread.h"

extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
}

#include "DevIO.h"

// include propres au projet
#include "DevioArchiveFluks.h"


void tokenize( std::vector<std::string> &Field, std::string text, std::string  delim )
{
	while (text.size() != 0)
	{
		std::string::size_type p = text.find( delim );
		if (p == std::string::npos)
		{
			Field.push_back(text);
			text = "";
		}
		else
		{
			if(p == 0)
			{
				Field.push_back("");
				text.erase( 0, p + 1 );
			}
			else
			{
				Field.push_back(text.substr( 0, p )) ;
				text.erase( 0, p + 1 );
			}
		}
	}
}

bool OpenOrCreateFile(IN const std::string& filePath, OUT std::fstream& file, int mode = std::fstream::in | std::fstream::out | std::fstream::app)
{
	if( filePath.length() == 0 )
		return false;

	file.open(filePath.c_str(), mode );

	if( file.good() && file.is_open() )
		return true;

	return false;
}


bool CloseFile(IN std::fstream& file)
{
	if ( ! file.is_open() )
		return false;

	file.close();
	return true;
}

bool AddLineToFile(IN std::fstream& file, IN std::string line)
{
	if ( ! file.is_open() )
		return false;

	file << line.c_str() << "\n";
	file.flush();
	return true;
}

bool AddLineToLogFile(int len)
{
	time_t ulTime = 0;
	time(&ulTime);
	struct tm *psTime = localtime ( &ulTime );

	if( len )
	{
		if ( ! logFile.is_open() )
			return false;

		logFile << std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_mday << "/" 
				<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_mon + 1 << "/" 
				<< std::setw( 4 ) << std::setfill( '0' ) << psTime->tm_year + 1900 << "-" 
				<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_hour << ":" 
				<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_min << ":" 
				<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_sec << "\t"
			    << achLogMsg 
				<< "\n";
		logFile.flush();
		return true;
	}

	return false;
}

std::string GetTimeText(time_t ulTime )
{
	std::ostringstream oss;
	struct tm* psTime = localtime (&ulTime);

	if( !psTime )
		return "";

	oss	<< psTime->tm_year +1900 
		<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_mon +1 
		<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_mday 
		<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_hour 
		<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_min 
		<< std::setw( 2 ) << std::setfill( '0' ) << psTime->tm_sec ;

	return oss.str();
}

void createTarGz(time_t ulTime)
{
	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Create Tar-Gz"));

	std::ostringstream oss;
	std::string nameTarGz;
	std::string mesuresFile;
	std::string installationsFile;
	std::string equipmentsFile;
	std::string sitesFile;

	oss.str("");
	oss << NAME_SITES_FILE << "_" << GetTimeText(ulTime) << ".csv" ;
	sitesFile = oss.str();

	oss.str("");
	oss << NAME_INSTALLATIONS_FILE << "_" << GetTimeText(ulTime) << ".csv" ;
	installationsFile = oss.str();

	oss.str("");
	oss << NAME_EQUIP_FILE << "_" << GetTimeText(ulTime) << ".csv" ;
	equipmentsFile = oss.str();

	oss.str("");
	oss << NAME_MESURES_FILE << "_" << GetTimeText(ulTime) << ".csv" ;
	mesuresFile = oss.str();

	oss.str("");
	oss << PathMesuresDirectory << "\\" << "DEVIO_" << site.name << "_" << GetTimeText(ulTime) << ".tar.gz" ;
	nameTarGz = oss.str();

	oss.str("");
	oss << "cmd /c \"cd " << PathMesuresDirectory << " && tar cf - "
		<< sitesFile 
		<< " " 
		<< installationsFile
		<< " "
		<< equipmentsFile
		<< " "
		<< mesuresFile
		<< " "
		<< "| gzip - > "
		<< nameTarGz
		<< "\"";


	system(oss.str().c_str());

	oss.str("");
	oss << PathMesuresDirectory << "\\" << sitesFile;
	DeleteFile(oss.str().c_str());

	oss.str("");
	oss << PathMesuresDirectory << "\\" << installationsFile;
	DeleteFile(oss.str().c_str());

	oss.str("");
	oss << PathMesuresDirectory << "\\" << equipmentsFile;
	DeleteFile(oss.str().c_str());

	oss.str("");
	oss << PathMesuresDirectory << "\\" << mesuresFile;
	DeleteFile(oss.str().c_str());

}

void getInfosPending()
{
	std::fstream file;

	if( ! OpenOrCreateFile(PathMesuresFile, file, std::fstream::in) )
		return;

	std::string line;

	while( std::getline (file,line) )
	{
		std::vector<std::string> vFields;
		tokenize(vFields, line, CSV_SEP);

		if( vFields.size() == 3 )
		{
			std::vector<std::string> vFields2;
			tokenize(vFields2, vFields[0], NAME_SEP);

			if( vFields2.size() == 3 )
			{
				DataInfos dataInfos(vFields2[0], vFields2[1], vFields2[2]);
				std::map< std::string,  std::set<DataInfos> >::iterator it = mapInstallEquip.find(vFields2[0]);
				
				if( it != mapInstallEquip.end() )
				{
					it->second.insert(dataInfos);
				}
				else
				{
					std::set<DataInfos> vDataInfos;
					vDataInfos.insert(dataInfos);
					mapInstallEquip[vFields2[0]] = vDataInfos;
				}

				vInstallationPending.insert(vFields2[0]);
			}
		}
	}

	file.close();
}

bool getInstallationsInfos(Site& site)
{
	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Get installations Infos"));
	std::set<std::string>::iterator it = vInstallationPending.begin();

	while(it != vInstallationPending.end() )
	{
		std::string pathFile;
		std::ostringstream oss;
		std::fstream file;

		oss << PathCSVDirectory << "\\" << *it << ".Device.csv";

		if( OpenOrCreateFile(oss.str(), file, std::fstream::in) )
		{
			AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "open %s", oss.str().c_str()));

			Installation installation;
			int count = 0;
			std::string line;

			while( std::getline (file,line) &&  count < 2)
			{
				if( count == 1 )
				{
					std::vector<std::string> vFields;
					tokenize(vFields, line, CSV_SEP);

					if( vFields.size() >= 7 )
					{
						installation.id = vFields[0];
						installation.name = vFields[0];
						installation.descp = vFields[3];
						installation.siteName = site.name;
						site.vInstallation.insert(installation);
					}
					else
						return false;
				}

				++count;
			}
		}
		else
		{
			vInstallationPending.erase(it++);
			continue;
		}

		++it;
	}

	return true;
}

bool getEquipmentsInfos(Installation& installation)
{
	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Get Equipments Infos"));
	std::map< std::string,  std::set<DataInfos> >::iterator it = mapInstallEquip.find(installation.id);

	if(it != mapInstallEquip.end() )
	{
		std::string pathFile;
		std::ostringstream oss;
		std::fstream file;

		oss << PathCSVDirectory << "\\" << it->first << ".IO.csv";

		if( OpenOrCreateFile(oss.str(), file, std::fstream::in) )
		{
			AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "open %s", oss.str().c_str()));
			int count = 0;
			std::string line;

			while( std::getline (file,line) )
			{
				if( count != 0 )
				{
					std::string idEquipment;
					DataInfos dataInfos("", "", "");
					std::vector<std::string> vFields;
					tokenize(vFields, line, CSV_SEP);

					if( vFields.size() >= 26 )
					{
						std::string nameEquip;
						size_t found  = vFields[0].find("_");

						if( found != std::string::npos &&  vFields[0].at(0) == 'B')
						{
							std::string prefix = vFields[0].substr(0,found);
							nameEquip = vFields[0].substr(found +1);
							nameEquip += "_";
							nameEquip += prefix;
						}
						else
						{
							nameEquip = vFields[0];
						}

						dataInfos.m_data = nameEquip;
						bool bFound = false;
						std::set<DataInfos>::iterator it2 = it->second.find(dataInfos);

						if( it2 != it->second.end() )
						{
							dataInfos  = *it2;
							bFound = true;
						}

						if( bFound )
						{
							Equip equip;
							equip.id = dataInfos.m_equipement;
							equip.id += NAME_SEP;
							equip.id += dataInfos.m_block;
							equip.id += NAME_SEP;
							equip.id += dataInfos.m_data;

							equip.InstallationId = vFields[1];

							equip.name = dataInfos.m_block;
							equip.name += NAME_SEP;
							equip.name += dataInfos.m_data;

							std::string desc = vFields[2];
							found = desc.find("\"");

							if( found != std::string::npos )
							{
								desc = desc.substr(found+1);
								found = desc.rfind("\"");

								if( found != std::string::npos )
									desc = desc.substr(0, found);
							}

							found = desc.find("_");

							if( found != std::string::npos && desc.at(0) == 'B' )
								equip.descp = desc.substr(found+1);
							else
								equip.descp = desc;

							if( vFields[13] == "8" )
								equip.type = "T";
							else if( vFields[13] != "20" && vFields[13] != "21" && vFields[13] != "22" )
								equip.type = "A";
							else
								continue;

							equip.unit = vFields[22];
							equip.valAlarm = vFields[25];
							equip.levelAlarm = "";
							equip.numDecimal = "";
							equip.lowAlarm = vFields[23];
							equip.highAlarm = vFields[24];
							installation.vEquip.insert(equip);
						}
					}
				}

				++count;
			}
		}
	}

	return true;
}


bool constructFiles(time_t	lTime)
{
	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Construct Files"));
	std::string pathFile;
	std::ostringstream oss;
	std::fstream fileInstallation, fileEquipments, fileSites;
	bool bfound = false;

	if( site.vInstallation.size() )
	{
		std::set<Installation>::iterator it1;

		for( it1 = site.vInstallation.begin() ;it1 != site.vInstallation.end() ;++it1)
		{
			if( it1->vEquip.size() )
			{
				bfound = true;
				oss.str("");
				oss << PathMesuresDirectory << "\\" << NAME_EQUIP_FILE << "_" << GetTimeText(lTime) << ".csv";

				if( ! OpenOrCreateFile(oss.str(), fileEquipments) )
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Open File Equipments <%s> Failed", oss.str().c_str()));
					return false;
				}

				std::set<Equip>::iterator it;

				for( it= it1->vEquip.begin(); it != it1->vEquip.end() ;++it)
				{

					oss.str("");
					oss << it->id 
						<< CSV_SEP 
						<< it->InstallationId 
						<< CSV_SEP 
						<< it->name 
						<< CSV_SEP 
						<< it->descp
						<< CSV_SEP 
						<< it->type
						<< CSV_SEP 
						<< it->unit
						<< CSV_SEP 
						<< it->valAlarm
						<< CSV_SEP
						<< it->levelAlarm
						<< CSV_SEP 
						<< it->numDecimal
						<< CSV_SEP 
						<< it->lowAlarm
						<< CSV_SEP 
						<< it->highAlarm;

					AddLineToFile(fileEquipments, oss.str());
				}
				
				fileEquipments.close();
			}

			if( bfound)
			{
				oss.str("");
				oss << PathMesuresDirectory << "\\" << NAME_INSTALLATIONS_FILE << "_" << GetTimeText(lTime) << ".csv";

				if( ! OpenOrCreateFile(oss.str(), fileInstallation) )
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Open File Installations <%s> Failed", oss.str().c_str()));
					return false;
				}

				oss.str("");
				oss << it1->id << CSV_SEP << it1->name << CSV_SEP << it1->descp << CSV_SEP << it1->siteName;
				AddLineToFile(fileInstallation, oss.str());
				fileInstallation.close();
			}
		}

		if( bfound)
		{
			oss.str("");
			oss << PathMesuresDirectory << "\\" << NAME_SITES_FILE << "_" << GetTimeText(lTime) << ".csv";

			if( OpenOrCreateFile(oss.str(), fileSites) )
			{
				oss.str("");
				oss << site.id << CSV_SEP << site.name;
				AddLineToFile(fileSites, oss.str());
			}

			fileSites.close();

			oss.str("");
			oss << PathMesuresDirectory << "\\" << NAME_MESURES_FILE << "_" << GetTimeText(lTime)  << ".csv";


			if(!MoveFileEx(PathMesuresFile.c_str(), oss.str().c_str(), MOVEFILE_REPLACE_EXISTING))
			{
				AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Rename File Mesurement <%s> Failed", oss.str().c_str()));
				return false;
			}
		}
	}

	if( !bfound )
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "ConstructFiles : No data found"));

	return bfound;
}

time_t timeToUlTime(const std::string& sTime )
{
	//hh:mm ou h:mm
	size_t found = sTime.find(NAME_SEP);

	if( found !=std::string::npos && sTime.length() >= 4 )
	{
		int hour(0), minute(0);
		hour = atoi(sTime.substr(0,found).c_str());
		minute = atoi(sTime.substr(found+1).c_str());
		return (hour*3600+ minute*60) ;//- (sTm->tm_hour*3600 + sTm->tm_min*60 + sTm->tm_sec);
	}

	return 0;
}

int diffUlTime2(const std::string& sTime )
{
	//hh:mm
	size_t found = sTime.find(NAME_SEP);

	if( found !=std::string::npos && sTime.length() >= 4 )
	{
		time_t now = 0;
		struct tm* sTmNow = 0;
		time( &now );

		sTmNow = localtime(&now);

		int hour(0), minute(0);
		hour = atoi(sTime.substr(0,found).c_str());
		minute = atoi(sTime.substr(found+1).c_str());

		return ((hour*3600+ minute*60) - (sTmNow->tm_hour*3600 + sTmNow->tm_min*60 + sTmNow->tm_sec));
	}

	return -1;
}

int diffUlTime(const time_t& ulTime)
{
	//hh*3600 + mm*60 + ss
	time_t now = 0;
	time_t ulTime2 = 0;
	time( &now );
	struct tm* sTmNow = 0;
	sTmNow = localtime(&now);

	ulTime2 = ulTime - (sTmNow->tm_hour*3600 + sTmNow->tm_min*60 + sTmNow->tm_sec);

	if( ulTime2 < 0 ) 
		ulTime2 = 24*3600 + ulTime2;

	return ulTime2;
}

int diffUlTime3(const std::string& sTime1,  const std::string& sTime2)
{
	//hh:mm
	size_t found1 = sTime1.find(NAME_SEP);
	size_t found2 = sTime2.find(NAME_SEP);

	if( found1 !=std::string::npos && found2 !=std::string::npos && sTime1.length() >= 4 && sTime2.length() >= 4)
	{

		int hour1(0), minute1(0), hour2(0), minute2(0);
		hour1 = atoi(sTime1.substr(0,found1).c_str());
		minute1 = atoi(sTime1.substr(found1+1).c_str());
		hour2 = atoi(sTime2.substr(0,found2).c_str());
		minute2 = atoi(sTime2.substr(found2+1).c_str());
		return ((hour1*3600+ minute1*60) - (hour2*3600+ minute2*60));
	}

	return -1;
}

int getTimeToSleep(const std::vector<time_t>& vUlTime )
{
	int timeToSleep = 0;

	for( size_t i=0; i<vUlTime.size(); i++)
	{
		int diffTime = diffUlTime(vUlTime[i]);

		if( diffTime > 0 )
		{
			if( timeToSleep == 0 )
				timeToSleep = diffTime;
			else if( diffTime < timeToSleep )
				timeToSleep = diffTime;
		}
	}

	return timeToSleep;
}


std::string getLastTimeSent()
{
	std::fstream file;
	std::string line;

	if( ! OpenOrCreateFile(PathSaveLastDateFile, file, std::fstream::in) )
		return "";

	if( ! std::getline (file,line) )
		return "";

	file.close();
	return line;
}

void saveLastTimeSent(time_t ulTime )
{
	std::fstream file;
	std::ostringstream oss;

	if( ! OpenOrCreateFile(PathSaveLastDateFile, file, std::fstream::out) )
		return ;

	struct tm* sTm = 0;
	sTm = localtime(&ulTime);

	oss.str("");
	oss << std::setw( 2 ) << std::setfill( '0' ) << sTm->tm_hour << NAME_SEP << std::setw( 2 ) << std::setfill( '0' ) << sTm->tm_min;

	AddLineToFile(file, oss.str());
	file.close();
}

DWORD WINAPI DevIOThreadTimer(LPVOID unused)
{

	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Start DevIOThreadTimer"));

	while(!G_bclose)
	{

		if( ! SendNow )
		{
			time_t timeToSleep = getTimeToSleep(vUlTime)*1000;
			AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "DevIOThreadTimer Sleep :%i", timeToSleep));
			Sleep(timeToSleep);
		}
		else
		{
			AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Sending last mesures file"));
			SendNow = false;
		}

		EnterCriticalSection( &criticalSection );
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "EnterCriticalSection DevIOThreadTimer"));

		time_t ulTime = 0;
		time( &ulTime );

		getInstallationsInfos(site);

		std::set<Installation>::iterator it;

		for( it = site.vInstallation.begin(); it != site.vInstallation.end() ; ++it )
		{
			getEquipmentsInfos(*it);
		}

		if( constructFiles(ulTime) )
		{
			createTarGz(ulTime);
			saveLastTimeSent(ulTime);
		}

		mapInstallEquip.clear();
		site.vInstallation.clear();

		LeaveCriticalSection( &criticalSection );
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "LeaveCriticalSection DevIOThreadTimer"));
	}

	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Stop DevIOThreadTimer"));
	return 0;
}

bool getInfosFromINIFile(IN std::fstream& file)
{
	int count = 0;
	std::string line;
	std::string stringToFind;

	while ( std::getline (file,line) )
    {
		size_t found = 0;

		switch (count)
		{
		case 0:
			{	stringToFind = PARM_DIR_CSV;
				found = line.find(stringToFind);

				if( found != std::string::npos )
				{
					PathCSVDirectory = line.substr(found + stringToFind.length());
				}
				else
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : .CSV files directory parameters error"));
					return false;
				}
			}
			break;

		case 1:
			{
				stringToFind = PARM_DIR_MESURE;
				found = line.find(stringToFind);

				if( found != std::string::npos )
				{
					PathMesuresDirectory = line.substr(found + stringToFind.length());
					std::ostringstream oss;
					oss << PathMesuresDirectory << "\\" << NAME_SAVE_DATE_FILE << ".txt";
					PathSaveLastDateFile = oss.str();
				}
				else
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : mesures directory parameters error"));
					return false;
				}
			}
			break;

		case 2:
			{
				stringToFind = PARM_TIMER;
				found = line.find(stringToFind);

				if( found != std::string::npos )
				{
					line = line.substr(found+ stringToFind.length()).c_str();

					std::vector<std::string> vFields;
					tokenize(vFields, line, CSV_SEP);

					if( vFields.size() >= 1 )
					{
						for( size_t i=0; i<vFields.size(); ++i )
						{
							time_t ulTime = timeToUlTime(vFields[i]);

							if( ulTime != 0)
							{
								vUlTime.push_back(ulTime);

								if( diffUlTime2(vFields[i]) <=0 && diffUlTime2(vFields[i]) >= -(DELTA) &&  static_cast<unsigned int>(diffUlTime3(getLastTimeSent(), vFields[i])) >  DELTA)
								{
									SendNow = true;
								}
							}
						}

						std::sort(vUlTime.begin(),vUlTime.end());
					}
					else
					{
						AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : No schedule found !"));
						return false;
					}
				}
				else
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : schedules parameters error"));
					return false;
				}
			}
			break;

		default:
			{
				stringToFind = PARM_STATION;
				found = line.find(stringToFind);

				if( found != std::string::npos )
				{
					line = line.substr(found+ stringToFind.length());
					found = line.find("|");

					if( found != std::string::npos )
					{
						site.name = line.substr(0, found);
						line = line.substr(found+1);
						found = line.find("|");

						if( found != std::string::npos )
						{
							site.name = line.substr(0, found);
						}
						else
						{
							site.id = line;
						}
					}
					else
					{
						AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : No stations found !"));
						return false;
					}
				}
				else
				{
					AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read .INI file : stations parameters error"));
					return false;
				}
			}
			break;
		}

		++count;
    }

	return  true;
}

VOID DevIOValue2Text(PSZ pszValue,ULONG ulengthbuffer,USHORT usObjectType,_DEVIO_VALUE sValue)
{
CHAR pszValeur[512];
CHAR pszValeurArray[10];
USHORT usCmp;
PUSHORT pusString;
	// raz chaine ;

	memset(pszValeur,0,512);
    memset(pszValue,0,ulengthbuffer);

	if(usObjectType != DEVIO_UNSIGNIFIANT)
	{
		if(usObjectType & DEVIO_DATA_TYPE_2_DOUBLE )
		{
			// il s'agit d'une E/S soumise à une formule => le résultat est forcé au
			// format DOUBLE
			sprintf(pszValeur,"%.20g",sValue.d);
		}
		else
		{
			switch(usObjectType)
			{
			case DEVIO_SERVER:
				strcpy(pszValeur,"Server");
				break;
			case DEVIO_CHANNEL_INTERFACE:
				strcpy(pszValeur,"ChannelInterface");
				break;
			case DEVIO_CHANNEL_PARAMETERS:
				strcpy(pszValeur,"ChannelParameters");
				break;
			case DEVIO_BOARD:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_CHANNEL:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_EQUIPMENT_INTERFACE:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_EQUIPMENT:
				// a t'on un buffer
				if(( sValue.sBuffer.pvData ) && (sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR )
				&& ( sValue.sBuffer.usLength > 0 ) && ( sValue.sBuffer.usLength <= 511 )) // secu supplementaire a cause des memset pas faits
				{
					memset(pszValeur,0,255);
					memcpy(pszValeur,sValue.sBuffer.pvData,min(sValue.sBuffer.usLength,511));
				}
				else
					sprintf(pszValeur,"%u",sValue.us);
				break;

			case DEVIO_BLOC:
				sprintf(pszValeur,"%u",sValue.us);
				break;
			case DEVIO_DATA_BOOL:
				sprintf(pszValeur,"%u",sValue.b);
				break;
			case DEVIO_DATA_BYTE:
				sprintf(pszValeur,"%u",sValue.by);
				break;
			case DEVIO_DATA_UCHAR:
				sprintf(pszValeur,"%c",sValue.c);
				
				break;
			case DEVIO_DATA_CHAR:
				sprintf(pszValeur,"%c",sValue.c);
				
				break;
			case DEVIO_DATA_USHORT:
				sprintf(pszValeur,"%hu",sValue.us);
				break;
			case DEVIO_DATA_SHORT:
				sprintf(pszValeur,"%hi",sValue.s);
				break;
			case DEVIO_DATA_UINT:
				sprintf(pszValeur,"%u",sValue.ui);
				break;
			case DEVIO_DATA_INT:
				sprintf(pszValeur,"%i",sValue.i);
				break;
			case DEVIO_DATA_ULONG:
				sprintf(pszValeur,"%lu",sValue.ul);
				break;
			case DEVIO_DATA_LONG:
				sprintf(pszValeur,"%li",sValue.l);
				break;
			case DEVIO_DATA_FLOAT:
				sprintf(pszValeur,"%.20g",sValue.f);
				break;
			case DEVIO_DATA_DOUBLE:
				sprintf(pszValeur,"%.20g",sValue.d);
				break;
			case DEVIO_DATA_DAY_TIME:
				sprintf(pszValeur,"DayTime");
				break;
			case DEVIO_DATA_STRUCTURE:
				sprintf(pszValeur,"structure <%u><%u>	",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
				{
					if((strlen(pszValeur) + sizeof(pszValeurArray) ) < 512)
					{
						// encore de la place...creer l'affichage de l avaleur de cet octet
						sprintf(pszValeurArray,"<%02x>",
							((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
						// ajouter la valeur
						strcat(pszValeur,pszValeurArray);
					}
				}
				break;
			case DEVIO_DATA_ARRAY:
				if(	(sValue.sBuffer.usObjectType == DEVIO_DATA_BYTE)||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR)||
					(sValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)	)
				{
					memset(pszValeur,0,255);
					memcpy(pszValeur,sValue.sBuffer.pvData,min(sValue.sBuffer.usLength,511));
				}
				else
				{
					sprintf(pszValeur,"ARRAY <%u><%u>",
							sValue.sBuffer.usLengthMax,sValue.sBuffer.usLength);

					for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength ; usCmp++)
					{
						if((strlen(pszValeur) + sizeof(pszValeurArray) ) < 512)
						{
							// encore de la place...creer l'affichage de l avaleur de cet octet
							sprintf(pszValeurArray,"<%02x>",
								((PBYTE)(sValue.sBuffer.pvData))[usCmp]);
							// ajouter la valeur
							strcat(pszValeur,pszValeurArray);
						}
					}
					break;

				}
				break;
			case DEVIO_DATA_STRING:
				pusString = (PUSHORT) sValue.sBuffer.pvData;
				for(usCmp = 0 ; usCmp < sValue.sBuffer.usLength/2 ; usCmp++)
				{
					pszValeur[usCmp]= (CHAR) pusString[usCmp];
				}
				break;

			case DEVIO_DATA_COUNTER:
				strcpy(pszValeur,"Counter");
				break;

			case DEVIO_DATA_CHRONOMETER:
				strcpy(pszValeur,"Chronometer");
				break;
			case DEVIO_DATA_HISTORICAL:
				sprintf(pszValeur,"?Historical");
				break;
			case DEVIO_DATA_HISTORICALS_RECORDS:	
				//sprintf(pszValeur,"?HistoricalRecords");
				// lorsque le type de donnee issu d'un historique n'est pas connu,
				// on se permet de recuperer la valeur passee sous forme de double
				sprintf(pszValeur,"%e",sValue.d);
				break;
			case DEVIO_DATA_FILE:
				sprintf(pszValeur,"?File");
				break;
			case DEVIO_DATA_PHYSICAL:
				sprintf(pszValeur,"%e",sValue.d);
				break;
			case DEVIO_DATA_LOGICAL:
			case DEVIO_DATA_ALARM:
				sprintf(pszValeur,"%u",sValue.b);
				break;
			default:
				sprintf(pszValeur,"<?ObjectType:%u ",usObjectType);
				break;
			}
		}
	}
	else
	{
		sprintf(pszValeur,"?ObjectType:%u ",usObjectType);
	}

	if(pszValue)
		memcpy(pszValue,pszValeur,min(strlen(pszValeur),ulengthbuffer));
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin,
											 PSZ pszDevIOPathFileDvo,
											 PSZ pcArguments)
{
	USHORT		usError = DEVIO_OK;
	time_t	lTime = 0;
	std::stringstream oss;
	HANDLE  hDevIOThread = 0;
	DWORD	dwDevIOThreadID = 0;
	
	time( &lTime );

	PathBin = pszDevIOPathFileBin;
	PathDbBin = pszDevIOPathFileDvo;

	size_t found = PathBin.rfind("\\");

	if( found == std::string::npos )
		return DEVIO_NO_OK;

	PathLogDirectory = PathBin.substr(0, found);

	oss << PathLogDirectory << "\\log\\" << NAME_ARCHIVE << GetTimeText(lTime) << ".log";

	PathLogFile = oss.str();

	if( ! OpenOrCreateFile(PathLogFile, logFile) )
		return DEVIO_NO_OK;

	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Log File Created"));

	oss.str("");
	oss << PathBin << "\\" << NAME_ARCHIVE << ".ini";
	PathINIFile = oss.str();

	if( ! OpenOrCreateFile(PathINIFile, INIFile, std::fstream::in) )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read File <%s> Failed", PathINIFile.c_str()));
		return DEVIO_NO_OK;
	}

	if( ! getInfosFromINIFile(INIFile) )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Read Parametres from <%s> Error", PathINIFile.c_str()));
		return DEVIO_NO_OK;
	}

	/*oss.str("");
	oss << "File " << PathINIFile << " Read Parameters : " << PARM_DIR_CSV  << PathCSVDirectory << " " << PARM_DIR_MESURE << PathMesuresDirectory <<  " " << "Name_Station=" << site.name << " "  << "Code_Station=" << site.id ;
	AddLineToFile(logFile, oss.str());*/

	oss.str("");
	oss << PathMesuresDirectory << "\\" << NAME_MESURES_FILE << ".csv";
	PathMesuresFile = oss.str();

	getInfosPending();

	InitializeCriticalSection(&criticalSection);

	hDevIOThread = DevIOCreateThread( (LPSECURITY_ATTRIBUTES) NULL,
									0, 
									DevIOThreadTimer,
									NULL,				// paramètres du thread
									0,	
									&dwDevIOThreadID);
	return (usError);
}



/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
	USHORT		usError = DEVIO_OK;
	G_bclose = TRUE;
	CloseFile(MesuresFile);
	CloseFile(logFile);
	return usError;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
											   _DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sPhysicalValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters,
											 USHORT usTypeRecord)
{

	if( pszName == NULL )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "No data name !"));
		return DEVIO_OK;
	}

	if( pszName[0] == '\0' )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Bad data name !"));
		return DEVIO_OK;
	}

	if( usType == DEVIO_DATA_ARRAY || usType == DEVIO_DATA_STRING )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Bad data type bad ! : %i", usType));
		return DEVIO_OK;
	}

	CHAR textValue[DEVIO_LEN_ARCHIVE_VALUE_ASCII+1];
	std::ostringstream oss, oss2;
	std::string prefix;
	time_t ulTime = sDevioTime.ulTimeT;
	std::map< std::string,  std::set<DataInfos> >::iterator it;
	std::string Name = pszName;

	size_t found1 = Name.find(NAME_SEP);
	size_t found2 = Name.rfind(NAME_SEP);

	if( found1 == std::string::npos ||  found2 == std::string::npos || found1 == found2)
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Bad data name format !: %s", Name.c_str()));
		return DEVIO_NO_OK;
	}

//	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Data : %s", Name.c_str()));

	std::string EquipName	= Name.substr(0, found1);
	std::string BlockName	= Name.substr(found1 + 1, found2 - found1 - 1); 
	std::string DataName	= Name.substr(found2 + 1);

	found2  = BlockName.find("_");

	if( found2 != std::string::npos &&  BlockName.at(0) == 'B')
		BlockName = BlockName.substr(found2 +1);


	found2  = DataName.find("_");

	if( found2 != std::string::npos &&  DataName.at(0) == 'B' )
	{
		prefix = DataName.substr(0, found2);
		DataName = DataName.substr(found2 +1);
		DataName += "_";
		DataName += prefix;
	}


	DevIOValue2Text(textValue,DEVIO_LEN_ARCHIVE_VALUE_ASCII+1,usType,sPhysicalValue);

	EnterCriticalSection( &criticalSection );
//	AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "EnterCriticalSection DevIOArchivesDBRecord"));

	vInstallationPending.insert(EquipName);

	oss2 << EquipName << NAME_SEP << BlockName << NAME_SEP << DataName;
	DataInfos dataInfos(EquipName, BlockName, DataName);
	it = mapInstallEquip.find(EquipName);
				
	if( it != mapInstallEquip.end() )
	{
		it->second.insert(dataInfos);
	}
	else
	{
		std::set<DataInfos> vDataInfos;
		vDataInfos.insert(dataInfos);
		mapInstallEquip[EquipName] = vDataInfos;
	}

	oss.str("");
	oss << EquipName << NAME_SEP << BlockName << NAME_SEP << DataName 
		<< CSV_SEP
		<< GetTimeText(ulTime) 
		<< CSV_SEP
		<< textValue;

	if( ! OpenOrCreateFile(PathMesuresFile, MesuresFile) )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Failed to create Mesures file <%s>", PathMesuresFile.c_str()));
		LeaveCriticalSection( &criticalSection );
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "LeaveCriticalSection DevIOArchivesDBRecord"));
		return DEVIO_NO_OK;
	}

	if( ! AddLineToFile( MesuresFile, oss.str()) )
	{
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "Failed to add data in Mesures file <%s>", PathMesuresFile.c_str()));
		MesuresFile.close();
		LeaveCriticalSection( &criticalSection );
		AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "LeaveCriticalSection DevIOArchivesDBRecord"));
		return DEVIO_NO_OK;
	}

	MesuresFile.close();
	LeaveCriticalSection( &criticalSection );
	//AddLineToLogFile(_snprintf( achLogMsg, LEN_LOG_MSG, "LeaveCriticalSection DevIOArchivesDBRecord"));
	return DEVIO_OK;
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
											 ULONG ulHandle,
											 PSZ pszName,
											 PSZ pszDescription,
											 _DEVIO_VALUE sValue,
											 USHORT	usState,
											 USHORT usType,
											 PSZ pszOthersParameters)
{
USHORT					usError = DEVIO_OK;
return (usError);
}