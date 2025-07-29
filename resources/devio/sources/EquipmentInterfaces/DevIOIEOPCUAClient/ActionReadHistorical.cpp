//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionReadHistorical.h"
#include "Interface.h"

#include <DevIoKitTime.h>

namespace DevIO { namespace OPCUAClientIE {
ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action(equipment)
	, m_historicalRequest(historicalRequest)
	, m_historicalHandle(0)
{

}
std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();
	setState(m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION);
}

void ActionReadHistorical::historyRead(const std::string& dataAddress, String ^nodeName, DateTime ^startTime, DateTime ^endTime, UINT ^maxReturned)
{
	ReadRawModifiedDetails ^details = gcnew ReadRawModifiedDetails();
	details->StartTime = DateTime::MinValue;
	details->EndTime = DateTime::MinValue;
	details->IsReadModified = false;
	details->NumValuesPerNode = 0;
	details->ReturnBounds = true;

	if (startTime != nullptr)
	{
		details->StartTime = startTime->ToUniversalTime();
	}

	if (endTime != nullptr)
	{
		details->EndTime = endTime->ToUniversalTime();
	}

	if (maxReturned != nullptr)
	{
		details->NumValuesPerNode = (UINT32)maxReturned;
	}

	HistoryReadValueId ^nodeToRead = gcnew HistoryReadValueId();
	nodeToRead->NodeId = Interface::global().GetNodeId(m_equipment.session(), nodeName);
	if (nodeToRead->NodeId == nullptr)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): historyRead(node Id not found for %s)\n")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(nodeName);
		return;
	}

	HistoryReadValueIdCollection ^nodesToRead = gcnew HistoryReadValueIdCollection();
	nodesToRead->Add(nodeToRead);

	Collections::Generic::List<DataValue^> ^history = gcnew Collections::Generic::List<DataValue^>();

	HistoryReadResult ^result = nullptr;
	do
	{
		if (result != nullptr)
		{
			nodeToRead->ContinuationPoint = result->ContinuationPoint;
			if (nodeToRead->ContinuationPoint == nullptr)
				return;
		}

		HistoryReadResultCollection ^results = nullptr;
		DiagnosticInfoCollection ^diagnosticInfos = nullptr;

		m_equipment.session()->HistoryRead(
			nullptr,
			gcnew ExtensionObject(details),
			TimestampsToReturn::Source,
			false,
			nodesToRead,
			results,
			diagnosticInfos);

		Session::ValidateResponse(results, nodesToRead);
		Session::ValidateDiagnosticInfos(diagnosticInfos, nodesToRead);

		if (StatusCode::IsBad(results[0]->StatusCode))
		{
			return;
		}

		result = results[0];
		if (result == nullptr)
		{
			return;
		}

		HistoryData ^historyData = dynamic_cast<HistoryData ^> (ExtensionObject::ToEncodeable(result->HistoryData));
		if (historyData == nullptr)
		{
			return;
		}

		for (int i = 0; i < historyData->DataValues->Count; i++)
		{
			if ((historyData->DataValues[i] != nullptr) && StatusCode::IsGood(historyData->DataValues[i]->StatusCode))
			{
				history->Add(historyData->DataValues[i]);
			}
		}

		if (history != nullptr)
		{
			setRecord(dataAddress, history);
			history = gcnew Collections::Generic::List<DataValue^>();
		}

	} while (true);
}

Action::Result ActionReadHistorical::start()
{
	if (!checkEquipmentConnected())
	{
		setState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_historicalRequest->usNumberOfData == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No data") % m_equipment.id;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}

	//L'adresse de l'équipement.
	std::string equipmentAddress = (PSZ)m_historicalRequest->aucEquipmentAddress;
	//le nombre total d’échantillons à récupérer(By default all).
	UINT maxReturned = Interface::global().maxReturned();

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	// context (TimeStamp) de l'échantillion le plus récent dans le context
	std::string context = std::string();
	if (strlen(m_historicalRequest->sHistorical.achIEContext))
		context = m_historicalRequest->sHistorical.achIEContext;

	time_t timestampStart = 0;
	if (Interface::global().defaultMaxDay() != 0)
	{
		if (context.length())
			timestampStart = (time_t)strtol(context.c_str(), NULL, 10);
		else
		{
			time_t ulTime = time(NULL);
			ulTime -= Interface::global().defaultMaxDay() * 24 * 3600;
			timestampStart = ulTime;
		}
	}
	else
	{
		if (context.length())
			timestampStart = (time_t)strtol(context.c_str(), NULL, 10);
	}

	DateTime ^startTime = time_tToDateTime(timestampStart);
	for (USHORT uCmp = 0; uCmp < m_historicalRequest->usNumberOfData; uCmp++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[uCmp];
		std::string blocAddress = std::string();
		std::string dataAddress = std::string();
		if (!tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, dataAddress))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad data address %s")
				% m_equipment.id
				% (PSZ)object.aucAddress;
			setState(DEVIO_BAD_PARAMETERS);
			return Failed;
		}

		try
		{
			std::string blocParameters((PSZ)m_historicalRequest->aucBlocParameters);
			std::string nodeName = getNodeName(object, dataAddress, blocAddress, blocParameters);
			String ^ ssNodeName = gcnew String(nodeName.c_str());
			historyRead(dataAddress, ssNodeName, startTime, DateTime::UtcNow, maxReturned);
		}
		catch (ServiceResultException ^ e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s")
				% msclr::interop::marshal_as<std::string>(e->ToString());
			setState(DEVIO_NO_OK);
			return Failed;
		}
		catch (...)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error when reading historical for %s")
				% m_equipment.id
				% dataAddress;
			setState(DEVIO_NO_OK);
			return Failed;
		}
	}

	setState(DEVIO_OK);
	return Completed;
}

void ActionReadHistorical::setRecord(const std::string& dataAddress, Collections::Generic::List<DataValue^> ^ historyList)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	sRecord.usState = DEVIO_OK;

	for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;

		if (!tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): tokenizeItemAddress failed")
				% m_equipment.id;
			return;
		}

		if (fullAddress != dataAddress)
			continue;

		strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
		strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
		sRecord.usObjectType = object.usType;
	
		// context (TimeStamp) de l'échantillion le plus récent dans le context
		std::string context(m_historicalRequest->sHistorical.achIEContext);

		unsigned long ultimestamp = 0;
		StringToValue<unsigned long>(context.c_str(), ultimestamp);
		DevIOTime currentTimestamp(ultimestamp);

		for (int index = 0; index < historyList->Count; index++)
		{
			_DEVIO_TIME timestamp = DateTimeToTime_t(historyList[index]->SourceTimestamp.ToUniversalTime());
			std::ostringstream oss;
			oss.imbue(std::locale::classic());
			oss << timestamp.ulTimeT;
			sRecord.sTime = timestamp;

			if (currentTimestamp == timestamp)
				continue;

			USHORT usLengthMax = 0, usObjectType = 0;
			if (object.usType == DEVIO_DATA_ARRAY || object.usType == DEVIO_DATA_STRING)
			{
				usLengthMax = object.sValue.sBuffer.usLengthMax;
				usObjectType = object.sValue.sBuffer.usObjectType;
				sRecord.sValue = object.sValue;
			}

			sRecord.usState = Equipment::opcVariantToDevio(
				object.usType,
				usObjectType,
				usLengthMax,
				historyList[index]->WrappedValue,
				sRecord.sValue);

			DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			object.sValue = sRecord.sValue;
			object.sTime = sRecord.sTime;

			// mise à jour de l'échantillion le plus récent dans le context
			strcpy(m_historicalRequest->sHistorical.achIEContext, oss.str().c_str());
			currentTimestamp = timestamp;
		}
	}
}

DateTime ^ ActionReadHistorical::time_tToDateTime(std::time_t date)
{
	DateTime ^ dateTime;
	double sec = static_cast<double>(date);
	dateTime = DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind::Utc).AddSeconds(sec);

	return dateTime;
}

_DEVIO_TIME ActionReadHistorical::DateTimeToTime_t(DateTime ^date)
{
	TimeSpan diff = date->ToUniversalTime() - DateTime(1970, 1, 1, 0, 0, 0, DateTimeKind::Utc);
	return DevIOTime((ULONG)diff.TotalSeconds, diff.Milliseconds);
}
void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if (m_historicalHandle)
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);
	}
}

bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	// Exemple: [][] ===>  blocAddress = ; itemAddress = ;

	size_t blocAddressBegin = address.find('[');
	if (blocAddressBegin == std::string::npos) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if (blocAddressEnd == std::string::npos) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if (itemAddressBegin == std::string::npos) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if (itemAddressEnd == std::string::npos) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}
}}
