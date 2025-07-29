//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
#pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderMbusDiehl.h"
#include "DIEHL.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO {
	namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
void DecoderMbusDiehl::MessageData::operator=(const MessageData& msgData)
{
	if (msgData.HasTimestamp && (msgData.Timestamp > Timestamp))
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

	// Default Message Data
	COPY_FIELD(Kind);
	COPY_FIELD(Energy);
	COPY_FIELD(CoolingEnergy);
	COPY_FIELD(Volume);
	COPY_FIELD(Power);
	COPY_FIELD(Flow);
	COPY_FIELD(ForwardTemp);
	COPY_FIELD(ReturnTemp);
	COPY_FIELD(MeterId);
	COPY_FIELD(MeterManufacturer);
	COPY_FIELD(MeterVersion);
	COPY_FIELD(DeviceType);
	COPY_FIELD(ErrorFlags);	
	COPY_FIELD(SerialNumber);
	COPY_FIELD(ErrorFlags2);
}
//////////////////////////////////////////////////////////////////////////////////////////////
DecoderMbusDiehl::DecoderMbusDiehl(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_model(model)
{
}

void DecoderMbusDiehl::MessageData::setSnr(double aSNR, unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long)aTime);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setRssi(double aRssiValue, unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long)aTime, DEVIO_DATA_BYTE);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setSeqNumber(unsigned int aSeqNumber, unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long)aSeqNumber, (long)aTime);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setSignalLevel(BYTE aSignalLevel, unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long)aTime);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setFcnt(unsigned int aFcntValue, unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long)aTime);
	this->usDataNumber++;
}

void DecoderMbusDiehl::MessageData::setPort(unsigned int aPortValue, unsigned long aTime)
{
	this->port = makeParameter(aPortValue, (long)aTime);
	//this->usDataNumber++;
}

bool DecoderMbusDiehl::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
{
	MessageData& msgData = static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);

		if (data.size() > 0)
		{
			msgData.Kind = makeParameter((BYTE)data[0], msgData.Timestamp);
			msgData.usDataNumber += 1;
		}
		size_t pos = 1;

		if (msgData.Kind == 0x1E && pos < data.size()) //DIEHL STANDARD
		{
			if(pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04  )
			{
				msgData.Energy = makeParameter( messageEnergy( data[pos+1], data[pos+2], data[pos+3], data[pos+4], data[pos+5], data[pos+6]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 7;
				else
				    pos = pos + 6;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04  )
			{
				msgData.Volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02  )
			{
				msgData.Power = makeParameter(messagePower(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 )
			{
				msgData.Flow = makeParameter(messageFlow(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos+1] == 0x5A)
			{
				msgData.ForwardTemp = makeParameter(messageTemperature( data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5E)
			{
				msgData.ReturnTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 10 <= data.size())
			{
				msgData.MeterId = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
				msgData.MeterManufacturer = makeParameter((unsigned short)(data[pos + 7] * 0x100U + data[pos + 6]), msgData.Timestamp);
				msgData.MeterVersion = makeParameter((byte)(data[pos + 8]), msgData.Timestamp);
				msgData.DeviceType = makeParameter((byte)(data[pos + 9]), msgData.Timestamp);
				msgData.usDataNumber += 4;
				pos = pos + 10;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x01) == 0x01 && data[pos+1] == 0xFD && data[pos + 2] == 0x17)
			{
				msgData.ErrorFlags = makeParameter((byte)(data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
		}
		else if (msgData.Kind == 0x23 && pos < data.size()) //DIEHL CONBINED HEAT/COOLING
		{
			if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Energy = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 7;
				else
					pos = pos + 6;
			}
			if (pos + 9 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.CoolingEnergy = makeParameter(messageCoolingEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6], data[pos + 7], data[pos + 8]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 9;
				else
					pos = pos + 8;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5A)
			{
				msgData.ForwardTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5E)
			{
				msgData.ReturnTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 10 <= data.size())
			{
				msgData.MeterId = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
				msgData.MeterManufacturer = makeParameter((unsigned short)(data[pos + 7] * 0x100U + data[pos + 6]), msgData.Timestamp);
				msgData.MeterVersion = makeParameter((byte)(data[pos + 8]), msgData.Timestamp);
				msgData.DeviceType = makeParameter((byte)(data[pos + 9]), msgData.Timestamp);
				msgData.usDataNumber += 4;
				pos = pos + 10;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x01) == 0x01 && data[pos + 1] == 0xFD && data[pos + 2] == 0x17)
			{
				msgData.ErrorFlags = makeParameter((byte)(data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}

		}
		else if (msgData.Kind == 0x14 && pos < data.size()) //ITRON Format Trame 14 Combined (M-Bus encoding)
		{
			if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Energy = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 7;
				else
					pos = pos + 6;
			}
			if (pos + 9 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.CoolingEnergy = makeParameter(messageCoolingEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6], data[pos + 7], data[pos + 8]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 9;
				else
					pos = pos + 8;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5A)
			{
				msgData.ForwardTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5E)
			{
				msgData.ReturnTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && data[pos + 1] == 0x78)
			{
				msgData.SerialNumber = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0xFD && data[pos + 2] == 0x17)
			{
				msgData.ErrorFlags2 = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}

		}
		else if (msgData.Kind == 0x0F && pos < data.size()) //ITRON Energie de chauffage
		{
			if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Energy = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				if (data[pos + 1] == 0xFB)
					pos = pos + 7;
				else
					pos = pos + 6;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
			{
				msgData.Volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
			{
				msgData.Power = makeParameter(messagePower(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
			{
				msgData.Flow = makeParameter(messageFlow(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5A)
			{
				msgData.ForwardTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0x5E)
			{
				msgData.ReturnTemp = makeParameter(messageTemperature(data[pos + 2], data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 4;
			}
			if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && data[pos + 1] == 0x78)
			{
				msgData.SerialNumber = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
				msgData.usDataNumber += 1;
				pos = pos + 6;
			}
			if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && data[pos + 1] == 0xFD && data[pos + 2] == 0x17)
			{
				msgData.ErrorFlags2 = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
		}
	}
	return true;
}

double DecoderMbusDiehl::messageEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5)
{
	double valeurBrut, valeurDecimal, valeurKWH = 0;
	if (B0 == 0xFB)
		valeurBrut = B5 * 0x1000000 + B4 * 0x10000 + B3 * 0x100 + B2;
	else
		valeurBrut = B4 * 0x1000000 + B3 * 0x10000 + B2 * 0x100 + B1;
	
	if (B0  == 0x03)
		valeurKWH = valeurDecimal = valeurBrut * 0.001;
	else if (B0  == 0x04)
		valeurKWH = valeurDecimal = valeurBrut * 0.01;
	else if (B0 == 0x05)
		valeurKWH = valeurDecimal = valeurBrut * 0.1;
	else if (B0 == 0x06)
		valeurKWH = valeurDecimal = valeurBrut;
	else if (B0 == 0x07)
		valeurKWH = valeurDecimal = valeurBrut * 10;
	else if (B0 == 0x0E)
	{
		valeurDecimal = valeurBrut * 0.001;
		valeurKWH = valeurDecimal*277.778;
	}
	else if (B0 == 0x0F)
	{
		valeurDecimal = valeurBrut * 0.01;
		valeurKWH = valeurDecimal*277.778;
	}
	else if (B0 == 0xFB)
	{
		if (B1 == 0x0D)
		{
			valeurDecimal = valeurBrut * 0.001;
			valeurKWH = valeurDecimal*1162.22222222;
		}
		else if (B1 == 0x0E)
		{
			valeurDecimal = valeurBrut * 0.01;
			valeurKWH = valeurDecimal*1162.22222222;
		}
		else if(B1 == 0x0F)
		{
			valeurDecimal = valeurBrut * 0.1;
			valeurKWH = valeurDecimal*1162.22222222;
		}
	}
	return valeurKWH;
}
double DecoderMbusDiehl::messageCoolingEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5, byte B6, byte B7)
{
	double valeurBrut, valeurDecimal, valeurKWH = 0;
	if (B0 == 0xFB)
		valeurBrut = B7 * 0x1000000 + B6 * 0x10000 + B5 * 0x100 + B4;
	else
		valeurBrut = B6 * 0x1000000 + B5 * 0x10000 + B4 * 0x100 + B3;

	if (B0 == 0x83)
		valeurKWH = valeurDecimal = valeurBrut * 0.001;
	else if (B0 == 0x84)
		valeurKWH = valeurDecimal = valeurBrut * 0.01;
	else if (B0 == 0x85)
		valeurKWH = valeurDecimal = valeurBrut * 0.1;
	else if (B0 == 0x86)
		valeurKWH = valeurDecimal = valeurBrut;
	else if (B0 == 0x87)
		valeurKWH = valeurDecimal = valeurBrut * 10;
	else if (B0 == 0x8E)
	{
		valeurDecimal = valeurBrut * 0.001;
		valeurKWH = valeurDecimal*277.778;
	}
	else if (B0 == 0x8F)
	{
		valeurDecimal = valeurBrut * 0.01;
		valeurKWH = valeurDecimal*277.778;
	}
	else if (B0 == 0xFB)
	{
		if (B1 == 0x8D)
		{
			valeurDecimal = valeurBrut * 0.001;
			valeurKWH = valeurDecimal*1162.22222222;
		}
		else if (B1 == 0x8E)
		{
			valeurDecimal = valeurBrut * 0.01;
			valeurKWH = valeurDecimal*1162.22222222;
		}
		else if (B1 == 0x8F)
		{
			valeurDecimal = valeurBrut * 0.1;
			valeurKWH = valeurDecimal*1162.22222222;
		}
	}
	return valeurKWH;
}

double DecoderMbusDiehl::messageVolume(byte B0, byte B1, byte B2, byte B3, byte B4)
{
	double valeurBrut, valeurM3 = 0;
	
	valeurBrut = B4 * 0x1000000 + B3 * 0x10000 + B2 * 0x100 + B1;
	
	if (B0 == 0x13)
		valeurM3 = valeurBrut * 0.001;
	else if (B0 == 0x14)
		valeurM3 = valeurBrut * 0.01;
	else if (B0 == 0x15)
		valeurM3 = valeurBrut * 0.1;
	else if (B0 == 0x16)
		valeurM3 = valeurBrut;

	return valeurM3;
}

double DecoderMbusDiehl::messagePower(byte B0, byte B1, byte B2)
{
	double valeurBrut, valeurKW = 0;

	valeurBrut = B2 * 0x100 + B1 ;

	if (B0 == 0x2B)
		valeurKW = valeurBrut * 0.001;
	else if (B0 == 0x2C)
		valeurKW = valeurBrut * 0.01;
	else if (B0 == 0x2D)
		valeurKW = valeurBrut * 0.1;
	else if (B0 == 0x2E)
		valeurKW = valeurBrut;

	return valeurKW;
}

double DecoderMbusDiehl::messageFlow(byte B0, byte B1, byte B2)
{
	double valeurBrut, valeurM3H = 0;

	valeurBrut = B2 * 0x100 + B1;

	if (B0 == 0x3B)
		valeurM3H = valeurBrut * 0.001;
	else if (B0 == 0x3C)
		valeurM3H = valeurBrut * 0.01;
	else if (B0 == 0x3D)
		valeurM3H = valeurBrut * 0.1;
	else if (B0 == 0x3E)
		valeurM3H = valeurBrut;

	return valeurM3H;
}

double DecoderMbusDiehl::messageTemperature(byte B1, byte B2)
{
	double valeurBrut, valeurC = 0;

	valeurBrut = B2 * 0x100 + B1;
	valeurC = valeurBrut * 0.1;
	return valeurC;
}
		

bool DecoderMbusDiehl::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for (auto i = dataArray.size(); i-- > 0; )
	{
		if (dataArray[i].type() != json_spirit::obj_type)
			return false;

		MessageData msgData;
		json_spirit::mObject obj = dataArray[i].get_obj();


		m_piInterface->PrepareDecode(obj, this, msgData);

		if (msgData.usDataNumber > 0 && msgData.HasTimestamp)
		{
			lastValidMsgData = msgData; // Sauvegarder le dernier historique valide temporairement
			long lastSampleDate = 0;
			std::string sLastSampledate(m_historicalRequest->sHistorical.achIEContext); // date (TimeStamp) de l'échantillon le plus récent dans le context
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

void DecoderMbusDiehl::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord, 0, sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for (int i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy(reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;

			if (boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid())
			{
				sRecord.usState = devioValue << msgData.SNR;
			}
			else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid())
			{
				sRecord.usState = devioValue << msgData.LinkQuality;
			}
			else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid())
			{
				sRecord.usState = devioValue << msgData.SeqNumber;
			}
			else if (boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid())
			{
				sRecord.usState = devioValue << msgData.RSSI;
			}
			else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid())
			{
				sRecord.usState = devioValue << msgData.SignalLevel;
			}
			else if (boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid())
			{
				sRecord.usState = devioValue << msgData.fcnt;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_KIND) && msgData.Kind.valid())
			{
				sRecord.usState = devioValue << msgData.Kind;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_ENERGY) && msgData.Energy.valid())
			{
				sRecord.usState = devioValue << msgData.Energy;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_COOLING_ENERGY) && msgData.CoolingEnergy.valid())
			{
				sRecord.usState = devioValue << msgData.CoolingEnergy;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_VOLUME) && msgData.Volume.valid())
			{
				sRecord.usState = devioValue << msgData.Volume;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_POWER) && msgData.Power.valid())
			{
				sRecord.usState = devioValue << msgData.Power;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_FLOW) && msgData.Flow.valid())
			{
				sRecord.usState = devioValue << msgData.Flow;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_FORWARD_TEMP) && msgData.ForwardTemp.valid())
			{
				sRecord.usState = devioValue << msgData.ForwardTemp;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_RETURN_TEMP) && msgData.ReturnTemp.valid())
			{
				sRecord.usState = devioValue << msgData.ReturnTemp;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_METER_ID) && msgData.MeterId.valid())
			{
				sRecord.usState = devioValue << msgData.MeterId;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_METER_MANUFACTURER) && msgData.MeterManufacturer.valid())
			{
				sRecord.usState = devioValue << msgData.MeterManufacturer;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_METER_VERSION) && msgData.MeterVersion.valid())
			{
				sRecord.usState = devioValue << msgData.MeterVersion;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_DEVICE_TYPE) && msgData.DeviceType.valid())
			{
				sRecord.usState = devioValue << msgData.DeviceType;
			}
			else if (boost::iequals(dataAddress, ADD_DIEHL_ERROR_FLAG) && msgData.ErrorFlags.valid())
			{
				sRecord.usState = devioValue << msgData.ErrorFlags;
			}
			else if (boost::iequals(dataAddress, ADD_ITRON_SERIAL_NUMBER) && msgData.SerialNumber.valid())
			{
				sRecord.usState = devioValue << msgData.SerialNumber;
			}
			else if (boost::iequals(dataAddress, ADD_ITRON_ERROR_FLAG) && msgData.ErrorFlags2.valid())
			{
				sRecord.usState = devioValue << msgData.ErrorFlags2;
			}

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderMbusDiehl::unsolicitedSend(MessageData& msgData, bool realunsoll)
{
	ULONG ulStrLen = 0;

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->hEquipmentHandle = DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usDataNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string blocAddress;
	std::string fullAddress;
	std::string dataAddress;
	std::string deviceId;

	if (!realunsoll)
	{
		if (!DecodeTools::tokenizeItemAddress((PSZ)m_historicalRequest->sObject[0].aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
			return;
	}
	else
	{
		std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
		size_t found = Address.find(ADD_RESS_SEPARATOR);
		if (found == std::string::npos)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nunsolicitedSend Invalid address:%s ") % Address;
			return;
		}
		deviceId = Address.substr(0, found);
		blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	}

	if (blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		for (int usCmp = 0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress = deviceId + ((deviceId != "") ? ADD_RESS_SEPARATOR : "");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			if (msgData.SNR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.SNR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
				continue;
			}
			if (msgData.LinkQuality.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.LinkQuality;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
				continue;
			}
			if (msgData.SeqNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.SeqNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
				continue;
			}
			if (msgData.RSSI.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.RSSI;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if (msgData.SignalLevel.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.SignalLevel;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if (msgData.fcnt.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.fcnt;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if (msgData.Kind.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_DIEHL_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
				continue;
			}
			if (msgData.Energy.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Energy;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Energy.timestamp();
				aucAddress += ADD_DIEHL_ENERGY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Energy.reset();
				continue;
			}
			if (msgData.CoolingEnergy.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.CoolingEnergy;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.CoolingEnergy.timestamp();
				aucAddress += ADD_DIEHL_COOLING_ENERGY;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.CoolingEnergy.reset();
				continue;
			}
			if (msgData.Volume.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Volume;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Volume.timestamp();
				aucAddress += ADD_DIEHL_VOLUME;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Volume.reset();
				continue;
			}
			if (msgData.Power.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Power;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Power.timestamp();
				aucAddress += ADD_DIEHL_POWER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Power.reset();
				continue;
			}
			if (msgData.Flow.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.Flow;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Flow.timestamp();
				aucAddress += ADD_DIEHL_FLOW;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Flow.reset();
				continue;
			}
			if (msgData.ForwardTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.ForwardTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ForwardTemp.timestamp();
				aucAddress += ADD_DIEHL_FORWARD_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ForwardTemp.reset();
				continue;
			}
			if (msgData.ReturnTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = msgData.ReturnTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ReturnTemp.timestamp();
				aucAddress += ADD_DIEHL_RETURN_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ReturnTemp.reset();
				continue;
			}
			if (msgData.MeterId.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.MeterId;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MeterId.timestamp();
				aucAddress += ADD_DIEHL_METER_ID;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MeterId.reset();
				continue;
			}
			if (msgData.MeterManufacturer.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.MeterManufacturer;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MeterManufacturer.timestamp();
				aucAddress += ADD_DIEHL_METER_MANUFACTURER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MeterManufacturer.reset();
				continue;
			}
			if (msgData.MeterVersion.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.MeterVersion;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.MeterVersion.timestamp();
				aucAddress += ADD_DIEHL_METER_VERSION;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.MeterVersion.reset();
				continue;
			}
			if (msgData.DeviceType.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.DeviceType;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DeviceType.timestamp();
				aucAddress += ADD_DIEHL_DEVICE_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DeviceType.reset();
				continue;
			}
			if (msgData.ErrorFlags.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.ErrorFlags;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ErrorFlags.timestamp();
				aucAddress += ADD_DIEHL_ERROR_FLAG;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ErrorFlags.reset();
				continue;
			}
			if (msgData.SerialNumber.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = msgData.SerialNumber;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.SerialNumber.timestamp();
				aucAddress += ADD_ITRON_SERIAL_NUMBER;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.SerialNumber.reset();
				continue;
			}
			if (msgData.ErrorFlags2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.ErrorFlags2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ErrorFlags2.timestamp();
				aucAddress += ADD_ITRON_ERROR_FLAG;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ErrorFlags2.reset();
				continue;
			}
			
		}

		DevIOReqSendL((char*)m_serverName.c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead.get(),
			usLen,
			DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}
// Send Unsollicited History
void DecoderMbusDiehl::SendUnsollData(std::string parameter)
{
	_DEVIO_HISTO_RECORD devioHistoRecord;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if (found == std::string::npos)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendUnsollData Invalid address:%s ") % Address;
		return;
	}
	std::string deviceId = Address.substr(0, found);

	memset(&devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD));
	std::string itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
	itemBlocAddress.copy((PSTR)devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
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

	// Common Data
	if (lastValidMsgData.SNR.valid()) { SET_HISTORICAL_RECORD_D(ADD_SNR, SNR); }
	if (lastValidMsgData.LinkQuality.valid()) { SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality); }
	if (lastValidMsgData.SeqNumber.valid()) { SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber); }
	if (lastValidMsgData.RSSI.valid()) { SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI); }
	if (lastValidMsgData.SignalLevel.valid()) { SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel); }
	if (lastValidMsgData.fcnt.valid()) { SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt); }
	// Default Message
	if (lastValidMsgData.Kind.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_KIND, DEVIO_DATA_BYTE, Kind); }
	if (lastValidMsgData.Energy.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_ENERGY, Energy); }
	if (lastValidMsgData.CoolingEnergy.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_COOLING_ENERGY, CoolingEnergy); }
	if (lastValidMsgData.Volume.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_VOLUME, Volume); }
	if (lastValidMsgData.Power.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_POWER, Power); }
	if (lastValidMsgData.Flow.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_FLOW, Flow); }
	if (lastValidMsgData.ForwardTemp.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_FORWARD_TEMP, ForwardTemp); }
	if (lastValidMsgData.ReturnTemp.valid()) { SET_HISTORICAL_RECORD_D(ADD_DIEHL_RETURN_TEMP, ReturnTemp); }
	if (lastValidMsgData.MeterId.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_METER_ID, DEVIO_DATA_UINT, MeterId); }
	if (lastValidMsgData.MeterManufacturer.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_METER_MANUFACTURER, DEVIO_DATA_USHORT, MeterManufacturer); }
	if (lastValidMsgData.MeterVersion.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_METER_VERSION, DEVIO_DATA_BYTE, MeterVersion); }
	if (lastValidMsgData.DeviceType.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_DEVICE_TYPE, DEVIO_DATA_BYTE, DeviceType); }
	if (lastValidMsgData.ErrorFlags.valid()) { SET_HISTORICAL_RECORD(ADD_DIEHL_ERROR_FLAG, DEVIO_DATA_BYTE, ErrorFlags); }
	if (lastValidMsgData.SerialNumber.valid()) { SET_HISTORICAL_RECORD(ADD_ITRON_SERIAL_NUMBER, DEVIO_DATA_UINT, SerialNumber); }
	if (lastValidMsgData.ErrorFlags2.valid()) { SET_HISTORICAL_RECORD(ADD_ITRON_ERROR_FLAG, DEVIO_DATA_USHORT, ErrorFlags2); }
	
}

void DecoderMbusDiehl::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr,
	bool &isblocDownlink, std::string Model, bool isPayLoad, std::string deviceID, bool OneDevice, std::string coeff, std::set<byte> Slaves)
{
	// Default Message
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_KIND, DEVIO_DATA_BYTE, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "0x1E=Standard 0x23=Combined head/cooling", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_ENERGY, DEVIO_DATA_DOUBLE, isFr ? "Energie" : "Energy", "", Model, deviceID, "", "kW/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_COOLING_ENERGY, DEVIO_DATA_DOUBLE, isFr ? "EnergieFroid" : "CoolingEnergy", "", Model, deviceID, "", "kW/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_VOLUME, DEVIO_DATA_DOUBLE, isFr ? "Volume" : "Volume", "", Model, deviceID, "", "m3", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_POWER, DEVIO_DATA_DOUBLE, isFr ? "Puissance" : "Power", "", Model, deviceID, "", "kW", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_FLOW, DEVIO_DATA_DOUBLE, isFr ? "Debit" : "Flow", "", Model, deviceID, "", "m3/h", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_FORWARD_TEMP, DEVIO_DATA_DOUBLE, isFr ? "TemperatureAller" : "ForwardTemperature", "", Model, deviceID, "", "Celsius", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_RETURN_TEMP, DEVIO_DATA_DOUBLE, isFr ? "TemperatureRetour" : "ReturnTemperature", "", Model, deviceID, "", "Celsius", OneDevice);
	if (Model == MODEL_DIEHL_SHARKY_775 || Model == MODEL_DIEHL_SCYLAR_INT8)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_METER_ID, DEVIO_DATA_UINT, isFr ? "IdCompteur" : "MeterId", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_METER_MANUFACTURER, DEVIO_DATA_USHORT, isFr ? "CodeFabricant" : "MeterManuFacturer", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_METER_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionCompteur" : "MeterVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_DEVICE_TYPE, DEVIO_DATA_BYTE, isFr ? "TypeCompteur" : "DeviceType", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DIEHL_ERROR_FLAG, DEVIO_DATA_BYTE, isFr ? "CodesErreurs" : "ErrorFlags", "", Model, deviceID, "", "", OneDevice);
	}
	else if (Model == MODEL_ITRON_CMI4130)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ITRON_SERIAL_NUMBER, DEVIO_DATA_UINT, isFr ? "NumeroSerie" : "SerialNumber", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ITRON_ERROR_FLAG, DEVIO_DATA_USHORT, isFr ? "CodesErreurs" : "ErrorFlags", "", Model, deviceID, "", "", OneDevice);
	}

}

}}