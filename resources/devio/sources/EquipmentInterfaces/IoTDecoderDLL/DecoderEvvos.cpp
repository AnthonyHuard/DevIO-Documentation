
#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderEvvos.h"
//#include "DecoderFactory.h"
#include "EVVOS.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

namespace DevIO { namespace IoT {

#define COPY_FIELD(f) if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; }

void DecoderEvvos::MessageData::operator=(const MessageData& msgData)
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

	COPY_FIELD(ValueA);
	COPY_FIELD(ValueB);
	COPY_FIELD(ValueC);
	COPY_FIELD(SettlingTime);
	COPY_FIELD(FirmwareVersion);
	COPY_FIELD(BatteryVoltageEvvos);
	COPY_FIELD(TransmitRate);
	COPY_FIELD(DeviceType);
	COPY_FIELD(Resolution);
	COPY_FIELD(CountingMode);

	COPY_FIELD(TransmitInterval);
	COPY_FIELD(BatteryIndicator);
	COPY_FIELD(Altitude);
	COPY_FIELD(SatelliteNr);
	COPY_FIELD(Vdop);
	COPY_FIELD(Hdop);
	COPY_FIELD(Longitude);
	COPY_FIELD(Latitude);
}

//Decoder le message
void DecoderEvvos::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}

void DecoderEvvos::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}

void DecoderEvvos::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}

void DecoderEvvos::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}

void DecoderEvvos::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}

void DecoderEvvos::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

DecoderEvvos::DecoderEvvos(IInterface* itf, const std::string& model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> req, const std::string& serverName, const std::string& intf)
	: IDecoder(itf, model, req, serverName, intf)
{
}

bool DecoderEvvos::DecodeMessage(const json_spirit::mArray& dataArray)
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

bool DecoderEvvos::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData = static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() == 12)
		{
			msgData.Kind = makeParameter((byte)((data[0] & 0xC0) >> 6), msgData.Timestamp);
			msgData.usDataNumber += 1;

			if (msgData.Kind == 1) // DAQ
			{
				unsigned int valueA = ((data[0] & 0x38) >> 3);
				unsigned int valueB = (data[0] & 0x07);
				for (int i = 1; i < 6; ++i)
				{
					valueA = valueA * 16 + ((data[i] & 0xf0) >> 4);
					valueB = valueB * 16 + (data[i] & 0xf);
				}
				msgData.ValueA = makeParameter(valueA, msgData.Timestamp);
				msgData.ValueB = makeParameter(valueB, msgData.Timestamp);
				msgData.ValueC = makeParameter(unsigned short(data[6] + data[7] * 256), msgData.Timestamp);

				msgData.SettlingTime = makeParameter(data[8], msgData.Timestamp);
				msgData.FirmwareVersion = makeParameter(data[9], msgData.Timestamp);
				msgData.BatteryVoltageEvvos = makeParameter(data[10], msgData.Timestamp);
				msgData.TransmitRate = makeParameter(byte((data[11] & 0xf0) >> 4), msgData.Timestamp);
				msgData.DeviceType = makeParameter(byte((data[11] & 0xc) >> 2), msgData.Timestamp);
				msgData.Resolution = makeParameter((data[11] & 0x2) != 0, msgData.Timestamp);
				msgData.CountingMode = makeParameter((data[11] & 1) != 0, msgData.Timestamp);

				msgData.usDataNumber += 10;
			}
			else if (msgData.Kind == 2 && m_model.find(MODEL_EVVOS_GNSS_SUFFIX) != std::string::npos) // GNSS
			{
				msgData.TransmitInterval = makeParameter(byte((data[0] & 0x38) >> 3), msgData.Timestamp);
				msgData.BatteryIndicator = makeParameter(byte((data[0] & 0x6) >> 1), msgData.Timestamp);
				msgData.Altitude = makeParameter(unsigned short( ((data[2] & 0xe0) >> 5) + (data[1] << 3) + ((data[0] & 1) << 11)), msgData.Timestamp);
				msgData.Vdop = makeParameter((((data[3] & 0xe0) >> 5) + ((data[2] & 0x1f) << 3)) / 10.f, msgData.Timestamp);
				msgData.Hdop = makeParameter((((data[4] & 0xe0) >> 5) + ((data[3] & 0x1f) << 3)) / 10.f, msgData.Timestamp);
				msgData.SatelliteNr = makeParameter(byte((data[4] & 0x1e) >> 1), msgData.Timestamp);
				bool north = (data[4] & 1) != 0;
				bool east = (data[5] & 0x80) != 0;
				unsigned int raw = ((data[8] & 0xf0) >> 4) + (data[7] << 4) + (data[6] << 12) + ((data[5] & 0x7f) << 20);
				unsigned short degrees = unsigned short(raw / 1000000);
				unsigned int minutes = raw % 1000000;
				double converted = degrees + minutes / 600000.;
				msgData.Latitude = makeParameter(north ? converted : -converted, msgData.Timestamp);
				raw = data[11] + (data[10] << 8) + (data[9] << 16) + ((data[8] & 0xf) << 24);
				degrees = unsigned short(raw / 1000000);
				minutes = raw % 1000000;
				converted = degrees + minutes / 600000.;
				msgData.Longitude = makeParameter(east ? converted : -converted, msgData.Timestamp);

				msgData.usDataNumber += 8;
			}
			else
				return false;
		}
	}

	return true;
}

void DecoderEvvos::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_F(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_FLOAT; \
		devioHistoRecord.sValue.f = lastValidMsgData.param; \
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

	if( lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind); }

	if( lastValidMsgData.ValueA.valid()) { SET_HISTORICAL_RECORD(ADD_ValueA, DEVIO_DATA_UINT, ValueA); }
	if( lastValidMsgData.ValueB.valid()) { SET_HISTORICAL_RECORD(ADD_ValueB, DEVIO_DATA_UINT, ValueB); }
	if( lastValidMsgData.ValueC.valid()) { SET_HISTORICAL_RECORD(ADD_ValueC, DEVIO_DATA_USHORT, ValueC); }
	if( lastValidMsgData.SettlingTime.valid()) { SET_HISTORICAL_RECORD(ADD_SettlingTime, DEVIO_DATA_BYTE, SettlingTime); }
	if( lastValidMsgData.FirmwareVersion.valid()) { SET_HISTORICAL_RECORD(ADD_FirmwareVersion, DEVIO_DATA_BYTE, FirmwareVersion); }
	if( lastValidMsgData.BatteryVoltageEvvos.valid()) { SET_HISTORICAL_RECORD(ADD_BatteryVoltageEvvos, DEVIO_DATA_BYTE, BatteryVoltageEvvos); }
	if( lastValidMsgData.TransmitRate.valid()) { SET_HISTORICAL_RECORD(ADD_TransmitRate, DEVIO_DATA_BYTE, TransmitRate); }
	if( lastValidMsgData.DeviceType.valid()) { SET_HISTORICAL_RECORD(ADD_DeviceType, DEVIO_DATA_BYTE, DeviceType); }
	if( lastValidMsgData.Resolution.valid()) { SET_HISTORICAL_RECORD(ADD_Resolution, DEVIO_DATA_BOOL, Resolution); }
	if( lastValidMsgData.CountingMode.valid()) { SET_HISTORICAL_RECORD(ADD_CountingMode, DEVIO_DATA_BOOL, CountingMode); }

	if( lastValidMsgData.TransmitInterval.valid()) { SET_HISTORICAL_RECORD(ADD_TransmitInterval, DEVIO_DATA_BYTE, TransmitInterval); }
	if( lastValidMsgData.BatteryIndicator.valid()) { SET_HISTORICAL_RECORD(ADD_BatteryIndicator, DEVIO_DATA_BYTE, BatteryIndicator); }
	if( lastValidMsgData.Altitude.valid()) { SET_HISTORICAL_RECORD(ADD_Altitude, DEVIO_DATA_USHORT, Altitude); }
	if( lastValidMsgData.SatelliteNr.valid()) { SET_HISTORICAL_RECORD(ADD_SatelliteNr, DEVIO_DATA_BYTE, SatelliteNr); }
	if( lastValidMsgData.Vdop.valid()) { SET_HISTORICAL_RECORD_F(ADD_Vdop, Vdop); }
	if( lastValidMsgData.Hdop.valid()) { SET_HISTORICAL_RECORD_F(ADD_Hdop, Hdop); }
	if( lastValidMsgData.Longitude.valid()) { SET_HISTORICAL_RECORD_D(ADD_Longitude, Longitude); }
	if( lastValidMsgData.Latitude.valid()) { SET_HISTORICAL_RECORD_D(ADD_Latitude, Latitude); }
}

void DecoderEvvos::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

			if( msgData.ValueA			.toObject(object, aucAddress, ADD_ValueA			)) continue;
			if( msgData.ValueB			.toObject(object, aucAddress, ADD_ValueB			)) continue;
			if( msgData.ValueC			.toObject(object, aucAddress, ADD_ValueC			)) continue;
			if( msgData.SettlingTime		.toObject(object, aucAddress, ADD_SettlingTime		)) continue;
			if( msgData.FirmwareVersion	.toObject(object, aucAddress, ADD_FirmwareVersion	)) continue;
			if( msgData.BatteryVoltageEvvos	.toObject(object, aucAddress, ADD_BatteryVoltageEvvos	)) continue;
			if( msgData.TransmitRate	.toObject(object, aucAddress, ADD_TransmitRate	)) continue;
			if( msgData.DeviceType		.toObject(object, aucAddress, ADD_DeviceType		)) continue;
			if( msgData.Resolution		.toObject(object, aucAddress, ADD_Resolution		)) continue;
			if( msgData.CountingMode	.toObject(object, aucAddress, ADD_CountingMode	)) continue;

			if( msgData.TransmitInterval.toObject(object, aucAddress, ADD_TransmitInterval)) continue;
			if( msgData.BatteryIndicator.toObject(object, aucAddress, ADD_BatteryIndicator)) continue;
			if( msgData.Altitude.toObject(object, aucAddress, ADD_Altitude)) continue;
			if( msgData.SatelliteNr.toObject(object, aucAddress, ADD_SatelliteNr)) continue;
			if( msgData.Vdop.toObject(object, aucAddress, ADD_Vdop)) continue;
			if( msgData.Hdop.toObject(object, aucAddress, ADD_Hdop)) continue;
			if( msgData.Longitude.toObject(object, aucAddress, ADD_Longitude)) continue;
			if( msgData.Latitude.toObject(object, aucAddress, ADD_Latitude)) continue;
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void DecoderEvvos::setRecord(MessageData& msgData)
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

			CONVERT_FIELD(ValueA			);
			CONVERT_FIELD(ValueB			);
			CONVERT_FIELD(ValueC			);
			CONVERT_FIELD(SettlingTime		);
			CONVERT_FIELD(FirmwareVersion	);
			CONVERT_FIELD(BatteryVoltageEvvos	);
			CONVERT_FIELD(TransmitRate	);
			CONVERT_FIELD(DeviceType		);
			CONVERT_FIELD(Resolution		);
			CONVERT_FIELD(CountingMode	);

			CONVERT_FIELD(TransmitInterval);
			CONVERT_FIELD(BatteryIndicator);
			CONVERT_FIELD(Altitude);
			CONVERT_FIELD(SatelliteNr);
			CONVERT_FIELD(Vdop);
			CONVERT_FIELD(Hdop);
			CONVERT_FIELD(Longitude);
			CONVERT_FIELD(Latitude);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderEvvos::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	bool voltage = Model.find(MODEL_EVVOS_ONESENSE_PULSE_VOLTAGE) != std::string::npos;
	bool gnss = Model.find(MODEL_EVVOS_GNSS_SUFFIX) != std::string::npos;

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND,						DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
	if (voltage)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueA,					DEVIO_DATA_UINT		,isFr? "TensionCanalA":"VoltageChannelA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueB,					DEVIO_DATA_UINT		,isFr? "TensionCanalB":"VoltageChannelB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueC,					DEVIO_DATA_USHORT	,isFr? "CompteurImpulsions":"PulseCounter","",Model,deviceID, "","",OneDevice);
	}
	else
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueA,					DEVIO_DATA_UINT		,isFr? "CourantCanalA":"CurrentChannelA","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueB,					DEVIO_DATA_UINT		,isFr? "CourantCanalB":"CurrentChannelB","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ValueC,					DEVIO_DATA_USHORT	,isFr? "CompteurImpulsions":"PulseCounter","",Model,deviceID, "","",OneDevice);
	}

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SettlingTime	,				DEVIO_DATA_BYTE	,isFr? "TempsEtablissement":"SettlingTime","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FirmwareVersion,				DEVIO_DATA_BYTE	,isFr? "VersionFirmware":"FirmwareVersion","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BatteryVoltageEvvos,			DEVIO_DATA_BYTE	,isFr? "TensionBatterie":"BatteryVoltage","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TransmitRate,				DEVIO_DATA_BYTE	,isFr? "VitesseTransmission":"TransmitRate","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DeviceType,					DEVIO_DATA_BYTE	,isFr? "TypeCapteur":"DeviceType","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Resolution,					DEVIO_DATA_BOOL	,isFr? "Resolution":"Resolution","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CountingMode,				DEVIO_DATA_BOOL	,isFr? "ModeComptage":"CountingMode","",Model,deviceID, "","",OneDevice);

	if (gnss)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TransmitInterval,		DEVIO_DATA_BYTE	,isFr? "IntervalTransmission":"TransmitInterval","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BatteryIndicator,		DEVIO_DATA_BYTE	,isFr? "IndicateurBatterie":"BatteryIndicator","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Altitude,				DEVIO_DATA_USHORT,isFr? "Altitude":"Altitude","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SatelliteNr,				DEVIO_DATA_BYTE	,isFr? "SatelliteNr":"SatelliteNr","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Vdop,					DEVIO_DATA_FLOAT,isFr? "Vpod":"Vpod","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Hdop,					DEVIO_DATA_FLOAT,isFr? "Hpod":"Hpod","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Longitude,				DEVIO_DATA_DOUBLE,isFr? "Longitude":"Longitude","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Latitude,				DEVIO_DATA_DOUBLE,isFr? "Latitude":"Latitude","",Model,deviceID, "","",OneDevice);
	}
}

}}
