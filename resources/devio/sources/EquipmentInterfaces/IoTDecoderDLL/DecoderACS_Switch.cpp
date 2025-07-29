//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderACS_Switch.h"
#include "INEO_SENSE.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderACS_Switch::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if( msgData.Kind.validAndNewerThan(Kind) )
	{
		if( !Kind.valid() )
			usDataNumber += 1;

		Kind = msgData.Kind ;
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

	if( msgData.Battery.validAndNewerThan(Battery))
	{
		if( !Battery.valid())
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}

	if( msgData.SwitchState.validAndNewerThan(SwitchState))
	{
		if( !SwitchState.valid())
			usDataNumber += 1;

		SwitchState = msgData.SwitchState ;
	}
	
	if( msgData.HighTemperature.validAndNewerThan(HighTemperature))
	{
		if( !HighTemperature.valid())
			usDataNumber += 1;

		HighTemperature = msgData.HighTemperature ;
	}

	if( msgData.LowTemperature.validAndNewerThan(LowTemperature))
	{
		if( !LowTemperature.valid())
			usDataNumber += 1;

		LowTemperature = msgData.LowTemperature ;
	}

	if( msgData.HighHygrometry.validAndNewerThan(HighHygrometry))
	{
		if( !HighHygrometry.valid())
			usDataNumber += 1;

		HighHygrometry = msgData.HighHygrometry ;
	}
	
	if( msgData.LowHygrometry.validAndNewerThan(LowHygrometry))
	{
		if( !LowHygrometry.valid())
			usDataNumber += 1;

		LowHygrometry = msgData.LowHygrometry ;
	}
	
	if( msgData.MemsError.validAndNewerThan(MemsError))
	{
		if( !MemsError.valid())
			usDataNumber += 1;

		MemsError = msgData.MemsError ;
	}
		
	if( msgData.MensRefference.validAndNewerThan(MensRefference))
	{
		if( !MensRefference.valid())
			usDataNumber += 1;

		MensRefference = msgData.MensRefference ;
	}
				
	if( msgData.ActiveStateCount.validAndNewerThan(ActiveStateCount))
	{
		if( !ActiveStateCount.valid())
			usDataNumber += 1;

		ActiveStateCount = msgData.ActiveStateCount ;
	}

	if( msgData.InactiveStateCount.validAndNewerThan(InactiveStateCount))
	{
		if( !InactiveStateCount.valid())
			usDataNumber += 1;

		InactiveStateCount = msgData.InactiveStateCount ;
	}	
		
	if( msgData.Temperature.validAndNewerThan(Temperature))
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}	

	if( msgData.Hygrometry.validAndNewerThan(Hygrometry))
	{
		if( !Hygrometry.valid())
			usDataNumber += 1;

		Hygrometry = msgData.Hygrometry ;
	}	
	
	if( msgData.SrcManaged.validAndNewerThan(SrcManaged))
	{
		if( !SrcManaged.valid())
			usDataNumber += 1;

		SrcManaged = msgData.SrcManaged ;
	}	

	if( msgData.SrcConf.validAndNewerThan(SrcConf))
	{
		if( !SrcConf.valid())
			usDataNumber += 1;

		SrcConf = msgData.SrcConf ;
	}	

	if( msgData.EvtSrc.validAndNewerThan(EvtSrc))
	{
		if( !EvtSrc.valid())
			usDataNumber += 1;

		EvtSrc = msgData.EvtSrc ;
	}	

	if( msgData.EvtSrcConf.validAndNewerThan(EvtSrcConf))
	{
		if( !EvtSrcConf.valid())
			usDataNumber += 1;

		EvtSrcConf = msgData.EvtSrcConf ;
	}	
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderACS_Switch::DecoderACS_Switch(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderACS_Switch::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderACS_Switch::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderACS_Switch::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderACS_Switch::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderACS_Switch::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderACS_Switch::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderACS_Switch::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0)
		{
			msgData.Kind = makeParameter((MessageKind)data[0], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}

		if (msgData.Kind == ALARM_V2 && data.size()>= 26) // 7bytes - ACS-Cylinder optional field  -> total 33bytes
		{
			msgData.EvtSrc = makeParameter(data[5], msgData.Timestamp);
			msgData.EvtSrcConf = makeParameter(data[6], msgData.Timestamp);
			if(msgData.EvtSrc == TEMPERATURE)
			{
				msgData.HighTemperature	= makeParameter(data[7] == HIGH_THRESHOLD, msgData.Timestamp);
				msgData.LowTemperature	= makeParameter(data[7] == LOW_THRESHOLD, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
			else if(msgData.EvtSrc  == HUMIDITY)
			{
				msgData.HighHygrometry	= makeParameter(data[7] == HIGH_THRESHOLD, msgData.Timestamp);
				msgData.LowHygrometry	= makeParameter(data[7] == LOW_THRESHOLD, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
			else if(msgData.EvtSrc == MEMS && data[7] >= MEMS_ERROR)
			{
				msgData.MemsError	= makeParameter(data[7] == MEMS_ERROR, msgData.Timestamp);
				msgData.MensRefference	= makeParameter(data[7] == MEMS_REFERENCE, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
			else
			{
				msgData.SwitchState = makeParameter(data[7]!= 0, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}

			msgData.ActiveStateCount = makeParameter(data[8] * 0x1000000U + data[9] * 0x10000U + data[10] * 0x100U + data[11], msgData.Timestamp);
			msgData.InactiveStateCount = makeParameter(data[12] * 0x1000000U + data[13] * 0x10000U + data[14] * 0x100U + data[15], msgData.Timestamp);
			msgData.Battery = makeParameter(data[16], msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperatureAndHum(data[17], data[18]), msgData.Timestamp);
			msgData.Hygrometry = makeParameter(GetTemperatureAndHum(data[19], data[20]), msgData.Timestamp);
			msgData.usDataNumber += 7;

		}
		else if (msgData.Kind == PRESENCE_V2 && data.size() >= 27) // 7bytes - ACS-Cylinder optional field  -> total 34bytes
		{
			msgData.SrcManaged = makeParameter(data[5], msgData.Timestamp);
			msgData.SrcConf = makeParameter(data[6], msgData.Timestamp);
			msgData.SwitchState = makeParameter(data[7]!= 0, msgData.Timestamp);
			msgData.ActiveStateCount = makeParameter(data[8] * 0x1000000U + data[9] * 0x10000U + data[10] * 0x100U + data[11], msgData.Timestamp);
			msgData.InactiveStateCount = makeParameter(data[12] * 0x1000000U + data[13] * 0x10000U + data[14] * 0x100U + data[15], msgData.Timestamp);
			msgData.Battery = makeParameter(data[16], msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperatureAndHum(data[17], data[18]), msgData.Timestamp);
			msgData.Hygrometry = makeParameter(GetTemperatureAndHum(data[19], data[20]), msgData.Timestamp);
			msgData.usDataNumber += 8;
		}
	}
	return true;
}

double DecoderACS_Switch::GetTemperatureAndHum(byte first, byte second)
{
	 int temp= ((first<<8)|second) &0xFFFF;
	 if (0x8000 & temp)
        temp = - (0x010000 - temp);
    return (double)temp/256;
}
bool DecoderACS_Switch::DecodeMessage(const json_spirit::mArray& dataArray)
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

void DecoderACS_Switch::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			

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
				sRecord.sTime.ulTimeT = (ULONG)msgData.SNR.timestamp();
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.LinkQuality.timestamp();
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.SeqNumber.timestamp();
				sRecord.usState = devioValue <<  msgData.SeqNumber;
			}
			else if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.RSSI.timestamp();
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.SignalLevel.timestamp();
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.fcnt.timestamp();
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Kind.timestamp();
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if( boost::iequals(dataAddress, ADD_BATTERY_LEVEL) &&  msgData.Battery.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Battery.timestamp();
				sRecord.usState = devioValue << msgData.Battery;
			}
			else if( boost::iequals(dataAddress, ADD_SRC_MANAGED) &&  msgData.SrcManaged.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.SrcManaged.timestamp();
				sRecord.usState = devioValue << msgData.SrcManaged;
			}
			else if( boost::iequals(dataAddress, ADD_SRC_CONF) &&  msgData.SrcConf.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.SrcConf.timestamp();
				sRecord.usState = devioValue << msgData.SrcConf;
			}
			else if( boost::iequals(dataAddress, ADD_EVT_SRC) &&  msgData.EvtSrc.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.EvtSrc.timestamp();
				sRecord.usState = devioValue << msgData.EvtSrc;
			}
			else if( boost::iequals(dataAddress, ADD_EVT_SRC_CONF) &&  msgData.EvtSrcConf.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.EvtSrcConf.timestamp();
				sRecord.usState = devioValue << msgData.EvtSrcConf;
			}
			else if( boost::iequals(dataAddress, ADD_SWITCH_STATE) &&  msgData.SwitchState.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.SwitchState.timestamp();
				sRecord.usState = devioValue << msgData.SwitchState;
			}
			else if( boost::iequals(dataAddress, ADD_ACTIVE_STATE_COUNTER) &&  msgData.ActiveStateCount.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.ActiveStateCount.timestamp();
				sRecord.usState = devioValue << msgData.ActiveStateCount;
			}
			else if( boost::iequals(dataAddress, ADD_INACTIVE_STATE_COUNTER) &&  msgData.InactiveStateCount.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.InactiveStateCount.timestamp();
				sRecord.usState = devioValue << msgData.InactiveStateCount;
			}
			else if( boost::iequals(dataAddress, ADD_TEMP) &&  msgData.Temperature.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Temperature.timestamp();
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_HUM) &&  msgData.Hygrometry.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Hygrometry.timestamp();
				sRecord.usState = devioValue << msgData.Hygrometry;
			}
			else if( boost::iequals(dataAddress, ADD_INS_HIGH_TEMP) &&  msgData.HighTemperature.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.HighTemperature.timestamp();
				sRecord.usState = devioValue << msgData.HighTemperature;
			}
			else if( boost::iequals(dataAddress, ADD_INS_LOW_TEMP) &&  msgData.LowTemperature.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.LowTemperature.timestamp();
				sRecord.usState = devioValue << msgData.LowTemperature;
			}
			else if( boost::iequals(dataAddress, ADD_INS_HIGH_HUM) &&  msgData.HighHygrometry.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.HighHygrometry.timestamp();
				sRecord.usState = devioValue << msgData.HighHygrometry;
			}
			else if( boost::iequals(dataAddress, ADD_INS_LOW_HUM) &&  msgData.LowHygrometry.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.LowHygrometry.timestamp();
				sRecord.usState = devioValue << msgData.LowHygrometry;
			}
			else if( boost::iequals(dataAddress, ADD_MEMS_ERROR) &&  msgData.MemsError.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.MemsError.timestamp();
				sRecord.usState = devioValue << msgData.MemsError;
			}
			else if( boost::iequals(dataAddress, ADD_MEMS_REFERENCE) &&  msgData.MensRefference.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.MensRefference.timestamp();
				sRecord.usState = devioValue << msgData.MensRefference;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderACS_Switch::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

			if( msgData.Kind.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Kind;
				object.sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.SNR.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SNR;
				object.sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LinkQuality;
				object.sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				object.usType = DEVIO_DATA_ULONG;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SeqNumber;
				object.sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RSSI;
				object.sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SignalLevel;
				object.sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
			}
			else if( msgData.fcnt.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.fcnt;
				object.sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
			}
			else if( msgData.Battery.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Battery;
				object.sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_BATTERY_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
			}
			else if( msgData.SrcManaged.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SrcManaged;
				object.sTime.ulTimeT = msgData.SrcManaged.timestamp();
				aucAddress += ADD_SRC_MANAGED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SrcManaged.reset();
			}
			else if( msgData.SrcConf.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SrcConf;
				object.sTime.ulTimeT = msgData.SrcConf.timestamp();
				aucAddress += ADD_SRC_CONF;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SrcConf.reset();
			}
			else if( msgData.SwitchState.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SwitchState;
				object.sTime.ulTimeT = msgData.SwitchState.timestamp();
				aucAddress += ADD_SWITCH_STATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SwitchState.reset();
			}
			else if( msgData.EvtSrc.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.EvtSrc;
				object.sTime.ulTimeT = msgData.EvtSrc.timestamp();
				aucAddress += ADD_EVT_SRC;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.EvtSrc.reset();
			}
			else if( msgData.EvtSrcConf.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.EvtSrcConf;
				object.sTime.ulTimeT = msgData.EvtSrcConf.timestamp();
				aucAddress += ADD_EVT_SRC_CONF;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.EvtSrcConf.reset();
			}
			else if( msgData.ActiveStateCount.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ActiveStateCount;
				object.sTime.ulTimeT = msgData.ActiveStateCount.timestamp();
				aucAddress += ADD_ACTIVE_STATE_COUNTER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ActiveStateCount.reset();
			}
			else if( msgData.InactiveStateCount.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.InactiveStateCount;
				object.sTime.ulTimeT = msgData.InactiveStateCount.timestamp();
				aucAddress += ADD_INACTIVE_STATE_COUNTER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InactiveStateCount.reset();
			}
			else if( msgData.Temperature.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Hygrometry.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Hygrometry;
				object.sTime.ulTimeT = msgData.Hygrometry.timestamp();
				aucAddress += ADD_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Hygrometry.reset();
			}
			else if( msgData.HighTemperature.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HighTemperature;
				object.sTime.ulTimeT = msgData.HighTemperature.timestamp();
				aucAddress += ADD_INS_HIGH_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighTemperature.reset();
			}
			else if( msgData.LowTemperature.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LowTemperature;
				object.sTime.ulTimeT = msgData.LowTemperature.timestamp();
				aucAddress += ADD_INS_LOW_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowTemperature.reset();
			}
			else if( msgData.HighHygrometry.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HighHygrometry;
				object.sTime.ulTimeT = msgData.HighHygrometry.timestamp();
				aucAddress += ADD_INS_HIGH_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighHygrometry.reset();
			}
			else if( msgData.LowHygrometry.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LowHygrometry;
				object.sTime.ulTimeT = msgData.LowHygrometry.timestamp();
				aucAddress += ADD_INS_LOW_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LowHygrometry.reset();
			}
			else if( msgData.MemsError.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MemsError;
				object.sTime.ulTimeT = msgData.MemsError.timestamp();
				aucAddress += ADD_MEMS_ERROR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MemsError.reset();
			}
			else if( msgData.MensRefference.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.MensRefference;
				object.sTime.ulTimeT = msgData.MensRefference.timestamp();
				aucAddress += ADD_MEMS_REFERENCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MensRefference.reset();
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

void DecoderACS_Switch::SendUnsollData(std::string parameter)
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

	if( lastValidMsgData.Kind.valid())
	{
		SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	}
	if( lastValidMsgData.SNR.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	}
	if( lastValidMsgData.LinkQuality.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	}
	if(  lastValidMsgData.SeqNumber.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	}
	if( lastValidMsgData.RSSI.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	}
	if( lastValidMsgData.SignalLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	}
	if( lastValidMsgData.fcnt.valid())
	{
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BATTERY_LEVEL, DEVIO_DATA_BYTE, Battery);
	}
	if( lastValidMsgData.SrcManaged.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SRC_MANAGED, DEVIO_DATA_BYTE, SrcManaged);
	}
	if( lastValidMsgData.SrcConf.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SRC_CONF, DEVIO_DATA_BYTE, SrcConf);
	}
	if( lastValidMsgData.EvtSrc.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EVT_SRC, DEVIO_DATA_BYTE, EvtSrc);
	}
	if( lastValidMsgData.EvtSrcConf.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EVT_SRC_CONF, DEVIO_DATA_BYTE, EvtSrcConf);
	}
	if( lastValidMsgData.SwitchState.valid())
	{
		SET_HISTORICAL_RECORD(ADD_SWITCH_STATE, DEVIO_DATA_BOOL, SwitchState);
	}
	if( lastValidMsgData.ActiveStateCount.valid())
	{
		SET_HISTORICAL_RECORD(ADD_ACTIVE_STATE_COUNTER, DEVIO_DATA_UINT, ActiveStateCount);
	}
	if( lastValidMsgData.InactiveStateCount.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INACTIVE_STATE_COUNTER, DEVIO_DATA_UINT, InactiveStateCount);
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature);
	}
	if( lastValidMsgData.Hygrometry.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_HUM, Hygrometry);
	}
	if( lastValidMsgData.HighTemperature.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INS_HIGH_TEMP, DEVIO_DATA_BOOL, HighTemperature);
	}
	if( lastValidMsgData.LowTemperature.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INS_LOW_TEMP, DEVIO_DATA_BOOL, LowTemperature);
	}
	if( lastValidMsgData.HighHygrometry.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INS_HIGH_HUM, DEVIO_DATA_BOOL, HighHygrometry);
	}
	if( lastValidMsgData.LowHygrometry.valid())
	{
		SET_HISTORICAL_RECORD(ADD_INS_LOW_HUM, DEVIO_DATA_BOOL, LowHygrometry);
	}
	if( lastValidMsgData.MemsError.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MEMS_ERROR, DEVIO_DATA_BOOL, MemsError);
	}
	if( lastValidMsgData.MensRefference.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MEMS_REFERENCE, DEVIO_DATA_BOOL, MensRefference);
	}
}
void DecoderACS_Switch::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND,	DEVIO_DATA_USHORT, isFr? "TypeMessage":"MessageKind", "",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP,	DEVIO_DATA_DOUBLE,	"Temperature", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HUM,	DEVIO_DATA_DOUBLE, isFr? "Humidite":"Humidity", "",Model,deviceID, "","",OneDevice);
	
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ACTIVE_STATE_COUNTER,		DEVIO_DATA_UINT, isFr? "CompteurEtatActif":"ActiveStateCounter", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INACTIVE_STATE_COUNTER,	DEVIO_DATA_UINT, isFr? "CompteurEtatInactif":"InactiveStateCounter", "",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INS_HIGH_TEMP,	DEVIO_DATA_BOOL, isFr? "TemperatureHaute":"HighTemperature", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INS_LOW_TEMP,		DEVIO_DATA_BOOL, isFr? "TemperatureBasse":"LowTemperature", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INS_HIGH_HUM,		DEVIO_DATA_BOOL, isFr? "HumiditeHaute":"HighHumidity", "",Model,deviceID, "","",OneDevice);	
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INS_LOW_HUM,		DEVIO_DATA_BOOL, isFr? "HumiditeBasse":"LowHumidity", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SWITCH_STATE,		DEVIO_DATA_BOOL, isFr? "EtatSwitch":"SwitchState", "",Model,deviceID, "","",OneDevice);	
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MEMS_ERROR,		DEVIO_DATA_BOOL, isFr? "ErreurMems":"MemsError", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MEMS_REFERENCE,	DEVIO_DATA_BOOL, isFr? "ReferenceMems":"MemsReference", "",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SRC_MANAGED,	 DEVIO_DATA_BYTE, "SourceManaged", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SRC_CONF,		 DEVIO_DATA_BYTE, "SourceConf", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_EVT_SRC,		 DEVIO_DATA_BYTE, "EventSource", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_EVT_SRC_CONF,	 DEVIO_DATA_BYTE, "EventSrcConf", "",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_LEVEL, DEVIO_DATA_BYTE, isFr? "NiveauBatterie":ADD_BATTERY_LEVEL, "",Model, deviceID, "", "", OneDevice);
}
}}