//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderMCF.h"
#include "MCF.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderMCF::MessageData::operator=(const MessageData& msgData)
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

	if( msgData.Temperature_2.validAndNewerThan(Temperature_2) )
	{
		if( !Temperature_2.valid())
			usDataNumber += 1;

		Temperature_2 = msgData.Temperature_2 ;
	}

	if( msgData.Humidity_2.validAndNewerThan(Humidity_2) )
	{
		if( !Humidity_2.valid())
			usDataNumber += 1;

		Humidity_2 = msgData.Humidity_2 ;
	}

	if( msgData.Pressure_2.validAndNewerThan(Pressure_2) )
	{
		if( !Pressure_2.valid() )
			usDataNumber += 1;

		Pressure_2 = msgData.Pressure_2 ;
	}

	if( msgData.Luminosity_2.validAndNewerThan(Luminosity_2) )
	{
		if( !Luminosity_2.valid())
			usDataNumber += 1;

		Luminosity_2 = msgData.Luminosity_2 ;
	}

	if( msgData.Co2_2.validAndNewerThan(Co2_2) )
	{
		if( !Co2_2.valid())
			usDataNumber += 1;

		Co2_2 = msgData.Co2_2 ;
	}

	if( msgData.Voc_2.validAndNewerThan(Voc_2) )
	{
		if( !Voc_2.valid())
			usDataNumber += 1;

		Voc_2 = msgData.Voc_2 ;
	}

	if( msgData.Kind.validAndNewerThan(Kind) )
	{
		if( !Kind.valid() )
			usDataNumber += 1;

		Kind = msgData.Kind ;
	}

	if( msgData.Battery.validAndNewerThan(Battery) )
	{
		if( !Battery.valid() )
			usDataNumber += 1;

		Battery = msgData.Battery ;
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderMCF::DecoderMCF(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderMCF::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderMCF::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderMCF::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderMCF::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderMCF::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderMCF::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderMCF::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.MsgTimestamp = timestamp ;
		
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if(boost::iequals(m_model, MODEL_MCF_LW12CO2) && data.size() >= 34)
		{
			//Byte 0
			msgData.Kind = makeParameter((MessageKind)data[0], msgData.MsgTimestamp);
			
			if(msgData.Kind == T_P_rH_Voc_Lux_Co2)
			{
				//Measure 1 - 16 bytes (4 bytes pour Timestamp)
				msgData.Timestamp = GetTimestamp(data[1], data[2], data[3], data[4]);
				msgData.HasTimestamp = true;

				//Byte 5--6
				msgData.Temperature = makeParameter(GetTemperature(data[5], data[6]), msgData.Timestamp);
				//Byte 7
				msgData.Humidity = makeParameter(GetHumidity(data[7]), msgData.Timestamp); 
				//Byte 8--9--10
				msgData.Pressure = makeParameter( GetPressure(data[8] ,data[9] ,data[10]), msgData.Timestamp);
				//Byte 11--12
				msgData.Luminosity = makeParameter(GetUshort(data[11], data[12]), msgData.Timestamp);
				//Byte 13--14
				msgData.Voc = makeParameter(GetUshort(data[13], data[14]), msgData.Timestamp);
				//Byte 15--16
				msgData.Co2 = makeParameter(GetUshort(data[15], data[16]), msgData.Timestamp);

				//Measure 2 - 16 bytes (4 bytes pour Timestamp)
				msgData.Timestamp = GetTimestamp(data[17], data[18], data[19], data[20]);	
				//Byte 21--22
				msgData.Temperature_2 = makeParameter(GetTemperature(data[21], data[22]), msgData.Timestamp);
				//Byte 23
				msgData.Humidity_2 = makeParameter(GetHumidity(data[23]), msgData.Timestamp);
				//Byte 24--25--26
				msgData.Pressure_2 = makeParameter( GetPressure(data[24] ,data[25] ,data[26]), msgData.Timestamp);
				//Byte 27--28
				msgData.Luminosity_2 = makeParameter(GetUshort(data[27], data[28]), msgData.Timestamp);
				//Byte 29--30
				msgData.Voc_2 = makeParameter(GetUshort(data[29], data[30]), msgData.Timestamp);
				//Byte 31--32
				msgData.Co2_2 = makeParameter(GetUshort(data[31], data[32]), msgData.Timestamp);
		
				//Byte 33
				msgData.Battery = makeParameter((USHORT)data[33], msgData.MsgTimestamp);
				msgData.usDataNumber += 8;
			}
		}
	}
return true;
}

bool DecoderMCF::DecodeMessage(const json_spirit::mArray& dataArray)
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

void DecoderMCF::setRecord(MessageData& msgData)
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
			else if( boost::iequals(dataAddress, ADD_TEMP) && 
				(msgData.Temperature.valid() || msgData.Temperature_2.valid()))
			{
				if(msgData.Temperature.valid()) //Temperature mesure 1
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Temperature.timestamp();
					sRecord.usState = devioValue << msgData.Temperature;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Temperature_2.valid()) //Temperature mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Temperature_2.timestamp();
					sRecord.usState = devioValue << msgData.Temperature_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_HR) && 
				(msgData.Humidity.valid() || msgData.Humidity_2.valid()))
			{
				if(msgData.Humidity.valid()) //Humidite mesure 1
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Humidity.timestamp();
					sRecord.usState = devioValue << msgData.Humidity;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Humidity_2.valid()) //Humidite mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Humidity_2.timestamp();
					sRecord.usState = devioValue << msgData.Humidity_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_PRESSURE) && 
				(msgData.Pressure.valid() || msgData.Pressure_2.valid()))
			{
				if(msgData.Pressure.valid()) //Pression mesure 1
				{ 
					sRecord.sTime.ulTimeT = (ULONG)msgData.Pressure.timestamp();
					sRecord.usState = devioValue << msgData.Pressure;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Pressure_2.valid()) //Pression mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Pressure_2.timestamp();
					sRecord.usState = devioValue << msgData.Pressure_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_LUM) && 
				(msgData.Luminosity.valid() || msgData.Luminosity_2.valid()))
			{
				if(msgData.Luminosity.valid()) //Luminosite mesure 1
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Luminosity.timestamp();
					sRecord.usState = devioValue << msgData.Luminosity;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Luminosity_2.valid())  //Luminosite mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Luminosity_2.timestamp();
					sRecord.usState = devioValue << msgData.Luminosity_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_CO2) && 
				(msgData.Co2.valid() || msgData.Co2_2.valid()))
			{
				if(msgData.Co2.valid()) //CO2 mesure 1
				{ 
					sRecord.sTime.ulTimeT = (ULONG)msgData.Co2.timestamp();
					sRecord.usState = devioValue <<  msgData.Co2;
					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Co2_2.valid())  //CO2 mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Co2_2.timestamp();
					sRecord.usState = devioValue <<  msgData.Co2_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_VOC) && 
				(msgData.Voc.valid() || msgData.Voc_2.valid()))
			{
				if(msgData.Voc.valid()) //VOC mesure 1
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Voc.timestamp();
					sRecord.usState = devioValue <<  msgData.Voc;
					if (sRecord.usState == DEVIO_OK) 
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}

				sRecord.usState = DEVIO_NO_OK;
				if(msgData.Voc_2.valid())	//VOC mesure 2
				{
					sRecord.sTime.ulTimeT = (ULONG)msgData.Voc_2.timestamp();
					sRecord.usState = devioValue <<  msgData.Voc_2;
				}
			}
			else if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Kind.timestamp();
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if( boost::iequals(dataAddress, ADD_VDD) && msgData.Battery.valid())
			{
				sRecord.sTime.ulTimeT = (ULONG)msgData.Battery.timestamp();
				sRecord.usState = devioValue << msgData.Battery;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderMCF::unsolicitedSend(MessageData& msgData,bool realunsoll)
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
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SignalLevel;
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
			else if( msgData.Temperature_2.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Temperature_2;
				object.sTime.ulTimeT = msgData.Temperature_2.timestamp();
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature_2.reset();
			}
			else if( msgData.Pressure_2.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Pressure_2;
				object.sTime.ulTimeT = msgData.Pressure_2.timestamp();
				aucAddress += ADD_PRESSURE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Pressure_2.reset();
			}
			else if( msgData.Humidity_2.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Humidity_2;
				object.sTime.ulTimeT = msgData.Humidity_2.timestamp();
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity_2.reset();
			}
			else if( msgData.Luminosity_2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Luminosity_2;
				object.sTime.ulTimeT = msgData.Luminosity_2.timestamp();
				aucAddress += ADD_LUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Luminosity_2.reset();
			}
			else if( msgData.Co2_2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Co2_2;
				object.sTime.ulTimeT = msgData.Co2_2.timestamp();
				aucAddress += ADD_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Co2_2.reset();
			}
			else if( msgData.Voc_2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Voc_2;
				object.sTime.ulTimeT = msgData.Voc_2.timestamp();
				aucAddress += ADD_VOC;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Voc_2.reset();
			}
			else if( msgData.Battery.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Battery;
				object.sTime.ulTimeT = msgData.Battery.timestamp();
				aucAddress += ADD_VDD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Battery.reset();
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

double DecoderMCF::GetTemperature(byte low, byte High)
{
	 int temp= High * 0x100U + low;
	 if (0x8000 & temp)
        temp = - (0x010000 - temp);
    return (double)temp/100;
}

double DecoderMCF::GetPressure(byte first, byte second, byte third)
{
	unsigned int pres= third * 0x10000 + second * 0x100 + first; 
    return (double)pres/100;
}

double DecoderMCF::GetHumidity(byte low)
{
	return((double)low /2);
}

long DecoderMCF::GetTimestamp(byte first, byte second, byte third, byte firth)
{
	long timeStamp = 0;

	struct tm sTime;
	memset( &sTime, 0, sizeof( sTime ));
	//Byte 3
	sTime.tm_mday = (third & 0x1F);
	//Byte 4-3
	sTime.tm_mon  = ((firth & 0x01) << 3) + ((third & 0xE0) >> 5) - 1;
	//Byte 4
	sTime.tm_year = ((firth >> 1 ) & 0x7F ) + 100; // +2000 - 1900
	//Byte 2
	sTime.tm_hour = ((second & 0xF8) >> 3) ;
	//Byte 1-2
	sTime.tm_min  = (((second & 0x07) << 3) + ((first & 0xE0) >> 5));
	//Byte 1
	sTime.tm_sec  = (first & 0x1F);

	sTime.tm_isdst = -1;
	timeStamp = (ULONG)mktime(&sTime);

	return timeStamp;
}

USHORT DecoderMCF::GetUshort(byte low, byte High)
{
	return(	USHORT (High * 0x100U + low));
}

void DecoderMCF::SendUnsollData(std::string parameter)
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
	if( lastValidMsgData.Temperature_2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_TEMP, Temperature_2);
	}
	if( lastValidMsgData.Pressure_2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_PRESSURE, Pressure_2);
	}
	if( lastValidMsgData.Humidity_2.valid())
	{
		SET_HISTORICAL_RECORD_D(ADD_HR, Humidity_2);
	}
	if( lastValidMsgData.Luminosity_2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_LUM, DEVIO_DATA_USHORT, Luminosity_2);
	}
	if( lastValidMsgData.Co2_2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_CO2, DEVIO_DATA_USHORT, Co2_2);
	}
	if( lastValidMsgData.Voc_2.valid())
	{
		SET_HISTORICAL_RECORD(ADD_VOC, DEVIO_DATA_USHORT, Voc_2);
	}
	if( lastValidMsgData.Battery.valid())
	{
		SET_HISTORICAL_RECORD(ADD_VDD, DEVIO_DATA_USHORT, Battery);
	}
}
void DecoderMCF::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_KIND,			DEVIO_DATA_USHORT,	isFr? "TypeMessage":"MessageKind", "",Model,deviceID, "","",OneDevice);

	if(Model == MODEL_MCF_LW12CO2)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP,		DEVIO_DATA_DOUBLE,"Temperature","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_PRESSURE,	DEVIO_DATA_DOUBLE,isFr? "Pression":"Pressure", "",Model,deviceID, "","hPa",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR,			DEVIO_DATA_DOUBLE,isFr? "Humidite":"Humidity","",Model,deviceID, "","Humidite",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_LUM,			DEVIO_DATA_USHORT,isFr? "Luminosite ":"luminosity","",Model,deviceID, "","lux",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2,			DEVIO_DATA_USHORT,"Co2","",Model,deviceID, "","ppm",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOC,			DEVIO_DATA_USHORT,"Voc","",Model,deviceID, "","ppb",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VDD,			DEVIO_DATA_USHORT,isFr? "Niveau de batterie":"Battery Level", "",Model,deviceID, "","mV",OneDevice);

	}
}
}}