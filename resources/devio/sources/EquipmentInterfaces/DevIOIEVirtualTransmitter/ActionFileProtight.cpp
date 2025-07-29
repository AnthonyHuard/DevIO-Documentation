//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 )
#endif

#include "DevIOIEVTInterface.h"
#include "ActionFileProtight.h"
#include "DevIOIEVTEquipments.h"
#include "DevIOKitTrace.h"
#include "DevIOKitXmlTimeZone.h"
#include "DevIOKitMemory.h"
#include "DevIOKitValue.h"
#include "DevIOIEVT.h"

#include <boost/regex.hpp>

namespace DevIO { namespace IEVT {

ActionFileProtight::ActionFileProtight( const std::string& ijinusFile, const std::string &equipmentAddress )
	: m_file( ijinusFile )
	, m_equipmentAddress( equipmentAddress )
	, m_active( TRUE )
{
	time_t now = time(NULL);

	struct tm *utc = gmtime(&now);
	utc->tm_isdst = -1;
	time_t utcTime = mktime(utc);

	struct tm *locTime = localtime(&now);
	locTime->tm_isdst = -1;
	time_t local = mktime(locTime);

	m_localTimeOffsetSeconds = local - utcTime;
}

BOOL ActionFileProtight::active()
{
	return m_active;	
}

void ActionFileProtight::renameFile(const std::string& file, const std::string& extension)
{
	std::string renameFile;
	renameFile = file;
	renameFile.erase( file.length() - strlen( EXT_BUSY ));
	renameFile += extension;

	if(!MoveFileEx(file.c_str(), renameFile.c_str(), MOVEFILE_REPLACE_EXISTING))
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Error rename file Protight: %s -> %s", file.c_str(), renameFile.c_str() );
	else if( extension == EXT_END )
		DevIOScreenMsg( DEVIO_SCR_GREEN, "\n Rename file Protight: %s -> %s", file.c_str(), renameFile.c_str() );
	else
		DevIOScreenMsg( DEVIO_SCR_YELLOW, "\n Rename file Protight: %s -> %s", file.c_str(), renameFile.c_str() );
}

VOID ActionFileProtight::start(DevIOIEVTEquipment & equipment)
{
	equipment.connected( TRUE );
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n Process Protight file: %s", m_file.c_str());

	xmlDocPtr pXmlDoc = xmlReadFile( m_file.c_str(), NULL, 1 );
	if( pXmlDoc )
	{
		xmlNode *pXmlRootNode = xmlDocGetRootElement( pXmlDoc );
		if( pXmlRootNode && DevIOIEVTInterface::global().vtType() == VTTYPE_PROTIGHT )
			xmlParseProtight( equipment, pXmlRootNode );
		else if( pXmlRootNode && DevIOIEVTInterface::global().vtType() == VTTYPE_PROTIGHT2 )
		{
			if (pXmlRootNode->type != XML_ELEMENT_NODE || pXmlRootNode->name != DevIO::kit::isolat1ToUTF8( "Responses" ))
			{
				renameFile(EXT_ERROR);
				m_active = false;
				return;
			}
			std::string machine, area;
			xmlNode *psNode;
			for( psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next )
			{
				if (psNode->type != XML_ELEMENT_NODE)
					continue;

				if (_stricmp((PSZ)psNode->name, "StationName") == 0)
					machine = (PSZ)xmlNodeGetContent(psNode);
				else if (_stricmp((PSZ)psNode->name, "Area") == 0)
					area = (PSZ)xmlNodeGetContent(psNode);
			}
			for( psNode = pXmlRootNode->children; psNode != 0; psNode = psNode->next )
			{
				if (psNode->type != XML_ELEMENT_NODE || _stricmp((PSZ)psNode->name, "TightResponse") != 0)
					continue;
				xmlParseProtight2( equipment, psNode, machine, area );
			}
		}
		else
			DevIOScreenMsg( DEVIO_SCR_RED, "\n Error XML Get Root Element in file: %s", m_file.c_str() );
	}
	renameFile(EXT_END);
	m_active = false;
}

VOID ActionFileProtight::processEvent( DevIOIEVTEquipment & equipment )
{
	if(equipment.getNumFile() < 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n NumFile Incorrect !!!!!!!! ");
	}
	m_active =FALSE;
}

USHORT ActionFileProtight::xmlParseProtight(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionFileProtight::xmlParseProtight(%s)", equipment.equipmentAddress().c_str() );
	USHORT usError = DEVIO_NO_OK;
	if (pXmlNode->type != XML_ELEMENT_NODE || pXmlNode->name != DevIO::kit::isolat1ToUTF8( "TighteningJobResults" ))
		return DEVIO_NO_OK;

	xmlNodePtr tighteningResultNode = 0;
	std::string jobName;

	for( xmlNode *psNode = pXmlNode->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (_stricmp((PSZ)psNode->name, "Area") == 0)
		{
			jobName = (PSZ)xmlNodeGetContent(psNode);
			continue;
		}

		if (_stricmp((PSZ)psNode->name, "tighteningresult") == 0)
		{
			tighteningResultNode = psNode;
			continue;
		}
	}

	xmlChar* propFinished = xmlGetProp(pXmlNode, BAD_CAST "Finished");
	xmlChar* propTighteningResultFileName = xmlGetProp(pXmlNode, BAD_CAST "TighteningResultFileName");
	xmlChar* propTimeStampStart = xmlGetProp(pXmlNode, BAD_CAST "TimeStampStart");
	xmlChar* propTimeStampStop = xmlGetProp(pXmlNode, BAD_CAST "TimeStampStop");

	sendDataTighteningJobResults(jobName, propFinished, propTighteningResultFileName, propTimeStampStart, propTimeStampStop);

	if (propFinished) { xmlFree(propFinished); }
	if (propTighteningResultFileName) { xmlFree(propTighteningResultFileName); }
	if (propTimeStampStart) { xmlFree(propTimeStampStart); }
	if (propTimeStampStop) { xmlFree(propTimeStampStop); }

	if (tighteningResultNode != 0)
		xmlParseProtightTighteningResult(equipment, tighteningResultNode);

	return usError;
}

typedef xmlChar* xmlCharPtr;
USHORT ActionFileProtight::xmlParseProtight2(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine, const std::string& area)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionFileProtight::xmlParseProtight2(%s)", equipment.equipmentAddress().c_str() );
	USHORT usError = DEVIO_NO_OK;
	if (pXmlNode->type != XML_ELEMENT_NODE || pXmlNode->name != DevIO::kit::isolat1ToUTF8( "TightResponse" ))
		return DEVIO_NO_OK;

	std::string wo, sn, datetimeStart, datetimeStop, finished, jrid;
	std::vector<xmlNodePtr> tighteningResultNodes;

	for( xmlNode *psNode = pXmlNode->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;

		if (_stricmp((PSZ)psNode->name, "Serial") == 0)
		{
			xmlCharPtr propBarcode = xmlGetProp(psNode, BAD_CAST "BarcodeSerial");
			if (propBarcode != 0)
			{
				wo = (PSZ)propBarcode;
				size_t pos;
				if ((pos = wo.find('_')) != std::string::npos)
				{
					sn = wo.substr(pos + 1);
					wo.erase(pos);
				}
				xmlFree(propBarcode);
			}

			continue;
		}

		if (_stricmp((PSZ)psNode->name, "DateTimeStart") == 0)
		{
			datetimeStart = (PSZ)xmlNodeGetContent(psNode);
			continue;
		}

		if (_stricmp((PSZ)psNode->name, "DateTimeStop") == 0)
		{
			datetimeStop = (PSZ)xmlNodeGetContent(psNode);
			continue;
		}

		if (_stricmp((PSZ)psNode->name, "Finished") == 0)
		{
			finished = (PSZ)xmlNodeGetContent(psNode);
			continue;
		}

		if (_stricmp((PSZ)psNode->name, "JobRequestId") == 0)
		{
			jrid = (PSZ)xmlNodeGetContent(psNode);
			continue;
		}

		if (_stricmp((PSZ)psNode->name, "TighteningCycleResult") == 0)
		{
			tighteningResultNodes.push_back(psNode);
			continue;
		}
	}

	sendDataTighteningJobResults2(machine, area, jrid, wo, sn, datetimeStart, datetimeStop, finished);

	for (size_t i = 0; i < tighteningResultNodes.size(); ++i)
		xmlParseProtightTighteningCycleResult(equipment, tighteningResultNodes[i], machine, area, jrid, wo, sn);

	return usError;
}

void setObjectData(DEVIO_SRV_OBJECT& object, DevIOTime now, USHORT type, const char* address, PCHAR& pvData, ULONG& ulStrLen, const char *data)
{
	strcpy((PSZ)object.aucAddress, address);
	object.sTime = now;
	object.usTypeIO = DEVIO_INPUT;
	object.usType = type;
	object.hHandle = DEVIO_NO_HANDLE;
	if (type == DEVIO_DATA_STRING)
	{
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = 500;
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;
		ulStrLen += object.sValue.sBuffer.usLengthMax;
	}
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	object.usState = devioValue << data;
}

void ActionFileProtight::sendDataTighteningJobResults(const std::string& jobName, xmlChar* propFinished, xmlChar* propTighteningResultFileName, xmlChar* propTimeStampStart, xmlChar* propTimeStampStop)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + 3 * sizeof(DEVIO_SRV_OBJECT) + 6 * 250;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 4;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), jobName.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "DATA");

	DevIOTime now = DevIOTime::now();
	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + 3 * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulStrLen = 0;
	setObjectData(pSrvRead->sObject[0], now, DEVIO_DATA_BOOL, "Finished", pvData, ulStrLen, (_stricmp((PSZ)propFinished,"true") == 0) ? "1" : "0");
	setObjectData(pSrvRead->sObject[1], now, DEVIO_DATA_STRING, "TighteningResultFileName", pvData, ulStrLen, (PSZ)propTighteningResultFileName);
	setObjectData(pSrvRead->sObject[2], now, DEVIO_DATA_STRING, "TimeStampStart", pvData, ulStrLen, (PSZ)propTimeStampStart);
	setObjectData(pSrvRead->sObject[3], now, DEVIO_DATA_STRING, "TimeStampStop", pvData, ulStrLen, (PSZ)propTimeStampStop);

	DevIOReqSendL( (PSZ) DevIOIEVTInterface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void ActionFileProtight::sendDataTighteningJobResults2(const std::string& machine, const std::string& area, const std::string& jrid, const std::string& wo, const std::string& sn, const std::string& datetimeStart, const std::string& datetimeStop, const std::string& finished)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + 6 * sizeof(DEVIO_SRV_OBJECT) + 12 * 250;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 7;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), machine.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "DATA");

	DevIOTime now = DevIOTime::now();
	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + 6 * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulStrLen = 0;
	int i = 0;
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_BOOL, "Finished", pvData, ulStrLen, (_stricmp(finished.c_str(),"true") == 0) ? "1" : "0");
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "Area", pvData, ulStrLen, area.c_str());
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "JobRequestId", pvData, ulStrLen, jrid.c_str());
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "WorkOrder", pvData, ulStrLen, wo.c_str());
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "SerialNumber", pvData, ulStrLen, sn.c_str());
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "TimeStampStart", pvData, ulStrLen, datetimeStart.c_str());
	setObjectData(pSrvRead->sObject[i++], now, DEVIO_DATA_STRING, "TimeStampStop", pvData, ulStrLen, datetimeStop.c_str());

	DevIOReqSendL( (PSZ) DevIOIEVTInterface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

USHORT ActionFileProtight::xmlParseProtightTighteningResult(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode)
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nActionFileProtight::xmlParseProtightTighteningResult(%s)", equipment.equipmentAddress().c_str() );
	if (pXmlNode->type != XML_ELEMENT_NODE || pXmlNode->name != DevIO::kit::isolat1ToUTF8( "tighteningresult" ))
		return DEVIO_NO_OK;

	for( xmlNode *psNode = pXmlNode->children; psNode != 0; psNode = psNode->next )
	{
		if (psNode->type != XML_ELEMENT_NODE || _stricmp((PSZ)psNode->name, "TighteningCycleResult") != 0)
			continue;

		xmlParseProtightTighteningCycleResult(equipment, psNode);
	}

	return DEVIO_OK;
}

VOID ActionFileProtight::convertTimestamp( const char* horo, DevIOTime& time)
{
static boost::regex reODBC("([0-9]{4})-((?:0[1-9])|(?:1[0-2]))-((?:0[1-9])|(?:[12][0-9])|(?:3[01]))T((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])(?:\\.[0-9]+)?(?:([+-][0-9][0-9]):([0-9][0-9]))?");
static int sIdxODBC[] = {0,1,2,3,4,5,6,7,8};
static boost::regex reFr("((?:0[1-9])|(?:[12][0-9])|(?:3[01]))/((?:0[1-9])|(?:1[0-2]))/([0-9]{4}) ((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])(?:\\.[0-9]{3})?");
static int sIdxFr[] = {0,3,2,1,4,5,6,0,0};

	int *sIdx = 0;
	boost::cmatch what;
	if (boost::regex_match(horo,what,reODBC))
		sIdx = sIdxODBC;
	else if (boost::regex_match(horo,what,reFr))
		sIdx = sIdxFr;

	if (sIdx != 0)
	{
		struct tm sTime;
		::memset( &sTime, 0, sizeof( sTime ));
		sTime.tm_mday = atoi(what.str(sIdx[3]).c_str());
		sTime.tm_mon  = atoi(what.str(sIdx[2]).c_str()) - 1;
		sTime.tm_year = atoi(what.str(sIdx[1]).c_str()) - 1900;
		sTime.tm_hour = atoi(what.str(sIdx[4]).c_str());
		sTime.tm_min  = atoi(what.str(sIdx[5]).c_str());
		sTime.tm_sec  = atoi(what.str(sIdx[6]).c_str());
		sTime.tm_isdst = -1;

		if (sIdx[7] != 0 && sIdx[8] != 0 && what.length(sIdx[7]) != 0 && what.length(sIdx[8]) != 0 )
		{
			/*
			int localTimeOffsetSeconds = (atoi(what.str(sIdx[7]).c_str()) * 3600);
			if (localTimeOffsetSeconds < 0)
				localTimeOffsetSeconds -= (atoi(what.str(sIdx[8]).c_str()) * 60);
			else
				localTimeOffsetSeconds += (atoi(what.str(sIdx[8]).c_str()) * 60);
				*/
			time.ulTimeT = mktime(&sTime) /* + localTimeOffsetSeconds */;
		}
		else
			time.ulTimeT = mktime(&sTime) + m_localTimeOffsetSeconds;
	}
}

USHORT ActionFileProtight::xmlParseProtightTighteningCycleResult(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine, const std::string& area, const std::string& jrid, const std::string& wo, const std::string& sn)
{
	xmlNodePtr psRundownResults = 0, psSpindleSerialNumber = 0, psSpindleDescription = 0;
	xmlNodePtr psNode;
	std::string spindleDescription;
	for (psNode = pXmlNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;
		if (_stricmp((PSZ)psNode->name, "SpindleDescription") == 0)
			spindleDescription = (PSZ)xmlNodeGetContent(psNode);
	}

	std::string rundownMachine = machine,
				angleTorqueResult;
	if (spindleDescription.length() != 0)
	{
		while (spindleDescription.length() > 0 && spindleDescription[spindleDescription.length()-1] == ' ')
			spindleDescription.erase(spindleDescription.length()-1);

		rundownMachine = spindleDescription;
	}

	xmlCharPtr propAngleTorqueResult = xmlGetProp(pXmlNode, BAD_CAST "AngleTorqueResult");
	if (propAngleTorqueResult != 0)
	{
		angleTorqueResult = (PSZ)propAngleTorqueResult;
		xmlFree(propAngleTorqueResult);
	}

	for (psNode = pXmlNode->children; psNode != 0; psNode = psNode->next)
	{
		if (psNode->type != XML_ELEMENT_NODE)
			continue;
		if (_stricmp((PSZ)psNode->name, "RundownResults") == 0)
			xmlParseProtightRundownResults(equipment, psNode, rundownMachine, area, jrid, wo, sn, angleTorqueResult);
	}
	return DEVIO_OK;
}

USHORT ActionFileProtight::xmlParseProtightRundownResults(DevIOIEVTEquipment & equipment, xmlNode *pXmlNode, const std::string& machine, const std::string& area, const std::string& jrid, const std::string& wo, const std::string& sn, const std::string& angleTorqueResult)
{
	xmlCharPtr 
				propTighteningId = xmlGetProp(pXmlNode, BAD_CAST "TighteningId"),
				propBoltNr = xmlGetProp(pXmlNode, BAD_CAST "BoltNr"),
				propComment = xmlGetProp(pXmlNode, BAD_CAST "Comment"),
				propFinalAngle = xmlGetProp(pXmlNode, BAD_CAST "FinalAngle"),
				propFinalTorque = xmlGetProp(pXmlNode, BAD_CAST "FinalTorque"),
				propTimeStamp = xmlGetProp(pXmlNode, BAD_CAST "TimeStamp");


	ULONG usLen = sizeof(DEVIO_SRV_READ) - sizeof(DEVIO_SRV_OBJECT);
	if (!angleTorqueResult.empty()) usLen += sizeof(DEVIO_SRV_OBJECT);
	/* if (!area.empty()) */ usLen += sizeof(DEVIO_SRV_OBJECT);
	/* if (!jrid.empty()) */ usLen += sizeof(DEVIO_SRV_OBJECT);
	/* if (!wo.empty()) */ usLen += sizeof(DEVIO_SRV_OBJECT);
	/* if (!sn.empty()) */ usLen += sizeof(DEVIO_SRV_OBJECT);
	if (propTighteningId != 0) usLen += sizeof(DEVIO_SRV_OBJECT);
	if (propBoltNr != 0) usLen += sizeof(DEVIO_SRV_OBJECT);
	if (propComment != 0) usLen += sizeof(DEVIO_SRV_OBJECT);
	if (propFinalAngle != 0) usLen += sizeof(DEVIO_SRV_OBJECT);
	if (propFinalTorque != 0) usLen += sizeof(DEVIO_SRV_OBJECT);

	ULONG ulStrLen = 0;
	if (!angleTorqueResult.empty()) ulStrLen += 500;
	/* if (!area.empty()) */ ulStrLen += 500;
	/* if (!jrid.empty()) */ ulStrLen += 500;
	/* if (!wo.empty()) */ ulStrLen += 500;
	/* if (!sn.empty()) */ ulStrLen += 500;
	if (propComment != 0) ulStrLen += 500;

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen + ulStrLen) );
	memset(pSrvRead.get(), 0, usLen + ulStrLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), machine.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "DATA");

	DevIOTime ts;
	convertTimestamp((PSZ)propTimeStamp, ts);

	PCHAR pvData = (PCHAR)pSrvRead.get() + usLen;
	ulStrLen = 0;
	int i = 0;
	if (!angleTorqueResult.empty())
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "AngleTorqueResult", pvData, ulStrLen, angleTorqueResult.c_str());
	/* if (!area.empty()) */ 
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "Area", pvData, ulStrLen, area.c_str());
	/* if (!jrid.empty()) */ 
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "JobRequestId", pvData, ulStrLen, jrid.c_str());
	/* if (!wo.empty()) */ 
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "WorkOrder", pvData, ulStrLen, wo.c_str());
	/* if (!sn.empty()) */ 
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "SerialNumber", pvData, ulStrLen, sn.c_str());
	if (propTighteningId != 0)
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_UINT, "TighteningId", pvData, ulStrLen, (PSZ)propTighteningId);
	if (propBoltNr != 0)
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_UINT, "BoltNr", pvData, ulStrLen, (PSZ)propBoltNr);
	if (propComment != 0)
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_STRING, "Comment", pvData, ulStrLen, (PSZ)propComment);
	if (propFinalAngle != 0)
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_DOUBLE, "FinalAngle", pvData, ulStrLen, (PSZ)propFinalAngle);
	if (propFinalTorque != 0)
		setObjectData(pSrvRead->sObject[i++], ts, DEVIO_DATA_DOUBLE, "FinalTorque", pvData, ulStrLen, (PSZ)propFinalTorque);

	pSrvRead->usNumberOfData = i;

	DevIOReqSendL( (PSZ) DevIOIEVTInterface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (i-1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	if (propTighteningId != 0) xmlFree(propTighteningId);
	if (propBoltNr != 0) xmlFree(propBoltNr);
	if (propComment != 0) xmlFree(propComment);
	if (propFinalAngle != 0) xmlFree(propFinalAngle);
	if (propFinalTorque != 0) xmlFree(propFinalTorque);
	if (propTimeStamp != 0) xmlFree(propTimeStamp);

	return DEVIO_OK;
}

}}
