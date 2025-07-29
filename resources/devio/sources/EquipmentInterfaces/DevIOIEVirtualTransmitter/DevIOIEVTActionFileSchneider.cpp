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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionFileSchneider.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>
#include <time.h>

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTActionConnect class
//-----------------------------------------------------------------------------
DevIOIEVTActionFileSchneider::DevIOIEVTActionFileSchneider(const std::string& zipFile, const std::string& csvFile, const std::string &equipmentAdresse)
	: m_active( TRUE ),
	  m_zipFile( zipFile ),
	  m_csvFile( csvFile ),
	  m_equipmentAdress( equipmentAdresse)
{
}

BOOL DevIOIEVTActionFileSchneider::active()
{
	return m_active;	
}

VOID DevIOIEVTActionFileSchneider::start (DevIOIEVTEquipment & equipment )
{
	equipment.connected( TRUE );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process csv file: %s", m_csvFile.c_str());

	try
	{
		readCSVFile(m_csvFile);
		unsolicitedSendHistory();
		m_active = FALSE;
	}
	catch( DecodeError &e)
	{
		renameFile(m_csvFile, EXT_ERROR);
		renameFile(m_zipFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
		m_active =FALSE;
	}
	catch( ReadFileError &e)
	{
		renameFile(m_csvFile, EXT_ERROR);
		renameFile(m_zipFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
		m_active =FALSE;
	}
	catch( ErrorHisto &e)
	{
		renameFile(m_csvFile, EXT_ERROR);
		renameFile(m_zipFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s of File : %s") % e %m_csvFile;
		m_active =FALSE;
	}
	catch( ... )
	{
		renameFile(m_csvFile, EXT_ERROR);
		renameFile(m_zipFile, EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ProcessDecodingFile:: Erreur : %s !!") %m_csvFile;
		m_active =FALSE;
	}
}

///********************************* Send History Data ************************************************************************
void DevIOIEVTActionFileSchneider::unsolicitedSendHistory()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr="";
	std::ostringstream oss;

	memset(&histoRecord,0,sizeof(histoRecord));
	
	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str() );
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_SCHNEIDER);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_BLOC_SCHNEIDER);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, m_equipmentAdress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if(historicalHandle)
	{
		if ( m_histData.size() )
		{
			for( size_t i=0; i < m_histData.size(); ++i)
			{
				std::map<std::string, Data>::iterator it = m_histData[i].begin();

				while( it != m_histData[i].end() )
				{
					memset(&sRecord,0,sizeof(sRecord));
					strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), it->first.c_str());
					strcpy((PSZ)sRecord.aucBlocAddress,ADR_BLOC_SCHNEIDER);	
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;

					bool ok = false;

					if (!ok)
					{
						DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_LONG) );
						USHORT status = test << it->second.value;
						if (status == DEVIO_OK)
						{
							sRecord.sValue.l = test.value().l;
							sRecord.usObjectType = DEVIO_OBJECTS_INTEGER;
							sRecord.usState = DEVIO_OK;
							ok = true;
						}
					}

					if (!ok)
					{
						DevIO::kit::AutoValue test( static_cast<e_DEVIO_Objects>(DEVIO_DATA_DOUBLE) );
						USHORT status = test << it->second.value;
						if (status == DEVIO_OK)
						{
							sRecord.sValue.d = test.value().d;
							sRecord.usObjectType = DEVIO_OBJECTS_REAL;
							sRecord.usState = DEVIO_OK;
							ok = true;
						}
					}

					if(!ok)
					{
						sRecord.sValue.d = 0;
						sRecord.usObjectType = DEVIO_OBJECTS_REAL;
						sRecord.usState = DEVIO_NO_OK;
					}

					sRecord.sTime.ulTimeT = static_cast<ULONG>(it->second.ulTimeT);
					DevIOSetHistoricalRecord(historicalHandle, sRecord);
					++it;
				}
			}

			DevIOStopHistoricalRecord(historicalHandle,DEVIO_OK);
			renameFile(m_csvFile, EXT_END);
			renameFile(m_zipFile, EXT_END);
		}
		else
		{
			DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
			throw ErrorHisto("\n unsolicitedSendHistory. Error No Data");
		}
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle,DEVIO_NO_OK);
		throw ErrorHisto("\n unsolicitedSendHistory. Erreur. DevIOStartHistoricalRecord");
	}
}
//*************************** READ FILE CSV ************************************************************************
void DevIOIEVTActionFileSchneider::readCSVFile(const std::string &filePath)
{
/*	Exemple du fichier CSV:

Linge 1		Gateway Name;Gateway SN;Gateway IP Address;Gateway MAC Address;Device Name;Device Local ID;Device Type ID;Device Type Name;Logging Interval;Historical Intervals
Linge 2		ComX200_F951A8;DN15075SE000078;10.159.204.83;00:00:00:00:00:00;ATV12;Resource-3;CustomModel_2;CustomModel_2;1;22
Linge 3		
Linge 4		;;;Topic ID1;Topic ID2;Topic ID3;Topic ID4;Topic ID5;Topic ID6;Topic ID7
Linge 5		;;;;;;;;;
Linge 6	
Linge 7		Error;UTC Offset (minutes);Local Time Stamp;customId_Total drive operating time (h);customId_Estimated motor current (A);customId_Output velocity (rpm);customId_Main voltage (V);customId_Estimated motor frequency (Hz);customId_Output power monitoring (%);customId_ETA ()
Linge 8		0;0;03-03-2016 10:38:00;995;0,30000000000000004;1500;234;50;8;1079
Linge 9		0;0;03-03-2016 10:39:00;995;0,30000000000000004;1500;234;50;7;1079
Linge 10	0;0;03-03-2016 10:40:00;995;0,30000000000000004;1050;233;35;4;1079
Linge 11	0;0;03-03-2016 10:41:00;995;0,30000000000000004;1050;235;35;5;1079
Linge 12	0;0;03-03-2016 10:42:00;995;0,30000000000000004;1050;234;35;5;1079
Linge 13	0;0;03-03-2016 10:43:00;995;0;0;235;0;0;51
Linge 14	0;0;03-03-2016 10:44:00;995;0;0;234;0;0;51
Linge 15	0;0;03-03-2016 10:45:00;995;0;0;235;0;0;51 */

	size_t numLine = 0;
	std::vector<std::string> vTopicId;
	std::vector<std::string> vDataAddress;

	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Read CSV file: %s", filePath.c_str());
	std::ifstream inputFile( filePath.c_str(),std::ifstream::in);
	
	if( inputFile.good() )
	{
		while (inputFile.good() )
		{
			std::string line;
			std::getline(inputFile, line);
			numLine += 1;

			if (!inputFile.good())
				return;

			// Ligne des Topic Ids
			if( numLine == 7 )
			{
				std::replace(line.begin(), line.end(), ' ', '_');
				DevIOIEVTInterface::global().tokenize( vTopicId, line, ";" );
				for( size_t i=0; i<vTopicId.size(); ++i )
				{
					std::string sName = vTopicId[i];

					size_t found = sName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_");

					while(found != std::string::npos)
					{
						sName.replace(found,1,"_");
						found = sName.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_");
					}

					sName.erase(0, sName.find_first_not_of('_')); //Supprimer les "_" du début
					sName.erase(sName.find_last_not_of('_')+1);  // Supprimer les "_" de la fin
					vDataAddress.push_back(sName);
				}
			}

			//Lignes des historiques 
			if( numLine >= 8 )
			{
				std::map<std::string, Data> mapData;
				std::vector<std::string> vFields;
				DevIOIEVTInterface::global().tokenize( vFields, line, ";" );
				getData(vDataAddress, vFields, mapData);
				m_histData.push_back(mapData);
			}
		}
	}
	else
		throw ReadFileError("\n Read CSV file Error in: (%s)") % filePath.c_str();

}

time_t DevIOIEVTActionFileSchneider::dateToTime(IN const std::string &date, IN int localOffset)
{
	// Format	: dd-mm-yy hh:mm:ss 
	// Exemple	: 03-03-2016 10:38:00

	if( date.length() != 19 )
		throw DecodeError("\n Unknown date format in : (%s)") % m_csvFile.c_str();

	int year, month, day, hh, mm, ss;
	struct tm when = {0};
	struct tm gm = {0};
	time_t ulTime = 0;
	int offset = 0;

	sscanf(date.c_str(), "%d-%d-%d %d:%d:%d", &day, &month, &year, &hh, &mm, &ss);

	when.tm_year = year -1900;
	when.tm_mon = month-1;
	when.tm_mday = day;
	when.tm_hour = hh;
	when.tm_min = mm;
	when.tm_sec = ss;

	TIME_ZONE_INFORMATION timeZoneInfos;
	GetTimeZoneInformation(&timeZoneInfos);


	ulTime = mktime(&when) - localOffset*60 - timeZoneInfos.Bias*60;
	return ulTime;
}


void DevIOIEVTActionFileSchneider::getData(IN const std::vector<std::string>& vTopicId, IN const std::vector<std::string>& Fields, OUT std::map<std::string, Data>& mapData)
{
	if( vTopicId.size() != Fields.size() )
		throw DecodeError("\n Size headers Error in : (%s)") % m_csvFile.c_str();

	USHORT Error = 0;;
	time_t ulTimeT = 0;
	int offset = 0;

	for( size_t i = 0; i<vTopicId.size(); ++i )
	{
		//colonne du code d'erreur
		if( i == 0 )
		{
			if(!StringToValue<USHORT>(Fields[i].c_str(), Error) )
				throw DecodeError("\n Impossible to get Error header in : (%s)") % m_csvFile.c_str();
		}

		// colonne de l'offset de la date
		if( i == 1 )
		{
			if(!StringToValue<int>(Fields[i].c_str(), offset) )
				throw DecodeError("\n Impossible to get Offset header in : (%s)") % m_csvFile.c_str();
		}

		// colonne de la date dd-mm-yy hh:mm:ss 
		if( i == 2 )
		{
			ulTimeT = dateToTime(Fields[i], offset);
		}
		
		// colonnes des valeurs
		if( i >= 3 )
		{
			Data data;
			data.error = Error;
			data.ulTimeT = ulTimeT;
			data.address = vTopicId[i];
			data.value = Fields[i];
			std::replace(data.value.begin(), data.value.end(), ',', '.'); // Remplacer les "," par des "." Exemple : 12,6 ---> 12.6
			mapData.insert(std::pair<std::string, Data>(vTopicId[i], data));
		}
	}
}

void DevIOIEVTActionFileSchneider::renameFile(const std::string &pathFile, std::string extension)
{
	std::string renameFile;
	renameFile = pathFile;
	renameFile.erase( pathFile.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(pathFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
	else
	{
		if( extension == EXT_END )
			DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
		else
			DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Rename file: %s -> %s", pathFile.c_str(), renameFile.c_str() );
	}
}

// ************************ PRCESS EVENT ***************************************
VOID DevIOIEVTActionFileSchneider::processEvent( DevIOIEVTEquipment & equipment )
{
	m_active = FALSE;
}

}}