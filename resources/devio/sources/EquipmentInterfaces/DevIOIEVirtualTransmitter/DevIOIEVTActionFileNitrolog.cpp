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

#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionFileNitrolog.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>

// boost
#include <boost/regex.hpp>

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTActionFileNitrolog class
//-----------------------------------------------------------------------------
// 
DevIOIEVTActionFileNitrolog::DevIOIEVTActionFileNitrolog( std::string nitrologFile, std::string &equipmentAdresse )
	: m_nitrologFile(nitrologFile),
	m_equipmentAdress(equipmentAdresse),
	m_active(TRUE),
	m_http(false)
{

}

DevIOIEVTActionFileNitrolog::DevIOIEVTActionFileNitrolog(std::map<std::string, std::string> query)
	: m_query(query),
	m_equipmentAdress(query["name"]),
	m_active(TRUE),
	m_http(true)
{
	std::stringstream id(query["requestId"]);
	id >> m_requestId;
}

BOOL DevIOIEVTActionFileNitrolog::active()
{
	return m_active;
}

void NitrologToTime(_DEVIO_TIME& dt)
{
	time_t ulTime = dt.ulTimeT;
	struct tm* ts = gmtime(&ulTime), t;
	if (ts != 0)
	{
		t = *ts;
		t.tm_isdst = -1; // La version 64bit ajuste l'heure si tm_isdst == 0
		ulTime = mktime(&t);
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nIllegal timestamp : %lu (corrected : %lu)") % dt.ulTimeT% ulTime;

	dt.ulTimeT = ulTime;
}

long timeZone(const std::string& tz)
{
	long offset = 0;
	const boost::regex itemTZ("([-+][0-9]{2})\\:?([0-9]{2})");
	boost::smatch what;
	if (boost::regex_match(tz, what, itemTZ))
	{
		std::string h = what[1].str();
		std::string s = what[2].str();

		if (!h.empty())
			offset = atoi(h.c_str()) * 3600;

		if (!s.empty())
		{
			if (offset < 0)
				offset -= atoi(s.c_str()) * 60;
			else
				offset += atoi(s.c_str()) * 60;
		}
	}

	return offset;
}

VOID DevIOIEVTActionFileNitrolog::start(DevIOIEVTEquipment& equipment)
{
	equipment.connected(TRUE);
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nProcess Nitrolog file: %s", m_nitrologFile.c_str());

	/*	Exemple du fichier CSV:
	Ligne 1 Timestamp;NO3-Neq;Flags;TSeq;Flags;Supply Current;Flags;Temperature;Flags
	Ligne 2	2023-07-16T23:40:00+0000;0.465; ;0.412; ;744; ;16.2
	Ligne 3 2023-07-17T11:44:00+0000;0.485; ;0.432; ;829; ;16.075
	...*/

	try
	{
		if (!readCSVFile())
		{
			m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				m_requestId,
				400, 
				"Bad request", 
				"Error while reading Nitrolog file"): renameFile(EXT_ERROR);
		}
		else
			unsolicitedSendHistory();

		m_active = FALSE;
	}
	catch (...)
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			"Error while reading Nitrolog file") : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nreadCSVFile-Nitrolog:: Erreur : %s !!") % m_nitrologFile;
		m_active = FALSE;
	}

}

///********************************* READ CSV FILE ************************************************************************
bool DevIOIEVTActionFileNitrolog::readCSVFile()
{
	// NO3-Neq(float)
	// TSeq(float)
	// Supply Current(int)
	// Temperature(float)

	std::stringstream fileImport;
	if(m_http)
		fileImport << m_query["content"].c_str();
	else
	{
		std::ifstream inputFile(m_nitrologFile.c_str(), std::ifstream::in);
		if (!inputFile.good())
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\nreadCSVFile-Nitrolog:: Error in: (%s)", m_nitrologFile.c_str());
			return false;
		}
		std::string content((std::istreambuf_iterator<char>(inputFile)), std::istreambuf_iterator<char>());
		fileImport << content.c_str();
	}

	size_t numLine = 0;
	std::vector<std::string> vDataName;
	std::string line;
	while (std::getline(fileImport, line))
	{
		numLine += 1;

		//	Ligne avec les noms des données 
		if (numLine == 1)
			DevIOIEVTInterface::global().tokenize(vDataName, line, ",");

		//Lignes des données 
		if (numLine >= 2)
		{
			std::vector<std::string> vData;
			if (line.back() == ',') line += ",";
			DevIOIEVTInterface::global().tokenize(vData, line, ",");
			if (vDataName.size() != vData.size())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nreadCSVFile-Nitrolog:: Size headers Error in line: (%d)") % numLine;
				return false;
			}

			// GET HISTORICAL DATA
			ULONG ulTimeT = 0;
			USHORT usMs = 0;
			for (size_t i = 0; i < vData.size(); ++i)
			{
				// timestamp
				if (i == 0)
				{
					std::string timestamp = vData[i].c_str();
					const boost::regex itemISO("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2})\\.?([0-9]{3})?([-+][0-9]{2}\\:?[0-9]{2}|Z)?");
					boost::smatch what;
					if (boost::regex_search(timestamp, what, itemISO))
					{
						struct tm t;
						t.tm_year = atoi(what[1].str().c_str()) - 1900;
						t.tm_mon = atoi(what[2].str().c_str()) - 1;
						t.tm_mday = atoi(what[3].str().c_str());
						t.tm_hour = atoi(what[4].str().c_str());
						t.tm_min = atoi(what[5].str().c_str());
						t.tm_sec = atoi(what[6].str().c_str());
						t.tm_isdst = -1;
						ulTimeT = (ULONG)mktime(&t);

						std::string utc = what[8].str();
						if (!utc.empty())
						{
							ulTimeT = (ULONG)_mkgmtime(&t);
							if (utc != "Z") ulTimeT -= timeZone(utc);
						}

						std::string ms = what[7].str();
						usMs = ms.empty() ? 0 : (USHORT)atoi(ms.c_str());
					}
				}

				// 1-NO3-Neq 2-Flags 3-Supply Current 4-Flags 5-Temperature 6-Flags
				if (i > 0)
				{
					sHistoricalData data;
					data.address = vDataName[i];
					if (data.address == "NO3-Neq" || data.address == "TSeq" || data.address == "Temperature")
						data.usObjectType = DEVIO_DATA_FLOAT;
					else if (data.address == "Supply Current")
						data.usObjectType = DEVIO_DATA_INT;
					else
						continue;

					data.value = vData[i];
					data.ulTimeT = ulTimeT;
					data.usMs = usMs;
					m_vHistoricalData.push_back(data);
					continue;
				}
			}
		}
	}

	return true;
}

///********************************* SEND HISTORY DATA ************************************************************************
void DevIOIEVTActionFileNitrolog::unsolicitedSendHistory()
{
	DEVIO_SRV_HISTORICAL histoRecord;
	_DEVIO_HISTO_RECORD sRecord;
	HANDLE historicalHandle;
	std::string callAdr = "";
	std::ostringstream oss;

	memset(&histoRecord, 0, sizeof(histoRecord));

	strcpy((PSZ)histoRecord.aucEquipmentCallAddress, callAdr.c_str());
	strcpy((PSZ)histoRecord.sHistorical.aucDirFileEquipment, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucBlocAddress, ADR_HISTO_H);
	strcpy((PSZ)histoRecord.aucEquipmentAddress, m_equipmentAdress.c_str());
	histoRecord.hEquipmentHandle = DEVIO_NO_HANDLE;
	histoRecord.hHandle = DEVIO_NO_HANDLE;

	DevIOStartHistoricalRecord(&histoRecord, &historicalHandle);

	if (historicalHandle)
	{
		if (m_vHistoricalData.size())
		{
			for (size_t i = 0; i < m_vHistoricalData.size() ; ++i)
			{
				sHistoricalData historicalData = m_vHistoricalData[i];
				memset(&sRecord, 0, sizeof(sRecord));

				strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), historicalData.address.c_str());
				strcpy((PSZ)sRecord.aucBlocAddress, ADR_HISTO_H);
				sRecord.usState = DEVIO_OK;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = historicalData.usObjectType;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(sRecord.usObjectType), sRecord.sValue);
				sRecord.usState = devioValue << historicalData.value;
				sRecord.sTime.ulTimeT = historicalData.ulTimeT;
				sRecord.sTime.usMs = historicalData.usMs;
				NitrologToTime(sRecord.sTime);
					
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
			DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);
			m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				m_requestId,
				202,
				"Accepted",
				"") : renameFile(EXT_END);
		}
		else
		{
			DevIOStopHistoricalRecord(historicalHandle, DEVIO_NO_OK);
			throw ErrorHisto("\nunsolicitedSendHistory. Erreur. VectorSize");
		}
	}
	else
	{
		DevIOStopHistoricalRecord(historicalHandle, DEVIO_NO_OK);
		throw ErrorHisto("\nunsolicitedSendHistory. Erreur. DevIOStartHistoricalRecord");
	}
}

///******************** RENAME FILE NITROLOG *********************************************************************************
void DevIOIEVTActionFileNitrolog::renameFile(std::string extension)
{
	std::string renameFile;
	renameFile = m_nitrologFile;
	renameFile.erase(m_nitrologFile.length() - strlen(EXT_BUSY));
	renameFile += extension;

	if (!MoveFileEx(m_nitrologFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg(DEVIO_SCR_RED, "\nError rename file Nitrolog: %s -> %s", m_nitrologFile.c_str(), renameFile.c_str());
	else
	{
		if (extension == EXT_END)
			DevIOScreenMsg(DEVIO_SCR_GREEN, "\nRename file Nitrolog: %s -> %s", m_nitrologFile.c_str(), renameFile.c_str());
		else
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\nRename file Nitrolog: %s -> %s", m_nitrologFile.c_str(), renameFile.c_str());
	}
}

// ************************ PRCESS EVENT ***************************************
VOID DevIOIEVTActionFileNitrolog::processEvent(DevIOIEVTEquipment& equipment)
{
	if (equipment.getNumFile() < 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n NumFile Incorrect !!!!!!!! ");
	}
	m_active = FALSE;
}
}}