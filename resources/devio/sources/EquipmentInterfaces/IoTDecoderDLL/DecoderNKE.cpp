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

#include "DecoderNKE.h"
#include "NKE.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
namespace DevIO { namespace IoT {

void DecoderNKE::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	for (int index = 0; index < 10; ++index)
	{
		if( msgData.DIx[index].validAndNewerThan(DIx[index]))
		{
			if( !DIx[index].valid())
				usDataNumber += 1;

			DIx[index] = msgData.DIx[index] ;
		}
	}

	for (int index = 0; index < 4; ++index)
	{
		if( msgData.RelayxStatus[index].validAndNewerThan(RelayxStatus[index]))
		{
			if( !RelayxStatus[index].valid())
				usDataNumber += 1;

			RelayxStatus[index] = msgData.RelayxStatus[index] ;
		}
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

	if( msgData.ModeStatus.validAndNewerThan(ModeStatus))
	{
		if( !ModeStatus.valid())
			usDataNumber += 1;

		ModeStatus = msgData.ModeStatus ;
	}

	if( msgData.s_ADS.validAndNewerThan(s_ADS))  // NKE TIK PMEPMI
	{
		if( !s_ADS.valid())
			usDataNumber += 1;

		s_ADS = msgData.s_ADS ;
	}

	if( msgData.by_Mesures1.validAndNewerThan(by_Mesures1))
	{
		if( !by_Mesures1.valid())
			usDataNumber += 1;

		by_Mesures1 = msgData.by_Mesures1 ;
	}

	if( msgData.s_DATE.validAndNewerThan(s_DATE))
	{
		if( !s_DATE.valid())
			usDataNumber += 1;

		s_DATE = msgData.s_DATE ;
	}

	if( msgData.by_Ptcour1.validAndNewerThan(by_Ptcour1))
	{
		if( !by_Ptcour1.valid())
			usDataNumber += 1;

		by_Ptcour1 = msgData.by_Ptcour1 ;
	}

	if( msgData.ul_Debp.validAndNewerThan(ul_Debp))
	{
		if( !ul_Debp.valid())
			usDataNumber += 1;

		ul_Debp = msgData.ul_Debp ;
	}

	if( msgData.ui_Eap_s.validAndNewerThan(ui_Eap_s))
	{
		if( !ui_Eap_s.valid())
			usDataNumber += 1;

		ui_Eap_s = msgData.ui_Eap_s ;
	}

	if( msgData.ui_Eap_i.validAndNewerThan(ui_Eap_i))
	{
		if( !ui_Eap_i.valid())
			usDataNumber += 1;

		ui_Eap_i = msgData.ui_Eap_i ;
	}

	if( msgData.ui_PS.validAndNewerThan(ui_PS))
	{
		if( !ui_PS.valid())
			usDataNumber += 1;

		ui_PS = msgData.ui_PS ;
	}

	if( msgData.Descriptor.validAndNewerThan(Descriptor))
	{
		/*if( !Descriptor.valid())
			usDataNumber += 1;*/

		Descriptor = msgData.Descriptor ;
	}
}
	//////////////////////////////////////////////////////////////////////////////////////////////
DecoderNKE::DecoderNKE(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderNKE::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderNKE::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderNKE::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderNKE::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderNKE::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderNKE::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderNKE::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() >= 7)
		{
			if(boost::iequals(m_model, MODEL_NKE_PILOT))
			{
				msgData.ModeStatus = makeParameter(data[7], msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			else if(boost::iequals(m_model, MODEL_NKE_INO))
			{
				if (_stricmp(payload_cleartext.substr(2,12).c_str(),"0A000F005510") == 0)
				{
					if ((data[0] & 0x1F) == 0x11) // 0x11, 0x31, 0x51, 0x71, 0x91, 0xB1, 0xD1, 0xF1
						msgData.DIx[ (data[0] & 0xE0) >> 5 ] = makeParameter((data[7] & 0x01) != 0, msgData.Timestamp);
					else if ((data[0] & 0x1F) == 0x13 && (data[0] & 0xD0) == 1) // 0x13 & 0x33
						msgData.DIx[ 8 + ((data[0] & 0xE0) >> 5) ] = makeParameter((data[7] & 0x01) != 0, msgData.Timestamp);
					else
						msgData.usDataNumber -= 1;
					msgData.usDataNumber += 1;
				}
				else if (_stricmp(payload_cleartext.substr(2,12).c_str(),"0a0006000010") == 0)
				{
					if ((data[0] & 0x1F) == 0x11) // 0x11, 0x31, 0x51, 0x71
					{
						msgData.RelayxStatus[(data[0] & 0xE0) >> 5] = makeParameter((data[7] & 0x01) != 0, msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
			}
			else if(boost::iequals(m_model, MODEL_NKE_TIC_PMEPMI) && data.size() >= 8)
			{
				USHORT pos = 0;
				USHORT descriptorDataSize = 0;
				USHORT descriptorTotalDataSize= (USHORT)(data[8] & 0x1F); // nombre d’octets total du descripteur 
				std::vector<byte> descriptorData;
				std::vector<byte> tic_pmepmi_data;
				
				if(descriptorTotalDataSize != 0)
				{
					descriptorDataSize = descriptorTotalDataSize - 1;
					descriptorData = HexStringToBytes(payload_cleartext.substr(18, (descriptorDataSize *2)));
					tic_pmepmi_data = HexStringToBytes(payload_cleartext.substr(18 + (descriptorTotalDataSize * 2)));
				}
				
				msgData.Descriptor	= makeParameter((MessageDescriptor)((data[8] & 0x20) >> 5), msgData.Timestamp);
				if((descriptorDataSize != 0) && msgData.Descriptor == VAR_BIT_FIELD)  
				{
					// la taille du descripteur dépendant du nombre de champ et de la position des champs.
					// descriptor bits (BigEndian) -> b(descriptorDataNumber*8–1)..b0
					getDataList(descriptorData, descriptorDataSize);
					for (std::list<TICPMEPMIData>::iterator i = m_tic_pmepmi_data_list.begin(); i != m_tic_pmepmi_data_list.end(); ++i)
						getDataValue(*i, tic_pmepmi_data, pos, msgData);

					if(!m_tic_pmepmi_data_list.empty())
						m_tic_pmepmi_data_list.clear();

				}
				else if((descriptorDataSize == 0) && (msgData.Descriptor == VAR_BIT_FIELD))
				{
					//  la trame « originale » contenant toujours les 8 octets significatifs du bitfield descripteur.
					// descriptor bits (BigEndian) -> b(7*8–1)..b0
					descriptorData = HexStringToBytes(payload_cleartext.substr(18, 14));
					tic_pmepmi_data = HexStringToBytes(payload_cleartext.substr(34));

					getDataList(descriptorData, 7);
					for (std::list<TICPMEPMIData>::iterator i = m_tic_pmepmi_data_list.begin(); i != m_tic_pmepmi_data_list.end(); ++i)
						getDataValue(*i, tic_pmepmi_data, pos, msgData);

					if(!m_tic_pmepmi_data_list.empty())
						m_tic_pmepmi_data_list.clear();
				}
				else if((descriptorDataSize != 0) && (msgData.Descriptor == VAR_INDEXES)) 
				{	
					// la taille du descripteur dépend uniquement du nombre de champ.
					// O1..O(descriptorDataNumber-1)
					for (USHORT i = 0; i < descriptorDataSize; i++)
						getDataValue((TICPMEPMIData)descriptorData[i], tic_pmepmi_data, pos, msgData);
				}
			}
		}
	}
return true;
}

void DecoderNKE::getDataList(std::vector<byte> descriptorData, USHORT descriptorDataSize)
{
	if(descriptorDataSize >= 1  && (descriptorData[descriptorDataSize - 1] & 0x02) != 0)
		m_tic_pmepmi_data_list.push_back(ADS);
	if(descriptorDataSize >= 1  && (descriptorData[descriptorDataSize - 1] & 0x04) != 0)
		m_tic_pmepmi_data_list.push_back(MESURES1);
	if(descriptorDataSize >= 1  && (descriptorData[descriptorDataSize - 1] & 0x08) != 0)
		m_tic_pmepmi_data_list.push_back(DATE);
	if(descriptorDataSize >= 2  && (descriptorData[descriptorDataSize - 2] & 0x10) != 0)
		m_tic_pmepmi_data_list.push_back(PTCOUR1);
	if(descriptorDataSize >= 6  && (descriptorData[descriptorDataSize - 6] & 0x01) != 0)
		m_tic_pmepmi_data_list.push_back(DEBP);
	if(descriptorDataSize >= 6  && (descriptorData[descriptorDataSize - 6] & 0x02) != 0)
		m_tic_pmepmi_data_list.push_back(EAP_S);
	if(descriptorDataSize >= 6  && (descriptorData[descriptorDataSize - 6] & 0x04) != 0)
		m_tic_pmepmi_data_list.push_back(EAP_I);
	if(descriptorDataSize >= 7  && (descriptorData[descriptorDataSize - 7] & 0x80) != 0)
		m_tic_pmepmi_data_list.push_back(PS);
}

void DecoderNKE::getDataValue(TICPMEPMIData data, std::vector<byte> tic_pmepmi_data, USHORT& pos, MessageData& msgData)
{
	switch(data)
	{
		case ADS: //ADS - STRING
			{
				if((USHORT)(tic_pmepmi_data.size() -1) < (pos + 5))
					return;

				std::stringstream ssads;
				ssads << std::setfill('0');
				for (size_t i = 0; i < 6; ++i)
					ssads << std::setw(2) << std::hex << static_cast< int >(tic_pmepmi_data[pos + i]);

				msgData.s_ADS = makeParameter(ssads.str(), msgData.Timestamp);
				pos+= 6;
				msgData.usDataNumber += 1;
			}
			break;
		case MESURES1: //Mesures1 - ENUM
			{
				if((USHORT)(tic_pmepmi_data.size() -1) < pos)
					return;

				msgData.by_Mesures1 = makeParameter((BYTE)tic_pmepmi_data[pos], msgData.Timestamp);
				pos+= 1;
				msgData.usDataNumber += 1;
			}
			break;
		case DATE: //Date - STRING
			{
				if((USHORT)(tic_pmepmi_data.size() - 1) < (pos + 5))
						return;

				std::stringstream ssdate;
				ssdate << std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos])   << "/"
						<< std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos +1]) << "/"
						<< std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos +2]) << " " 
						<< std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos +3]) << ":"
						<< std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos +4]) << ":"
						<< std::setw(2) << std::setfill( '0' ) << static_cast< int >(tic_pmepmi_data[pos +5]); 
				msgData.s_DATE = makeParameter(ssdate.str(), msgData.Timestamp);
				pos+= 6;
				msgData.usDataNumber += 1;
			}
			break;
		case PTCOUR1: //Ptcour1 - ENUM
			{
				if((USHORT)(tic_pmepmi_data.size() - 1) < pos)
					return;

				msgData.by_Ptcour1 = makeParameter((BYTE)tic_pmepmi_data[pos], msgData.Timestamp);
				pos+= 1;
				msgData.usDataNumber += 1;
			}
			break;
		case DEBP: //Debp - LONG (TIMESTAMP)
			{
				if((USHORT)(tic_pmepmi_data.size() - 1) < (pos + 3))
					return;

				msgData.ul_Debp = makeParameter(get_timestamp(tic_pmepmi_data[pos], tic_pmepmi_data[pos +1], tic_pmepmi_data[pos +2], tic_pmepmi_data[pos +3]), msgData.Timestamp);
				pos+= 4;
				msgData.usDataNumber += 1;
			}
			break;
		case EAP_S: //Eap_s - UNIT
			{
				if((USHORT)(tic_pmepmi_data.size() -1) < (pos + 2))
					return;

				msgData.ui_Eap_s = makeParameter(U24_TO_U32(tic_pmepmi_data[pos], tic_pmepmi_data[pos +1], tic_pmepmi_data[pos +2]), msgData.Timestamp);
				pos+= 3;
				msgData.usDataNumber += 1;
			}
			break;
		case EAP_I: //Eap_i - UNIT
			{
				if((USHORT)(tic_pmepmi_data.size() -1) < (pos + 2))
					return;

				msgData.ui_Eap_i = makeParameter(U24_TO_U32(tic_pmepmi_data[pos], tic_pmepmi_data[pos +1], tic_pmepmi_data[pos +2]), msgData.Timestamp);
				pos+= 3;
				msgData.usDataNumber += 1;
			}
			break;
		case PS: //PS - UNIT
			{
				if((USHORT)(tic_pmepmi_data.size() -1) < (pos + 2))
					return;

				msgData.ui_PS = makeParameter(U24_TO_U32(tic_pmepmi_data[pos], tic_pmepmi_data[pos +1], tic_pmepmi_data[pos +2]), msgData.Timestamp);
				pos+= 3;
				msgData.usDataNumber += 1;
			}
			break;
		default:
			return;
	}
}

ULONG DecoderNKE::get_timestamp(byte first, byte second, byte third, byte fourth) 
{
	UINT TIMESTAMP = 0;
	TIMESTAMP  = first;  TIMESTAMP <<= 8;
	TIMESTAMP += second; TIMESTAMP <<= 8;
	TIMESTAMP += third;  TIMESTAMP <<= 8;
	TIMESTAMP += fourth;

	TIMESTAMP += get_timestamp_ref() + 3600;
	return TIMESTAMP;
}
time_t DecoderNKE::get_timestamp_ref() 
{
	time_t  time_stamp_ref = 0;
	struct tm sTime;

	// Evaluate 01/01/2000 00:00:00 timestamp as reference for TIC
	sTime.tm_mday  = 1; 
	sTime.tm_mon   = 0; 
	sTime.tm_year  = 2000 - 1900; 
	sTime.tm_hour  = 0; 
	sTime.tm_min   = 0;
	sTime.tm_sec   = 0; 
	sTime.tm_isdst = 0;

	time_stamp_ref = mktime(& sTime);
	
	return time_stamp_ref;
}
UINT DecoderNKE::U24_TO_U32(byte first, byte second, byte third) 
{ 
	UINT u32 = 0;
	u32  = first; u32 <<= 8; 
	u32 += second; u32 <<= 8; 
	u32 += third; 

	return u32;
}
bool DecoderNKE::DecodeMessage(const json_spirit::mArray& dataArray)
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

void DecoderNKE::setRecord(MessageData& msgData)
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
			boost::regex reDIx(ADD_DIx_RE); boost::smatch mr;
			boost::regex reRelayxStatus(ADD_RELAYx_STATUS_RE);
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
			else if( boost::iequals(dataAddress, ADD_MODE_STATUS) && msgData.ModeStatus.valid())
			{
				sRecord.usState = devioValue << msgData.ModeStatus;
			}
			else if( boost::regex_match(dataAddress, mr, reDIx) )
			{
				int index = atoi(mr.str(1).c_str());
				if (index >= 1 && index <= 10 && msgData.DIx[index-1].valid())
					sRecord.usState = devioValue << msgData.DIx[index-1];
			}
			else if( boost::regex_match(dataAddress, mr, reRelayxStatus))
			{
				int index = atoi(mr.str(1).c_str());
				if (index >= 1 && index <= 4 && msgData.RelayxStatus[index-1].valid())
					sRecord.usState = devioValue << msgData.RelayxStatus[index-1];
			}
			else if( boost::iequals(dataAddress, ADD_ADS) && msgData.s_ADS.valid()) // NKE TIK PMEPMI
			{
				sRecord.usState = devioValue << msgData.s_ADS;
			}
			else if( boost::iequals(dataAddress, ADD_MESURE1) && msgData.by_Mesures1.valid())
			{
				sRecord.usState = devioValue << msgData.by_Mesures1;
			}
			else if( boost::iequals(dataAddress, ADD_DEBP) && msgData.ul_Debp.valid())
			{
				sRecord.usState = devioValue << msgData.ul_Debp;
			}
			else if( boost::iequals(dataAddress, ADD_EAP_S) && msgData.ui_Eap_s.valid())
			{
				sRecord.usState = devioValue << msgData.ui_Eap_s;
			}
			else if( boost::iequals(dataAddress, ADD_EAP_I) && msgData.ui_Eap_i.valid())
			{
				sRecord.usState = devioValue << msgData.ui_Eap_i;
			}
			else if( boost::iequals(dataAddress, ADD_PATCOUR1) && msgData.by_Ptcour1.valid())
			{
				sRecord.usState = devioValue << msgData.by_Ptcour1;
			}
			else if( boost::iequals(dataAddress, ADD_PS) && msgData.ui_PS.valid())
			{
				sRecord.usState = devioValue << msgData.ui_PS;
			}
			else if( boost::iequals(dataAddress, ADD_DATE) && msgData.s_DATE.valid())
			{
				sRecord.usState = devioValue << msgData.s_DATE;
			}
			

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderNKE::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG ulStrLen = 0;
	if(msgData.s_ADS.valid() )
		ulStrLen += std::string(msgData.s_ADS).size() * sizeof(USHORT);

	if(msgData.s_DATE.valid() )
		ulStrLen += std::string(msgData.s_DATE).size() * sizeof(USHORT);

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber-1) * sizeof( DEVIO_SRV_OBJECT ) + ulStrLen;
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
			else if( msgData.ModeStatus.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.ModeStatus;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ModeStatus.timestamp();
				aucAddress += ADD_MODE_STATUS;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ModeStatus.reset();
			}
			else if( msgData.s_ADS.valid()) // NKE TIK PMEPMI
			{
				object.usType = DEVIO_DATA_STRING;
				std::string ads = msgData.s_ADS;
				
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = ads.size() *sizeof(USHORT);
				object.sValue.sBuffer.usLength = ads.size() *sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << ads;
				object.sTime.ulTimeT = msgData.s_ADS.timestamp();
				aucAddress += ADD_ADS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.s_ADS.reset();
			}
			else if( msgData.by_Mesures1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.by_Mesures1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.by_Mesures1.timestamp();
				aucAddress += ADD_MESURE1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.by_Mesures1.reset();
			}
			else if( msgData.ul_Debp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.ul_Debp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ul_Debp.timestamp();
				aucAddress += ADD_DEBP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ul_Debp.reset();
			}
			else if( msgData.ui_Eap_s.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.ui_Eap_s;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ui_Eap_s.timestamp();
				aucAddress += ADD_EAP_S;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ui_Eap_s.reset();
			}
			else if(msgData.ui_Eap_i.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.ui_Eap_i;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ui_Eap_i.timestamp();
				aucAddress += ADD_EAP_I;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ui_Eap_i.reset();
			}
			else if( msgData.by_Ptcour1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.by_Ptcour1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.by_Ptcour1.timestamp();
				aucAddress += ADD_PATCOUR1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.by_Ptcour1.reset();
			}
			else if(msgData.ui_PS.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.ui_PS;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ui_PS.timestamp();
				aucAddress += ADD_PS;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ui_PS.reset();
			}
			else if( msgData.s_DATE.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string date = msgData.s_DATE;
				
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = date.size() *sizeof(USHORT);
				object.sValue.sBuffer.usLength = date.size() *sizeof(USHORT);
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << date;
				object.sTime.ulTimeT = msgData.s_DATE.timestamp();
				aucAddress += ADD_DATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.s_DATE.reset();
			}
			else
			{
				for (int index = 0; index < 10; ++index)
				{
					if( msgData.DIx[index].valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.DIx[index];
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DIx[index].timestamp();
						aucAddress += (boost::format(ADD_DIx_FMT) % (index + 1)).str();
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.DIx[index].reset();
						break;
					}
					else if((index < 4) && msgData.RelayxStatus[index].valid())
					{
						pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
						pSrvRead->sObject[usCmp].sValue.b = msgData.RelayxStatus[index];
						pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RelayxStatus[index].timestamp();
						aucAddress += (boost::format(ADD_RELAYx_STATUS) % (index + 1)).str();
						strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
						msgData.RelayxStatus[index].reset();
						break;
					}
				}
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
void DecoderNKE::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_UL(address, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_ULONG; \
		devioHistoRecord.sValue.ul = lastValidMsgData.param; \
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
	if( lastValidMsgData.ModeStatus.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MODE_STATUS, DEVIO_DATA_BYTE, ModeStatus);
	}
	if( lastValidMsgData.s_ADS.valid())
	{
		SET_HISTORICAL_RECORD_S(ADD_ADS, s_ADS);
	}
	if( lastValidMsgData.by_Mesures1.valid())
	{
		SET_HISTORICAL_RECORD(ADD_MESURE1, DEVIO_DATA_BYTE, by_Mesures1);
	}
	if( lastValidMsgData.ul_Debp.valid())
	{
		SET_HISTORICAL_RECORD_UL(ADD_DEBP, ul_Debp);
	}
	if( lastValidMsgData.ui_Eap_s.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EAP_S, DEVIO_DATA_UINT, ui_Eap_s);
	}
	if( lastValidMsgData.ui_Eap_i.valid())
	{
		SET_HISTORICAL_RECORD(ADD_EAP_I, DEVIO_DATA_UINT, ui_Eap_i);
	}
	if( lastValidMsgData.by_Ptcour1.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PATCOUR1, DEVIO_DATA_BYTE, by_Ptcour1);
	}
	if( lastValidMsgData.ui_PS.valid())
	{
		SET_HISTORICAL_RECORD(ADD_PS, DEVIO_DATA_UINT, ui_PS);
	}
	if( lastValidMsgData.s_DATE.valid())
	{
		SET_HISTORICAL_RECORD_S(ADD_DATE, s_DATE);
	}

	for (int index = 0; index < 10; ++index)
	{
		if( lastValidMsgData.DIx[index].valid())
		{
			SET_HISTORICAL_RECORD((boost::format(ADD_DIx_FMT) % (index + 1)).str(), DEVIO_DATA_BOOL, DIx[index]);
		}
		else if((index < 4) && lastValidMsgData.RelayxStatus[index].valid())
		{
			SET_HISTORICAL_RECORD((boost::format(ADD_RELAYx_STATUS) % (index + 1)).str(), DEVIO_DATA_BOOL, RelayxStatus[index]);
		}
	}
}
void DecoderNKE::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	if(Model == MODEL_NKE_PILOT)
	{
		isblocDownlink = true;
		DecodeTools::addDataToBlock(m_interface, blocDownlink, ADD_MODE_CMD, isFr? "CmdMode": ADD_MODE_CMD,	DEVIO_DATA_BYTE, deviceID, OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MODE_STATUS, DEVIO_DATA_BYTE, isFr? "StatutMode":ADD_MODE_STATUS, "", Model, deviceID, "", "", OneDevice);
	}
	else if(Model == MODEL_NKE_INO)	
	{
		isblocDownlink = true;
		for (int index = 1; index <= 4; ++index)
		{
			std::string relayCMD = (boost::format(ADD_RELAYx_CMD) % index).str();
			std::string relayTOGGLE = (boost::format(ADD_RELAYx_TOGGLE) % index).str();
			std::string relayPULSE = (boost::format(ADD_RELAYx_PULSE) % index).str();
			std::string relayPULSETIME = (boost::format(ADD_RELAYx_PULSETIME) % index).str();
			DecodeTools::addDataToBlock(m_interface, blocDownlink, relayCMD.c_str(), relayCMD.c_str(),				DEVIO_DATA_BOOL, deviceID, OneDevice);
			DecodeTools::addDataToBlock(m_interface, blocDownlink, relayTOGGLE.c_str(), relayTOGGLE.c_str(),		DEVIO_DATA_BOOL, deviceID, OneDevice);
			DecodeTools::addDataToBlock(m_interface, blocDownlink, relayPULSE.c_str(), relayPULSE.c_str(),			DEVIO_DATA_BOOL, deviceID, OneDevice);
			DecodeTools::addDataToBlock(m_interface, blocDownlink, relayPULSETIME.c_str(), relayPULSETIME.c_str(),	DEVIO_DATA_BYTE, deviceID, OneDevice);
	
			std::string relaySTATUS = (boost::format(ADD_RELAYx_STATUS) % index).str();
			DecodeTools::insertBlocData(m_interface, bloc, histo, relaySTATUS.c_str(), DEVIO_DATA_BYTE, relaySTATUS.c_str(), "", Model, deviceID, "", "", OneDevice);
		}

		for (int index = 1; index <= 10; ++index)
		{
			std::string address = (boost::format(ADD_DIx_FMT) % index).str();
			DecodeTools::insertBlocData(m_interface, bloc, histo, address.c_str(), DEVIO_DATA_BOOL, address.c_str(), "", Model, deviceID, "", "", OneDevice);
		}
	}
	else if(Model == MODEL_NKE_TIC_PMEPMI)	
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ADS,	DEVIO_DATA_STRING, isFr? "AdresseCompteur":"CounterAddress", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DATE, DEVIO_DATA_STRING, isFr? "FinPeriodTarifaire":"EndTarrifPeriod", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MESURE1,	DEVIO_DATA_BYTE, isFr? "TypeContrat":"ContractType", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_PATCOUR1, DEVIO_DATA_BYTE, isFr? "IdPeriodeTarifaire":"TarrifPeriodId", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_EAP_S,	DEVIO_DATA_UINT, isFr? "idxEnergieActiveSoutire":"ActiveEnergyIdxDrawnOff", "", Model, deviceID, "", "KWh", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_EAP_I,	DEVIO_DATA_UINT, isFr? "IdxEnergieActiveInjecte":"ActiveEnergyIdxInjected", "", Model, deviceID, "", "KWh", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_PS,		DEVIO_DATA_UINT, isFr? "PuissanceSouscrite":"SubscribedPower", "", Model, deviceID, "", "KVA", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DEBP,		DEVIO_DATA_ULONG, isFr? "DebutPeriodeContractuelle":"BeginningContractualPeriod", "", Model, deviceID, "", "", OneDevice);
	}
}
}}