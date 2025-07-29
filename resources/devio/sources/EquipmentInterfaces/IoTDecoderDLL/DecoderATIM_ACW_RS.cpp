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

#include "DecoderATIM_ACW_RS.h"
#include "ATIM.h"
#include "ENLESS.h"
#include <DevIOKitValue.h>

namespace DevIO { namespace IoT {

void DecoderATIM_ACW_RS::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if( msgData.SNR.validAndNewerThan(SNR) )
	{
		if( !SNR.valid())
			usDataNumber += 1;

		SNR = msgData.SNR ;
	}

	if( msgData.LinkQuality.validAndNewerThan(LinkQuality) )
	{
		if( !LinkQuality.valid())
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
		if( !RSSI.valid())
			usDataNumber += 1;

		RSSI = msgData.RSSI;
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
} 
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderATIM_ACW_RS::DecoderATIM_ACW_RS(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
void DecoderATIM_ACW_RS::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_RS::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_RS::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}

void DecoderATIM_ACW_RS::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}

void DecoderATIM_ACW_RS::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_RS::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderATIM_ACW_RS::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
//		if(data.size() >= 5)
		{
			for(std::vector<byte>::iterator it = data.begin(); it!=data.end(); it++)
			{
				msgData.regs.push_back(makeParameter(*it, msgData.Timestamp));
			}

			msgData.usDataNumber +=1;
		}
	}
	return true;
}
bool DecoderATIM_ACW_RS::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( unsigned short i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		json_spirit::mObject obj = dataArray[i].get_obj();
		MessageData msgData;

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
void DecoderATIM_ACW_RS::decodAddress(MessageData& msgData, const std::string& dataAddress, int& iBit, int& istart, bool& isFindDataAddress)
{
	const boost::regex SlaveRegisterFilter("S?([0-9]*)-?R?([0-9]*)-?O([0-9]+):?([0-7]?)");
	boost::smatch what;

	if( boost::regex_search(dataAddress, what, SlaveRegisterFilter ))
	{
		std::string Slave = what[1].str();
		std::string Register = what[2].str();
	
		if(!Slave.empty())
		{
			byte bySlave = msgData.regs[0];
			if(bySlave != (byte)atoi(Slave.c_str()))
				return;
		}

		if(!Register.empty())
		{
			unsigned short usRegister = (unsigned short)(msgData.regs[1] * 0x100U + msgData.regs[2]);
			if(usRegister != (unsigned short)atoi(Register.c_str()))
				return;
		}
		 
		isFindDataAddress = true;
		istart = atoi(what[3].str().c_str());
		if(!what[4].str().empty())
			iBit = atoi(what[4].str().c_str());
	}
}
void DecoderATIM_ACW_RS::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;			
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	size_t lastOctet = msgData.regs.size()? (msgData.regs.size()-1):0;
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

			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if(  boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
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

			if(msgData.regs.size())
			{
				int istart = 0, iBit = 0;
				bool isFindDataAddress = false;
				decodAddress(msgData, dataAddress, iBit, istart, isFindDataAddress);

				if (!isFindDataAddress)
				{
					if(boost::iequals(dataAddress, ADD_SLAVE))
					{
						isFindDataAddress = true;
						istart = 0;
					}
					else if(boost::iequals(dataAddress, ADD_REGISTER))
					{
						isFindDataAddress = true;
						istart = 1;
					}
				}
			
				if(isFindDataAddress)
				{
					if(object.usType == DEVIO_DATA_BYTE && lastOctet >= (unsigned int)istart)
					{
						sRecord.usState = devioValue << msgData.regs[istart];
					}
					else if(object.usType == DEVIO_DATA_BOOL && lastOctet >= (unsigned int)istart)
					{
						byte Mask[] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};
						if (iBit < 0) iBit = 0;
						if (iBit > 7) iBit = 7;
						sRecord.usState = devioValue << (msgData.regs[istart] & Mask[iBit]);
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}

					std::string decodeDataType = "";
					std::string sParameters((PSZ)object.aucParameters);
					DecodeTools::getDataTypeFromParameters(sParameters, decodeDataType);

					if(((object.usType == DEVIO_DATA_SHORT || 
							object.usType == DEVIO_DATA_USHORT) && lastOctet >= (unsigned int)istart+1))
					{
						DecodeTools::decodeShortData(object, sRecord, msgData.regs[istart], msgData.regs[istart+1], decodeDataType);

						if (sRecord.usState == DEVIO_OK)
							DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
					else if((object.usType == DEVIO_DATA_LONG || 
							object.usType == DEVIO_DATA_ULONG ||
							object.usType == DEVIO_DATA_FLOAT ||
							object.usType == DEVIO_DATA_DOUBLE||
							object.usType == DEVIO_DATA_INT ||
							object.usType == DEVIO_DATA_UINT) && lastOctet >= (unsigned int)istart+3)
					{
						DecodeTools::decodeLongData(object, sRecord, msgData.regs[istart], msgData.regs[istart+1], 
							msgData.regs[istart+2], msgData.regs[istart+3], decodeDataType);

						if (sRecord.usState == DEVIO_OK)
							DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
					}
				}
			}
		}
	}
}
}}