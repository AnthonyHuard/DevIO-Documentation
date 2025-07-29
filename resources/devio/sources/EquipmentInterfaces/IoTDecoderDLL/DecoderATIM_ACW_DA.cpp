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

#include "DecoderATIM_ACW_DA.h"
#include "ATIM.h"
#include <DevIOKitValue.h>

namespace DevIO { namespace IoT {

void DecoderATIM_ACW_DA::MessageData::operator=(const MessageData& msgData)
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

	if( msgData.Value.validAndNewerThan(Value) )
	{
		if( !Value.valid())
			usDataNumber += 1;

		Value = msgData.Value ;
	}

	if( msgData.Mesure.validAndNewerThan(Mesure) )
	{
		if( !Mesure.valid() )
			usDataNumber += 1;

		Mesure = msgData.Mesure ;
	}

	if( msgData.LowAlert.validAndNewerThan(LowAlert))
	{
		if( !LowAlert.valid() )
			usDataNumber += 1;

		LowAlert = msgData.LowAlert ;
	}

	if( msgData.HighAlert.validAndNewerThan(HighAlert) )
	{
		if( !HighAlert.valid() )
			usDataNumber += 1;

		HighAlert = msgData.HighAlert ;
	}

	if( msgData.LowBattery.validAndNewerThan(LowBattery) )
	{
		if( !LowBattery.valid() )
			usDataNumber += 1;

		LowBattery = msgData.LowBattery ;
	}

	if( msgData.FrameCounter.validAndNewerThan(FrameCounter) )
	{
		if( !FrameCounter.valid() )
			usDataNumber += 1;

		FrameCounter = msgData.FrameCounter ;
	}

	if( msgData.Di1.validAndNewerThan(Di1) )
	{
		if( !Di1.valid() )
			usDataNumber += 1;

		Di1 = msgData.Di1 ;
	}
	if( msgData.Di2.validAndNewerThan(Di2) )
	{
		if( !Di2.valid() )
			usDataNumber += 1;

		Di2 = msgData.Di2 ;
	}
	if( msgData.Di1Level.validAndNewerThan(Di1Level) )
	{
		if( !Di1Level.valid() )
			usDataNumber += 1;

		Di1Level = msgData.Di1Level ;
	}
	if( msgData.Di2Level.validAndNewerThan(Di2Level) )
	{
		if( !Di2Level.valid() )
			usDataNumber += 1;

		Di2Level = msgData.Di2Level ;
	}
}


DecoderATIM_ACW_DA::DecoderATIM_ACW_DA(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf, bool DAv)
	: IDecoder(piInterface,model,historicalRequest, serverName,intf)
	, m_DAv(DAv)
{
}
//Decoder le message
void DecoderATIM_ACW_DA::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_DA::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_DA::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_DA::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_DA::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_DA::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderATIM_ACW_DA::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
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
			msgData.Mesure = makeParameter((data[0] & 0x01) != 0, msgData.Timestamp);
			msgData.LowAlert = makeParameter((data[0] & 0x02) != 0, msgData.Timestamp);
			msgData.HighAlert = makeParameter((data[0] & 0x04) != 0, msgData.Timestamp);
			msgData.LowBattery = makeParameter((data[0] & 0x08) != 0, msgData.Timestamp);
			msgData.Di1 = makeParameter((data[0] & 0x10) != 0, msgData.Timestamp);
			msgData.Di2 = makeParameter((data[0] & 0x20) != 0, msgData.Timestamp);
			msgData.Di1Level = makeParameter((data[0] & 0x40) != 0, msgData.Timestamp);
			msgData.Di2Level = makeParameter((data[0] & 0x80) != 0, msgData.Timestamp);
			msgData.usDataNumber += 8;
		}
		if (data.size() > 1)
		{
			msgData.FrameCounter = makeParameter(data[1], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		if (data.size() > 11)
		{
			unsigned short VALEUR = (unsigned short)((unsigned int)data[2] * 256 + (unsigned int)data[3]);

			unsigned short Y1 = (unsigned short)((unsigned int)data[4] * 256 + (unsigned int)data[5]);
			Y1 = Y1 >= 32768 ? (short)(-1 - ~Y1) : (short)Y1;

			unsigned short Y2 = (unsigned short)((unsigned int)data[6] * 256 + (unsigned int)data[7]);
			Y2 = Y2 >= 32768 ? (unsigned short)(-1 - ~Y2) : (short)Y2;

			for (int i = 0; i < 4; i++)
			{
				if (data[8 + i] == 0)
					break;

				msgData.UNITE += (char)(data[8 + i]);
			}

			if( m_DAv )
			{
				double A = (double)(Y2 - Y1)/(10*64240);
				double B = (double)Y1 / 10;
				msgData.Value = makeParameter(VALEUR * A + B, msgData.Timestamp);
			}
			else
			{
				double A = (double)(Y2 - Y1)/(10*47584);
				double B = (double)(Y1) / 10 - A*(16*743);
				msgData.Value = makeParameter(VALEUR * A + B, msgData.Timestamp);
			}

			msgData.usDataNumber += 1;
		}
	}
	return true;
}
bool DecoderATIM_ACW_DA::DecodeMessage(const json_spirit::mArray& dataArray)
{

	for(size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		json_spirit::mObject obj = dataArray[i].get_obj();
		MessageData msgData;
		m_piInterface->PrepareDecode(obj,this,msgData);

		if( msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillion le plus récent dans le context

			if( StringToValue<long>(m_historicalRequest->sHistorical.achIEContext, lastSampleDate) )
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

		if( i == 0 ) //Dernier Echantillon
		{
			if( lastValidMsgData.usDataNumber > 0 && lastValidMsgData.HasTimestamp )
				unsolicitedSend(lastValidMsgData); //Dernier Historique ----> Envoyer unsolicitedRead du dernier historique valide
		}
	}
	return true;
}
void DecoderATIM_ACW_DA::setRecord(const MessageData& msgData)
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
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str() );
			sRecord.usObjectType = m_historicalRequest->sObject[i].usType;
			sRecord.usState = DEVIO_NO_OK;

			if( boost::iequals(dataAddress, ADD_VALUE) && msgData.Value.valid() )
			{
				sRecord.usState = devioValue << msgData.Value;
			}
			else if( boost::iequals(dataAddress, ADD_MEASURE) &&  msgData.Mesure.valid() )
			{
				sRecord.usState = devioValue << msgData.Mesure;
			}
			else if( boost::iequals(dataAddress, ADD_LOW_BATTERY) && msgData.LowBattery.valid())
			{
				sRecord.usState = devioValue << msgData.LowBattery;
			}
			else if( boost::iequals(dataAddress, ADD_LOWER_TRESHOLD) &&  msgData.LowAlert.valid())
			{
				sRecord.usState = devioValue << msgData.LowAlert;
			}
			else if( boost::iequals(dataAddress, ADD_HIGH_TRESHOLD) && msgData.HighAlert.valid())
			{
				sRecord.usState = devioValue << msgData.HighAlert;
			}
			else if( boost::iequals(dataAddress, ADD_FRAME_COUNT) && msgData.FrameCounter.valid())
			{
				sRecord.usState = devioValue << msgData.FrameCounter;
			}
			else if( boost::iequals(dataAddress, ADD_DI1) && msgData.Di1.valid())
			{
				sRecord.usState = devioValue << msgData.Di1;
			}
			else if( boost::iequals(dataAddress, ADD_DI2) && msgData.Di2.valid())
			{
				sRecord.usState = devioValue << msgData.Di2;
			}
			else if( boost::iequals(dataAddress, ADD_LEVEL_DI1) && msgData.Di1Level.valid())
			{
				sRecord.usState = devioValue << msgData.Di1Level;
			}
			else if( boost::iequals(dataAddress, ADD_LEVEL_DI2) && msgData.Di2Level.valid())
			{
				sRecord.usState = devioValue << msgData.Di2Level;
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

void DecoderATIM_ACW_DA::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	PDEVIO_SRV_READ pSrvRead;
	ULONG usLen = 0;

	usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT );

	pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);
			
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
			DevIOMemFree( (PCHAR)pSrvRead );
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
			DevIOMemFree( (PCHAR)pSrvRead );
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
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");

			pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			if( msgData.Value.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Value;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Value.timestamp();
				aucAddress += ADD_VALUE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Value.reset();
			}
			else if( msgData.Mesure.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Mesure;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Mesure.timestamp();
				aucAddress += ADD_MEASURE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Mesure.reset();
			}
			else if( msgData.LowBattery.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowBattery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowBattery.timestamp();
				aucAddress += ADD_LOW_BATTERY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowBattery.reset();
			}
			else if( msgData.LowAlert.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.LowAlert;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LowAlert.timestamp();
				aucAddress += ADD_LOWER_TRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LowAlert.reset();
			}
			else if( msgData.HighAlert.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.HighAlert;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.HighAlert.timestamp();
				aucAddress += ADD_HIGH_TRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.HighAlert.reset();
			}
			else if( msgData.FrameCounter.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.FrameCounter;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.FrameCounter.timestamp();
				aucAddress += ADD_FRAME_COUNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.FrameCounter.reset();
			}
			else if( msgData.Di1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di1.timestamp();
				aucAddress += ADD_DI1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di1.reset();
			}
			else if( msgData.Di2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di2.timestamp();
				aucAddress += ADD_DI2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di2.reset();
			}
			else if( msgData.Di1Level.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di1Level;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di1Level.timestamp();
				aucAddress += ADD_LEVEL_DI1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di1Level.reset();
			}
			else if( msgData.Di2Level.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Di2Level;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Di2Level.timestamp();
				aucAddress += ADD_LEVEL_DI2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Di2Level.reset();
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
				pSrvRead,
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);	
	}
	DevIOMemFree( (PCHAR)pSrvRead );
}
void DecoderATIM_ACW_DA::SendUnsollData(std::string parameter)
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

	if( lastValidMsgData.Value.valid())
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_VALUE;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = lastValidMsgData.Value;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Value.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.Mesure.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_MEASURE;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.Mesure;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Mesure.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.LowBattery.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LOW_BATTERY;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.LowBattery;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.LowBattery.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.LowAlert.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LOWER_TRESHOLD;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.LowAlert;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.LowAlert.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.HighAlert.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_HIGH_TRESHOLD;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.HighAlert;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.HighAlert.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.FrameCounter.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_FRAME_COUNT;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
		devioHistoRecord.sValue.by = lastValidMsgData.FrameCounter;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.FrameCounter.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.Di1.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_DI1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.Di1;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Di1.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.Di2.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_DI2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.Di2;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Di2.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.Di1Level.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LEVEL_DI1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.Di1Level;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Di1Level.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.Di2Level.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LEVEL_DI2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = lastValidMsgData.Di2Level;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Di2Level.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.SNR.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SNR;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = lastValidMsgData.SNR;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SNR.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.LinkQuality.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LNK_QUALITY;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
		devioHistoRecord.sValue.by = lastValidMsgData.LinkQuality;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.LinkQuality.timestamp();	
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.SeqNumber.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SEQUENCE_NUMBER;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_ULONG;
		devioHistoRecord.sValue.ul = lastValidMsgData.SeqNumber;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SeqNumber.timestamp();	
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.RSSI.valid() )
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_RSSI;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = lastValidMsgData.RSSI;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.RSSI.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.SignalLevel.valid())
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SIGNAL_LEVEL;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
		devioHistoRecord.sValue.by = lastValidMsgData.SignalLevel;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SignalLevel.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if(  lastValidMsgData.fcnt.valid())
	{
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_FCNT;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = lastValidMsgData.fcnt;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.fcnt.timestamp();
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	
}

void DecoderATIM_ACW_DA::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VALUE,			DEVIO_DATA_DOUBLE,isFr ? "VALEUR":"VALUE","",Model,deviceID,"",(Model == MODEL_ACW_DAV)? "Volt":"mA",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI1,				DEVIO_DATA_BOOL, "DI1" ,"",Model,deviceID,"","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_DI2,				DEVIO_DATA_BOOL, "DI2","", Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LEVEL_DI1,		DEVIO_DATA_BOOL,isFr ? "NIVEAU_DI1":"LEVEL_DI1", "",Model,deviceID,"","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LEVEL_DI2,		DEVIO_DATA_BOOL, isFr ?"NIVEAU_DI2":"LEVEL_DI2","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MEASURE,			DEVIO_DATA_BOOL, isFr ?"MESURE":"MEASURE","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOW_BATTERY,		DEVIO_DATA_BOOL, isFr ?"BATTERIE_FAIBLE":"LOW_BATTERY","",Model,deviceID,"", "",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LOWER_TRESHOLD,	DEVIO_DATA_BOOL, isFr ?"SEUIL_BAS":"LOWER_TRESHOLD","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HIGH_TRESHOLD,	DEVIO_DATA_BOOL, isFr ?"SEUIL_HAUT":"HIGH_TRESHOLD","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_FRAME_COUNT,		DEVIO_DATA_USHORT, isFr ?"CNT_TRAME":"FRAME_COUNT","",Model,deviceID, "","",OneDevice);
}
}}