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

#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionFileCasip.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTime.h"
#include <DevIoKitValue.h>

// boost
#include <boost/regex.hpp>

namespace DevIO {namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTActionFileCasip class
//-----------------------------------------------------------------------------
// 
DevIOIEVTActionFileCasip::DevIOIEVTActionFileCasip(const std::string& casipFile, const std::string& equipmentAdresse)
	: m_casipFile(casipFile)
	, m_equipmentAddress(equipmentAdresse)
	, m_active(TRUE)
	, m_http(false)
	, m_noDataFound(true)
{

}

DevIOIEVTActionFileCasip::DevIOIEVTActionFileCasip(std::map<std::string, std::string> query)
	: m_query(query)
	, m_casipFile(query["name"])
	, m_equipmentAddress(query["name"])
	, m_active(TRUE)
	, m_http(true)
	, m_noDataFound(true)
{
	std::stringstream id(query["requestId"]);
	id >> m_requestId;
}

void CasipToTime(_DEVIO_TIME& dt)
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

short int16(byte buffer0, byte buffer1)
{
	union
	{
		short s;
		BYTE bytes[2];
	} u;

	// little endian
	u.bytes[0] = buffer0;
	u.bytes[1] = buffer1;

	return u.s;
}

int int32(byte buffer0, byte buffer1, byte buffer2, byte buffer3)
{
	union
	{
		int i;
		BYTE bytes[4];
	} u;

	// little endian
	u.bytes[0] = buffer0;
	u.bytes[1] = buffer1;
	u.bytes[2] = buffer2;
	u.bytes[3] = buffer3;

	return u.i;
}

double dbl(byte buffer0, byte buffer1, byte buffer2, byte buffer3,
	byte buffer4, byte buffer5, byte buffer6, byte buffer7)
{
	union
	{
		double d;
		BYTE bytes[8];
	} u;

	// little endian
	u.bytes[0] = buffer0;
	u.bytes[1] = buffer1;
	u.bytes[2] = buffer2;
	u.bytes[3] = buffer3;
	u.bytes[4] = buffer4;
	u.bytes[5] = buffer5;
	u.bytes[6] = buffer6;
	u.bytes[7] = buffer7;

	return u.d;
}

BOOL DevIOIEVTActionFileCasip::active()
{
	return m_active;
}

VOID DevIOIEVTActionFileCasip::start(DevIOIEVTEquipment& equipment)
{
	equipment.connected(TRUE);
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\nProcess Casip file: %s", m_casipFile.c_str());

	// 01 20 20 20 01 20 48 CD BD 67 01 20 20 20 20 20 20 20 F0 3F FF -> 21 octets - int32(address) - int16(stats) -int32(date) - int16(ms) -double(value) - const 0xFF
	// 01 20 20 20 01 20 48 CD BD 67 1A 20 20 20 20 20 20 20 F0 3F FF 
	// 01 20 20 20 01 20 48 CD BD 67 36 20 20 20 20 20 20 20 F0 3F FF 
	// 02 20 20 20 01 20 48 CD BD 67 02 20 20 20 20 20 20 20 F0 3F FF 
	// 02 20 20 20 01 20 49 CD BD 67 02 20 29 5C 8F C2 F5 28 F0 3F FF
	// 02 20 20 20 01 20 49 CD BD 67 03 20 52 B8 1E 2026 EB 51 20 40 FF

	try
	{
		std::vector<uint8_t> contents;
		if (m_http)
		{
			std::string cont = m_query["content"];
			contents.reserve(cont.size());
			std::transform(std::begin(cont), std::end(cont), std::back_inserter(contents), [](char c) {
				return uint8_t(c);
				});
		}
		else
		{
			std::ifstream file(m_casipFile.c_str(), std::ifstream::in | std::ios::binary);
			if (!file.good())
			{
				m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
					m_requestId,
					400,
					"Bad request",
					"Error while reading Casip file") : renameFile(EXT_ERROR);
				DevIOScreenMsg(DEVIO_SCR_RED, "\nread Casip file:: Error in: (%s)", m_casipFile.c_str());
				m_active = FALSE;
				return;
			}

			//Data
			contents.assign((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
			file.close();
		}

		size_t pos = 0;
		while (pos + 1 < contents.size())
		{
			sData sdata = {};
			if (pos + 4 <= contents.size())
			{// 1 - int32 : numéro unique de la variable 

				sdata.address = int32(contents[pos], contents[pos + 1], contents[pos + 2], contents[pos + 3]);
				pos += 4;
			}
			if (pos + 2 <= contents.size())
			{// 2 - int16 : etat de la mesure (1=ok, autre valeur = non ok)

				short status = int16(contents[pos], contents[pos + 1]);
				sdata.usStatus = status == 1 ? DEVIO_OK : DEVIO_NO_OK;
				pos += 2;
			}
			if (pos + 4 <= contents.size())
			{// 3 - int32 : date (format timestamp unix, nombre de secondes depuis le 01/01/1970 0:00UTC)

				sdata.ulTimeT = (unsigned long)int32(contents[pos], contents[pos + 1], contents[pos + 2], contents[pos + 3]);
				pos += 4;
			}
			if (pos + 2 <= contents.size())
			{// 4 - int16 : nombre de millisecondes (à ajouter à la colonne précédente)

				sdata.usMs = int16(contents[pos], contents[pos + 1]);
				pos += 2;
			}
			if (pos + 8 <= contents.size())
			{// 5 - double : valeur

				sdata.value = dbl(contents[pos], contents[pos + 1], contents[pos + 2], contents[pos + 3],
					contents[pos + 4], contents[pos + 5], contents[pos + 6], contents[pos + 7]);
				pos += 8;
			}
			pos += 1; // 0xFF

			auto it = m_mapOfData.find(sdata.address);
			if (it != m_mapOfData.end())
				it->second.push_back(sdata);
			else
			{
				std::vector<sData> listOfData;
				listOfData.push_back(sdata);
				m_mapOfData.insert(std::make_pair(sdata.address, listOfData));
			}
		}

		while (m_mapOfData.size())
			unsolicitedSend();

		if(m_noDataFound)
		{
			m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
				m_requestId,
				400,
				"Bad request",
				"Error while reading Casip file") : renameFile(EXT_ERROR);
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nread Casip file :: Erreur. data size : %s !!") % m_casipFile;
			m_active = FALSE;
		}
	}
	catch (...)
	{
		m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
			m_requestId,
			400,
			"Bad request",
			"Error while reading Casip file") : renameFile(EXT_ERROR);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nread Casip file :: Erreur : %s !!") % m_casipFile;
		m_active = FALSE;
	}

	m_http ? DevIOIEVTInterface::global().pHttpFileImportApi->httpResponse(
		m_requestId,
		202,
		"Accepted",
		"") : renameFile(EXT_END);
	m_active = FALSE;
}
//************************ SEND UNSOL DATA *********************************************************************
void DevIOIEVTActionFileCasip::unsolicitedSend()
{
	ULONG usLen = static_cast<unsigned long>(sizeof(DEVIO_SRV_READ) + (m_mapOfData.size() - 1) * sizeof(DEVIO_SRV_OBJECT));
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = (unsigned short)m_mapOfData.size();
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "DATA");

	unsigned short usCmp = 0;
	for (auto it = m_mapOfData.begin() ; it!= m_mapOfData.end();)
	{
		std::ostringstream oss;
		oss << it->first;
		strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), oss.str().c_str());

		std::vector<sData> data = it->second;
		pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
		pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
		pSrvRead->sObject[usCmp].sValue.d = data.front().value;
		pSrvRead->sObject[usCmp].sTime.ulTimeT = data.front().ulTimeT;
		pSrvRead->sObject[usCmp].sTime.usMs = data.front().usMs;
		pSrvRead->sObject[usCmp].usState = data.front().usStatus;

		++usCmp;
		it->second.erase(it->second.begin());
		if (it->second.empty())
			it = m_mapOfData.erase(it);
		else
			++it;
	}

	DevIOReqSendL((PSZ)DevIOIEVTInterface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		usLen,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	if (m_noDataFound) m_noDataFound = false;
}
///******************** RENAME FILE CASIP *********************************************************************************
void DevIOIEVTActionFileCasip::renameFile(std::string extension)
{
	std::string renameFile = m_casipFile;
	renameFile.erase(m_casipFile.length() - strlen(EXT_BUSY));
	renameFile += extension;

	if (!MoveFileEx(m_casipFile.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg(DEVIO_SCR_RED, "\nError rename file casip: %s -> %s", m_casipFile.c_str(), renameFile.c_str());
	else
	{
		if (extension == EXT_END)
			DevIOScreenMsg(DEVIO_SCR_GREEN, "\nRename file casip: %s -> %s", m_casipFile.c_str(), renameFile.c_str());
		else
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\nRename file casip: %s -> %s", m_casipFile.c_str(), renameFile.c_str());
	}
}

// ************************ PRCESS EVENT ***************************************
VOID DevIOIEVTActionFileCasip::processEvent(DevIOIEVTEquipment& equipment)
{
	m_active = FALSE;
}
}}