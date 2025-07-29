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

#include "DecoderEXEM.h"
#include "EXEM.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderEXEM::MessageData::operator=(const MessageData& msgData)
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

	if( msgData.ElectricField.validAndNewerThan(ElectricField) )
	{
		if( !ElectricField.valid())
			usDataNumber += 1;

		ElectricField = msgData.ElectricField ;
	}

	if( msgData.Vx.validAndNewerThan(Vx) )
	{
		if( !Vx.valid())
			usDataNumber += 1;

		Vx = msgData.Vx ;
	}

	if( msgData.Vy.validAndNewerThan(Vy) )
	{
		if( !Vy.valid())
			usDataNumber += 1;

		Vy = msgData.Vy ;
	}

	if( msgData.Vz.validAndNewerThan(Vz) )
	{
		if( !Vz.valid())
			usDataNumber += 1;

		Vz = msgData.Vz ;
	}

	if( msgData.Temperature.validAndNewerThan(Temperature) )
	{
		if( !Temperature.valid())
			usDataNumber += 1;

		Temperature = msgData.Temperature ;
	}

	if( msgData.Vbat.validAndNewerThan(Vbat) )
	{
		if( !Vbat.valid())
			usDataNumber += 1;

		Vbat = msgData.Vbat ;
	}

	if( msgData.Battery.validAndNewerThan(Battery) )
	{
		if( !Battery.valid())
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}

	if( msgData.BackupBattery.validAndNewerThan(BackupBattery) )
	{
		if( !BackupBattery.valid())
			usDataNumber += 1;

		BackupBattery = msgData.BackupBattery ;
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderEXEM::DecoderEXEM(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderEXEM::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderEXEM::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderEXEM::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderEXEM::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderEXEM::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderEXEM::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderEXEM::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data(codage little-endian)
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() >= 11)
		{
			msgData.ElectricField = makeParameter((double)(data[1] * 0x100 + data[0])/100, msgData.Timestamp);
			msgData.Vx = makeParameter(GetVoltage(data[2], data[3]), msgData.Timestamp);
			msgData.Vy = makeParameter(GetVoltage(data[4], data[5]), msgData.Timestamp);
			msgData.Vz = makeParameter(GetVoltage(data[6],data[7]), msgData.Timestamp);
			msgData.Temperature = makeParameter(GetTemperature(data[8]), msgData.Timestamp);
			msgData.Vbat = makeParameter((unsigned short)data[9], msgData.Timestamp); // tension de la batterie en volt(vraie valeur /10)
			// Flags (data[10]) : 000X2000X1
			// X1 -> Battery.
			msgData.Battery			= makeParameter((data[10] & 0x01) != 0, msgData.Timestamp);
			//X2 -> passage sur la pile de secours.
			msgData.BackupBattery	= makeParameter((data[10] & 0x10) != 0, msgData.Timestamp);
			msgData.usDataNumber += 8;
		}
	}
return true;
}

int DecoderEXEM::GetVoltage(byte first, byte second)
{
	 int voltage= ((second<<8)|first) &0xFFFF;
	 if (0x8000 & voltage)
        voltage = - (0x010000 - voltage);
    return voltage;
}
SHORT DecoderEXEM::GetTemperature(byte first)
{
	byte byTemp = first &0xFF;
    if (0x80 & byTemp) 
        byTemp = - (0x0100 - byTemp);
	 return (SHORT)byTemp;
}
bool DecoderEXEM::DecodeMessage(const json_spirit::mArray& dataArray)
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

void DecoderEXEM::setRecord(MessageData& msgData)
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
				sRecord.sTime.ulTimeT = (ULONG)msgData.SeqNumber.timestamp();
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
			else if( boost::iequals(dataAddress, ADD_ELECTRIC_FIELD) && msgData.ElectricField.valid())
			{
				sRecord.usState = devioValue << msgData.ElectricField;
			}
			else if( boost::iequals(dataAddress, ADD_Vx) && msgData.Vx.valid())
			{
				sRecord.usState = devioValue << msgData.Vx;
			}
			else if( boost::iequals(dataAddress, ADD_Vy) && msgData.Vy.valid())
			{
				sRecord.usState = devioValue << msgData.Vy;
			}
			else if( boost::iequals(dataAddress, ADD_Vz) && msgData.Vz.valid())
			{
				sRecord.usState = devioValue << msgData.Vz;
			}
			else if( boost::iequals(dataAddress, ADD_TEMP) && msgData.Temperature.valid())
			{
				sRecord.usState = devioValue << msgData.Temperature;
			}
			else if( boost::iequals(dataAddress, ADD_Vbat) && msgData.Vbat.valid())
			{
				sRecord.usState = devioValue << msgData.Vbat;
			}
			else if( boost::iequals(dataAddress, ADD_BATTERY) &&  msgData.Battery.valid())
			{
				sRecord.usState = devioValue << msgData.Battery;
			}
			else if( boost::iequals(dataAddress, ADD_BACKUP_BATTERY) &&  msgData.BackupBattery.valid())
			{
				sRecord.usState = devioValue << msgData.BackupBattery;
			}
			

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderEXEM::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );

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
			else if( msgData.ElectricField.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.ElectricField;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ElectricField.timestamp();
				aucAddress += ADD_ELECTRIC_FIELD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ElectricField.reset();
			}
			else if( msgData.Vx.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.Vx;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Vx.timestamp();
				aucAddress += ADD_Vx;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Vx.reset();
			}
			else if( msgData.Vy.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.Vy;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Vy.timestamp();
				aucAddress += ADD_Vy;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Vy.reset();
			}
			else if( msgData.Vz.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.Vz;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Vz.timestamp();
				aucAddress += ADD_Vz;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Vz.reset();
			}
			else if( msgData.Temperature.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_SHORT;
				pSrvRead->sObject[usCmp].sValue.s = msgData.Temperature;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
			}
			else if( msgData.Vbat.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Vbat;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Vbat.timestamp();
				aucAddress += ADD_Vbat;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Vbat.reset();
			}
			else if( msgData.Battery.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Battery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_BATTERY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
			}
			else if( msgData.BackupBattery.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.BackupBattery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.BackupBattery.timestamp();
				aucAddress += ADD_BACKUP_BATTERY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.BackupBattery.reset();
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
void DecoderEXEM::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_SHORT(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_SHORT; \
		devioHistoRecord.sValue.s = lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_I(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_INT; \
		devioHistoRecord.sValue.i = lastValidMsgData.param; \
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
	if( lastValidMsgData.ElectricField.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_ELECTRIC_FIELD, ElectricField);
	}
	if( lastValidMsgData.Vx.valid())
	{
		SET_HISTORICAL_RECORD_I(ADD_Vx, Vx);
	}
	if( lastValidMsgData.Vy.valid())
	{
		SET_HISTORICAL_RECORD_I(ADD_Vy, Vy);
	}
	if( lastValidMsgData.Vz.valid())
	{
		SET_HISTORICAL_RECORD_I(ADD_Vz, Vz);
	}
	if( lastValidMsgData.Temperature.valid())
	{
		SET_HISTORICAL_RECORD_SHORT(ADD_TEMP,Temperature);
	}
	if( lastValidMsgData.Vbat.valid())
	{
		SET_HISTORICAL_RECORD(ADD_Vbat, DEVIO_DATA_USHORT, Vbat);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BATTERY, DEVIO_DATA_BOOL, Battery);
	}
	if( lastValidMsgData.BackupBattery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_BACKUP_BATTERY, DEVIO_DATA_BOOL, BackupBattery);
	}
}
void DecoderEXEM::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_ELECTRIC_FIELD,		DEVIO_DATA_DOUBLE,isFr?"Champ Electrique":"Electric Field","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Vx,					DEVIO_DATA_INT,"Vx","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Vy,					DEVIO_DATA_INT,"Vy","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Vz,					DEVIO_DATA_INT,"Vz","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,				DEVIO_DATA_SHORT,"Temperature","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_Vbat,				DEVIO_DATA_USHORT,isFr?"Voltage de Batterie":"Battery Voltage","",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BATTERY,				DEVIO_DATA_BOOL,isFr? "Batterie":"Battery","",Model,deviceID, "","1=faible 0=OK",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_BACKUP_BATTERY,		DEVIO_DATA_BOOL,isFr? "Pile de Secours":"Backup Battery","",Model,deviceID, "","",OneDevice);
}
}}