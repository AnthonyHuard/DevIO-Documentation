
#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderMClimate.h"
//#include "DecoderFactory.h"
#include "MClimate.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

namespace DevIO { namespace IoT {

#define COPY_FIELD(f) if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; }

void DecoderMClimate::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	// Common Data
	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);
	COPY_FIELD(Kind);

	COPY_FIELD(ValveState);
	COPY_FIELD(BoxTamperStatus);
	COPY_FIELD(FloodDetectorWireStatus);
	COPY_FIELD(FloodDetectionStatus);
	COPY_FIELD(MagnetDetectionStatus);

	COPY_FIELD(AlarmValidatedIndicator);
	COPY_FIELD(ManualValveOpenIndicator);
	COPY_FIELD(ManualValveCloseIndicator);

	COPY_FIELD(InReducedAccessModeControlsTheValveCloseTimeMin);
	COPY_FIELD(InReducedAccessModeControlsTheValveOpenTimeMin);
	COPY_FIELD(TemperatureSensor1ValueC);
	COPY_FIELD(TemperatureSensor2ValueC);
	COPY_FIELD(BatteryVoltage);

}

//Decoder le message
void DecoderMClimate::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}

void DecoderMClimate::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}

void DecoderMClimate::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}

void DecoderMClimate::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}

void DecoderMClimate::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}

void DecoderMClimate::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

DecoderMClimate::DecoderMClimate(IInterface* itf, const std::string& model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> req, const std::string& serverName, const std::string& intf)
	: IDecoder(itf, model, req, serverName, intf)
{
}

bool DecoderMClimate::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( unsigned short i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;
		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();	
		m_piInterface->PrepareDecode(obj,this,msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context

			if (StringToValue<long>(m_historicalRequest->sHistorical.achIEContext, lastSampleDate))
			{
				if (lastSampleDate < msgData.Timestamp)
				{
					strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
					setRecord(msgData);
				}
			}
			else
			{
				strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<long>(msgData.Timestamp).c_str());
				setRecord(msgData);
			}
		}

		if (i == 0) //Dernier Echantillon
		{
			if (lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp)
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}

bool DecoderMClimate::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData = static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (m_model == MODEL_MCLIMATE_FLOOD)
		{
			if (data.size() >= 2)
			{
				msgData.Kind = makeParameter((byte)((data[0] & 0xE0) >> 5), msgData.Timestamp); // byte 0 : 5-7
				msgData.BoxTamperStatus = makeParameter((data[0] & 0x08) != 0, msgData.Timestamp); // byte 0 : 3
				msgData.FloodDetectionStatus = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp); // byte 0 : 1
				msgData.usDataNumber += 3;

				msgData.BatteryVoltage = makeParameter(data[1] * 16U, msgData.Timestamp); // byte 1
				msgData.usDataNumber += 1;
			}
			if (data.size() == 3) // Flood with temp
			{
				msgData.TemperatureSensor1ValueC = makeParameter<float>(data[2], msgData.Timestamp); // byte 2
				msgData.usDataNumber += 1;
			}
		}
		else if (data.size() == 2)
		{
			msgData.TemperatureSensor1ValueC = makeParameter(data[0]/2.f, msgData.Timestamp); // byte 0
			msgData.usDataNumber += 1;
			msgData.TemperatureSensor2ValueC = makeParameter(((data[1] & 0x7f) - 20)/2.f, msgData.Timestamp); // byte 1 : 0-6
			msgData.usDataNumber += 1;
			msgData.ValveState = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp); // byte 1 : 7
			msgData.usDataNumber += 1;
		}
		else if (data.size() == 5)
		{
			msgData.Kind = makeParameter((byte)((data[0] & 0xE0) >> 5), msgData.Timestamp); // byte 0 : 5-7
			msgData.BoxTamperStatus = makeParameter((data[0] & 0x08) != 0, msgData.Timestamp); // byte 0 : 3
			msgData.FloodDetectorWireStatus = makeParameter((data[0] & 0x04) != 0, msgData.Timestamp); // byte 0 : 2
			msgData.FloodDetectionStatus = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp); // byte 0 : 1
			msgData.MagnetDetectionStatus = makeParameter((data[0] & 0x01) != 0, msgData.Timestamp); // byte 0 : 0
			msgData.usDataNumber += 5;

			msgData.AlarmValidatedIndicator = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp); // byte 1 : 7
			msgData.ManualValveOpenIndicator = makeParameter((data[1] & 0x40) != 0, msgData.Timestamp); // byte 1 : 6
			msgData.ManualValveCloseIndicator = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp); // byte 1 : 5
			msgData.usDataNumber += 3;

			msgData.InReducedAccessModeControlsTheValveCloseTimeMin = makeParameter(data[2], msgData.Timestamp); // byte 2
			msgData.usDataNumber += 1;
			msgData.InReducedAccessModeControlsTheValveOpenTimeMin = makeParameter(data[3], msgData.Timestamp); // byte 3
			msgData.usDataNumber += 1;
			msgData.BatteryVoltage = makeParameter(data[4] * 8U + 1600, msgData.Timestamp); // byte 5
			msgData.usDataNumber += 1;
		}
		else if (data.size() == 7)
		{
			msgData.Kind = makeParameter((byte)((data[0] & 0xE0) >> 5), msgData.Timestamp); // byte 0 : 5-7
			msgData.ValveState = makeParameter((data[0] & 0x10) != 0, msgData.Timestamp); // byte 0 : 4
			msgData.BoxTamperStatus = makeParameter((data[0] & 0x08) != 0, msgData.Timestamp); // byte 0 : 3
			msgData.FloodDetectorWireStatus = makeParameter((data[0] & 0x04) != 0, msgData.Timestamp); // byte 0 : 2
			msgData.FloodDetectionStatus = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp); // byte 0 : 1
			msgData.MagnetDetectionStatus = makeParameter((data[0] & 0x01) != 0, msgData.Timestamp); // byte 0 : 0

			msgData.usDataNumber += 6;

			msgData.AlarmValidatedIndicator = makeParameter((data[1] & 0x80) != 0, msgData.Timestamp); // byte 1 : 7
			msgData.ManualValveOpenIndicator = makeParameter((data[1] & 0x40) != 0, msgData.Timestamp); // byte 1 : 6
			msgData.ManualValveCloseIndicator = makeParameter((data[1] & 0x20) != 0, msgData.Timestamp); // byte 1 : 5

			msgData.usDataNumber += 3;
			msgData.InReducedAccessModeControlsTheValveCloseTimeMin = makeParameter(data[2], msgData.Timestamp); // byte 2
			msgData.usDataNumber += 1;
			msgData.InReducedAccessModeControlsTheValveOpenTimeMin = makeParameter(data[3], msgData.Timestamp); // byte 3
			msgData.usDataNumber += 1;
			msgData.TemperatureSensor1ValueC = makeParameter((float)data[4], msgData.Timestamp); // byte 4
			msgData.usDataNumber += 1;
			msgData.TemperatureSensor2ValueC = makeParameter((float)data[5], msgData.Timestamp); // byte 5
			msgData.usDataNumber += 1;
			msgData.BatteryVoltage = makeParameter(data[6] * 4U + 3000, msgData.Timestamp); // byte 6
			msgData.usDataNumber += 1;
		}
	}

	return true;
}

void DecoderMClimate::SendUnsollData(std::string parameter)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
		return ;
	}
	std::string deviceId = Address.substr(0,found);

	memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
	std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
	devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	devioHistoRecord.usState = DEVIO_OK;

#define SET_HISTORICAL_RECORD(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_D(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	// ----- Common Data-----
	if(  lastValidMsgData.SNR.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	}

	if(  lastValidMsgData.LinkQuality.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	}

	if(  lastValidMsgData.SeqNumber.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	}

	if(  lastValidMsgData.RSSI.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	}

	if(  lastValidMsgData.SignalLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	}

	if(  lastValidMsgData.fcnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	}

	if( lastValidMsgData.Kind.valid())
	{
		SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	}

	if( lastValidMsgData.ValveState.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ValveState, DEVIO_DATA_BOOL, ValveState);
	}
	if( lastValidMsgData.BoxTamperStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BoxTamperStatus, DEVIO_DATA_BOOL, BoxTamperStatus);
	}
	if( lastValidMsgData.FloodDetectorWireStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FloodDetectorWireStatus, DEVIO_DATA_BOOL, FloodDetectorWireStatus);
	}
	if( lastValidMsgData.FloodDetectionStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FloodDetectionStatus, DEVIO_DATA_BOOL, FloodDetectionStatus);
	}
	if( lastValidMsgData.MagnetDetectionStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MagnetDetectionStatus, DEVIO_DATA_BOOL, MagnetDetectionStatus);
	}
	if( lastValidMsgData.AlarmValidatedIndicator.valid())
	{
		SET_HISTORICAL_RECORD(ADD_AlarmValidatedIndicator, DEVIO_DATA_BOOL, AlarmValidatedIndicator);
	}
	if( lastValidMsgData.ManualValveOpenIndicator.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ManualValveOpenIndicator, DEVIO_DATA_BOOL, ManualValveOpenIndicator);
	}
	if( lastValidMsgData.ManualValveCloseIndicator.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ManualValveCloseIndicator, DEVIO_DATA_BOOL, ManualValveCloseIndicator);
	}
	if( lastValidMsgData.InReducedAccessModeControlsTheValveCloseTimeMin.valid())
	{
		SET_HISTORICAL_RECORD(ADD_InReducedAccessModeControlsTheValveCloseTimeMin, DEVIO_DATA_USHORT, InReducedAccessModeControlsTheValveCloseTimeMin);
	}
	if( lastValidMsgData.InReducedAccessModeControlsTheValveOpenTimeMin.valid())
	{
		SET_HISTORICAL_RECORD(ADD_InReducedAccessModeControlsTheValveOpenTimeMin, DEVIO_DATA_USHORT, InReducedAccessModeControlsTheValveOpenTimeMin);
	}
	if( lastValidMsgData.TemperatureSensor1ValueC.valid())
	{
		SET_HISTORICAL_RECORD(ADD_TemperatureSensor1ValueC, DEVIO_DATA_FLOAT, TemperatureSensor1ValueC);
	}
	if( lastValidMsgData.TemperatureSensor2ValueC.valid())
	{
		SET_HISTORICAL_RECORD(ADD_TemperatureSensor2ValueC, DEVIO_DATA_FLOAT, TemperatureSensor2ValueC);
	}
	if( lastValidMsgData.BatteryVoltage.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BatteryVoltage, DEVIO_DATA_USHORT, BatteryVoltage);
	}
}

void DecoderMClimate::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usDataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if(!realunsoll)
	{
		if( !DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			return;
		}
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return ;
		}
		deviceId = Address.substr(0,found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}
	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		for(int usCmp=0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			if (msgData.SNR.toObject(object, aucAddress, ADD_SNR)) continue;
			if( msgData.SeqNumber.toObject(object, aucAddress, ADD_SEQUENCE_NUMBER)) continue;
			if( msgData.RSSI.toObject(object, aucAddress, ADD_RSSI)) continue;
			if( msgData.SignalLevel.toObject(object, aucAddress, ADD_SIGNAL_LEVEL)) continue;
			if( msgData.fcnt.toObject(object, aucAddress, ADD_FCNT)) continue;
			if( msgData.Kind.toObject(object, aucAddress, ADD_KIND)) continue;

			if( msgData.LinkQuality.toObject(object, aucAddress, ADD_LNK_QUALITY)) continue;
			if( msgData.ValveState.toObject(object, aucAddress, ADD_ValveState)) continue;
			if( msgData.BoxTamperStatus.toObject(object, aucAddress, ADD_BoxTamperStatus)) continue;
			if( msgData.FloodDetectorWireStatus.toObject(object, aucAddress, ADD_FloodDetectorWireStatus)) continue;
			if( msgData.FloodDetectionStatus.toObject(object, aucAddress, ADD_FloodDetectionStatus)) continue;
			if( msgData.MagnetDetectionStatus.toObject(object, aucAddress, ADD_MagnetDetectionStatus)) continue;
			if( msgData.AlarmValidatedIndicator.toObject(object, aucAddress, ADD_AlarmValidatedIndicator)) continue;
			if( msgData.ManualValveOpenIndicator.toObject(object, aucAddress, ADD_ManualValveOpenIndicator)) continue;
			if( msgData.ManualValveCloseIndicator.toObject(object, aucAddress, ADD_ManualValveCloseIndicator)) continue;
			if( msgData.InReducedAccessModeControlsTheValveCloseTimeMin.toObject(object, aucAddress, ADD_InReducedAccessModeControlsTheValveCloseTimeMin)) continue;
			if( msgData.InReducedAccessModeControlsTheValveOpenTimeMin.toObject(object, aucAddress, ADD_InReducedAccessModeControlsTheValveOpenTimeMin)) continue;
			if( msgData.TemperatureSensor1ValueC.toObject(object, aucAddress, ADD_TemperatureSensor1ValueC)) continue;
			if( msgData.TemperatureSensor2ValueC.toObject(object, aucAddress, ADD_TemperatureSensor2ValueC)) continue;
			if( msgData.BatteryVoltage.toObject(object, aucAddress, ADD_BatteryVoltage)) continue;
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void DecoderMClimate::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;
			
			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
			{
				sRecord.usState = devioValue <<  msgData.SeqNumber;
			}
			else if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid())
			{
				sRecord.usState = devioValue << msgData.Kind;
			}

#define CONVERT_FIELD(f) \
			else if( boost::iequals(dataAddress, ADD_ ## f) &&  msgData.f.valid()) \
				sRecord.usState = devioValue << msgData.f

			CONVERT_FIELD(ValveState);										
			CONVERT_FIELD(BoxTamperStatus);
			CONVERT_FIELD(FloodDetectorWireStatus);
			CONVERT_FIELD(FloodDetectionStatus);
			CONVERT_FIELD(MagnetDetectionStatus);
			CONVERT_FIELD(AlarmValidatedIndicator);
			CONVERT_FIELD(ManualValveOpenIndicator);
			CONVERT_FIELD(ManualValveCloseIndicator);
			CONVERT_FIELD(InReducedAccessModeControlsTheValveCloseTimeMin);
			CONVERT_FIELD(InReducedAccessModeControlsTheValveOpenTimeMin);
			CONVERT_FIELD(TemperatureSensor1ValueC);
			CONVERT_FIELD(TemperatureSensor2ValueC);
			CONVERT_FIELD(BatteryVoltage);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderMClimate::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND,						DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);

	bool tvalve = Model.find(MODEL_MCLIMATE_TVALVE) != std::string::npos;

	if (tvalve)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValveState,										DEVIO_DATA_BOOL  ,isFr? "EtatVanne":"ValveState","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FloodDetectorWireStatus,							DEVIO_DATA_BOOL	 ,isFr? "EtatFilDetecteurInondation":"FloodDetectorWireStatus","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MagnetDetectionStatus,							DEVIO_DATA_BOOL	 ,isFr? "EtatDetectionMagnetique":"MagnetDetectionStatus","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_AlarmValidatedIndicator,							DEVIO_DATA_BOOL	 ,isFr? "IndicateurAlarmeValide":"AlarmValidatedIndicator","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ManualValveOpenIndicator,						DEVIO_DATA_BOOL	 ,isFr? "IndicateurOuvertureManuelleVanne":"ManualValveOpenIndicator","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ManualValveCloseIndicator,						DEVIO_DATA_BOOL	 ,isFr? "IndicateurFermetureManuelleVanne":"ManualValveCloseIndicator","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_InReducedAccessModeControlsTheValveCloseTimeMin,	DEVIO_DATA_USHORT,isFr? "TempsFermetureVanneMin":"ValveCloseTimeMin","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_InReducedAccessModeControlsTheValveOpenTimeMin,	DEVIO_DATA_USHORT,isFr? "TempsOuvertureVanneMin":"ValveOpenTimeMin","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TemperatureSensor2ValueC,						DEVIO_DATA_FLOAT, isFr? "TemperatureCapteur2C":"TemperatureSensor2ValueC","",Model,deviceID, "","",OneDevice);
	}
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BoxTamperStatus,									DEVIO_DATA_BOOL	 ,isFr? "EtatEffraction":"BoxTamperStatus","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FloodDetectionStatus,							DEVIO_DATA_BOOL	 ,isFr? "EtatDetectionInondation":"FloodDetectionStatus","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TemperatureSensor1ValueC,						DEVIO_DATA_FLOAT,isFr? "TemperatureCapteur1C":"TemperatureSensor1ValueC","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BatteryVoltage,									DEVIO_DATA_USHORT,isFr? "TensionBatterie":"BatteryVoltage","",Model,deviceID, "","",OneDevice);
}

}}