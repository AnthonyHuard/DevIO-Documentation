//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderEWATTCH_AMB.h"
#include "EWATTCH.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderEWATTCH_AMB::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if( msgData.SNR.validAndNewerThan(SNR) )
	{
		if( !SNR.valid() )
			usDataNumber += 1;

		SNR = msgData.SNR ;
	}

	if( msgData.LinkQuality.validAndNewerThan(LinkQuality) )
	{
		if( !LinkQuality.valid() )
			usDataNumber += 1;

		LinkQuality = msgData.LinkQuality ;
	}

	if( msgData.SeqNumber.validAndNewerThan(SeqNumber) )
	{
		if( !SeqNumber.valid())
			usDataNumber += 1;

		SeqNumber = msgData.SeqNumber ;
	}

	if( msgData.RSSI.validAndNewerThan(RSSI) )
	{
		if( !RSSI.valid() )
			usDataNumber += 1;

		RSSI = msgData.RSSI ;
	}

	if( msgData.SignalLevel.validAndNewerThan(SignalLevel))
	{
		if( !SignalLevel.valid())
			usDataNumber += 1;

		SignalLevel = msgData.SignalLevel ;
	}

	if( msgData.fcnt.validAndNewerThan(fcnt))
	{
		if( !fcnt.valid())
			usDataNumber += 1;

		fcnt = msgData.fcnt ;
	}

	if( msgData.Kind.validAndNewerThan(Kind) )
	{
		if( !Kind.valid())
			usDataNumber += 1;

		Kind = msgData.Kind ;
	}

	if( msgData.PayloadSize.validAndNewerThan(PayloadSize) )
	{
		if( !PayloadSize.valid())
			usDataNumber += 1;

		PayloadSize = msgData.PayloadSize ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature) )
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.Humidity.validAndNewerThan(Humidity) )
	{
		if( !Humidity.valid())
			usDataNumber += 1;

		Humidity = msgData.Humidity ;
	}

	if( msgData.CO2.validAndNewerThan(CO2) )
	{
		if( !CO2.valid())
			usDataNumber += 1;

		CO2 = msgData.CO2 ;
	}

	if( msgData.luminosity.validAndNewerThan(luminosity) )
	{
		if( !luminosity.valid())
			usDataNumber += 1;

		luminosity = msgData.luminosity ;
	}

	if( msgData.Presence.validAndNewerThan(Presence) )
	{
		if( !Presence.valid())
			usDataNumber += 1;

		Presence = msgData.Presence ;
	}

	if( msgData.IndexPresence.validAndNewerThan(IndexPresence) )
	{
		if( !IndexPresence.valid())
			usDataNumber += 1;

		IndexPresence = msgData.IndexPresence ;
	}

	if( msgData.Battery.validAndNewerThan(Battery) )
	{
		if( !Battery.valid() )
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}

	if( msgData.FirmWareVersion.validAndNewerThan(FirmWareVersion) )
	{
		if( !FirmWareVersion.valid() )
			usDataNumber += 1;

		FirmWareVersion = msgData.FirmWareVersion ;
	}

	if( msgData.Periodicity.validAndNewerThan(Periodicity) )
	{
		if( !Periodicity.valid() )
			usDataNumber += 1;

		Periodicity = msgData.Periodicity ;
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderEWATTCH_AMB::DecoderEWATTCH_AMB(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
void DecoderEWATTCH_AMB::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderEWATTCH_AMB::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderEWATTCH_AMB::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderEWATTCH_AMB::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderEWATTCH_AMB::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderEWATTCH_AMB::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderEWATTCH_AMB::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);

		if (data.size() > 1)
		{
			msgData.Kind = makeParameter((MessageKind)data[0], msgData.Timestamp);
			msgData.PayloadSize = makeParameter((USHORT)data[1], msgData.Timestamp);
			msgData.usDataNumber += 2;
		}

		size_t dataSize = (size_t)(msgData.PayloadSize + 2);
		if (msgData.Kind == PeriodicData && data.size()>= dataSize)
		{
			msgData.usBytePosition = 2 ;
			USHORT Index = 0;
			while( (msgData.usBytePosition < (msgData.PayloadSize +2)) && Index < 2)
			{
				msgData.PData= makeParameter((ObjectTypePData)data[msgData.usBytePosition], msgData.Timestamp);
				if (msgData.PData == TempType)
				{
					msgData.Temperature = makeParameter( GetTemperature(data[msgData.usBytePosition + 1], data[msgData.usBytePosition + 2]), msgData.Timestamp);
					msgData.usDataNumber += 1;
					msgData.usBytePosition += 3;
				}

				msgData.PData = makeParameter((ObjectTypePData)data[msgData.usBytePosition], msgData.Timestamp);
				if (msgData.PData == HumType)
				{
					msgData.Humidity = makeParameter( GetHumidity(data[msgData.usBytePosition + 1]), msgData.Timestamp);
					msgData.usDataNumber += 1;
					msgData.usBytePosition += 2;
				}
			
				msgData.PData = makeParameter((ObjectTypePData)data[msgData.usBytePosition], msgData.Timestamp);
				if (msgData.PData == CO2Type)
				{
					msgData.CO2 = makeParameter(double(data[msgData.usBytePosition + 2] * 0x100U + data[msgData.usBytePosition + 1]), msgData.Timestamp);
					msgData.usDataNumber += 1;
					msgData.usBytePosition += 3;
				}
			
				msgData.PData = makeParameter((ObjectTypePData)data[msgData.usBytePosition], msgData.Timestamp);
				if (msgData.PData == LumType)
				{
					msgData.luminosity = makeParameter(double(data[msgData.usBytePosition + 2] * 0x100U + data[msgData.usBytePosition + 1]), msgData.Timestamp);
					msgData.usDataNumber += 1;
					msgData.usBytePosition += 3;
				}
			
				msgData.PData = makeParameter((ObjectTypePData)data[msgData.usBytePosition], msgData.Timestamp);
				if (msgData.PData == PirType)
				{
					msgData.IndexPresence = makeParameter(GetPeriod(data[msgData.usBytePosition + 1], data[msgData.usBytePosition + 2]), msgData.Timestamp);
					msgData.Presence = makeParameter(GetPresence(data[msgData.usBytePosition + 2]), msgData.Timestamp);
					msgData.usDataNumber += 2;
					msgData.usBytePosition += 3;
				}

				Index ++;
			}
			
		}
		else if (msgData.Kind == StatusData && data.size()>= 12)
		{
			msgData.SData = makeParameter((ObjectTypeSData)data[2], msgData.Timestamp);
			msgData.SType= makeParameter((SensorType)data[3], msgData.Timestamp);
			if (msgData.SType == Ambience && msgData.SData == SnrType)
			{
				msgData.SData = makeParameter((ObjectTypeSData)data[4], msgData.Timestamp);
				if (msgData.SData == FirmVersion)
				{
					msgData.FirmWareVersion = makeParameter(GetVersione(data[5], data[6]), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}

				msgData.SData = makeParameter((ObjectTypeSData)data[7], msgData.Timestamp);
				if (msgData.SData == BatterylevelType)
				{
					msgData.Battery = makeParameter((byte)data[8], msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				msgData.SData = makeParameter((ObjectTypeSData)data[9], msgData.Timestamp);
				if (msgData.SData == PeriodicityType)
				{
					msgData.Periodicity = makeParameter(GetPeriod(data[10], data[11]), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
			}
		}
	}
return true;
}
bool DecoderEWATTCH_AMB::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for(size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();

		/*DecodeOneMessageObjenious(obj);*/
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

void DecoderEWATTCH_AMB::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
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

			if( boost::iequals(dataAddress, ADD_KIND) && msgData.Kind.valid())
			{
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if( boost::iequals(dataAddress, ADD_PayloadSize) && msgData.PayloadSize.valid())
			{
				sRecord.usState = devioValue << msgData.PayloadSize;
			}
			else if( boost::iequals(dataAddress, ADD_TEMP) && msgData.Temperature.valid())
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_HR) && msgData.Humidity.valid())
			{
				sRecord.usState = devioValue << msgData.Humidity;
			}
			else if( boost::iequals(dataAddress, ADD_LUM) && msgData.luminosity.valid())
			{
				sRecord.usState = devioValue << msgData.luminosity;
			}
			else if( boost::iequals(dataAddress, ADD_CO2) && msgData.CO2.valid())
			{
				sRecord.usState = devioValue <<  msgData.CO2;
			}
			else if( boost::iequals(dataAddress, ADD_PRESENCE) &&  msgData.Presence.valid())
			{
				sRecord.usState = devioValue << msgData.Presence;
			}
			else if( boost::iequals(dataAddress, ADD_INDEX_PRESENCE) &&  msgData.IndexPresence.valid())
			{
				sRecord.usState = devioValue << msgData.IndexPresence;
			}
			else if( boost::iequals(dataAddress, ADD_BATTERY) && msgData.Battery.valid())
			{
				sRecord.usState = devioValue << msgData.Battery;
			}
			else if( boost::iequals(dataAddress, ADD_FIRMWARE) && msgData.FirmWareVersion.valid())
			{
				sRecord.usState = devioValue << msgData.FirmWareVersion;
			}
			else if( boost::iequals(dataAddress, ADD_PERIODICITY) && msgData.FirmWareVersion.valid())
			{
				sRecord.usState = devioValue << msgData.Periodicity;
			}
			else if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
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

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderEWATTCH_AMB::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_S(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_STRING; \
		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(devioHistoRecord.usObjectType), devioHistoRecord.sValue); \
		devioHistoRecord.usState = devioValue << lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	if( lastValidMsgData.Kind.valid())
	{
		SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	}
	if( lastValidMsgData.PayloadSize.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PayloadSize, DEVIO_DATA_USHORT, PayloadSize);
	}
	if( lastValidMsgData.luminosity.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_LUM,luminosity);
	}
	if( lastValidMsgData.Humidity.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_HR, Humidity);
	}
	if( lastValidMsgData.CO2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_CO2,CO2);
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	}
	if( lastValidMsgData.Presence.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PRESENCE,DEVIO_DATA_BOOL, Presence);
	}
	if( lastValidMsgData.IndexPresence.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INDEX_PRESENCE, DEVIO_DATA_UINT,IndexPresence);
	}
	if( lastValidMsgData.FirmWareVersion.valid())
	{
		SET_HISTORICAL_RECORD_S(ADD_FIRMWARE,FirmWareVersion);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BATTERY,DEVIO_DATA_BYTE, Battery);
	}
	if( lastValidMsgData.Periodicity.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PERIODICITY,DEVIO_DATA_UINT, Periodicity);
	}
}
void DecoderEWATTCH_AMB::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	if(msgData.FirmWareVersion.valid() )
		usLen += std::string(msgData.FirmWareVersion).size() * 2;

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

			if( msgData.Kind.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Kind;
				object.sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.PayloadSize.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.PayloadSize;
				object.sTime.ulTimeT = msgData.PayloadSize.timestamp();
				aucAddress += ADD_PayloadSize;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PayloadSize.reset();
			}
			else if( msgData.Temperature.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Humidity.valid() )
			{ 
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Humidity;
				object.sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
			}
			else if( msgData.CO2.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.CO2;
				object.sTime.ulTimeT = msgData.CO2.timestamp();
				aucAddress += ADD_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2.reset();
			}
			else if( msgData.luminosity.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.luminosity;
				object.sTime.ulTimeT = msgData.luminosity.timestamp();
				aucAddress += ADD_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.luminosity.reset();
			}
			else if( msgData.IndexPresence.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IndexPresence;
				object.sTime.ulTimeT = msgData.IndexPresence.timestamp();
				aucAddress += ADD_INDEX_PRESENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IndexPresence.reset();
			}
			else if( msgData.Presence.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Presence;
				object.sTime.ulTimeT = msgData.Presence.timestamp();
				aucAddress += ADD_PRESENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Presence.reset();
			}
			else if( msgData.Battery.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Battery;
				object.sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_BATTERY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
			}
			else if( msgData.Periodicity.valid() )
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Periodicity;
				object.sTime.ulTimeT = msgData.Periodicity.timestamp();
				aucAddress += ADD_PERIODICITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Periodicity.reset();
			}
			else if( msgData.FirmWareVersion.valid() )
			{
				object.usType = DEVIO_DATA_STRING;
				std::string version = msgData.FirmWareVersion;
				
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = version.size() *sizeof(USHORT);
				object.sValue.sBuffer.usLength = version.size() *sizeof(USHORT);
				object.sValue.sBuffer.pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << version;
				object.sTime.ulTimeT = msgData.FirmWareVersion.timestamp();
				aucAddress += ADD_FIRMWARE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.FirmWareVersion.reset();
			}
			else if( msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
			}
			else if( msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
			}
		}

		DevIOReqSendL( (char*)m_serverName.c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
double DecoderEWATTCH_AMB::GetTemperature(byte first, byte second)
{
	return(	(double (second * 0x100U + first))/100);
}
double DecoderEWATTCH_AMB::GetHumidity(byte first)
{
	return (double(first) * 5 / 10);
}
UINT DecoderEWATTCH_AMB::GetPeriod(byte first, byte second)
{
	return(	UINT (second * 0x100U + first) *10);
}
bool DecoderEWATTCH_AMB::GetPresence(byte second)
{
	return((second & 0x01) == 0x01);
}
std::string DecoderEWATTCH_AMB::GetVersione(byte first, byte second)
{
	 std::stringstream ss;
	 ss<<(USHORT)second << '.' << (USHORT)first;

	return ss.str();
}
void DecoderEWATTCH_AMB::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,			DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PayloadSize,		DEVIO_DATA_USHORT,isFr? "SizeMessage":"MessageSize","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_INDEX_PRESENCE,	DEVIO_DATA_UINT,"IndexPresence","",Model,deviceID, "","Seconde",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PERIODICITY,		DEVIO_DATA_UINT,isFr? "Periodicite":"Periodicity","",Model,deviceID, "","Seconde",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,			DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,				DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","Humidite",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2,				DEVIO_DATA_DOUBLE,"Co2","",Model,deviceID, "","ppm",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,				DEVIO_DATA_DOUBLE,isFr? " Luminosite ":"luminosity","",Model,deviceID, "","lux",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESENCE,		DEVIO_DATA_BOOL,"Presence","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FIRMWARE,		DEVIO_DATA_STRING,"Version","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,			DEVIO_DATA_BYTE,isFr? "Batterie":"Battery","",Model,deviceID, "","",OneDevice);

	
}
}}