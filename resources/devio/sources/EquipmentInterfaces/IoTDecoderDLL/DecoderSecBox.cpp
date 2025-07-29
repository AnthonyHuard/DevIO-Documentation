//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderSecBox.h"
#include "ATIM.h"
#include "SECBOX.h"
#include <boost/regex.hpp>
#include <DevIOKitValue.h>


namespace DevIO { namespace IoT {

void DecoderSecBox::MessageData::operator=(const MessageData& msgData)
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
		if( !RSSI.valid())
			usDataNumber += 1;

		RSSI = msgData.RSSI ;
	}

	if (msgData.DownlinkAllowed.validAndNewerThan(DownlinkAllowed))
	{
		if (!DownlinkAllowed.valid())
			usDataNumber += 1;

		DownlinkAllowed = msgData.DownlinkAllowed;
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
		if( !Kind.valid() )
			usDataNumber += 1;

		Kind = msgData.Kind ;
	}

	if( msgData.Temperature1.validAndNewerThan(Temperature1) )
	{
		if( !Temperature1.valid() )
			usDataNumber += 1;

		Temperature1 = msgData.Temperature1 ;
	}

	if( msgData.Temperature2.validAndNewerThan(Temperature2) )
	{
		if( !Temperature2.valid() )
			usDataNumber += 1;

		Temperature2 = msgData.Temperature2 ;
	}

	if( msgData.Temperature3.validAndNewerThan(Temperature3) )
	{
		if( !Temperature3.valid() )
			usDataNumber += 1;

		Temperature3 = msgData.Temperature3 ;
	}

	if( msgData.Temperature4.validAndNewerThan(Temperature4) )
	{
		if( !Temperature4.valid() )
			usDataNumber += 1;

		Temperature4 = msgData.Temperature4 ;
	}

	if( msgData.Temperature5.validAndNewerThan(Temperature5) )
	{
		if( !Temperature5.valid() )
			usDataNumber += 1;

		Temperature5 = msgData.Temperature5 ;
	}

	if( msgData.Etat1.validAndNewerThan(Etat1) )
	{
		if( !Etat1.valid() )
			usDataNumber += 1;

		Etat1 = msgData.Etat1 ;
	}

	if( msgData.Etat2.validAndNewerThan(Etat2) )
	{
		if( !Etat2.valid() )
			usDataNumber += 1;

		Etat2 = msgData.Etat2 ;
	}

	if( msgData.Etat3.validAndNewerThan(Etat3) )
	{
		if( !Etat3.valid() )
			usDataNumber += 1;

		Etat3 = msgData.Etat3 ;
	}

	if( msgData.Etat4.validAndNewerThan(Etat4) )
	{
		if( !Etat4.valid() )
			usDataNumber += 1;

		Etat4 = msgData.Etat4 ;
	}

	if( msgData.Alarm1.validAndNewerThan(Alarm1) )
	{
		if( !Alarm1.valid() )
			usDataNumber += 1;

		Alarm1 = msgData.Alarm1 ;
	}

}

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderSecBox::DecoderSecBox(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
	if(m_historicalRequest.valid())
	{
		for(DEVIO_OBJECT_NUMBER i=0; i < m_historicalRequest->usNumberOfData; i++)
		{
			std::string blocAddress;
			std::string fullAddress;
			std::string dataAddress;
			std::string deviceId;
			if( DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[i].aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
			{
				if( boost::iequals(dataAddress, ADD_SNR) )
					msgRequest.SNR.set();	
				else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) )
					msgRequest.LinkQuality.set();
				else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) )
					msgRequest.SeqNumber.set();
				else if( boost::iequals(dataAddress, ADD_RSSI) )
					msgRequest.RSSI.set();	
				else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED))
					msgRequest.DownlinkAllowed.set();
				else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) )
					msgRequest.SignalLevel.set();
				else if( boost::iequals(dataAddress, ADD_FCNT) )
					msgRequest.fcnt.set();
				else if( boost::iequals(dataAddress, ADD_KIND)  )
					msgRequest.Kind.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP1)  )
					msgRequest.Temperature1.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP2)  )
					msgRequest.Temperature2.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP3)  )
					msgRequest.Temperature3.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP4)  )
					msgRequest.Temperature4.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP5)  )
					msgRequest.Temperature5.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT1)  )
					msgRequest.Etat1.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT2)  )
					msgRequest.Etat2.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT3)  )
					msgRequest.Etat3.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT4)  )
					msgRequest.Etat4.set();
				else if( boost::iequals(dataAddress, ADD_SECBOX_ALARME1)  )
					msgRequest.Alarm1.set();
			}
		}
	}
}
bool DecoderSecBox::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() >= 12)
		{
			msgData.Kind = makeParameter((MessageKind)data[11], msgData.Timestamp);
			msgData.usDataNumber += 1;
			if(msgData.Kind == SecBoxV1)
			{
				byte decimal = (data[5]&0xf0)/ 0x10;
				msgData.Temperature1 = makeParameter(GetTemperature( (char) data[0],decimal), msgData.Timestamp);
				msgData.usDataNumber += 1;

				decimal = data[5]&0x0f;
				msgData.Temperature2 = makeParameter(GetTemperature( (char) data[1],decimal), msgData.Timestamp);
				msgData.usDataNumber += 1;

				decimal = (data[6]&0xf0)/ 0x10;
				msgData.Temperature3 = makeParameter(GetTemperature( (char) data[2],decimal), msgData.Timestamp);
				msgData.usDataNumber += 1;

				decimal = data[6]&0x0f;
				msgData.Temperature4 = makeParameter(GetTemperature( (char) data[3],decimal), msgData.Timestamp);
				msgData.usDataNumber += 1;
					
				msgData.Temperature5 = makeParameter(GetTemperature( (char) data[4]), msgData.Timestamp);
				msgData.usDataNumber += 1;

				bool Etat1 = ((data[7]&0x02) == 0x02)? true:false;
				msgData.Etat1 = makeParameter(Etat1, msgData.Timestamp);
				msgData.usDataNumber += 1;

				bool Etat2 = ((data[7]&0x01) == 0x01)? true:false;
				msgData.Etat2 = makeParameter(Etat2, msgData.Timestamp);
				msgData.usDataNumber += 1;

				bool Etat3 = ((data[8]&0x01) == 0x01)? true:false;
				msgData.Etat3 = makeParameter(Etat3, msgData.Timestamp);
				msgData.usDataNumber += 1;

				bool Etat4 = ((data[8]&0x02) == 0x02)? true:false;
				msgData.Etat4 = makeParameter(Etat4, msgData.Timestamp);
				msgData.usDataNumber += 1;

				bool Alarm1 = ((data[7]&0x04) == 0x04)? true:false;
				msgData.Alarm1 = makeParameter(Alarm1, msgData.Timestamp);
				msgData.usDataNumber += 1;

			}

		}

	}
	return true;
}
void DecoderSecBox::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr == "true") ? true : false, (long)aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderSecBox::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
bool DecoderSecBox::DecodeMessage(const json_spirit::mArray& dataArray)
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
void DecoderSecBox::SendUnsollData(std::string parameter)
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

	if( lastValidMsgData.SNR.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SNR;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.SNR;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SNR.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.LinkQuality.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_LNK_QUALITY;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.by = lastValidMsgData.LinkQuality;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.LinkQuality.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.SeqNumber.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SEQUENCE_NUMBER;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_ULONG;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.ul = lastValidMsgData.SeqNumber;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SeqNumber.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.RSSI.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_RSSI;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.RSSI;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.RSSI.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if (lastValidMsgData.DownlinkAllowed.valid())
	{
		memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy((PSTR)devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_DOWNLINK_ALLOWED;
		itemDataAddress.copy((PSTR)devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.b = lastValidMsgData.DownlinkAllowed;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.DownlinkAllowed.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord(m_historicalHandle, devioHistoRecord);
	}
	if( lastValidMsgData.SignalLevel.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SIGNAL_LEVEL;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BYTE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.by = lastValidMsgData.SignalLevel;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.SignalLevel.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.fcnt.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_FCNT;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.ui = lastValidMsgData.fcnt;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.fcnt.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Kind.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_KIND;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_USHORT;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.us = lastValidMsgData.Kind;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Kind.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Temperature1.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_TEMP1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.Temperature1;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Temperature1.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Temperature2.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_TEMP2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.Temperature2;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Temperature2.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Temperature3.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_TEMP3;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.Temperature3;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Temperature3.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Temperature4.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_TEMP4;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.Temperature4;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Temperature4.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Temperature5.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_TEMP5;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.d = lastValidMsgData.Temperature5;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Temperature5.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Etat1.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_ETAT1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.b = lastValidMsgData.Etat1? TRUE:FALSE;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Etat1.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Etat2.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_ETAT2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.b = lastValidMsgData.Etat2? TRUE:FALSE;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Etat2.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Etat3.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_ETAT3;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.b = lastValidMsgData.Etat3? TRUE:FALSE;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Etat3.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Etat4.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_ETAT4;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		devioHistoRecord.sValue.b = lastValidMsgData.Etat4? TRUE:FALSE;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Etat4.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
	if( lastValidMsgData.Alarm1.valid())
	{
		memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
		std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
		itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_SECBOX_ALARME1;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
		devioHistoRecord.sValue.b = lastValidMsgData.Alarm1? TRUE:FALSE;
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.Alarm1.timestamp();
		devioHistoRecord.usState = DEVIO_OK;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
	}
		
}

void DecoderSecBox::setRecord(MessageData& msgData)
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

			if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid() && msgRequest.SNR.valid() )
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid() && msgRequest.LinkQuality.valid() )
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid() && msgRequest.SeqNumber.valid())
			{
				sRecord.usState = devioValue <<  msgData.SeqNumber;
			}
			else if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid() && msgRequest.RSSI.valid() )
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid() && msgRequest.DownlinkAllowed.valid())
			{
				sRecord.usState = devioValue << msgData.DownlinkAllowed;
			}
			else if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if( boost::iequals(dataAddress, ADD_KIND) && msgData.Kind.valid() && msgRequest.Kind.valid()  )
			{
				sRecord.usState = devioValue << msgData.Kind;
			}		
			else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP1) && msgData.Temperature1.valid() && msgRequest.Temperature1.valid()  )
			{
				sRecord.usState = devioValue << msgData.Temperature1;
			}	
			else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP2) && msgData.Temperature2.valid() && msgRequest.Temperature2.valid()  )
			{
				sRecord.usState = devioValue << msgData.Temperature2;
			}	
			else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP3) && msgData.Temperature3.valid() && msgRequest.Temperature3.valid()  )
			{
				sRecord.usState = devioValue << msgData.Temperature3;
			}
			else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP4) && msgData.Temperature4.valid() && msgRequest.Temperature4.valid()  )
			{
				sRecord.usState = devioValue << msgData.Temperature4;
			}
			else if( boost::iequals(dataAddress, ADD_SECBOX_TEMP5) && msgData.Temperature5.valid() && msgRequest.Temperature5.valid()  )
			{
				sRecord.usState = devioValue <<  msgData.Temperature5;
			}
			else if(boost::iequals(dataAddress, ADD_SECBOX_ETAT1) && msgData.Etat1.valid() && msgRequest.Etat1.valid()  )
			{
				sRecord.usState = devioValue << msgData.Etat1;
			}
			else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT2) && msgData.Etat2.valid() && msgRequest.Etat2.valid()  )
			{
				sRecord.usState = devioValue << msgData.Etat2;
			}
			else if( boost::iequals(dataAddress, ADD_SECBOX_ETAT3) && msgData.Etat3.valid() && msgRequest.Etat3.valid()  )
			{
				sRecord.usState = devioValue << msgData.Etat3;
			}
			else if(boost::iequals(dataAddress, ADD_SECBOX_ETAT4) &&  msgData.Etat4.valid() && msgRequest.Etat4.valid()  )
			{
				sRecord.usState = devioValue << msgData.Etat4;
			}
			else if( boost::iequals(dataAddress, ADD_SECBOX_ALARME1) && msgData.Alarm1.valid() && msgRequest.Alarm1.valid()  )
			{
				sRecord.usState = devioValue << msgData.Alarm1;
				sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;	
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}
void DecoderSecBox::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

			if( msgData.SNR.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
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
			else if( msgData.RSSI.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if (msgData.DownlinkAllowed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.DownlinkAllowed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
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
			else if( msgData.Kind.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.Temperature1.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature1.timestamp();
				aucAddress += ADD_SECBOX_TEMP1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature1.reset();
			}
			else if( msgData.Temperature2.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature2.timestamp();
				aucAddress += ADD_SECBOX_TEMP2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature2.reset();
			}
			else if( msgData.Temperature3.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature3.timestamp();
				aucAddress += ADD_SECBOX_TEMP3;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature3.reset();
			}
			else if( msgData.Temperature4.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature4.timestamp();
				aucAddress += ADD_SECBOX_TEMP4;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature4.reset();
			}
			else if( msgData.Temperature5.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Temperature5;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Temperature5.timestamp();
				aucAddress += ADD_SECBOX_TEMP5;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Temperature5.reset();
			}
			else if( msgData.Etat1.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Etat1? TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Etat1.timestamp();
				aucAddress += ADD_SECBOX_ETAT1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Etat1.reset();
			}
			else if( msgData.Etat2.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Etat2? TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Etat2.timestamp();
				aucAddress += ADD_SECBOX_ETAT2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Etat2.reset();
			}
			else if( msgData.Etat3.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Etat3? TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Etat3.timestamp();
				aucAddress += ADD_SECBOX_ETAT3;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Etat3.reset();
			}
			else if( msgData.Etat4.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Etat4? TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Etat4.timestamp();
				aucAddress += ADD_SECBOX_ETAT4;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Etat4.reset();
			}
			else if( msgData.Alarm1.valid() )
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.Alarm1? TRUE:FALSE;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Alarm1.timestamp();
				aucAddress += ADD_SECBOX_ALARME1;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Alarm1.reset();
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

double DecoderSecBox::GetTemperature(char mesure,byte decimal)
{
	double temperature =  mesure*10;
	if(mesure >= 0)
		temperature = temperature + decimal;
	else
		temperature = temperature - decimal;
	temperature = temperature / 10;
	return temperature;
}

void DecoderSecBox::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	if(Model == MODEL_SECBOX_V1)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,				DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_TEMP1,DEVIO_DATA_DOUBLE,ADD_SECBOX_TEMP1,"T° Départ ECS",Model,deviceID, "","Temperature ",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_TEMP2,DEVIO_DATA_DOUBLE,ADD_SECBOX_TEMP2,"T° Recyclage ECS",Model,deviceID, "","Temperature ",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_TEMP3,DEVIO_DATA_DOUBLE,ADD_SECBOX_TEMP3,"T° Départ Chauffage",Model,deviceID, "","Temperature ",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_TEMP4,DEVIO_DATA_DOUBLE,ADD_SECBOX_TEMP4,"T° Retour Chauffage",Model,deviceID, "","Temperature ",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_TEMP5,DEVIO_DATA_DOUBLE,ADD_SECBOX_TEMP5,"T° Départ Primaire",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_ETAT1,DEVIO_DATA_BOOL,ADD_SECBOX_ETAT1,"Position Bouton Commande",Model,deviceID, "autorisé","non autorisé",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_ETAT2,DEVIO_DATA_BOOL,ADD_SECBOX_ETAT2,"Chauffage",Model,deviceID, "En marche","A l'arrêt",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_ETAT3,DEVIO_DATA_BOOL,ADD_SECBOX_ETAT3,"Reflet Commande",Model,deviceID, "Ordre marche","Ordre arrêt",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_ETAT4,DEVIO_DATA_BOOL,ADD_SECBOX_ETAT4,"Etat Sondes Température",Model,deviceID, "Normal","Etat Sondes",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SECBOX_ALARME1,DEVIO_DATA_BOOL,ADD_SECBOX_ALARME1,"Alarme Synthèse",Model,deviceID, "Défaut","Normal",OneDevice);
	}

}


}}