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
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderASCOEL.h"
#include "ASCOEL.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderASCOEL::MessageData::operator=(const MessageData& msgData)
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

	if( msgData.port.validAndNewerThan(port))
	{
		/*if( !port.valid())
			usDataNumber += 1;*/

		port = msgData.port ;
	}

	if( msgData.BatteryLevel.validAndNewerThan(BatteryLevel))
	{
		if( !BatteryLevel.valid())
			usDataNumber += 1;

		BatteryLevel = msgData.BatteryLevel ;
	}

	if( msgData.BatteryStatus.validAndNewerThan(BatteryStatus)) // ----- ASCOEL-CM868LR -----
	{
		if( !BatteryStatus.valid())
			usDataNumber += 1;

		BatteryStatus = msgData.BatteryStatus ;
	}

	if( msgData.Reed.validAndNewerThan(Reed))
	{
		if( !Reed.valid())
			usDataNumber += 1;

		Reed = msgData.Reed ;
	}

	if( msgData.Tamper.validAndNewerThan(Tamper))
	{
		if( !Tamper.valid())
			usDataNumber += 1;

		Tamper = msgData.Tamper ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature)) // ----- ASCOEL-TH868LR -----
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.Humidity.validAndNewerThan(Humidity))
	{
		if( !Humidity.valid())
			usDataNumber += 1;

		Humidity = msgData.Humidity ;
	}
}

	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderASCOEL::DecoderASCOEL(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderASCOEL::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderASCOEL::MessageData::setPort(unsigned int aPortValue,unsigned long aTime)
{
	this->port = makeParameter(aPortValue, (long) aTime);
	//this->usDataNumber++;
}

bool DecoderASCOEL::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);

		unsigned int port = 0;
		if(msgData.port.valid())
			port = msgData.port;
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage: port value not founded");
			return false;
		}

		switch(port)
		{
			case 9: //ALIVE
				{
					if(boost::iequals(m_model, MODEL_ASCOEL_CM868LR))
					{
						msgData.BatteryLevel = makeParameter((BYTE)(data[0] & 0x7F), msgData.Timestamp);
						msgData.Reed = makeParameter((data[1] & 0x01) != 0, msgData.Timestamp);
						msgData.Tamper = makeParameter((data[1] & 0x02) != 0, msgData.Timestamp);
						msgData.BatteryStatus = makeParameter((data[1] & 0x04) != 0, msgData.Timestamp);
						msgData.usDataNumber += 4;
					}
					else if(boost::iequals(m_model, MODEL_ASCOEL_TH868LR))
					{
						msgData.BatteryLevel = makeParameter((BYTE)(data[0] & 0x7F), msgData.Timestamp);
						msgData.Temperature = makeParameter(getTempHr(data[1], data[2], data[3], data[4]), msgData.Timestamp);
						msgData.Humidity = makeParameter(getTempHr(data[5], data[6], data[7], data[8]), msgData.Timestamp);
						msgData.usDataNumber += 3;
					}
				}
				break;
			case 30 : // Specific Sensor Information message 
				{
					if(boost::iequals(m_model, MODEL_ASCOEL_CM868LR))
					{
						msgData.Reed = makeParameter((data[0] & 0x01) != 0, msgData.Timestamp);
						msgData.Tamper = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp);
						msgData.BatteryStatus = makeParameter((data[0] & 0x04) != 0, msgData.Timestamp);
						msgData.usDataNumber += 3;
					}
				}
				break;
			default:
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage: port value (%d) not supported") % port;
				return false;
		}
	}

return true;
}

float DecoderASCOEL::getTempHr(byte firstBy, byte secondBy, byte thirdBy, byte fourthBy)
{
	union {
			float f;
			BYTE byte[4];
			} u;

	// little endian
	u.byte[3] = fourthBy;
	u.byte[2] = thirdBy;
	u.byte[1] = secondBy;
	u.byte[0] = firstBy;

	return u.f;
}
bool DecoderASCOEL::DecodeMessage(const json_spirit::mArray& dataArray)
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

void DecoderASCOEL::setRecord(MessageData& msgData)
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
			else if( boost::iequals(dataAddress, ADD_BATTERY_LEVEL) && msgData.BatteryLevel.valid())
			{
				sRecord.usState = devioValue << msgData.BatteryLevel;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_BATTERY) && msgData.BatteryStatus.valid()) // ----- ASCOEL-CM868LR -----
			{
				sRecord.usState = devioValue << msgData.BatteryStatus;
			}
			else if( boost::iequals(dataAddress, ADD_REED) && msgData.Reed.valid())
			{
				sRecord.usState = devioValue << msgData.Reed;
			}
			else if( boost::iequals(dataAddress, ADD_TAMPER) && msgData.Tamper.valid())
			{
				sRecord.usState = devioValue << msgData.Tamper;
			}
			else if( boost::iequals(dataAddress, ADD_TEMP) &&  msgData.Temperature.valid()) // ----- ASCOEL-TH868LR -----
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_HUM) &&  msgData.Humidity.valid())
			{
				sRecord.usState = devioValue << msgData.Humidity;
			}
			
			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderASCOEL::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

			if( msgData.SNR.valid())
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
			else if( msgData.BatteryLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.BatteryLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BatteryLevel.timestamp();
				aucAddress += ADD_BATTERY_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BatteryLevel.reset();
			}
			else if( msgData.BatteryStatus.valid()) // ----- ASCOEL-CM868LR -----
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.BatteryStatus;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BatteryStatus.timestamp();
				aucAddress += ADD_LOW_BATTERY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BatteryStatus.reset();
			}
			else if( msgData.Reed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Reed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Reed.timestamp();
				aucAddress += ADD_REED;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Reed.reset();
			}
			else if( msgData.Tamper.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Tamper;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Tamper.timestamp();
				aucAddress += ADD_TAMPER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Tamper.reset();
			}
			else if( msgData.Temperature.valid()) // ----- ASCOEL-TH868LR -----
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Humidity.valid())
			{
				object.usType = DEVIO_DATA_FLOAT;
				object.sValue.f = msgData.Humidity;
				object.sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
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
void DecoderASCOEL::SendUnsollData(std::string parameter)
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
	if( lastValidMsgData.BatteryLevel.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BATTERY_LEVEL, DEVIO_DATA_BYTE, BatteryLevel);
	}	
	if( lastValidMsgData.BatteryStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LOW_BATTERY, DEVIO_DATA_BOOL, BatteryStatus);
	}	
	if( lastValidMsgData.Reed.valid())
	{
		SET_HISTORICAL_RECORD(ADD_REED, DEVIO_DATA_BOOL, Reed);
	}
	if( lastValidMsgData.Tamper.valid())
	{
		SET_HISTORICAL_RECORD(ADD_TAMPER, DEVIO_DATA_BOOL, Tamper);
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_TEMP, Temperature);
	}
	if( lastValidMsgData.Humidity.valid())
	{
		SET_HISTORICAL_RECORD_F(ADD_HUM, Humidity);
	}
}
void DecoderASCOEL::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_LEVEL, DEVIO_DATA_BYTE, isFr? "Niveau de batterie":ADD_BATTERY_LEVEL, "",Model, deviceID, "", "", OneDevice);

	if(Model == MODEL_ASCOEL_CM868LR)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LOW_BATTERY,	DEVIO_DATA_BOOL, isFr? "BATTERIE_FAIBLE":ADD_LOW_BATTERY, "",Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REED,			DEVIO_DATA_BOOL, ADD_REED, "", Model,deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TAMPER,		DEVIO_DATA_BOOL, ADD_TAMPER, "", Model,deviceID, "", "", OneDevice);
	}
	else if(Model == MODEL_ASCOEL_TH868LR)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HUM,	DEVIO_DATA_FLOAT,isFr? "Humidite":"Humidity","", Model, deviceID, "", "Humidite", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TEMP,	DEVIO_DATA_FLOAT,"Temperature","", Model, deviceID, "", "Temperature", OneDevice);
	}
}
}}