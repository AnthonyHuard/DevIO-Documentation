//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderGESOP.h"
#include "GESOP.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderGESOP::MessageData::operator=(const MessageData& msgData)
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
	COPY_FIELD(typeAnt);
	COPY_FIELD(presAnt);
	COPY_FIELD(cumulStartDate);
	COPY_FIELD(cumulCurrentDate);
	COPY_FIELD(referenceDate);
	vCounter.resize(msgData.vCounter.size());
	for (size_t i = 0; i < msgData.vCounter.size(); ++i)
	{
		if( msgData.vCounter[i].first.validAndNewerThan(vCounter[i].first) )
		{
			if( !vCounter[i].first.valid()) usDataNumber += 1;
			vCounter[i] = msgData.vCounter[i];
		}
	}

	for (CEGIDEventsMap::const_iterator it = msgData.vEvents.begin(); it != msgData.vEvents.end(); ++it)
	{
		bool periodicDone = false;
		vEvents[it->first].resize(it->second.size());
		for (size_t i = 0; i < it->second.size(); ++i)
		{
			if( it->second[i].validAndNewerThan(vEvents[it->first][i]))
			{
				if( !periodicDone && !vEvents[it->first][i].valid())
				{
					usDataNumber += 1;
					periodicDone = true;
				}

				vEvents[it->first][i] = it->second[i];
			}
		}
	}
	// GESOP-CEGI-1
	COPY_FIELD(typo);
	COPY_FIELD(ve);
	COPY_FIELD(vp);
	vE.resize(msgData.vE.size());
	for (size_t i = 0; i < msgData.vE.size(); ++i)
	{
		if( msgData.vE[i].first.validAndNewerThan(vE[i].first) )
		{
			if( !vE[i].first.valid()) usDataNumber += 1;
			vE[i] = msgData.vE[i];
		}
	}
	// GESOP-CEGI-2
	COPY_FIELD(gyroDelay);
	COPY_FIELD(gyroAd);
	COPY_FIELD(motorS);
	COPY_FIELD(diMode);
	COPY_FIELD(di);
	COPY_FIELD(dmd);
	COPY_FIELD(dml);
	COPY_FIELD(rearm);
	COPY_FIELD(dc);
	COPY_FIELD(fc);
	COPY_FIELD(dcGif);
	COPY_FIELD(fcGif);
	COPY_FIELD(pwr);
	COPY_FIELD(battery);
	COPY_FIELD(motor);
	COPY_FIELD(suctionCup);
	COPY_FIELD(gyro);
}

DecoderGESOP::DecoderGESOP(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
	, m_referenceDate(0)
	, m_cumulStartDate(0)
{
}
//Decoder le message
void DecoderGESOP::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderGESOP::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderGESOP::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderGESOP::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderGESOP::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderGESOP::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderGESOP::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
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

		if (msgData.Kind == GESOP_60 && data.size() >= 6) // au moins un compteur
		{
			size_t currentOctet = 2;
			for (size_t i = 1; i <= 12; ++i)
			{
				if((currentOctet +3) >= data.size())
					break;

				unsigned int counter = unsigned int (data[currentOctet] * 0x1000000U + data[currentOctet+1] * 0x10000U + data[currentOctet+2] * 0x100U + data[currentOctet+3]);
				msgData.vCounter.push_back(std::make_pair(makeParameter(counter, msgData.Timestamp), i));
				currentOctet += 4;
				msgData.usDataNumber +=1;
			}
		}
		else if (msgData.Kind == GESOP_61 && m_model == MODEL_GESOP_CEGI_1 && data.size()>= 30)
		{
			msgData.typo = makeParameter((byte)((data[2] >> 4) &0x0F), msgData.Timestamp); //  byte 3 : 4-7
			msgData.typeAnt = makeParameter((data[2] & 0x02) != 0, msgData.Timestamp); //  byte 3 : 1
			msgData.presAnt = makeParameter((data[2] & 0x01) != 0, msgData.Timestamp); //  byte 3 : 0
			msgData.ve = makeParameter((data[3] & 0x01) != 0, msgData.Timestamp); //  byte 4 : 0
			msgData.vp = makeParameter((data[4] & 0x01) != 0, msgData.Timestamp); //  byte 5 : 0
			msgData.usDataNumber += 5;
			
			size_t currentOctet = 5;
			for (size_t i = 1; i <= 8; ++i)
			{
				msgData.vE.push_back(std::make_pair(makeParameter((data[currentOctet] & 0x01) != 0, msgData.Timestamp), i));
				currentOctet += 1;
				msgData.usDataNumber += 1;
			}
		
			msgData.cumulStartDate = makeParameter(getx61Date(data[18] ,data[19] ,data[20] ,data[21], data[22], data[23]), msgData.Timestamp);
			msgData.cumulCurrentDate = makeParameter(getx61Date(data[24] ,data[25] ,data[26] ,data[27], data[28], data[29]), msgData.Timestamp);
			msgData.usDataNumber += 2;
	
			if(update(msgData)) 
			{
				msgData.referenceDate = makeParameter(msgData.cumulCurrentDate.timestamp() - msgData.cumulCurrentDate, msgData.Timestamp);
				msgData.usDataNumber += 1;

				m_referenceDate = msgData.referenceDate;
			}
		}
		else if (msgData.Kind == GESOP_61 && m_model == MODEL_GESOP_CEGI_2 && data.size()>= 30)
		{
			msgData.typeAnt = makeParameter((data[2] & 0x20) != 0, msgData.Timestamp); //  byte 3 : 5
			msgData.presAnt = makeParameter((data[2] & 0x10) != 0, msgData.Timestamp); //  byte 3 : 4
			msgData.gyroDelay = makeParameter((data[2] & 0x08) != 0, msgData.Timestamp); //  byte 3 : 3
			msgData.gyroAd = makeParameter((data[2] & 0x04) != 0, msgData.Timestamp); //  byte 3 : 2
			msgData.motorS = makeParameter((data[2] & 0x02) != 0, msgData.Timestamp); //  byte 3 : 1
			msgData.diMode = makeParameter((data[2] & 0x01) != 0, msgData.Timestamp); //  byte 3 : 0
			msgData.di = makeParameter((data[3] & 0x01) != 0, msgData.Timestamp); //  byte 4 : 0
			msgData.dmd = makeParameter((data[4] & 0x01) != 0, msgData.Timestamp); //  byte 5 : 0
			msgData.dml = makeParameter((data[5] & 0x01) != 0, msgData.Timestamp); //  byte 6 : 0
			msgData.rearm = makeParameter((data[6] & 0x01) != 0, msgData.Timestamp); //  byte 7 : 0
			msgData.dc = makeParameter((data[7] & 0x01) != 0, msgData.Timestamp); //  byte 8 : 0
			msgData.fc = makeParameter((data[8] & 0x01) != 0, msgData.Timestamp); //  byte 9 : 0
			msgData.dcGif = makeParameter((data[9] & 0x01) != 0, msgData.Timestamp); //  byte 10 : 0
			msgData.fcGif = makeParameter((data[10] & 0x01) != 0, msgData.Timestamp); //  byte 11 : 0
			msgData.pwr = makeParameter((data[11] & 0x01) != 0, msgData.Timestamp); //  byte 12 : 0
			msgData.battery = makeParameter((data[12] & 0x01) != 0, msgData.Timestamp); //  byte 13 : 0
			msgData.motor = makeParameter((data[13] & 0x01) != 0, msgData.Timestamp); //  byte 14 : 0
			msgData.suctionCup = makeParameter((data[14] & 0x01) != 0, msgData.Timestamp); //  byte 15 : 0
			msgData.gyro = makeParameter((data[15] & 0x01) != 0, msgData.Timestamp); //  byte 16 : 0
			msgData.cumulStartDate = makeParameter(getx61Date(data[18] ,data[19] ,data[20] ,data[21], data[22], data[23]), msgData.Timestamp);
			msgData.cumulCurrentDate = makeParameter(getx61Date(data[24] ,data[25] ,data[26] ,data[27], data[28], data[29]), msgData.Timestamp);
			msgData.usDataNumber += 21;

			if(update(msgData)) 
			{
				msgData.referenceDate = makeParameter(msgData.cumulCurrentDate.timestamp() - msgData.cumulCurrentDate, msgData.Timestamp);
				msgData.usDataNumber += 1;

				m_referenceDate = msgData.referenceDate;
			}
		}
		else if ((msgData.Kind == GESOP_62 ||  msgData.Kind == GESOP_63) && data.size()>= 8) // periodic Frame - au moins un event
		{
			if(m_referenceDate == 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage : The reference date is null (Periodic Frame)");	
				return false;
			}

			size_t currentOctet = 2;
			for (size_t i = 0; i <= 7; ++i) // max : 7 logs/frame.
			{
				if((currentOctet +5) >= data.size())
					break;

				long evtTime = m_referenceDate + getx62Date(data[currentOctet +4], data[currentOctet +3], data[currentOctet +2], data[currentOctet +1], data[currentOctet]);
				unsigned short dataAddress = unsigned short((data[currentOctet +5] >> 3) & 0x1F); //  byte 4 : 3-7
				byte state = byte(data[currentOctet +5] & 0x07); //  byte 4 : 0-2
				currentOctet += 6;
				
				CEGIDEventsMap::iterator it = msgData.vEvents.find(dataAddress);
				if(it != msgData.vEvents.end()) 
					it->second.push_back(makeParameter(state, evtTime));
				else
				{
					CEGIDEventsVectorBYTE v;
					v.push_back(makeParameter(state, evtTime));
					msgData.vEvents.insert(CEGIDEventsPair(dataAddress, v));
					msgData.usDataNumber +=1;
				}
			}	
		}
		else if (msgData.Kind == GESOP_71 && data.size() >= 15)
		{
			size_t currentOctet = 11;
			for (size_t i = 1; i <= 8; ++i)
			{
				if((currentOctet +3) >= data.size())
					break;

				unsigned int counter = unsigned int (data[currentOctet] * 0x1000000U + data[currentOctet+1] * 0x10000U + data[currentOctet+2] * 0x100U + data[currentOctet+3]);
				msgData.vCounter.push_back(std::make_pair(makeParameter(counter, msgData.Timestamp), i));
				currentOctet += 4;
				msgData.usDataNumber +=1;
			}
		}
		else if (msgData.Kind == GESOP_91 && data.size() >= 15)
		{
			size_t currentOctet = 11;
			for (size_t i = 9; i <= 12; ++i)
			{
				if((currentOctet +3) >= data.size())
					break;

				unsigned int counter = unsigned int (data[currentOctet] * 0x1000000U + data[currentOctet+1] * 0x10000U + data[currentOctet+2] * 0x100U + data[currentOctet+3]);
				msgData.vCounter.push_back(std::make_pair(makeParameter(counter, msgData.Timestamp), i));
				currentOctet += 4;
				msgData.usDataNumber +=1;
			}
		}
		else if (msgData.Kind == GESOP_B1 && m_model == MODEL_GESOP_CEGI_1 && data.size()>= 39)
		{
			msgData.typo = makeParameter((byte)((data[11] >> 4) &0x0F), msgData.Timestamp); //  byte 12 : 4-7
			msgData.typeAnt = makeParameter((data[11] & 0x02) != 0, msgData.Timestamp); //  byte 12 : 1
			msgData.presAnt = makeParameter((data[11] & 0x01) != 0, msgData.Timestamp); //  byte 12 : 0
			msgData.ve = makeParameter((data[12] & 0x01) != 0, msgData.Timestamp); //  byte 13 : 0
			msgData.vp = makeParameter((data[13] & 0x01) != 0, msgData.Timestamp); //  byte 14 : 0
			msgData.usDataNumber += 5;
			
			size_t currentOctet = 14;
			for (size_t i = 1; i <= 8; ++i)
			{
				msgData.vE.push_back(std::make_pair(makeParameter((data[currentOctet] & 0x01) != 0, msgData.Timestamp), i));
				currentOctet += 1;
				msgData.usDataNumber += 1;
			}
		
			msgData.cumulStartDate = makeParameter(getx61Date(data[27] ,data[28] ,data[29] ,data[30], data[31], data[32]), msgData.Timestamp);
			msgData.cumulCurrentDate = makeParameter(getx61Date(data[33] ,data[34] ,data[35] ,data[36], data[37], data[38]), msgData.Timestamp);
			msgData.usDataNumber += 2;
	
			if(update(msgData)) 
			{
				msgData.referenceDate = makeParameter(msgData.cumulCurrentDate.timestamp() - msgData.cumulCurrentDate, msgData.Timestamp);
				msgData.usDataNumber += 1;

				m_referenceDate = msgData.referenceDate;
			}
		}
		else if (msgData.Kind == GESOP_B1 && m_model == MODEL_GESOP_CEGI_2 && data.size()>= 39)
		{
			msgData.typeAnt = makeParameter((data[11] & 0x20) != 0, msgData.Timestamp); //  byte 12 : 5
			msgData.presAnt = makeParameter((data[11] & 0x10) != 0, msgData.Timestamp); //  byte 12 : 4
			msgData.gyroDelay = makeParameter((data[11] & 0x08) != 0, msgData.Timestamp); //  byte 12 : 3
			msgData.gyroAd = makeParameter((data[11] & 0x04) != 0, msgData.Timestamp); //  byte 12 : 2
			msgData.motorS = makeParameter((data[11] & 0x02) != 0, msgData.Timestamp); //  byte 12 : 1
			msgData.diMode = makeParameter((data[11] & 0x01) != 0, msgData.Timestamp); //  byte 12 : 0
			msgData.di = makeParameter((data[12] & 0x01) != 0, msgData.Timestamp); //  byte 13 : 0
			msgData.dmd = makeParameter((data[13] & 0x01) != 0, msgData.Timestamp); //  byte 14 : 0
			msgData.dml = makeParameter((data[14] & 0x01) != 0, msgData.Timestamp); //  byte 15 : 0
			msgData.rearm = makeParameter((data[15] & 0x01) != 0, msgData.Timestamp); //  byte 16 : 0
			msgData.dc = makeParameter((data[16] & 0x01) != 0, msgData.Timestamp); //  byte 17 : 0
			msgData.fc = makeParameter((data[17] & 0x01) != 0, msgData.Timestamp); //  byte 18 : 0
			msgData.dcGif = makeParameter((data[18] & 0x01) != 0, msgData.Timestamp); //  byte 19 : 0
			msgData.fcGif = makeParameter((data[19] & 0x01) != 0, msgData.Timestamp); //  byte 20 : 0
			msgData.pwr = makeParameter((data[20] & 0x01) != 0, msgData.Timestamp); //  byte 21 : 0
			msgData.battery = makeParameter((data[21] & 0x01) != 0, msgData.Timestamp); //  byte 22 : 0
			msgData.motor = makeParameter((data[22] & 0x01) != 0, msgData.Timestamp); //  byte 23 : 0
			msgData.suctionCup = makeParameter((data[23] & 0x01) != 0, msgData.Timestamp); //  byte 24 : 0
			msgData.gyro = makeParameter((data[24] & 0x01) != 0, msgData.Timestamp); //  byte 25 : 0
			msgData.cumulStartDate = makeParameter(getx61Date(data[27] ,data[28] ,data[29] ,data[30], data[31], data[32]), msgData.Timestamp);
			msgData.cumulCurrentDate = makeParameter(getx61Date(data[33] ,data[34] ,data[35] ,data[36], data[37], data[38]), msgData.Timestamp);
			msgData.usDataNumber += 21;

			if(update(msgData)) 
			{
				msgData.referenceDate = makeParameter(msgData.cumulCurrentDate.timestamp() - msgData.cumulCurrentDate, msgData.Timestamp);
				msgData.usDataNumber += 1;

				m_referenceDate = msgData.referenceDate;
			}
		}
		else if ((msgData.Kind == GESOP_D1 ||  msgData.Kind == GESOP_F1 
			||  msgData.Kind == GESOP_13 ||  msgData.Kind == GESOP_33) && data.size()>= 17) // periodic Frame - au moins un event
		{
			if(m_referenceDate == 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nDecodeOneMessage : The reference date is null (Periodic Frame)");	
				return false;
			}

			size_t currentOctet = 11;
			for (size_t i = 0; i <= 4; ++i) // max : 4 logs/frame.
			{
				if((currentOctet +5) >= data.size())
					break;

				long evtTime = m_referenceDate + getx62Date(data[currentOctet +4], data[currentOctet +3], data[currentOctet +2], data[currentOctet +1], data[currentOctet]);
				unsigned short dataAddress = unsigned short((data[currentOctet +5] >> 3) & 0x1F); //  byte 4 : 3-7
				byte state = byte(data[currentOctet +5] & 0x07); //  byte 4 : 0-2
				currentOctet += 6;
				
				CEGIDEventsMap::iterator it = msgData.vEvents.find(dataAddress);
				if(it != msgData.vEvents.end()) 
					it->second.push_back(makeParameter(state, evtTime));
				else
				{
					CEGIDEventsVectorBYTE v;
					v.push_back(makeParameter(state, evtTime));
					msgData.vEvents.insert(CEGIDEventsPair(dataAddress, v));
					msgData.usDataNumber +=1;
				}
			}	
		}
	}
	return true;
}

bool DecoderGESOP::DecodeMessage(const json_spirit::mArray& dataArray)
{
	if(!getGESOPDate()) return false;

	for( unsigned short i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;
		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();	
		m_piInterface->PrepareDecode(obj,this,msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			if(i == 0) lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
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

void DecoderGESOP::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	boost::smatch mr;
	boost::regex reCounter(ADD_COUNTER_x_RE);
	boost::regex reE(ADD_E_x_RE);
	boost::regex reEVENTS(ADD_EVENTS_x_RE);

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress, fullAddress, dataAddress, deviceId;
		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;
			
			do
			{
				if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()) { sRecord.usState = devioValue << msgData.SNR; break;}
				if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()) { sRecord.usState = devioValue <<  msgData.LinkQuality; break;}
				if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()) { sRecord.usState = devioValue <<  msgData.SeqNumber; break;}
				if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()) { sRecord.usState = devioValue << msgData.RSSI; break;}
				if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid()) { sRecord.usState = devioValue << msgData.Kind; break;}
				if( boost::iequals(dataAddress, ADD_FCNT) &&  msgData.fcnt.valid()) { sRecord.usState = devioValue << msgData.fcnt; break;}
				if( boost::iequals(dataAddress, ADD_TYPE_ANT) && msgData.typeAnt.valid()) { sRecord.usState = devioValue << msgData.typeAnt; break;}  // common data
				if( boost::iequals(dataAddress, ADD_PRES_ANT) && msgData.presAnt.valid()) { sRecord.usState = devioValue << msgData.presAnt; break;}
				if( boost::iequals(dataAddress, ADD_CUMUL_CUR_DATE) && msgData.cumulCurrentDate.valid()) { sRecord.usState = devioValue << msgData.cumulCurrentDate; break;}
				if( boost::iequals(dataAddress, ADD_CUMUL_START_DATE) && msgData.cumulStartDate.valid()) 
				{
					if(msgData.referenceDate != 0 && msgData.referenceDate.valid()) sRecord.usState = devioValue << msgData.cumulStartDate; 
					break;
				}
				if( boost::iequals(dataAddress, ADD_REFERENCE_DATE) && msgData.referenceDate.valid()) { sRecord.usState = devioValue << msgData.referenceDate; break;}
				if( boost::regex_match(dataAddress, mr, reCounter))
				{
					unsigned short number = (unsigned short)atoi(mr.str(1).c_str());
					CEGIDataVectorUINT::iterator ic;
					for (ic = msgData.vCounter.begin(); ic != msgData.vCounter.end(); ++ic)
					{
						if(number != ic->second)
							continue;

						sRecord.sTime.ulTimeT = ic->first.timestamp();
						sRecord.usState = devioValue << ic->first;
						break;
					}
					break;
				}
				if( boost::regex_match(dataAddress, mr, reEVENTS))
				{
					unsigned short number = (unsigned short)atoi(mr.str(1).c_str());
					for (CEGIDEventsMap::iterator it = msgData.vEvents.begin(); it != msgData.vEvents.end(); ++it)
					{
						if(number != it->first)
							continue;

						CEGIDEventsVectorBYTE::iterator ie;
						for (ie = it->second.begin(); ie != it->second.end(); ++ie)
						{
							sRecord.sTime.ulTimeT = ie->timestamp();
							sRecord.usState = devioValue << *ie;
							if (sRecord.usState == DEVIO_OK)
							{
								sRecord.sValue = devioValue.value();
								DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
							}

							sRecord.usState = DEVIO_NO_OK;
						}
						break;	
					}
				}
				if( boost::iequals(dataAddress, ADD_TYPO) && msgData.typo.valid()) { sRecord.usState = devioValue << msgData.typo; break;}  // GESOP-CEGI-1
				if( boost::iequals(dataAddress, ADD_VE) && msgData.ve.valid()) { sRecord.usState = devioValue << msgData.ve; break;}
				if( boost::iequals(dataAddress, ADD_VP) && msgData.vp.valid()) { sRecord.usState = devioValue << msgData.vp; break;}
				if( boost::regex_match(dataAddress, mr, reE))
				{
					unsigned short number = (unsigned short)atoi(mr.str(1).c_str());
					CEGIDataVectorBOOL::iterator ie;
					for (ie = msgData.vE.begin(); ie != msgData.vE.end(); ++ie)
					{
						if(number != ie->second)
							continue;

						sRecord.sTime.ulTimeT = ie->first.timestamp();
						sRecord.usState = devioValue << ie->first;
						break;
					}
					break;
				}
				if( boost::iequals(dataAddress, ADD_GYRO_DELAY) && msgData.gyroDelay.valid()) { sRecord.usState = devioValue << msgData.gyroDelay; break;} // GESOP-CEGI-2
				if( boost::iequals(dataAddress, ADD_GYRO_AD) && msgData.gyroAd.valid()) { sRecord.usState = devioValue << msgData.gyroAd; break;}
				if( boost::iequals(dataAddress, ADD_MOTOR_S) && msgData.motorS.valid()) { sRecord.usState = devioValue << msgData.motorS; break;}
				if( boost::iequals(dataAddress, ADD_DI_MODE) && msgData.diMode.valid()) { sRecord.usState = devioValue << msgData.diMode; break;}
				if( boost::iequals(dataAddress, ADD_DI) && msgData.di.valid()) { sRecord.usState = devioValue << msgData.di; break;}
				if( boost::iequals(dataAddress, ADD_DMD) && msgData.dmd.valid()) { sRecord.usState = devioValue << msgData.dmd; break;}
				if( boost::iequals(dataAddress, ADD_DML) && msgData.dml.valid()) { sRecord.usState = devioValue << msgData.dml; break;}
				if( boost::iequals(dataAddress, ADD_REARM) && msgData.rearm.valid()) { sRecord.usState = devioValue << msgData.rearm; break;}
				if( boost::iequals(dataAddress, ADD_DC) && msgData.dc.valid()) { sRecord.usState = devioValue << msgData.dc; break;}
				if( boost::iequals(dataAddress, ADD_FC) && msgData.fc.valid()) { sRecord.usState = devioValue << msgData.fc; break;}
				if( boost::iequals(dataAddress, ADD_DC_GIF) && msgData.dcGif.valid()) { sRecord.usState = devioValue << msgData.dcGif; break;}
				if( boost::iequals(dataAddress, ADD_FC_GIF) && msgData.fcGif.valid()) { sRecord.usState = devioValue << msgData.fcGif; break;}
				if( boost::iequals(dataAddress, ADD_PWR) && msgData.pwr.valid()) { sRecord.usState = devioValue << msgData.pwr; break;}
				if( boost::iequals(dataAddress, ADD_BATTERY_LEVEL) && msgData.battery.valid()) { sRecord.usState = devioValue << msgData.battery; break;}
				if( boost::iequals(dataAddress, ADD_MOTOR) && msgData.motor.valid()) { sRecord.usState = devioValue << msgData.motor; break;}
				if( boost::iequals(dataAddress, ADD_SUCTION_CUP) && msgData.suctionCup.valid()) { sRecord.usState = devioValue << msgData.suctionCup; break;}
				if( boost::iequals(dataAddress, ADD_GYRO) && msgData.gyro.valid()) { sRecord.usState = devioValue << msgData.gyro; break;}

			} while (false);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderGESOP::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

	std::string blocAddress, fullAddress, dataAddress, deviceId;
	if(!realunsoll)
	{
		if( !DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
			return;
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if( found == std::string::npos )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend : Invalid address %s") % Address;
			return;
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
				continue;
			}
			if( msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
				continue;
			}
			if( msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
				continue;
			}
			if( msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if( msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if( msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if( msgData.Kind.valid()) // common data
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
				continue;
			}
			if( msgData.presAnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.presAnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.presAnt.timestamp();
				aucAddress += ADD_PRES_ANT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.presAnt.reset();
				continue;
			}
			if( msgData.typeAnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.typeAnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.typeAnt.timestamp();
				aucAddress += ADD_TYPE_ANT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.typeAnt.reset();
				continue;
			}
			if( msgData.cumulCurrentDate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.cumulCurrentDate;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.cumulCurrentDate.timestamp();
				aucAddress += ADD_CUMUL_CUR_DATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.cumulCurrentDate.reset();
				continue;
			}
			if( msgData.cumulStartDate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.cumulStartDate;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.cumulStartDate.timestamp();
				aucAddress += ADD_CUMUL_START_DATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.cumulStartDate.reset();
				continue;
			}
			if( msgData.referenceDate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.referenceDate;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.referenceDate.timestamp();
				aucAddress += ADD_REFERENCE_DATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.referenceDate.reset();
				continue;
			}
			if( msgData.vCounter.size() && msgData.vCounter.rbegin()->first.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.vCounter.rbegin()->first;
				object.sTime.ulTimeT = msgData.vCounter.rbegin()->first.timestamp();
				aucAddress += (boost::format(ADD_COUNTER_x) %msgData.vCounter.rbegin()->second).str();
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.vCounter.pop_back();
				continue;
			}
			if( msgData.vEvents.size())
			{
				auto it = msgData.vEvents.begin();
				while (it != msgData.vEvents.end())
				{
					object.usType = DEVIO_DATA_BYTE;
					object.sValue.by = *it->second.rbegin();
					object.sTime.ulTimeT = it->second.rbegin()->timestamp();
					aucAddress += (boost::format(ADD_EVENTS_x) %it->first).str();
					strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
					it = msgData.vEvents.erase(it);
					break;
				}
				continue;
			}
			if( msgData.typo.valid()) // GESOP-CEGI-1
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.typo;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.typo.timestamp();
				aucAddress += ADD_TYPO;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.typo.reset();
				continue;
			}
			if( msgData.ve.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.ve;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ve.timestamp();
				aucAddress += ADD_VE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ve.reset();	
				continue;
			}
			if( msgData.vp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.vp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.vp.timestamp();
				aucAddress += ADD_VP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.vp.reset();
				continue;
			}
			if( msgData.vE.size() && msgData.vE.rbegin()->first.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.vE.rbegin()->first;
				object.sTime.ulTimeT = msgData.vE.rbegin()->first.timestamp();
				aucAddress += (boost::format(ADD_E_x) %msgData.vE.rbegin()->second).str();
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.vE.pop_back();
				continue;
			}
			if( msgData.gyroDelay.valid()) // GESOP-CEGI-2
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.gyroDelay;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.gyroDelay.timestamp();
				aucAddress += ADD_GYRO_DELAY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.gyroDelay.reset();	
				continue;
			}
			if( msgData.gyroAd.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.gyroAd;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.gyroAd.timestamp();
				aucAddress += ADD_GYRO_AD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.gyroAd.reset();	
				continue;
			}
			if( msgData.motorS.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.motorS;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.motorS.timestamp();
				aucAddress += ADD_MOTOR_S;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.motorS.reset();
				continue;
			}
			if( msgData.diMode.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.diMode;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.diMode.timestamp();
				aucAddress += ADD_DI_MODE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.diMode.reset();	
				continue;
			}
			if( msgData.di.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.di;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.di.timestamp();
				aucAddress += ADD_DI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.di.reset();	
				continue;
			}
			if( msgData.dmd.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.dmd;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.dmd.timestamp();
				aucAddress += ADD_DMD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.dmd.reset();	
				continue;
			}
			if( msgData.dml.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.dml;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.dml.timestamp();
				aucAddress += ADD_DML;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.dml.reset();
				continue;
			}
			if( msgData.rearm.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.rearm;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.rearm.timestamp();
				aucAddress += ADD_REARM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.rearm.reset();
				continue;
			}
			if( msgData.dc.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.dc;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.dc.timestamp();
				aucAddress += ADD_DC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.dc.reset();
				continue;
			}
			if( msgData.fc.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.fc;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fc.timestamp();
				aucAddress += ADD_FC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fc.reset();
				continue;
			}
			if( msgData.dcGif.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.dcGif;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.dcGif.timestamp();
				aucAddress += ADD_DC_GIF;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.dcGif.reset();
				continue;
			}
			if( msgData.fcGif.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.fcGif;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcGif.timestamp();
				aucAddress += ADD_FC_GIF;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcGif.reset();
				continue;
			}
			if( msgData.pwr.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.pwr;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.pwr.timestamp();
				aucAddress += ADD_PWR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.pwr.reset();
				continue;
			}
			if( msgData.battery.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.battery;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.battery.timestamp();
				aucAddress += ADD_BATTERY_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.battery.reset();
				continue;
			}
			else if( msgData.motor.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.motor;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.motor.timestamp();
				aucAddress += ADD_MOTOR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.motor.reset();
				continue;
			}
			else if( msgData.suctionCup.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.suctionCup;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.suctionCup.timestamp();
				aucAddress += ADD_SUCTION_CUP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.suctionCup.reset();
				continue;
			}
			else if( msgData.gyro.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.gyro;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.gyro.timestamp();
				aucAddress += ADD_GYRO;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.gyro.reset();
				continue;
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
void DecoderGESOP::SendUnsollData(std::string parameter)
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

	// Common Data
	if (lastValidMsgData.SNR.valid()) { SET_HISTORICAL_RECORD_D(ADD_SNR, SNR); }
	if (lastValidMsgData.LinkQuality.valid()) { SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality); }
	if (lastValidMsgData.SeqNumber.valid()) { SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber); }
	if (lastValidMsgData.RSSI.valid()) { SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI); }
	if (lastValidMsgData.SignalLevel.valid()) { SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel); }
	if (lastValidMsgData.fcnt.valid()) { SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt); }
	if (lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);}
	if (lastValidMsgData.typeAnt.valid()) { SET_HISTORICAL_RECORD(ADD_TYPE_ANT, DEVIO_DATA_BOOL, typeAnt);}
	if (lastValidMsgData.presAnt.valid()) { SET_HISTORICAL_RECORD(ADD_PRES_ANT, DEVIO_DATA_BOOL, presAnt);}
	if (lastValidMsgData.cumulStartDate.valid()) { SET_HISTORICAL_RECORD(ADD_CUMUL_START_DATE, DEVIO_DATA_ULONG, cumulStartDate);}
	if (lastValidMsgData.cumulCurrentDate.valid()) { SET_HISTORICAL_RECORD(ADD_CUMUL_CUR_DATE, DEVIO_DATA_ULONG, cumulCurrentDate);}
	if (lastValidMsgData.referenceDate.valid()) { SET_HISTORICAL_RECORD(ADD_REFERENCE_DATE, DEVIO_DATA_ULONG, referenceDate);}
	if (lastValidMsgData.vCounter.size())
	{
		CEGIDataVectorUINT::iterator ic;
		for (ic = lastValidMsgData.vCounter.begin(); ic != lastValidMsgData.vCounter.end(); ++ic)
		{
			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_COUNTER_x) %ic->second).str();
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
			devioHistoRecord.sValue.ui = ic->first;
			devioHistoRecord.sTime.ulTimeT = ic->first.timestamp();
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	if (lastValidMsgData.vEvents.size())
	{
		for (CEGIDEventsMap::iterator it = lastValidMsgData.vEvents.begin(); it != lastValidMsgData.vEvents.end(); ++it)
		{		
			CEGIDEventsVectorBYTE::iterator ie;
			for (ie = it->second.begin(); ie != it->second.end(); ++ie)
			{
				memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
				std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_EVENTS_x) %it->first).str();
				itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
				devioHistoRecord.sValue.by = *ie;
				devioHistoRecord.sTime.ulTimeT = ie->timestamp();
				DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
				devioHistoRecord.usState = DEVIO_OK;
			}
		}
	}
	// GESOP-CEGI-1
	if (lastValidMsgData.typo.valid()) { SET_HISTORICAL_RECORD(ADD_TYPO, DEVIO_DATA_BYTE, typo);}
	if (lastValidMsgData.ve.valid()) { SET_HISTORICAL_RECORD(ADD_VE, DEVIO_DATA_BOOL, ve);}
	if (lastValidMsgData.vp.valid()) { SET_HISTORICAL_RECORD(ADD_VP, DEVIO_DATA_BOOL, vp);}
	if (lastValidMsgData.vEvents.size())
	{
		CEGIDataVectorBOOL::iterator ie;
		for (ie = lastValidMsgData.vE.begin(); ie != lastValidMsgData.vE.end(); ++ie)
		{
			memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
			std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_E_x) %ie->second).str();
			itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
			devioHistoRecord.sValue.b = ie->first;
			devioHistoRecord.sTime.ulTimeT = ie->first.timestamp();
			DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
			devioHistoRecord.usState = DEVIO_OK;
		}
	}
	// GESOP-CEGI-2
	if (lastValidMsgData.gyroDelay.valid()) { SET_HISTORICAL_RECORD(ADD_GYRO_DELAY, DEVIO_DATA_BOOL, gyroDelay);}
	if (lastValidMsgData.gyroAd.valid()) { SET_HISTORICAL_RECORD(ADD_GYRO_AD, DEVIO_DATA_BOOL, gyroAd);}
	if (lastValidMsgData.motorS.valid()) { SET_HISTORICAL_RECORD(ADD_MOTOR_S, DEVIO_DATA_BOOL, motorS);}
	if (lastValidMsgData.diMode.valid()) { SET_HISTORICAL_RECORD(ADD_DI_MODE, DEVIO_DATA_BOOL, diMode);}
	if (lastValidMsgData.di.valid()) { SET_HISTORICAL_RECORD(ADD_DI, DEVIO_DATA_BOOL, di);}
	if (lastValidMsgData.dmd.valid()) { SET_HISTORICAL_RECORD(ADD_DMD, DEVIO_DATA_BOOL, dmd);}
	if (lastValidMsgData.dml.valid()) { SET_HISTORICAL_RECORD(ADD_DML, DEVIO_DATA_BOOL, dml);}
	if (lastValidMsgData.rearm.valid()) { SET_HISTORICAL_RECORD(ADD_REARM, DEVIO_DATA_BOOL, rearm);}
	if (lastValidMsgData.dc.valid()) { SET_HISTORICAL_RECORD(ADD_DC, DEVIO_DATA_BOOL, dc);}
	if (lastValidMsgData.fc.valid()) { SET_HISTORICAL_RECORD(ADD_FC, DEVIO_DATA_BOOL, fc);}
	if (lastValidMsgData.dcGif.valid()) { SET_HISTORICAL_RECORD(ADD_DC_GIF, DEVIO_DATA_BOOL, dcGif);}
	if (lastValidMsgData.fcGif.valid()) { SET_HISTORICAL_RECORD(ADD_FC_GIF, DEVIO_DATA_BOOL, fcGif);}
	if (lastValidMsgData.pwr.valid()) { SET_HISTORICAL_RECORD(ADD_PWR, DEVIO_DATA_BOOL, pwr);}
	if (lastValidMsgData.battery.valid()) { SET_HISTORICAL_RECORD(ADD_BATTERY_LEVEL, DEVIO_DATA_BOOL, battery);}
	if (lastValidMsgData.motor.valid()) { SET_HISTORICAL_RECORD(ADD_MOTOR, DEVIO_DATA_BOOL, motor);}
	if (lastValidMsgData.suctionCup.valid()) { SET_HISTORICAL_RECORD(ADD_SUCTION_CUP, DEVIO_DATA_BOOL, suctionCup);}
	if (lastValidMsgData.gyro.valid()) { SET_HISTORICAL_RECORD(ADD_GYRO, DEVIO_DATA_BOOL, gyro);}
}

unsigned long DecoderGESOP::getx61Date(byte b1 ,byte b2 ,byte b3 ,byte b4, byte b5, byte b6)
{
	uint64_t date;
	date = b1; date <<= 8;
	date |= b2; date <<= 8;
	date |= b3; date <<= 8;
	date |= b4; date <<= 8;
	date |= b5; date <<= 8;
	date |= b6;

	unsigned long s = unsigned long(date / 1000);
	unsigned short ms = date % 1000;
	return s;
}

unsigned long DecoderGESOP::getx62Date(byte b1 ,byte b2 ,byte b3 ,byte b4, byte b5)
{
	uint64_t date;
	date = b1; date <<= 8;
	date |= b2; date <<= 8;
	date |= b3; date <<= 8;
	date |= b4; date <<= 8;
	date |= b5;

	unsigned long s = unsigned long(date / 1000);
	unsigned short ms = date % 1000;
	return s;
}

bool DecoderGESOP::getGESOPDate()
{
	bool csd = false;
	bool rd = false;
	for (int i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress, fullAddress, dataAddress, deviceId;
		if (!DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
			continue;
		
		if (boost::iequals(dataAddress, ADD_REFERENCE_DATE))
		{ 
			rd = true;
			m_referenceDate = object.sValue.ul; // sauvegarder la valeur de reference Date	
		}

		if (boost::iequals(dataAddress, ADD_CUMUL_START_DATE))
		{
			csd = true;
			m_cumulStartDate = object.sValue.ul; // sauvegarder la valeur de cumul Start Date
		}
	}

	if(!csd || !rd)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\ngetGESOPDate : cumul start date and/or reference date not found");	
		return false;
	}
	return true;
}

bool DecoderGESOP::update(MessageData& msgData)
{
	if(msgData.cumulStartDate.valid() && m_cumulStartDate < msgData.cumulStartDate)
	{
		m_cumulStartDate = msgData.cumulStartDate;
		return true;
	}

	return false;
}
void DecoderGESOP::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND, DEVIO_DATA_USHORT, isFr? "TypeMessage":"MessageKind", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TYPE_ANT, DEVIO_DATA_BOOL, "TYPE_ANT", "", Model, deviceID, "", "",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_PRES_ANT, DEVIO_DATA_BOOL, "PRES_ANT", "", Model, deviceID, "", "",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CUMUL_START_DATE, DEVIO_DATA_ULONG, "CUMUL_DATE_DEM", "", Model, deviceID, "", "",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CUMUL_CUR_DATE, DEVIO_DATA_ULONG, "CUMUL_DATE_CURRENT", "", Model, deviceID, "", "",OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REFERENCE_DATE, DEVIO_DATA_ULONG, "REFERENCE_DATE", "", Model, deviceID, "", "",OneDevice);
	for(USHORT i = 1; i <= 12; i++)
		DecodeTools::insertBlocData(m_interface, bloc, histo, (boost::format(ADD_COUNTER_x) %i).str(), DEVIO_DATA_UINT, (boost::format("COUNTER_%1%") %i).str(), "", Model, deviceID, "", "",OneDevice);

	if(Model == MODEL_GESOP_CEGI_1)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TYPO, DEVIO_DATA_BYTE, "TYPO", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VE, DEVIO_DATA_BOOL, "VE", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VP, DEVIO_DATA_BOOL, "VP", "", Model, deviceID, "", "", OneDevice);
		for(USHORT i = 1; i <= 8; i++)
			DecodeTools::insertBlocData(m_interface, bloc, histo, (boost::format(ADD_E_x) %i).str(), DEVIO_DATA_BOOL, (boost::format("E_%1%") %i).str(), "", Model, deviceID, "", "",OneDevice);
	}
	else if(Model == MODEL_GESOP_CEGI_2)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_GYRO_DELAY, DEVIO_DATA_BOOL, "GYRO_DELAY", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_GYRO_AD, DEVIO_DATA_BOOL, "GYRO_AD", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MOTOR_S, DEVIO_DATA_BOOL, "MOTOR_S", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DI_MODE, DEVIO_DATA_BOOL, "DI_MODE", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DI, DEVIO_DATA_BOOL, "DI", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DMD, DEVIO_DATA_BOOL, "DMD", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DML, DEVIO_DATA_BOOL, "DML", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REARM, DEVIO_DATA_BOOL, "REARM", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DC, DEVIO_DATA_BOOL, "DC", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FC, DEVIO_DATA_BOOL, "FC", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DC_GIF, DEVIO_DATA_BOOL, "DC_GIF", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FC_GIF, DEVIO_DATA_BOOL, "FC_GIF", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_PWR, DEVIO_DATA_BOOL, "PWR", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_LEVEL, DEVIO_DATA_BOOL, "BATTERY", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MOTOR, DEVIO_DATA_BOOL, "MOTOR", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_SUCTION_CUP, DEVIO_DATA_BOOL, "SUCTION_CUP", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_GYRO, DEVIO_DATA_BOOL, "GYRO", "", Model, deviceID, "", "", OneDevice);
	}
}
}}