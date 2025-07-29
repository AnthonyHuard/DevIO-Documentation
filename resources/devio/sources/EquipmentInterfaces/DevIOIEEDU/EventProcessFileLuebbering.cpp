#pragma warning(disable:4251 4275)

#include "EventProcessFileLuebbering.h"
#include <DevIOKitValue.h>
#include <DevIOKitTime.h>

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <boost/regex.hpp>
#include <fstream>
#include <memory>

//#define _ONE_RECORD_PER_DATA

namespace DevIO { namespace EDUIE {

EventProcessFileLuebbering::EventProcessFileLuebbering(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak)
	: EventProcessFile(id, fileName, tempName, bak)
{
}

void EventProcessFileLuebbering::process()
{
	std::ifstream ifs(m_tempName);
	if (!ifs)
		return;

	std::string::size_type p = m_fileName.rfind('\\');

	std::string simpleFileName = p == std::string::npos ? m_fileName : m_fileName.substr(p + 1);

	bool hasData = false,
		hasCycleTimeHeader = false,
		hasCycleTime = false,
		hasPositionHeader = false;

	double cycleTime, distance;
	int linenum = 1;

	std::unique_ptr<DEVIO_SRV_HISTORICAL> pHistoReq((PDEVIO_SRV_HISTORICAL)new char[sizeof(DEVIO_SRV_HISTORICAL) + sizeof(DEVIO_SRV_OBJECT)]);
	DEVIO_SRV_HISTORICAL& historicalRequest = *pHistoReq;
	memset(&historicalRequest, 0, sizeof(historicalRequest));
	strcpy((PSZ)historicalRequest.aucEquipmentCallAddress, m_id.equipmentCallAddress.c_str());
	strcpy((PSZ)historicalRequest.aucBlocAddress, "DATA_BLOCK");
	strcpy((PSZ)historicalRequest.aucEquipmentAddress, m_id.equipmentAddress.c_str());
	historicalRequest.hEquipmentHandle = DEVIO_NO_HANDLE;
	historicalRequest.hHandle = DEVIO_NO_HANDLE;
	strcpy((PSZ)historicalRequest.sHistorical.aucDirFileEquipment, "DATA_BLOCK_H");

#ifndef _ONE_RECORD_PER_DATA
	// Allocation des buffers de données pour les tableaux
	historicalRequest.usNumberOfData = 2;

	strcpy((PSZ)historicalRequest.sObject[0].aucAddress, "DATA_HEADER");
	historicalRequest.sObject[0].hHandle = DEVIO_NO_HANDLE;
	historicalRequest.sObject[0].usType = DEVIO_DATA_ARRAY;
	historicalRequest.sObject[0].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	historicalRequest.sObject[0].sValue.sBuffer.usLengthMax = 512;

	strcpy((PSZ)historicalRequest.sObject[1].aucAddress, "DATA_LINE");
	historicalRequest.sObject[1].hHandle = DEVIO_NO_HANDLE;
	historicalRequest.sObject[1].usType = DEVIO_DATA_ARRAY;
	historicalRequest.sObject[1].sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	historicalRequest.sObject[1].sValue.sBuffer.usLengthMax = 512;
#else
	// Besoin de rien pour les scalaires
	historicalRequest.usNumberOfData = 0;
#endif

	HANDLE historicalHandle;
	DevIOStartHistoricalRecord(&historicalRequest, &historicalHandle);

	DevIOTime ts = DevIOTime::now();

	while (ifs)
	{
		std::string line;
		std::getline(ifs, line);

		if (!ifs.good())
			break;

		if (!hasData && line.find("*** Data ***") == std::string::npos)
			continue;
		else if (!hasData)
		{
			hasData = true;
			continue;
		}

		if (!hasCycleTimeHeader && line.find("Cycle Time (s)\tDistance (mm)") == std::string::npos)
			continue;
		else if (!hasCycleTimeHeader)
		{
			hasCycleTimeHeader = true;
			continue;
		}

		if (!hasCycleTime)
		{
			boost::smatch m;

			if (boost::regex_match(line, m, boost::regex("([0-9]*,[0-9]*)\t([0-9]*,[0-9]*)\t\t\t\t\t\t")))
			{
				cycleTime = convertToDouble(m.str(1));
				distance = convertToDouble(m.str(2));
#ifndef _ONE_RECORD_PER_DATA
				json_spirit::mObject object;
				object["cycleTime"] = cycleTime;
				object["distance"] = distance;
				object["file"] = simpleFileName;
				object["section"] = "Data";
				object["machine"] = m_id.equipmentAddress;

				std::string jsonstr = json_spirit::write_string(static_cast<const json_spirit::mValue&>(object), 0, 10);

				_DEVIO_HISTO_RECORD record;
				memset(&record, 0, sizeof record);
				record.usObjectType = DEVIO_DATA_ARRAY;
				record.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
				record.sValue.sBuffer.usLengthMax = 512;
				record.sValue.sBuffer.usLength = jsonstr.size();
				record.sValue.sBuffer.pvData = const_cast<char *>(jsonstr.c_str());
				record.usState = DEVIO_OK;
				record.sTime = ts;
				record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				strcpy(reinterpret_cast<char*>(record.aucDataAddress), "DATA_HEADER");
				strcpy((PSZ)record.aucBlocAddress, "DATA_BLOCK");

				DevIOSetHistoricalRecord(historicalHandle, record);
#else
				_DEVIO_HISTO_RECORD record;
				memset(&record, 0, sizeof record);
				record.usObjectType = DEVIO_DATA_FLOAT;
				record.sValue.f = cycleTime;
				record.usState = DEVIO_OK;
				record.sTime = ts;
				record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				strcpy(reinterpret_cast<char*>(record.aucDataAddress), "CYCLE_TIME");
				strcpy((PSZ)record.aucBlocAddress, "DATA_BLOCK");

				DevIOSetHistoricalRecord(historicalHandle, record);

				strcpy(reinterpret_cast<char*>(record.aucDataAddress), "DISTANCE");
				record.sValue.f = distance;

				DevIOSetHistoricalRecord(historicalHandle, record);
#endif
				hasCycleTime = true;
				continue;
			}
			else
				break;
		}

		if (!hasPositionHeader && line.find("Position (mm)\t"
											"I Torque (A)\t"
											"I Thrust (A)\t"
											"I Torque Empty (A)\t"
											"Step (nb)\t"
											"Stop code\t"
											"Mem Torque min (A)\t"
											"Mem Thrust min (A)") != std::string::npos)
		{
			hasPositionHeader = true;
			continue;
		}

		// -0,480	-0,195	0,305	2,441	0,000	0,000	0,000	0,000
		boost::regex re("(-?[0-9]+,[0-9]+)\t" // (1) Position
						"(-?[0-9]+,[0-9]+)\t" // (2) I Torque
						"(-?[0-9]+,[0-9]+)\t" // (3) I Thrust
						"(-?[0-9]+,[0-9]+)\t" // (4) I Torque Empty
						"(-?[0-9]+,[0-9]+)\t" // (5) Step
						"(-?[0-9]+,[0-9]+)\t" // (6) Stop Code
						"(-?[0-9]+,[0-9]+)\t" // (7) Mem Torque min
						"(-?[0-9]+,[0-9]+)"); // (8) Mem Thrust min

		boost::smatch m;
		if (boost::regex_match(line, m, re))
		{
			double position = convertToDouble(m.str(1)),
					iTorque = convertToDouble(m.str(2)),
					iThrust = convertToDouble(m.str(3)),
					iTorqueEmpty = convertToDouble(m.str(4)),
					step = convertToDouble(m.str(5)),
					stopCode = convertToDouble(m.str(6)),
					memTorqueMin = convertToDouble(m.str(7)),
					memThrustMin = convertToDouble(m.str(8));

#ifdef _ONE_RECORD_PER_DATA
			_DEVIO_HISTO_RECORD record;
			memset(&record, 0, sizeof record);
			record.usObjectType = DEVIO_DATA_FLOAT;
			record.usState = DEVIO_OK;
			record.sTime = ts;
			record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			strcpy((PSZ)record.aucBlocAddress, "DATA_BLOCK");

			record.sValue.f = position;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "POSITION");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = iTorque;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "I_TORQUE");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = iThrust;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "I_THRUST");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = iTorqueEmpty;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "I_TORQUE_EMPTY");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = step;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "STEP");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = stopCode;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "STOP_CODE");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = memTorqueMin;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "MEM_TORQUE_MIN");
			DevIOSetHistoricalRecord(historicalHandle, record);

			record.sValue.f = memThrustMin;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "MEM_THRUST_MIN");
			DevIOSetHistoricalRecord(historicalHandle, record);
#else
			json_spirit::mObject object;
			//object["cycleTime"] = cycleTime;
			//object["distance"] = distance;
			//object["file"] = simpleFileName;
			//object["section"] = "Data";
			//object["machine"] = m_id.equipmentAddress;

			object["position"] = position;
			object["iTorque"] = iTorque;
			object["iThrust"] = iThrust;
			object["iTorqueEmpty"] = iTorqueEmpty;
			object["step"] = step;
			object["stopCode"] = stopCode;
			object["memTorqueMin"] = memTorqueMin;
			object["memThrustMin"] = memThrustMin;
			object["line"] = linenum++;

			std::string jsonstr = json_spirit::write_string(static_cast<const json_spirit::mValue&>(object), 0, 10);

			_DEVIO_HISTO_RECORD record;
			memset(&record, 0, sizeof record);
			record.usObjectType = DEVIO_DATA_ARRAY;
			record.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
			record.sValue.sBuffer.usLengthMax = 512;
			record.sValue.sBuffer.usLength = jsonstr.size();
			record.sValue.sBuffer.pvData = const_cast<char *>(jsonstr.c_str());
			record.usState = DEVIO_OK;
			record.sTime = ts;
			record.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			strcpy(reinterpret_cast<char*>(record.aucDataAddress), "DATA_LINE");
			strcpy((PSZ)record.aucBlocAddress, "DATA_BLOCK");

			DevIOSetHistoricalRecord(historicalHandle, record);
#endif
			ts = ts + DevIODuration(0, 1); // Ajouter 1ms à chaque ligne
		}
	}

	DevIOStopHistoricalRecord(historicalHandle, DEVIO_OK);

	if (!m_backup)
		DeleteFile(m_fileName.c_str());
	DeleteFile(m_tempName.c_str());
}


} }
