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
   #pragma warning( disable : 4231 4244 4275 4786 4251 4800)
#endif

#include "DecoderKamstrup.h"
#include "Kamstrup.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
#include <DevIOKitParameter.h>
#include <bitset>

//BOOST
#include <boost/crc.hpp> // for boost::crc_basic, etc.

//Cryptopp
#include "modes.h"
#include "aes.h"
#include "secblock.h"
#include "osrng.h"
#include "ccm.h"
#include "filters.h"
#include "hex.h"
#include "cmac.h"

namespace DevIO { namespace IoT {

DevIOParameterDescription kamstrupParametersDescription[] = {
	{ 0,"-KEY" }};
DevIOParameters kamstrupParameters( sizeof(kamstrupParametersDescription) / sizeof(kamstrupParametersDescription[0]), kamstrupParametersDescription );

const DecoderKamstrup::CMI4140Units DecoderKamstrup::cmi4140Units = {
	{"Wh", 0},{"kWh", 1},{"MWh", 2},{"GWh", 3},{"J", 4},{"kJ", 5},{"MJ", 6},{"GJ", 7},{"Cal", 8},
	{"kCal", 9},{"MCal", 10},{"GCal", 11},
};
#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)

void DecoderKamstrup::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	if (msgData.scaling.validAndNewerThan(scaling))
	{
		/*if( !scaling.valid())
			usDataNumber += 1;*/

		scaling = msgData.scaling;
	}

	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);
	COPY_FIELD(Kind);
	COPY_FIELD(targetVolume);
	COPY_FIELD(minFlow);
	COPY_FIELD(maxFlow);
	COPY_FIELD(minWTemp);
	COPY_FIELD(minATemp);
	COPY_FIELD(maxATemp);
	COPY_FIELD(batteryLifetime);
	COPY_FIELD(log);
	COPY_FIELD(units);
	COPY_FIELD(burst);
	COPY_FIELD(leak);
	COPY_FIELD(reverse);
	COPY_FIELD(dry);
	// Cmi4140
	COPY_FIELD(unitsDescription);
	COPY_FIELD(meterID);
	COPY_FIELD(sMeterID);
	COPY_FIELD(meterTime);
	COPY_FIELD(currentMeterTime);
	COPY_FIELD(energyConsumption);
	COPY_FIELD(energyE8);
	COPY_FIELD(energyE9);
	COPY_FIELD(coolingEnergy);
	COPY_FIELD(heatEnergy);
	COPY_FIELD(fwTemp);
	COPY_FIELD(rtTemp);
	COPY_FIELD(flow);
	COPY_FIELD(power);
	COPY_FIELD(volume);
	COPY_FIELD(errorFlags);

	COPY_FIELD(errorFlag1);
	COPY_FIELD(errorFlag2);
	COPY_FIELD(errorFlag3);
	COPY_FIELD(errorFlag4);
	COPY_FIELD(errorFlag5);
	COPY_FIELD(errorFlag6);
	COPY_FIELD(errorFlag7);
	COPY_FIELD(errorFlag8);

	COPY_FIELD(manufacturerID);
	COPY_FIELD(version);
	COPY_FIELD(deviceType);
	COPY_FIELD(aceessNo);
	COPY_FIELD(status);
	COPY_FIELD(keyVersion);
	COPY_FIELD(messageCounter);
	COPY_FIELD(moduleTypeConfigNumber);

	COPY_FIELD(infoWaterMeterFull);
	COPY_FIELD(InfoColdWaterMeter);
	COPY_FIELD(infoWaterMeterFullAggregated);
	COPY_FIELD(acousticNoise);
	COPY_FIELD(acousticNoiseLastDay);
	COPY_FIELD(volumeFlowMaximum);
	COPY_FIELD(volumeFlowMinimum);
	COPY_FIELD(flowTemperatureMinimum);
	COPY_FIELD(flowTemperatureMaximum);

	COPY_FIELD(tamper);
	COPY_FIELD(lowBattery);
	COPY_FIELD(lowAmbientTemperature);
	COPY_FIELD(highAmbientTemperature);
	COPY_FIELD(flowAboveQ4);
	COPY_FIELD(ultrasonicInterruption);
	COPY_FIELD(noConsumption);
	COPY_FIELD(hardwareFailure);
	COPY_FIELD(batteryCapacity);

	bool periodicDone = false;
	for (PeriodicDataMapVolume::const_iterator it = msgData.periodicVolume.begin(); it != msgData.periodicVolume.end(); ++it)
	{
		if (it->second.validAndNewerThan(periodicVolume[it->first]))
		{
			if (!periodicDone && !periodicVolume[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicVolume[it->first] = it->second;
		}
	}
}


DecoderKamstrup::DecoderKamstrup(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf, const std::string& parametres)
	: IDecoder(piInterface, model, historicalRequest, serverName, intf)
	, m_parametres(parametres)
{
}
//Decoder le message
void DecoderKamstrup::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderKamstrup::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderKamstrup::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderKamstrup::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderKamstrup::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderKamstrup::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}
time_t DecoderKamstrup::toMidnightTime(time_t in)
{
	struct tm sTime =  *localtime(&in);
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	return mktime(&sTime);
}

bool DecoderKamstrup::getValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int* value)
{
	if (offset + size > databits.size())
		return false;
	*value = 0;
	unsigned int mask = 1;
	for (int i = size; i > 0; i--)
	{
		if (databits[offset + (i - 1)])
			*value |= mask;
		mask = mask << 1;
	}
	return true;
}

unsigned long DecoderKamstrup::messageDateTimeTypeG(const std::string& data)
{
	// YYYY-MM-DD
	unsigned long dt = 0;
	return dt;
}

unsigned long DecoderKamstrup::messageDateTimeTypeJ(const std::string& data)
{
	// hh-mm-ss
	unsigned long dt = 0;
	return dt;
}

unsigned long DecoderKamstrup::messageDateTimeTypeF(const std::string& data)
{
	// YYYY-MM-DD hh-mm
	unsigned long dt = 0;
	//Bit 31 - 28 = Year - high * Bit 27 - 24 = Month Bit 23 - 21 = Year - low * Bit 20 - 16 = Day Bit 15 = Summertime flag * * Bit 12 - 8 = Hour Bit 7 = Error flag * ** Bit 6 = Reserved for future use*** Bit 5 - 0 = Minute
	//The year is read by combining the year - high and year - low field.For example, year - high = 0010 and year - low = 010 = > year = 0010010
	// Bit 15 = Summertime flag -> 0 = standard time, 1 = daylight - saving time
	// Bit 7 = Error flag -> 0 = timestamp is valid, 1 = timestamp is not valid

	//0010 1000 1111 1101 0010 1100 0000 0000
	//29 - 08 - 2023  12:00 : 00
	std::vector<byte> dateTime = HexStringToBytes(data);
	bool valid = (dateTime[0] & 0x40) != 0;
	if (valid) // timestamp is not valid
		return dt;

	bool daylight = (dateTime[1] & 0x80) != 0;
	struct tm sTime;
	sTime.tm_year = (int)(((dateTime[3] & 0xF0) >> 1) + ((dateTime[2] & 0xE0) >> 5)) + 100;
	sTime.tm_mon = (int)(dateTime[3] & 0x0F) - 1;
	sTime.tm_mday = (int)(dateTime[2] & 0x1F);
	sTime.tm_hour = (int)(dateTime[1] & 0x1F);
	sTime.tm_min = (int)(dateTime[0] & 0x3F);
	sTime.tm_sec = 0;
	sTime.tm_isdst = !daylight ? -1 : 1;
	dt = mktime(&sTime);
	return dt;
}

double DecoderKamstrup::messageVolume(byte B0, byte B1, byte B2, byte B3, byte B4)
{
	// Volume m³
	double valeurBrut, valeurM3 = 0;
	valeurBrut = B4 * 0x1000000 + B3 * 0x10000 + B2 * 0x100 + B1;

	if (B0 == 0x11)
		valeurM3 = valeurBrut * 0.00001;
	else if (B0 == 0x12)
		valeurM3 = valeurBrut * 0.0001;
	else if (B0 == 0x13)
		valeurM3 = valeurBrut * 0.001;
	else if (B0 == 0x14)
		valeurM3 = valeurBrut * 0.01;
	else if (B0 == 0x15)
		valeurM3 = valeurBrut * 0.1;
	else if (B0 == 0x16)
		valeurM3 = valeurBrut;
	else if (B0 == 0x17)
		valeurM3 = valeurBrut * 10;

	// codes possible for the flowIQ2200 meter:
	// 
	// 10 68 Volume_V1 Int4 l 3 dec
	// FBA073 68 Volume_V1 Int4 ft3 3 dec
	// FBA074 68 Volume_V1 Int4 ft3 2 dec
	// 90BDFF13 68 Volume_V1 Int4 ImpGal 3 dec
	// 91BDFF13 68 Volume_V1 Int4 ImpGal 2 dec
	// 92BDFF13 68 Volume_V1 Int4 ImpGal 1 dec
	// 93BDFF13 68 Volume_V1 Int4 ImpGal 0 dec
	// 903D 68 Volume_V1 Int4 USGal 3 dec
	// 913D 68 Volume_V1 Int4 USGal 2 dec
	// 923D 68 Volume_V1 Int4 USGal 1 dec
	// 933D 68 Volume_V1 Int4 USGal 0 dec
	// FB20 68 Volume_V1 Int4 ft3 0 dec
	// FB21 68 Volume_V1 Int4 ft3 1 dec
	return valeurM3;
}

double DecoderKamstrup::messagePower2(byte B0, byte B1, byte scaling)
{
	double valeurBrut, valeurKW = 0;
	valeurBrut = B1 * 0x100 + B0;
	// 10scaling-3 W
	valeurKW = valeurBrut * pow((double)10, (int)(scaling - 3)) * 0.001;
	return valeurKW;
}
double DecoderKamstrup::messagePower(byte B0, byte B1, byte B2)
{
	// Power KW
	double valeurBrut, valeurKW = 0;
	valeurBrut = B2 * 0x100 + B1;

	if (B0 == 0x2A)
		valeurKW = valeurBrut * 0.0001;
	else if (B0 == 0x2B)
		valeurKW = valeurBrut * 0.001;
	else if (B0 == 0x2C)
		valeurKW = valeurBrut * 0.01;
	else if (B0 == 0x2D)
		valeurKW = valeurBrut * 0.1;
	else if (B0 == 0x2E)
		valeurKW = valeurBrut;
	else if (B0 == 0x2F)
		valeurKW = valeurBrut * 10;

	return valeurKW;
}

double DecoderKamstrup::messageFlow2(byte B0, byte B1, byte scaling)
{
	double valeurBrut, valeurM3H = 0;
	valeurBrut = B1 * 0x100 + B0;
	// 10scaling-3 m3/h
	valeurM3H = valeurBrut * pow((double)10, (int)(scaling - 3));
	return valeurM3H;
}

double DecoderKamstrup::messageFlow(byte B0, byte B1, byte B2)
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
	else if (B0 == 0x3F)
		valeurM3H = valeurBrut * 10;

	return valeurM3H;
}

double DecoderKamstrup::messageTemperature2(byte B0, byte B1)
{
	double valeurBrut= 0;
	valeurBrut = B1 * 0x100 + B0;
	return valeurBrut;
}

double DecoderKamstrup::messageTemperature(byte B0, byte B1, byte B2)
{
	//  temperature °C
	double valeurBrut, valeurC = 0;
	valeurBrut = B2 * 0x100 + B1;

	if (B0 == 0x58 || B0 == 0x5C)
		valeurC = valeurBrut * 0.001;
	else if (B0 == 0x59 || B0 == 0x5D)
		valeurC = valeurBrut * 0.01;
	else if (B0 == 0x5A || B0 == 0x5E)
		valeurC = valeurBrut * 0.1;
	else if (B0 == 0x5B || B0 == 0x5F)
		valeurC = valeurBrut;

	return valeurC;
}

double DecoderKamstrup::messageFlowTemperature(byte B0, byte B1)
{
	//  temperature °C
	double valeurBrut, valeurC = 0;
	valeurBrut = B1;

	if (B0 == 0x58 || B0 == 0x5C)
		valeurC = valeurBrut * 0.001;
	else if (B0 == 0x59 || B0 == 0x5D)
		valeurC = valeurBrut * 0.01;
	else if (B0 == 0x5A || B0 == 0x5E)
		valeurC = valeurBrut * 0.1;
	else if (B0 == 0x5B || B0 == 0x5F)
		valeurC = valeurBrut;

	return valeurC;
}
double DecoderKamstrup::messageEnergy(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5)
{
	// Energy consumption KWh
	double valeurBrut, valeurDecimal, valeurKWH = 0;
	if (B0 == 0xFB)
		valeurBrut = B5 * 0x1000000 + B4 * 0x10000 + B3 * 0x100 + B2;
	else
		valeurBrut = B4 * 0x1000000 + B3 * 0x10000 + B2 * 0x100 + B1;

	if (B0 == 0x00)
		valeurKWH = valeurDecimal = valeurBrut * 0.000001;
	else if (B0 == 0x01)
		valeurKWH = valeurDecimal = valeurBrut * 0.00001;
	else if (B0 == 0x02)
		valeurKWH = valeurDecimal = valeurBrut * 0.0001;
	if (B0 == 0x03)
		valeurKWH = valeurDecimal = valeurBrut * 0.001;
	else if (B0 == 0x04)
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
		valeurKWH = valeurDecimal * 277.778; //  1 MJ = 0.277777778 kWh
	}
	else if (B0 == 0x0F)
	{
		valeurDecimal = valeurBrut * 0.01;
		valeurKWH = valeurDecimal * 277.778; //  1 MJ = 0.277777778 kWh
	}
	else if (B0 == 0xFB)
	{
		if (B1 == 0x0D)
		{
			valeurDecimal = valeurBrut * 0.001;
			valeurKWH = valeurDecimal * 1162.22222222; // 1 Mcal = 1.162222 kWh
		}
		else if (B1 == 0x0E)
		{
			valeurDecimal = valeurBrut * 0.01;
			valeurKWH = valeurDecimal * 1162.22222222; // 1 Mcal = 1.162222 kWh
		}
		else if (B1 == 0x0F)
		{
			valeurDecimal = valeurBrut * 0.1;
			valeurKWH = valeurDecimal * 1162.22222222; // 1 Mcal = 1.162222 kWh
		}
	}
	return valeurKWH;
}

double DecoderKamstrup::messageEnergyE3(byte B0, byte B1, byte B2, byte B3, byte B4, byte B5, byte B6, byte B7)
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
		valeurKWH = valeurDecimal * 277.778;
	}
	else if (B0 == 0x8F)
	{
		valeurDecimal = valeurBrut * 0.01;
		valeurKWH = valeurDecimal * 277.778;
	}
	else if (B0 == 0xFB)
	{
		if (B1 == 0x8D)
		{
			valeurDecimal = valeurBrut * 0.001;
			valeurKWH = valeurDecimal * 1162.22222222;
		}
		else if (B1 == 0x8E)
		{
			valeurDecimal = valeurBrut * 0.01;
			valeurKWH = valeurDecimal * 1162.22222222;
		}
		else if (B1 == 0x8F)
		{
			valeurDecimal = valeurBrut * 0.1;
			valeurKWH = valeurDecimal * 1162.22222222;
		}
	}
	return valeurKWH;
}

std::string DecoderKamstrup::messageMeterId(byte B0, byte B1, byte B2, byte B3)
{
	std::stringstream ss;
	ss << std::hex << std::setfill('0') << std::setw(2) << (B0 * 0x1000000U + B1 * 0x10000U + B2 * 0x100U + B3);
	return ss.str();
}

bool DecoderKamstrup::decodeCmi4140(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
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
			msgData.Kind = makeParameter((MessageKind)(data[0]), msgData.Timestamp); //Message format identifier
			msgData.usDataNumber += 1;
		}

		// Payload data follows the M-Bus Standard with the least significant byte (LSB) first  
		switch (msgData.Kind)
		{
			case ClockMessage:
				{
					// The clock message will be transmitted once every day
					unsigned int pos = 1;
					// Byte 1 = DIF, 0x04 = valid, 0x34 = invalid
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0x6D) == 0x6D)
					{
						msgData.currentMeterTime = makeParameter((unsigned long)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				break;
			case Cmi4140Standard:
				{
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1/ Cooling energy E3 -> 6-7 bytes(Energy consumption (Wh, J, Cal))
						msgData.energyConsumption = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 2 - Volume -> 6 bytes (Volume (m3))
						msgData.volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 6;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 3 - Power -> 4 bytes (Power (KW))
						msgData.power = makeParameter(messagePower(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 4 - Flow -> 4 bytes (Flow (m3/h))
						msgData.flow = makeParameter(messageFlow(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 5 - Fw temp -> 4 bytes (Forward temperature (°C))
						msgData.fwTemp = makeParameter(messageTemperature(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 6 - Rt temp -> 4 bytes (Return temperature (°C))
						msgData.rtTemp = makeParameter(messageTemperature(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && (data[pos + 1] & 0x78) == 0x78)
					{//  7 - Meter ID -> 6 bytes (Meter ID)
						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);					
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 2;
						pos = pos + 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFD) == 0xFD && (data[pos + 2] & 0x17) == 0x17)
					{// 8 - Info bits -> 7 bytes (Error and warning flags) 
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);

						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.usDataNumber += 9;
					}
				}
				break;
			case Cmi4140Compact:
				{
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1/ Cooling energy E3 -> 6-7 bytes(Energy consumption (Wh, J, Cal))
						msgData.energyConsumption = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && (data[pos + 1] & 0x78) == 0x78)
					{// 2 - Meter ID  -> 6 bytes
						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 2;
						pos = pos + 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFD) == 0xFD && (data[pos + 2] & 0x17) == 0x17)
					{// 3 - Info bits -> 7 bytes
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);

						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.usDataNumber += 9;
					}
				}
				break;
			case Cmi4140JSON:
				{
					//{"E":12345678,"U":"kWh","ID":87654321} 
					json_spirit::mValue jsonData;
					std::string ascii = hexToASCII(payload_cleartext.substr(2, payload_cleartext.size()));
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n decodeCmi4140(%s)") % ascii;
					try
					{
						if (!json_spirit::read_string(ascii, jsonData) || jsonData.type() != json_spirit::obj_type || jsonData.is_null())
							return false;
						
						json_spirit::mObject obj = jsonData.get_obj();
						json_spirit::mObject::iterator it = obj.find("U");
						if (it != obj.end())
						{
							msgData.unitsDescription = makeParameter(it->second.get_str(), msgData.Timestamp);
							msgData.usDataNumber += 1;
							auto u = cmi4140Units.find(msgData.unitsDescription);
							if (u != cmi4140Units.end())
							{
								msgData.units = makeParameter((byte)u->second, msgData.Timestamp);
								msgData.usDataNumber += 1;
							}
						}
						it = obj.find("E");
						if (it != obj.end())
						{
							msgData.energyConsumption = makeParameter((double)it->second.get_real(), msgData.Timestamp);
							msgData.usDataNumber += 1;
						}
						it = obj.find("ID");
						if (it != obj.end())
						{
							std::stringstream ss;
							ss << it->second.get_int();
							msgData.sMeterID = makeParameter(ss.str(), msgData.Timestamp);
							msgData.meterID = makeParameter((unsigned int)it->second.get_int(), msgData.Timestamp);
							msgData.usDataNumber += 2;
						}
					}
					catch (const json_spirit::Error_position e)
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n decodeCmi4140(%s)") % (boost::format("decodeCmi4140 : json format error line: %2%, column: %3%, reason: %4%")
							% e.line_ % e.column_ % e.reason_).str();
						return false;
					}
				}
				break;
			case Cmi4140Scheduled:
				{
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1/ Cooling energy E3 -> 6-7 bytes(Energy consumption (Wh, J, Cal))
						msgData.energyConsumption = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 2 - Volume -> 6 bytes (Volume (m3))
						msgData.volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && (data[pos + 1] & 0x78) == 0x78)
					{// 3 - Meter ID  -> 6 bytes
						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);	
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 2;
						pos = pos + 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFD) == 0xFD && (data[pos + 2] & 0x17) == 0x17)
					{// 4 - Info bits -> 7 bytes
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);


						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.usDataNumber += 9;
						pos += 7;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0x6D) == 0x6D)
					{// 5 - Meter date / time -> 6 bytes
						std::ostringstream dateTime;
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 2];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 3];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 4];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 5];
						dateTime << std::ends;

						msgData.meterTime = makeParameter(messageDateTimeTypeF(dateTime.str()), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos += 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x44) == 0x44)
					{// 6 - Accumulated heat /cooling energy at 24:00 -> 6-7 bytes
						msgData.energyConsumption = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				break;
			case Cmi4140ScheduledExtended:
				{
					// Contains all the data fields from message format 
					// Standard.In addition to these, it also includes the meter date / time to transmit messages on the full hour
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1/ Cooling energy E3 -> 6-7 bytes(Energy consumption (Wh, J, Cal))
						msgData.energyConsumption = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 2 - Volume -> 6 bytes (Volume (m3))
						msgData.volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos += 6;
					}
					if (pos + 12 <= data.size() && (data[pos] & 0x07) == 0x07 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0xA0) == 0xA0)
					{// 3 - Power / Flow / Fw temp /Rt temp -> 12 bytes
						// Byte 3 = Scaling of Power / Flow
						byte powerScaling = byte((data[pos + 3] >> 4) & 0x0F); // bites 4-7
						byte flowScaling = byte(data[pos + 3] & 0x07); // bites 0-2

						msgData.fwTemp = makeParameter(messageTemperature2(data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.rtTemp = makeParameter(messageTemperature2(data[pos + 6], data[pos + 7]), msgData.Timestamp);
						msgData.flow = makeParameter(messageFlow2(data[pos + 8], data[pos + 9], powerScaling), msgData.Timestamp);
						msgData.power = makeParameter(messagePower2(data[pos + 10], data[pos + 11], flowScaling), msgData.Timestamp);
						msgData.usDataNumber += 4;
						pos += 12;
					}
					if (pos + 11 <= data.size() && (data[pos] & 0x07) == 0x07 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x21) == 0x21)
					{// 4 - Meter ID / Info bits -> 16 bytes
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);        // bites 0-3

						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 11;
						pos += 11;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0x6D) == 0x6D)
					{// 5 - Meter date / time -> 6 bytes
						std::ostringstream dateTime;
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 2];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 3];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 4];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 5];
						dateTime << std::ends;

						msgData.meterTime = makeParameter(messageDateTimeTypeF(dateTime.str()), msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				break;
			case Cmi4140Combined:
				{
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1 -> 6-7 bytes
						msgData.heatEnergy = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 9 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 2 - Cooling Energy E3 -> 8-9 bytes
						msgData.coolingEnergy = makeParameter(messageEnergyE3(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6],
							data[pos + 7], data[pos + 8]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 8;
						else
							pos += 9;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 3 - Volume -> 6 bytes
						msgData.volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 6;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 5 - Fw temp -> 4 bytes (Forward temperature (°C))
						msgData.fwTemp = makeParameter(messageTemperature(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x02) == 0x02)
					{// 6 - Rt temp -> 4 bytes (Return temperature (°C))
						msgData.rtTemp = makeParameter(messageTemperature(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x0C) == 0x0C && (data[pos + 1] & 0x78) == 0x78)
					{//  7 - Meter ID -> 6 bytes (Meter ID)
						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 2;
						pos = pos + 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFD) == 0xFD && (data[pos + 2] & 0x17) == 0x17)
					{// 7 - Info bits -> 7 bytes (Error and warning flags) 
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);

						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);        // bites 0-3
						msgData.usDataNumber += 9;
					}
				}
				break;
			case Cmi4140HeatIntelligence:
				{
					unsigned int pos = 1;
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 1 - Heat energy E1 -> 6-7 bytes
						msgData.heatEnergy = makeParameter(messageEnergy(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 7;
						else
							pos += 6;
					}
					if (pos + 9 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 2 - Cooling Energy E3 -> 8-9 bytes
						msgData.coolingEnergy = makeParameter(messageEnergyE3(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5], data[pos + 6], data[pos + 7]
							 ,data[pos + 8]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						if (data[pos + 1] == 0xFB)
							pos += 8;
						else
							pos += 9;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{// 3 - Volume -> 6 bytes
						msgData.volume = makeParameter(messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 6;
					}
					if (pos + 16 <= data.size() && (data[pos] & 0x07) == 0x07 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x21) == 0x21)
					{// 4 - Meter ID / Info bits -> 16 bytes
					 //Byte 0-2 = DIF/VIF codes, 0x07FF21 Byte 3 - 6 = Info bits(lsByte->msByte) Byte 7 - 10 = Meter ID(lsByte->msByte) *
						msgData.errorFlags = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.errorFlag1 = makeParameter((byte)((data[pos + 6] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag2 = makeParameter((byte)(data[pos + 6] & 0x0F), msgData.Timestamp);       // bites 0-3
						msgData.errorFlag3 = makeParameter((byte)((data[pos + 5] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag4 = makeParameter((byte)(data[pos + 5] & 0x0F), msgData.Timestamp);       // bites 0-3	
						msgData.errorFlag5 = makeParameter((byte)((data[pos + 4] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag6 = makeParameter((byte)(data[pos + 4] & 0x0F), msgData.Timestamp);       // bites 0-3
						msgData.errorFlag7 = makeParameter((byte)((data[pos + 3] >> 4) & 0x0F), msgData.Timestamp); // bites 4-7
						msgData.errorFlag8 = makeParameter((byte)(data[pos + 3] & 0x0F), msgData.Timestamp);       // bites 0-3


						msgData.sMeterID = makeParameter(messageMeterId(data[pos + 5], data[pos + 4], data[pos + 3], data[pos + 2]), msgData.Timestamp);
						msgData.meterID = makeParameter((unsigned int)(data[pos + 5] * 0x1000000U + data[pos + 4] * 0x10000U + data[pos + 3] * 0x100U + data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 11;
						pos = pos + 16;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x04) == 0x07)
					{// 8 - Energy E8->7 bytes
						msgData.energyE8 = makeParameter(double(data[pos + 6] * 0x1000000 + data[pos + 5] * 0x10000 + data[pos + 4] * 0x100 + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 7;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x04) == 0x08)
					{// 6 - Energy E9->7 bytes
						msgData.energyE8 = makeParameter(double(data[pos + 6] * 0x1000000 + data[pos + 5] * 0x10000 + data[pos + 4] * 0x100 + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
					}
				}
				break;
			default:
				return false;
		}
	}
	return true;
}

bool DecoderKamstrup::decodeOmsLorawanWaterMeter(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg)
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
			msgData.Kind = makeParameter((MessageKind)(data[0]), msgData.Timestamp); //Message format identifier
			msgData.usDataNumber += 1;
		}

		// Payload data follows the M-Bus Standard 
		// In the value information field VIF the other seven bits give the unit and the multiplier of the transmitted value. 
		// Bit	7(Extension Bit -> VIFE)6(LSB of storage number)4-5(Function Field) (3	2	1	0)VIF
		switch (msgData.Kind)
		{
			case LongTPLheader: //  Security Profile 0 & Security Profile D -> installation frame
				{
					unsigned int pos = 1;
					// M-Bus data header
					//  The Identification number, Manufacturer ID, version and device type from the installation frame shall be 
					//	stored(for the given LoRaWAN device) as the regular data frames will not contain this information, but the information is needed for decoding.
	
					//  Ident.Nr.
					msgData.meterID = makeParameter((unsigned int)(data[pos + 3] * 0x1000000U + data[pos + 2] * 0x10000U + data[pos + 1] * 0x100U + data[pos]), msgData.Timestamp);
					//  Manufr
					msgData.manufacturerID = makeParameter((unsigned short)(data[pos + 5] * 0x100U + data[pos + 4]), msgData.Timestamp);
					//  Version
					msgData.version = makeParameter((byte)(data[pos + 6]), msgData.Timestamp);
					//  Device type
					msgData.deviceType = makeParameter((byte)(data[pos + 7]), msgData.Timestamp);
					//  Access No.
					msgData.aceessNo = makeParameter((byte)(data[pos + 8]), msgData.Timestamp);
					//  Status - set if any info codes is active
					msgData.status = makeParameter((byte)(data[pos + 9]), msgData.Timestamp);
					msgData.usDataNumber += 6;
					//  Config Field
					// Security mode 10 (OMS standard for advanced symmetric authenticated-encryption) :  
					// CCZMMMMM  NNNNNNNN -> M is always 0Ah to mark AES128 with CCM and ephemeral key. C declares the Content of the Message. C declares the Content of the Message.
					
					// Security mode 0 (no encryption) : 
					// BASMMMMM NNNNCCRH -> If N is set to 0000b, no encrypted data follows. C declares the Content of Message. B, A, S, R, and H are used to control the link.
					unsigned short configField = (unsigned short)(data[pos + 10] * 0x100U + data[pos + 11]);
					bool securityMode0 = (((byte)data[pos + 11] & 0x1F) == 0x0A) ? false : true;
					if (securityMode0)
					{
						// Plain bytes
						pos += 12;
						if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x16) == 0x16)
						{
							// Code 0x04 -> 32 bit Integer
							msgData.moduleTypeConfigNumber = makeParameter((unsigned int)(data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
							msgData.usDataNumber += 1;
						}
					}
					else
					{
						//  Conf. Field Ext :
						//  00IIIIOO  0VDDKKKK ->  K selects the KeyID for the authenticated-encryption used in the TPL. O is always 01b to mark an 8 byte Authentication Tag at the end of the message.
						int tagSize = 8;
						unsigned short configFieldExt = (unsigned short)(data[pos + 12] * 0x100U + data[pos + 13]);
						// KeyVersion (only present in security mode 10 and only if enabled in the CF / CFE)
						// If V is 1b then the field KeyVersion (KV) is present (1 byte, acc. to [EN 13757-7:2018], 7.7.8). Otherwise, V is 0.
						bool keyVersion = (((byte)data[pos + 12] & 0x40) != 0) ? true : false;
						if (keyVersion)
						{
							msgData.keyVersion = makeParameter((byte)(data[pos + 14]), msgData.Timestamp);
							pos += 15;
						}
						else
							pos += 14;
						//  MCR -  Security Mode 10
						msgData.messageCounter = makeParameter((unsigned int)(data[pos + 3] * 0x1000000U + data[pos + 2] * 0x10000U + data[pos + 1] * 0x100U + data[pos]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						// Encrypted bytes
						std::string encryptedByte = payload_cleartext.substr(38);
						std::string payloadDecryptedText = std::string();

						// The CCM associated data : {CI-field  ||  Access  No.  ||  Status  ||  Config.  field  (CF)  ||  Config.  field  extension  (CFE)}
						std::ostringstream associatedData;
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.Kind; // CI-field
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.aceessNo; // Access  No.
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.status; // Status
						associatedData << std::hex << std::setw(4) << std::setfill('0') << configField; // Config.  field  (CF)
						associatedData << std::hex << std::setw(4) << std::setfill('0') << configFieldExt; // C Config.  field  extension
						associatedData << std::ends;
						// The nonce N :  {Manufacturer(LSB first 11-12) Identification number(LSB first 7- 10) Version(6) Device type(5) 00 CCM counter(0-3) -> Length of nonce, n, is fixed to 13 bytes}
						std::ostringstream nonce;
						nonce << decodeDataBA(msgData.manufacturerID); // Manufacturer ID
						nonce << decodeDataDCBA(msgData.meterID); // Identification number
						nonce << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.version; // Version
						nonce << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.deviceType; // Device type
						nonce << "00";
						nonce << std::hex << std::setw(8) << std::setfill('0') << (unsigned int)msgData.messageCounter; // CCM counter
						nonce << std::ends;
						//  It is important to verify that the authentication tag received is valid to prove the authentication of the frame.
						std::string tag = payload_cleartext.substr(payload_cleartext.size() - 16);

						// Multi byte fields C and ID are arranged in the same order as in the transmitted frame
						std::ostringstream cmacMsg;
						cmacMsg << "00"; // DC 00:Encryption from the OMS end-device(Kenc) , 01:MAC from the OMS end-device(Kmac),  10:Encryption from the gateway(Lenc), 11:MAC from the gateway (Lmac) 
						cmacMsg << decodeDataDCBA(msgData.messageCounter); // C message Counter
						cmacMsg << decodeDataDCBA(msgData.meterID); // ID meterId
						cmacMsg << "07070707070707";
						cmacMsg << std::ends;

						if (!ccmDescryptor(nonce.str(), associatedData.str(), cmacMsg.str(), encryptedByte, payloadDecryptedText))
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Decryption failed");
							return false;
						}
						
						unsigned int decryptedPose = 0;
						std::vector<byte> decryptedData = HexStringToBytes(payloadDecryptedText);
					}
				}
				break;
			case NoTPLheader: //  Security Profile 0
				{
					unsigned int pos = 1;
					// Plain bytes
					// M-Bus timestamps :  VIF Coding -> 0x6D&Length 32 (YYYY-MM-DD hh-mm)  0x6D&Length 24(hh-mm-ss)  0x6C&Length 16(YYYY-MM-DD)
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0x6D) == 0x6D)
					{
						// Code 0x04 -> 32 bit Integer
						std::ostringstream dateTime;
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 2];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 3];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 4];
						dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 5];
						dateTime << std::ends;

						msgData.meterTime = makeParameter(messageDateTimeTypeF(dateTime.str()), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 6;
					}
					if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
					{
						// Code 0x04 -> 32 bit Integer
						double volume = messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]);
						unsigned long time = (unsigned long)msgData.meterTime;
						periodicVolume(msgData, volume, time);
						pos = pos + 6;
					}
					if (pos + 7 <= data.size() && (data[pos] & 0x0D) == 0x0D && (data[pos + 1] & 0x93) == 0x93 && (data[pos + 2] & 0x13) == 0x13)
					{
						// Code 0x0D -> 32 Bit Real(variable length)
						//  Spacing control (= Increments, hours, 16 bit)

						//  Spacing value (true = 1 hour spacing)
						msgData.log = makeParameter(((data[pos + 5] & 0x01) == 0x01), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos += 6;

						unsigned int period = msgData.log? 3600 : 0;
						unsigned long time = (unsigned long)msgData.meterTime;
						double volume = msgData.periodicVolume[time];
						while (pos + 2 < data.size())
						{
							unsigned short value = (unsigned short)(data[pos + 1] * 0x100U + data[pos]);
							time = time - period;
							volume = volume - (double)(value*0.001);
							periodicVolume(msgData, volume, time);
							pos += 2;
						}
					}
					if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x25) == 0x25) //  InfoWaterMeterFull
					{
						// Code 0x02 -> 16 Bit Integer
						// InfoWaterMeterFull is a bitfield where each bit can indicate an alarm. Multiple alarms might be active at the 
						// same time

						msgData.infoWaterMeterFull = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						{
							msgData.dry = makeParameter((data[pos + 3] & 0x01) != 0, msgData.Timestamp);
							msgData.reverse = makeParameter((data[pos + 3] & 0x02) != 0, msgData.Timestamp);
							msgData.leak = makeParameter((data[pos + 3] & 0x04) != 0, msgData.Timestamp);
							msgData.burst = makeParameter((data[pos + 3] & 0x08) != 0, msgData.Timestamp);
							msgData.tamper = makeParameter((data[pos + 3] & 0x10) != 0, msgData.Timestamp);
							msgData.lowBattery = makeParameter((data[pos + 3] & 0x20) != 0, msgData.Timestamp);
							msgData.lowAmbientTemperature = makeParameter((data[pos + 3] & 0x40) != 0, msgData.Timestamp);
							msgData.highAmbientTemperature = makeParameter((data[pos + 3] & 0x80) != 0, msgData.Timestamp);
							msgData.flowAboveQ4 = makeParameter((data[pos + 4] & 0x01) != 0, msgData.Timestamp);
							msgData.ultrasonicInterruption = makeParameter((data[pos + 4] & 0x02) != 0, msgData.Timestamp);
							msgData.noConsumption = makeParameter((data[pos + 4] & 0x04) != 0, msgData.Timestamp);
							msgData.hardwareFailure = makeParameter((data[pos + 4] & 0x08) != 0, msgData.Timestamp);
						}
						msgData.usDataNumber += 13;
						pos = pos + 5;
					}
					if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x23) == 0x23) //  InfoColdWaterMeter
					{
						// Code 0x02 -> 16 Bit Integer
						msgData.InfoColdWaterMeter = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 5;
					}
					if (pos + 5 <= data.size() && (data[pos] & 0x12) == 0x12 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x25) == 0x25) //  InfoWaterMeterFull Aggregated
					{
						// Code 0x02 -> 16 Bit Integer, , 01b Maximum value
						msgData.infoWaterMeterFullAggregated = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 5;
					}
					if (pos + 9 <= data.size() && (data[pos] & 0x06) == 0x06 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x1B) == 0x1B) // AcousticNoise
					{
						// Code 0x06 -> 48 Bit Integer
						msgData.acousticNoise = makeParameter((unsigned long long)(data[pos + 8] * 0x10000000000U + data[pos + 7] * 0x100000000U + data[pos + 6] * 0x1000000U + data[pos + 5] * 0x10000U + data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 9;
					}
					if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x1C) == 0x1C) // Acoustic Noise Last Day Value
					{
						// Code 0x02 -> 16 Bit Integer
						msgData.acousticNoiseLastDay = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 5;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x01) == 0x01 && (data[pos + 1] & 0xFF) == 0xFF && (data[pos + 2] & 0x26) == 0x26) // Battery capacity
					{
						// Code 0x01 -> 8 Bit Integer
						msgData.batteryCapacity = makeParameter((unsigned short)(data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 5 <= data.size() && (data[pos] & 0x02) == 0x02 && (data[pos + 1] & 0xFD) == 0xFD && (data[pos + 2] & 0x74) == 0x74) // BatteryDaysLeft
					{
						// Code 0x02 -> 16 Bit Integer
						msgData.batteryLifetime = makeParameter((unsigned short)(data[pos + 4] * 0x100U + data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 5;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x22) == 0x22)
					{
						// Code 0x02 -> 16 Bit Integer, 10b	Minimum value
						msgData.volumeFlowMinimum = makeParameter(messageFlow(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 4 <= data.size() && (data[pos] & 0x12) == 0x12)
					{
						// Code 0x02 -> 16 Bit Integer , 01b Maximum value
						msgData.volumeFlowMaximum = makeParameter(messageFlow(data[pos + 1], data[pos + 2], data[pos + 3]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 4;
					}
					if (pos + 3 <= data.size() && (data[pos] & 0x21) == 0x21)
					{
						// Code 0x01 -> 8 Bit Integer , 10b	Minimum value
						msgData.flowTemperatureMinimum = makeParameter(messageFlowTemperature(data[pos + 1], data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 3;
					}
					if (pos + 3 <= data.size() && (data[pos] & 0x11) == 0x11)
					{
						// Code 0x01 -> 8 Bit Integer , 01b Maximum value
						msgData.flowTemperatureMaximum = makeParameter(messageFlowTemperature(data[pos + 1], data[pos + 2]), msgData.Timestamp);
						msgData.usDataNumber += 1;
						pos = pos + 3;
					}
				}
				break;
			case ShortTPLheader: //  Security Profile 0 & Security Profile D
				{
					unsigned int pos = 1;
					// M-Bus data header
					//  Access No.
					msgData.aceessNo = makeParameter((byte)(data[pos]), msgData.Timestamp);
					//  Status
					msgData.status = makeParameter((byte)(data[pos + 1]), msgData.Timestamp);
					msgData.usDataNumber += 2;
					//  Config Field
					// Security mode 10 (OMS standard for advanced symmetric authenticated-encryption) :  
					// CCZMMMMM  NNNNNNNN -> M is always 0Ah to mark AES128 with CCM and ephemeral key. C declares the Content of the Message. C declares the Content of the Message.
					// The  length  of  the  encrypted  data are defined by the N-subfield of the configuration field
					
					// Security mode 0 (no encryption) : 
					// BASMMMMM NNNNCCRH -> If N is set to 0000b, no encrypted data follows. C declares the Content of Message. B, A, S, R, and H are used to control the link.
					unsigned short configField = (unsigned short)(data[pos + 2] * 0x100U + data[pos + 3]);
					bool securityMode0 = (((byte)data[pos + 3] & 0x1F) == 0x0A) ? false : true;
					if (securityMode0)
					{
						pos += 4;
						// Plain bytes
						// M-Bus timestamps :  VIF Coding -> 0x6D&Length 32 (YYYY-MM-DD hh-mm)  0x6D&Length 24(hh-mm-ss)  0x6C&Length 16(YYYY-MM-DD)
						if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04 && (data[pos + 1] & 0x6D) == 0x6D)
						{
							// Code 0x01 -> 32 Bit Integer
							std::ostringstream dateTime;
							dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 2];
							dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 3];
							dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 4];
							dateTime << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)data[pos + 5];
							dateTime << std::ends;

							msgData.meterTime = makeParameter(messageDateTimeTypeF(dateTime.str()), msgData.Timestamp);
							msgData.usDataNumber += 1;
							pos = pos + 6;
						}
						if (pos + 6 <= data.size() && (data[pos] & 0x04) == 0x04)
						{
							// Code 0x01 -> 32 Bit Integer
							double volume = messageVolume(data[pos + 1], data[pos + 2], data[pos + 3], data[pos + 4], data[pos + 5]);
							unsigned long time = (unsigned long)msgData.meterTime;
							periodicVolume(msgData, volume, time);
							pos = pos + 6;
						}
						if (pos + 7 <= data.size() && (data[pos] & 0x0D) == 0x0D && (data[pos + 1] & 0x93) == 0x93 && (data[pos + 2] & 0x13) == 0x13)
						{
							// Code 0x0D -> 32 Bit Real(variable length)
							//  Spacing control (= Increments, hours, 16 bit)

							//  Spacing value (true = 1 hour spacing)
							msgData.log = makeParameter(((data[pos + 5] & 0x01) == 0x01), msgData.Timestamp);
							msgData.usDataNumber += 1;
							pos += 6;

							unsigned int period = msgData.log * 3600;
							unsigned long time = (unsigned long)msgData.meterTime;
							double volume = msgData.periodicVolume[time];
							while (pos + 2 < data.size())
							{
								unsigned short value = (unsigned short)(data[pos + 1] * 0x100U + data[pos]);
								time = time - period;
								volume = volume - (double)(value * 0.001);
								periodicVolume(msgData, volume, time);
								pos += 2;
							}
						}
					}
					else
					{
						//  Conf. Field Ext :
						//  00IIIIOO  0VDDKKKK ->  K selects the KeyID for the authenticated-encryption used in the TPL. O is always 01b to mark an 8 byte Authentication Tag at the end of the message.
					    // D is always 01b to mark key derivation function
						int tagSize = 8;
						unsigned short configFieldExt = (unsigned short)(data[pos + 4] * 0x100U + data[pos + 5]);
						// KeyVersion (only present in security mode 10 and only if enabled in the CF / CFE)
						// If V is 1b then the field KeyVersion (KV) is present (1 byte, acc. to [EN 13757-7:2018], 7.7.8). Otherwise, V is 0.
						bool keyVersion = (((byte)data[pos + 4] & 0x40) != 0) ? true : false;
						if (keyVersion)
						{
							msgData.keyVersion = makeParameter((byte)(data[pos + 5]), msgData.Timestamp);
							pos += 6;
						}
						else
							pos += 5;
						//  MCR -  Security Mode 10
						msgData.messageCounter = makeParameter((unsigned int)(data[pos + 3] * 0x1000000U + data[pos + 2] * 0x10000U + data[pos + 1] * 0x100U + data[pos]), msgData.Timestamp);
						// Encrypted bytes
						std::string encryptedByte = payload_cleartext.substr(22);
						std::string payloadDecryptedText = std::string();

						// Since the short header is used, which does not contain M-Bus ID, manufacture etc. 
						// the receiver will need to get this information from elsewhere since it is needed for calculating the nonce.
						getDeviceInfo();
						if (m_identificationNumber == 0 || m_manufacturerID == 0 || m_version == 0 || m_deviceType == 0)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n  Invalid data M-Bus ID, manufacture ..");
							return false;
						}
						// The CCM associated data : {CI-field  ||  Access  No.  ||  Status  ||  Config.  field  (CF)  ||  Config.  field  extension  (CFE)}
						// Data that is authenticated but not encrypted
						std::ostringstream associatedData;
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.Kind; // CI-field
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.aceessNo; // Access  No.
						associatedData << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)msgData.status; // Status
						associatedData << std::hex << std::setw(4) << std::setfill('0') << configField; // Config.  field  (CF)
						associatedData << std::hex << std::setw(4) << std::setfill('0') << configFieldExt; // C Config.  field  extension
						associatedData << std::ends;
						// The nonce N :  {Manufacturer(LSB first 11-12) Identification number(LSB first 7- 10) Version(6) Device type(5) 00 CCM counter(0-3) -> Length of nonce, n, is fixed to 13 bytes}
						// A unique value that is assigned to the payload and the associated data
						std::ostringstream nonce;
						nonce << decodeDataBA(m_manufacturerID); // Manufacturer ID
						nonce << decodeDataDCBA(m_identificationNumber); // Identification number
						nonce << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)m_version; // Version
						nonce << std::hex << std::setw(2) << std::setfill('0') << (unsigned short)m_deviceType; // Device type
						nonce << "00";
						nonce << std::hex << std::setw(8) << std::setfill('0') << (unsigned int)msgData.messageCounter; // CCM counter
						nonce << std::ends;
						//  It is important to verify that the authentication tag received is valid to prove the authentication of the frame.
						std::string tag = payload_cleartext.substr(payload_cleartext.size() - 16);

						// Multi byte fields C and ID are arranged in the same order as in the transmitted frame
						std::ostringstream cmacMsg;
						cmacMsg << "00"; // DC 00:Encryption from the OMS end-device(Kenc) , 01:MAC from the OMS end-device(Kmac),  10:Encryption from the gateway(Lenc), 11:MAC from the gateway (Lmac) 
						cmacMsg << decodeDataDCBA(msgData.messageCounter); // C message Counter
						cmacMsg << decodeDataDCBA(m_identificationNumber); // ID meterId
						cmacMsg << "07070707070707";
						cmacMsg << std::ends;
						if (!ccmDescryptor(nonce.str(), associatedData.str(), cmacMsg.str(), encryptedByte, payloadDecryptedText))
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Decryption failed");
							return false;
						}
						
						unsigned int decryptedPose = 0;
						std::vector<byte> decryptedData = HexStringToBytes(payloadDecryptedText);
					}
				}
				break;
			default:
				break;
		}
	}
	return true;
}

void DecoderKamstrup::periodicVolume(MessageData& msgData, double volume, time_t time)
{
	if (msgData.periodicVolume.size() == 0)
		msgData.usDataNumber += 1;

	PeriodicDataMapVolume::iterator it = msgData.periodicVolume.find(time);
	if (it != msgData.periodicVolume.end())
		it->second = makeParameter(volume, msgData.Timestamp);
	else
		msgData.periodicVolume.insert(std::pair<time_t, Parameter<double>>(time, makeParameter(volume, msgData.Timestamp)));
}

void DecoderKamstrup::getDeviceInfo()
{
	m_identificationNumber = 0;
	m_manufacturerID = 0;
	m_version = 0;
	m_deviceType = 0;

	for (USHORT i = 0; i < m_historicalRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;

		if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
		{
			if (boost::iequals(dataAddress, ADD_METER_ID))
			{
				m_identificationNumber = object.sValue.ui;
			}
			else if (boost::iequals(dataAddress, ADD_MANUFACTURER_ID))
			{
				m_manufacturerID = object.sValue.us;
			}
			else if (boost::iequals(dataAddress, ADD_VERSION))
			{
				m_version = object.sValue.by;
			}
			else if (boost::iequals(dataAddress, ADD_DEVICE_TYPE))
			{
				m_deviceType = object.sValue.by;
			}
		}
	}
}

bool DecoderKamstrup::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	if (boost::iequals(m_model, MODEL_KAMSTRUP_CMI4140))
		return decodeCmi4140(type, payload_cleartext, timestamp, commonMsg);

	if (boost::iequals(m_model, MODEL_KAMSTRUP_OMS_LORAWAN_WATER_METER))
		return decodeOmsLorawanWaterMeter(type, payload_cleartext, timestamp, commonMsg);

	std::string key = "";
	kamstrupParameters[0].in((PCSTR)m_parametres.c_str()).getValue(key);

	if((key.length() % 2) != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Invalid decryption key(%s)")%key;
		return false;
	}

	if((key.length() / 2) != CryptoPP::AES::DEFAULT_KEYLENGTH)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Invalid decryption key length(%d)") %(key.length() / 2);
		return false;
	}

	MessageData& msgData= static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		ULONG MidnightTime = toMidnightTime(timestamp);
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0)
		{
			msgData.Kind = makeParameter((MessageKind)(data[0] & 0x07), msgData.Timestamp);				//Package type- byte 0:0-2. 
			msgData.log = makeParameter(((data[0] & 0x08) != 0), msgData.Timestamp);					//log- byte 0:3. 
			msgData.units = makeParameter((byte)((data[0] >> 4) & 0x03), msgData.Timestamp);			//units- byte 0:4-5. 
			msgData.scaling = makeParameter((byte)((data[0] >> 6) & 0x03), msgData.Timestamp);			//scaling- byte 0:6-7. 
			msgData.usDataNumber += 3;
		}
		
		std::string payload_decryptedText = std::string();
		if (msgData.Kind < 2)
		{
			if (!ctrDescryptor(data[1], payload_cleartext.substr(4, 20), key, payload_decryptedText)) //AES Cnt & the last 10 bytes of the data.
				return false;
		}
		else
		{
			if (!msgData.SeqNumber.valid())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No SeqNumber can't decrypt Kind >= 2");
				return false;
			}
			ULONG SeqNumber = msgData.SeqNumber;
			if (!ctrDescryptorWithSeqNumber(data[1], payload_cleartext, key, payload_decryptedText, SeqNumber)) //AES Cnt & the last 12 bytes of the data.
				return false;

			payload_decryptedText = payload_decryptedText.substr(4, 20);
		}
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Decrypted data = %s") % payload_decryptedText;

		std::vector<byte> decryptedData = HexStringToBytes(payload_decryptedText);
		switch(msgData.Kind)
		{
			case MinFlow:
				{
					if(!ctrVerifyCRC16(payload_decryptedText.substr(0,16), (boost::uint16_t)(decryptedData[9] * 0x100+ decryptedData[8])))
						return false;

					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, MidnightTime);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, MidnightTime);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, MidnightTime);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, MidnightTime);
					msgData.usDataNumber += 4;

					msgData.targetVolume = makeParameter(targetVolume_V1(decryptedData[2], decryptedData[3], decryptedData[4], decryptedData[5], msgData.scaling), MidnightTime);
					msgData.minFlow = makeParameter((double)(decryptedData[7] * 0x100+ decryptedData[6]), MidnightTime);
					msgData.usDataNumber += 2;
				}
				break;
			case MaxFlow:
				{
					if(!ctrVerifyCRC16(payload_decryptedText.substr(0,16), (boost::uint16_t)(decryptedData[9] * 0x100+ decryptedData[8])))
						return false;

					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, MidnightTime);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, MidnightTime);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, MidnightTime);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, MidnightTime);
					msgData.usDataNumber += 4;

					msgData.targetVolume = makeParameter(targetVolume_V1(decryptedData[2], decryptedData[3], decryptedData[4], decryptedData[5], msgData.scaling), MidnightTime);
					msgData.maxFlow = makeParameter((double)(decryptedData[7] * 0x100+ decryptedData[6]), MidnightTime);
					msgData.usDataNumber += 2;
				}
				break;
			case MinMaxFlow:
				{
					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, MidnightTime);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, MidnightTime);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, MidnightTime);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, MidnightTime);
					msgData.usDataNumber += 4;

					msgData.targetVolume = makeParameter(targetVolume_V1(decryptedData[2], decryptedData[3], decryptedData[4], decryptedData[5], msgData.scaling), MidnightTime);
					msgData.minFlow = makeParameter((double)(decryptedData[7] * 0x100+ decryptedData[6]), MidnightTime);
					msgData.maxFlow = makeParameter((double)(decryptedData[9] * 0x100+ decryptedData[8]), MidnightTime);
					msgData.usDataNumber += 3;
				}
				break;
			case MaxFlowMinWATemp:
				{
					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, MidnightTime);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, MidnightTime);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, MidnightTime);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, MidnightTime);
					msgData.usDataNumber += 4;

					msgData.targetVolume = makeParameter(targetVolume_V1(decryptedData[2], decryptedData[3], decryptedData[4], decryptedData[5], msgData.scaling), MidnightTime);
					msgData.maxFlow  = makeParameter((double)(decryptedData[7] * 0x100+ decryptedData[6]), MidnightTime);
					msgData.minWTemp = makeParameter((unsigned short)(decryptedData[8]), MidnightTime);
					msgData.minATemp = makeParameter((unsigned short)(decryptedData[9]), MidnightTime);
					msgData.usDataNumber += 4;
				}
				break;
			case MaxFlowMinWMaxATemp:
				{
					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, MidnightTime);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, MidnightTime);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, MidnightTime);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, MidnightTime);
					msgData.usDataNumber += 4;

					msgData.targetVolume = makeParameter(targetVolume_V1(decryptedData[2], decryptedData[3], decryptedData[4], decryptedData[5], msgData.scaling), MidnightTime);
					msgData.maxFlow  = makeParameter((double)(decryptedData[7] * 0x100+ decryptedData[6]), MidnightTime);
					msgData.minWTemp = makeParameter((unsigned short)(decryptedData[8]), MidnightTime);
					msgData.maxATemp = makeParameter((unsigned short)(decryptedData[9]), MidnightTime);
					msgData.usDataNumber += 4;
				}
				break;
			case MinMaxFlowMinWMaxMinATemp:
				{
					msgData.dry = makeParameter((decryptedData[0] & 0x01) != 0, msgData.Timestamp);
					msgData.reverse = makeParameter((decryptedData[0] & 0x02) != 0, msgData.Timestamp);
					msgData.leak = makeParameter((decryptedData[0] & 0x04) != 0, msgData.Timestamp);
					msgData.burst = makeParameter((decryptedData[0] & 0x08) != 0, msgData.Timestamp);
					msgData.usDataNumber += 4;

					msgData.minFlow = makeParameter(interpretedFlow((double)(decryptedData[3] * 0x100+ decryptedData[2]), msgData.scaling), MidnightTime);
					msgData.maxFlow = makeParameter(interpretedFlow((double)(decryptedData[5] * 0x100+ decryptedData[4]), msgData.scaling), MidnightTime);
					msgData.minWTemp = makeParameter((unsigned short)(decryptedData[6]), MidnightTime);
					msgData.minATemp = makeParameter((unsigned short)(decryptedData[7]), MidnightTime);
					msgData.maxATemp = makeParameter((unsigned short)(decryptedData[8]), MidnightTime);
					msgData.batteryLifetime = makeParameter((unsigned short)(decryptedData[9]), MidnightTime);
					msgData.usDataNumber += 6;
				}
				break;
			default:
				return false;
		}	
	}

	return true;
}

std::string DecoderKamstrup::decodeDataDCBA(UINT uiValue)
{
	union {
		byte by[4];
		unsigned int ui;
	} p;
	p.ui = uiValue;

	std::stringstream ss;
	ss << std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[0]
		<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[1]
		<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[2]
		<< std::hex << std::setfill('0') << std::setw(2) << (unsigned int)p.by[3];
	return ss.str();
}

std::string DecoderKamstrup::decodeDataBA(USHORT usValue)
{
	union { unsigned short us; byte by[2]; } u;
	u.us = usValue;
	std::swap(u.by[0], u.by[1]);

	std::stringstream ss;
	ss << std::hex << std::setfill('0') << std::setw(4) << u.us;
	return ss.str();
}

bool DecoderKamstrup::ccmDescryptor(const std::string& nonce, const std::string& associatedData, const std::string& message, const std::string& encryptedByte, std::string& decryptedByte)
{
	return false;
	// nonce : 2D2C37612980351600005B8D81, ccm assiciated data : 72A100FFAA1001 -> key k A4136B944C1A8FD516C321D4BE1E9EE4 (key : A9DC0F9D1905CE8238A3A3257E1392BD message : 00818d5b003761298007070707070707)
	const int TAG_SIZE = 8;
	std::string k;
	kamstrupParameters[0].in((PCSTR)m_parametres.c_str()).getValue(k); // DEK: Data Encryption Key

	if ((k.length() % 2) != 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : Invalid decryption key(%s)") % k;
		return false;
	}

	if ((k.length() / 2) != CryptoPP::AES::DEFAULT_KEYLENGTH)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : Invalid decryption key length(%d)") % (k.length() / 2);
		return false;
	}

	try
	{
		// AES-CCM  To decrypt a message the following information is required: • The encryption key K. • The nonce N. • The additional authenticated data a. • The encrypted and authenticated message c.
		// The Encryption key K : CMAC(MK, DC || C || ID || 07 || 07 || 07 || 07 || 07 || 07 || 07)	
		std::string mac;
		{
		}
		
		// AES-CCM génère deux sorties : un texte chiffré (ciphertext) et un code d'authentification de message (aussi appelé une étiquette d'authentification).
		CryptoPP::CCM<CryptoPP::AES, TAG_SIZE>::Decryption decryptor;
		// Encryption Session Key Kenc 
		std::vector<byte> key = HexStringToBytes(mac);
		// Nonce
		std::vector<byte> n = HexStringToBytes(nonce);
		decryptor.SetKeyWithIV(reinterpret_cast<const byte*>(&key[0]), key.size(), reinterpret_cast<const byte*>(&n[0]), n.size());

		// Encrypted data
		std::vector<byte> ciphertext = HexStringToBytes(encryptedByte.substr(0, encryptedByte.length() - 16));
		// Tag
		std::vector<byte> tag = HexStringToBytes(encryptedByte.substr(encryptedByte.length() - 16));
		// Associated data
		std::vector<byte> a = HexStringToBytes(associatedData);
		decryptor.SpecifyDataLengths(a.size(), ciphertext.size(), 0);

		CryptoPP::AuthenticatedDecryptionFilter df(decryptor,
			new CryptoPP::HexEncoder(new CryptoPP::StringSink(decryptedByte)),
			CryptoPP::AuthenticatedDecryptionFilter::MAC_AT_END |
			CryptoPP::AuthenticatedDecryptionFilter::THROW_EXCEPTION,
			(int)tag.size());

		// AAD_CHANNEL: Used for associated data that is authenticated but not encrypted
		df.ChannelPut(CryptoPP::AAD_CHANNEL, reinterpret_cast<const byte*>(&a[0]), a.size());
		// DEFAULT_CHANNEL: Used for the actual plaintext data that is encrypted and authenticated
		df.ChannelPut(CryptoPP::DEFAULT_CHANNEL, reinterpret_cast<const byte*>(&ciphertext[0]), ciphertext.size());
		df.ChannelPut(CryptoPP::DEFAULT_CHANNEL, reinterpret_cast<const byte*>(&tag[0]), tag.size());

		df.ChannelMessageEnd(CryptoPP::AAD_CHANNEL);
		df.ChannelMessageEnd(CryptoPP::DEFAULT_CHANNEL);

		if (!df.GetLastResult() || decryptedByte.size() == 0)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : Decryption or authentication failed!\n");
			return false;
		}

		return true;
	}
	catch (const CryptoPP::Exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : %s\n") % e.what();
	}
	catch (const std::exception& e) 
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : %s\n") % e.what();
	}
	catch (...) 
	{
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ccmDescryptor : Decryption or authentication failed!\n");
	return false;
}

bool DecoderKamstrup::ctrVerifyTag()
{

	return false;
}

bool DecoderKamstrup::ctrDescryptor(byte& cnt, const std::string& encryptedByte, std::string& keyByte, std::string & payload_decryptedText)
{
	try
	{
		//AES-128 KEY
		std::vector<byte> v_key = HexStringToBytes(keyByte);
		//AES-128 IV
		CryptoPP::byte iv[ CryptoPP::AES::BLOCKSIZE];
		::memset( iv, cnt, CryptoPP::AES::BLOCKSIZE);

		//Decrypt
		std::vector<byte> v_encryptedtext = HexStringToBytes(encryptedByte);
		size_t length = v_encryptedtext.size();
		CryptoPP::byte decryptedText[10];

		CryptoPP::CTR_Mode<CryptoPP::AES>::Decryption decryptor(reinterpret_cast<const byte*>(&v_key[0]), CryptoPP::AES::DEFAULT_KEYLENGTH, iv );
		decryptor.ProcessString(decryptedText, reinterpret_cast<const byte*>(&v_encryptedtext[0]), length);

		std::stringstream ss;
		for( size_t i = 0; i < length; i++ )
			ss << std::hex << std::setfill('0') << std::setw(2) << (0xFF & static_cast<CryptoPP::byte>(decryptedText[i]));

		payload_decryptedText = ss.str();
	}
	catch (const CryptoPP::Exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ctrDescryptor : %s\n") %e.what();
		return false;
	}
	catch (...)
	{
		return false;
	}

	return true;
}
bool DecoderKamstrup::ctrDescryptorWithSeqNumber(byte& cnt, const std::string& encryptedByte, std::string& keyByte, std::string & payload_decryptedText, unsigned long& aSeqNumber)
{
	try
	{
		//AES-128 KEY
		std::vector<byte> v_key = HexStringToBytes(keyByte);

		std::ostringstream ossIV;
		ossIV << "00000000"; // Padding with 0 (32 bits)
		ossIV << std::hex << std::setw(8) << std::setfill('0') << strtol(m_device.c_str(), NULL, 16); // deviceId (32 bits) Hexa
		ossIV << "484B484C"; //Static filler value (32 bits): 484b484c Hexa
		ossIV << std::hex << std::setw(5) << std::setfill('0') << (int)cnt; // AES counter 
		ossIV << std::hex << std::setw(3) << std::setfill('0') << aSeqNumber; //Sigfox sequence
		ossIV << std::ends;	
		
		//AES-128 IV
		std::vector<byte> iv = HexStringToBytes(ossIV.str());
		
		//Decrypt
		std::vector<byte> v_encryptedtext = HexStringToBytes(encryptedByte);
		size_t length = v_encryptedtext.size();
		CryptoPP::byte decryptedText[12];

		CryptoPP::CTR_Mode<CryptoPP::AES>::Decryption decryptor(reinterpret_cast<const byte*>(&v_key[0]), CryptoPP::AES::DEFAULT_KEYLENGTH, reinterpret_cast<const byte*> (&iv[0]));
		decryptor.ProcessString(decryptedText, reinterpret_cast<const byte*>(&v_encryptedtext[0]), length);

		std::stringstream ss;
		for (size_t i = 0; i < length; i++)
			ss << std::hex << std::setfill('0') << std::setw(2) << (0xFF & static_cast<CryptoPP::byte>(decryptedText[i]));

		payload_decryptedText = ss.str();
	}
	catch (const CryptoPP::Exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ctrDescryptorWithSeqNumber : %s\n") % e.what();
		return false;
	}
	catch (...)
	{
		return false;
	}
	return true;
}

bool DecoderKamstrup::ctrVerifyCRC16(const std::string& decryptedByte, boost::uint16_t decryptedByteCrc_16)
{
	//Verify CRC16.
	std::vector<byte> v_decryptedByte = HexStringToBytes(decryptedByte);
	boost::crc_basic<16> crc_ccit_zero( 0x1021, 0x0000, 0, false, false );
	crc_ccit_zero.process_bytes( reinterpret_cast<const char*>(&v_decryptedByte[0]), v_decryptedByte.size());
	boost::uint16_t crc_16 = crc_ccit_zero.checksum();

	if(decryptedByteCrc_16 != crc_16)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ctrVerifyCRC16 : Invalid CRC16");
		return false;
	}
	return true;
}

std::string DecoderKamstrup::hexToASCII(const std::string& hex)
{
	std::string ascii = std::string();
	for (size_t i = 0; i < hex.length(); i += 2)
	{
		std::string part = hex.substr(i, 2);
		char ch = stoul(part, nullptr, 16);
		ascii += ch;
	}
	return ascii;
}
double DecoderKamstrup::targetVolume_V1(byte first, byte second, byte third, byte fourth, byte scaling)
{
	unsigned int v1 = (fourth<<24)|(third<<16)|(second<<8)|first;
	switch(scaling)
	{
		case 0:		//none
			return (double)v1;
		case 1:		//0.1
			return (double)v1/10;
		case 2:		//0.01
			return (double)v1/100;
		case 3:		//0.001
			return (double)v1/1000;
		default:
			break;
	}
	return 0;
}
double DecoderKamstrup::interpretedFlow(double inValue, byte scaling)
{
	double outvalue = inValue;
	switch (scaling)
	{
	case 0:		//none
		return (double)outvalue;
	case 1:		//0.1
		return (double)outvalue / 10;
	case 2:		//0.01
		return (double)outvalue / 100;
	case 3:		//0.001
		return (double)outvalue / 1000;
	default:
		break;
	}
	return 0;
}

bool DecoderKamstrup::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( size_t i = dataArray.size(); i-- > 0; )
	{
		if( dataArray[i].type() != json_spirit::obj_type )
			return false;

		json_spirit::mObject obj = dataArray[i].get_obj();
		if (m_interface == "sigfox")
		{
			/*json_spirit::mObject::iterator idevice = obj.find("device");
			if (idevice != obj.end())
			{
				m_device = idevice->second.get_str();
			}*/
			try{
				m_device = obj["device"].get_obj()["id"].get_str(); //pour le format JSON des messages sollicité 
			}
			catch(const std::exception&)
			{
				try{
					m_device = obj["device"].get_str(); //pour le format JSON du message de callback non-sollicité
				}
				catch(const std::exception&)
				{
					m_device="";
				}
			}
		}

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
void DecoderKamstrup::setRecord(const MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;
	sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(USHORT i=0; i < m_historicalRequest->usNumberOfData; i++)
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

			do {
				if (boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()) { sRecord.usState = devioValue << msgData.SNR; break; }
				if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()) { sRecord.usState = devioValue << msgData.LinkQuality; break; }
				if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()) { sRecord.usState = devioValue << msgData.SeqNumber; break; }
				if (boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()) { sRecord.usState = devioValue << msgData.RSSI; break; }
				if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid()) { sRecord.usState = devioValue << msgData.SignalLevel; break; }
				if (boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid()) { sRecord.usState = devioValue << msgData.fcnt; break; }
				if (boost::iequals(dataAddress, ADD_KIND) && msgData.Kind.valid()) { sRecord.usState = devioValue << msgData.Kind; break; }
				if (boost::iequals(dataAddress, ADD_TARGET_VOLUME) && msgData.targetVolume.valid()) { sRecord.usState = devioValue << msgData.targetVolume; break; }
				if (boost::iequals(dataAddress, ADD_MIN_FLOW) && msgData.minFlow.valid()) { sRecord.usState = devioValue << msgData.minFlow; break; }
				if (boost::iequals(dataAddress, ADD_MAX_FLOW) && msgData.maxFlow.valid()) { sRecord.usState = devioValue << msgData.maxFlow; break; }
				if (boost::iequals(dataAddress, ADD_MIN_A_TEMP) && msgData.minATemp.valid()) { sRecord.usState = devioValue << msgData.minATemp; break; }
				if (boost::iequals(dataAddress, ADD_MAX_A_TEMP) && msgData.maxATemp.valid()) { sRecord.usState = devioValue << msgData.maxATemp; break; }
				if (boost::iequals(dataAddress, ADD_MIN_W_TEMP) && msgData.minWTemp.valid()) { sRecord.usState = devioValue << msgData.minWTemp; break; }
				if (boost::iequals(dataAddress, ADD_BATTERY_LIFETIME) && msgData.batteryLifetime.valid()) { sRecord.usState = devioValue << msgData.batteryLifetime; break; }
				if (boost::iequals(dataAddress, ADD_TRANS_INTERVAL) && msgData.log.valid()) { sRecord.usState = devioValue << msgData.log; break; }
				if (boost::iequals(dataAddress, ADD_UNITS) && msgData.units.valid()) { sRecord.usState = devioValue << msgData.units; break; }
				if (boost::iequals(dataAddress, ADD_BURST) && msgData.burst.valid()) { sRecord.usState = devioValue << msgData.burst; break; }
				if (boost::iequals(dataAddress, ADD_LEAK) && msgData.leak.valid()) { sRecord.usState = devioValue << msgData.leak; break; }
				if (boost::iequals(dataAddress, ADD_REVERSE) && msgData.reverse.valid()) { sRecord.usState = devioValue << msgData.reverse; break; }
				if (boost::iequals(dataAddress, ADD_DRY) && msgData.dry.valid()) { sRecord.usState = devioValue << msgData.dry; break; }
				//Cmi4140
				if (boost::iequals(dataAddress, ADD_UNITS_DESCRIPTION) && msgData.unitsDescription.valid()) { sRecord.usState = devioValue << msgData.unitsDescription; break; }
				if (boost::iequals(dataAddress, ADD_METER_ID) && msgData.meterID.valid()) { sRecord.usState = devioValue << msgData.meterID; break; }
				if (boost::iequals(dataAddress, ADD_METER_ID_HEX) && msgData.sMeterID.valid()) { sRecord.usState = devioValue << msgData.sMeterID; break; }
				if (boost::iequals(dataAddress, ADD_METER_TIME) && msgData.meterTime.valid()) { sRecord.usState = devioValue << msgData.meterTime; break; }
				if (boost::iequals(dataAddress, ADD_CURRENT_METER_TIME) && msgData.currentMeterTime.valid()) { sRecord.usState = devioValue << msgData.currentMeterTime; break; }
				if (boost::iequals(dataAddress, ADD_ENERGY) && msgData.energyConsumption.valid()) { sRecord.usState = devioValue << msgData.energyConsumption; break; }
				if (boost::iequals(dataAddress, ADD_ENERGY_E8) && msgData.energyE8.valid()) { sRecord.usState = devioValue << msgData.energyE8; break; }
				if (boost::iequals(dataAddress, ADD_ENERGY_E9) && msgData.energyE9.valid()) { sRecord.usState = devioValue << msgData.energyE9; break; }
				if (boost::iequals(dataAddress, ADD_COOLING_ENERGY) && msgData.coolingEnergy.valid()) { sRecord.usState = devioValue << msgData.coolingEnergy; break; }
				if (boost::iequals(dataAddress, ADD_HEAT_ENERGY) && msgData.heatEnergy.valid()) { sRecord.usState = devioValue << msgData.heatEnergy; break; }
				if (boost::iequals(dataAddress, ADD_FW_TEMP) && msgData.fwTemp.valid()) { sRecord.usState = devioValue << msgData.fwTemp; break; }
				if (boost::iequals(dataAddress, ADD_RT_TEMP) && msgData.rtTemp.valid()) { sRecord.usState = devioValue << msgData.rtTemp; break; }
				if (boost::iequals(dataAddress, ADD_FLOW) && msgData.flow.valid()) { sRecord.usState = devioValue << msgData.flow; break; }
				if (boost::iequals(dataAddress, ADD_POWER) && msgData.power.valid()) { sRecord.usState = devioValue << msgData.power; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAGS) && msgData.errorFlags.valid()) { sRecord.usState = devioValue << msgData.errorFlags; break;}

				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_1) && msgData.errorFlag1.valid()) { sRecord.usState = devioValue << msgData.errorFlag1; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_2) && msgData.errorFlag2.valid()) { sRecord.usState = devioValue << msgData.errorFlag2; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_3) && msgData.errorFlag3.valid()) { sRecord.usState = devioValue << msgData.errorFlag3; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_4) && msgData.errorFlag4.valid()) { sRecord.usState = devioValue << msgData.errorFlag4; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_5) && msgData.errorFlag5.valid()) { sRecord.usState = devioValue << msgData.errorFlag5; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_6) && msgData.errorFlag6.valid()) { sRecord.usState = devioValue << msgData.errorFlag6; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_7) && msgData.errorFlag7.valid()) { sRecord.usState = devioValue << msgData.errorFlag7; break; }
				if (boost::iequals(dataAddress, ADD_ERROR_FLAG_8) && msgData.errorFlag8.valid()) { sRecord.usState = devioValue << msgData.errorFlag8; break; }

				//OMS LW WM
				if (boost::iequals(dataAddress, ADD_MANUFACTURER_ID) && msgData.manufacturerID.valid()) { sRecord.usState = devioValue << msgData.manufacturerID; break; }
				if (boost::iequals(dataAddress, ADD_VERSION) && msgData.version.valid()) { sRecord.usState = devioValue << msgData.version; break; }
				if (boost::iequals(dataAddress, ADD_DEVICE_TYPE) && msgData.deviceType.valid()) { sRecord.usState = devioValue << msgData.deviceType; break; }
				if (boost::iequals(dataAddress, ADD_ACESS_NO) && msgData.aceessNo.valid()) { sRecord.usState = devioValue << msgData.aceessNo; break; }
				if (boost::iequals(dataAddress, ADD_STATUS) && msgData.status.valid()) { sRecord.usState = devioValue << msgData.status; break; }
				if (boost::iequals(dataAddress, ADD_KEY_VERSION) && msgData.keyVersion.valid()) { sRecord.usState = devioValue << msgData.keyVersion; break; }
				if (boost::iequals(dataAddress, ADD_MESSAGE_COUNTER) && msgData.messageCounter.valid()) { sRecord.usState = devioValue << msgData.messageCounter; break; }
				if (boost::iequals(dataAddress, ADD_MESSAGE_MODULE_CONFIG) && msgData.moduleTypeConfigNumber.valid()) { sRecord.usState = devioValue << msgData.moduleTypeConfigNumber; break; }
				if (boost::iequals(dataAddress, ADD_INFO_WM_FULL) && msgData.infoWaterMeterFull.valid()) { sRecord.usState = devioValue << msgData.infoWaterMeterFull; break; }
				if (boost::iequals(dataAddress, ADD_INFO_COLD_WM) && msgData.InfoColdWaterMeter.valid()) { sRecord.usState = devioValue << msgData.InfoColdWaterMeter; break; }
				if (boost::iequals(dataAddress, ADD_INFO_WM_FULL_AGGRE) && msgData.infoWaterMeterFullAggregated.valid()) { sRecord.usState = devioValue << msgData.infoWaterMeterFullAggregated; break; }
				if (boost::iequals(dataAddress, ADD_NOISE) && msgData.acousticNoise.valid()) { sRecord.usState = devioValue << msgData.acousticNoise; break; }
				if (boost::iequals(dataAddress, ADD_NOISE_LAST_DAY) && msgData.acousticNoiseLastDay.valid()) { sRecord.usState = devioValue << msgData.acousticNoiseLastDay; break; }
				if (boost::iequals(dataAddress, ADD_VOLUME_FLOW_MAX) && msgData.volumeFlowMaximum.valid()) { sRecord.usState = devioValue << msgData.volumeFlowMaximum; break; }
				if (boost::iequals(dataAddress, ADD_VOLUME_FLOW_MIN) && msgData.volumeFlowMinimum.valid()) { sRecord.usState = devioValue << msgData.volumeFlowMinimum; break; }
				if (boost::iequals(dataAddress, ADD_FLOW_TEMP_MIN) && msgData.flowTemperatureMinimum.valid()) { sRecord.usState = devioValue << msgData.flowTemperatureMinimum; break; }
				if (boost::iequals(dataAddress, ADD_FLOW_TEMP_MAX) && msgData.flowTemperatureMaximum.valid()) { sRecord.usState = devioValue << msgData.flowTemperatureMaximum; break; }
				if (boost::iequals(dataAddress, ADD_TAMPER) && msgData.tamper.valid()) { sRecord.usState = devioValue << msgData.tamper; break; }
				if (boost::iequals(dataAddress, ADD_LOW_BATTERY) && msgData.lowBattery.valid()) { sRecord.usState = devioValue << msgData.lowBattery; break; }
				if (boost::iequals(dataAddress, ADD_LOW_TEMP) && msgData.lowAmbientTemperature.valid()) { sRecord.usState = devioValue << msgData.lowAmbientTemperature; break; }
				if (boost::iequals(dataAddress, ADD_HIGH_TEMP) && msgData.highAmbientTemperature.valid()) { sRecord.usState = devioValue << msgData.highAmbientTemperature; break; }
				if (boost::iequals(dataAddress, ADD_FLOW_ABOVEQ4) && msgData.flowAboveQ4.valid()) { sRecord.usState = devioValue << msgData.flowAboveQ4; break; }
				if (boost::iequals(dataAddress, ADD_ULTRASONIC) && msgData.ultrasonicInterruption.valid()) { sRecord.usState = devioValue << msgData.ultrasonicInterruption; break; }
				if (boost::iequals(dataAddress, ADD_NO_CONSUMPTION) && msgData.noConsumption.valid()) { sRecord.usState = devioValue << msgData.noConsumption; break; }
				if (boost::iequals(dataAddress, ADD_HARDWARE_FAILURE) && msgData.hardwareFailure.valid()) { sRecord.usState = devioValue << msgData.hardwareFailure; break; }
				if (boost::iequals(dataAddress, ADD_BATTERY_CAPACITY) && msgData.batteryCapacity.valid()) { sRecord.usState = devioValue << msgData.batteryCapacity; break; }

				if (boost::iequals(dataAddress, ADD_VOLUME) && msgData.periodicVolume.size())
				{
					for (auto it = msgData.periodicVolume.begin(); it != msgData.periodicVolume.end(); ++it)
					{
						sRecord.sTime.ulTimeT = it->first;
						sRecord.usState = devioValue << it->second;
						if (sRecord.usState == DEVIO_OK)
						{
							sRecord.sValue = devioValue.value();
							DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
						}
						sRecord.usState = DEVIO_NO_OK;
					}
					break;
				}
				else if (boost::iequals(dataAddress, ADD_VOLUME) && msgData.volume.valid()) { sRecord.usState = devioValue << msgData.volume; break; }
			} while (false);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
				continue;
			}
		}
	}
}

void DecoderKamstrup::unsolicitedSend(MessageData& msgData,bool realunsoll)
{
	ULONG ulStrLen = 0;
	if (msgData.unitsDescription.valid())
		ulStrLen += (ULONG)(std::string(msgData.unitsDescription).size() * sizeof(USHORT));

	if (msgData.sMeterID.valid())
		ulStrLen += (ULONG)(std::string(msgData.sMeterID).size() * sizeof(USHORT));

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);

	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (msgData.usDataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);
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
	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		for(int usCmp=0; usCmp < msgData.usDataNumber; usCmp++)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			object.usTypeIO = DEVIO_INPUT;
			object.usState = DEVIO_OK;

			bool ok = false;
			for (auto it = msgData.periodicVolume.rbegin(); it != msgData.periodicVolume.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_VOLUME;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicVolume.clear();
				continue;
			}

			if( msgData.SNR.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.SNR;
				object.sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
			}
			else if( msgData.LinkQuality.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.LinkQuality;
				object.sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
			}
			else if( msgData.SeqNumber.valid())
			{
				object.usType = DEVIO_DATA_ULONG;
				object.sValue.ul = msgData.SeqNumber;
				object.sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
			}
			else if( msgData.RSSI.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.RSSI;
				object.sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
			}
			else if( msgData.SignalLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.SignalLevel;
				object.sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
			}
			else if( msgData.fcnt.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.fcnt;
				object.sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
			}
			else if( msgData.Kind.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.Kind;
				object.sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
			}
			else if( msgData.minATemp.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.minATemp;
				object.sTime.ulTimeT = msgData.minATemp.timestamp();
				aucAddress += ADD_MIN_A_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.minATemp.reset();
			}
			else if( msgData.maxATemp.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.maxATemp;
				object.sTime.ulTimeT = msgData.maxATemp.timestamp();
				aucAddress += ADD_MAX_A_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.maxATemp.reset();
			}
			else if( msgData.minWTemp.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.minWTemp;
				object.sTime.ulTimeT = msgData.minWTemp.timestamp();
				aucAddress += ADD_MIN_W_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.minWTemp.reset();
			}
			else if( msgData.batteryLifetime.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.batteryLifetime;
				object.sTime.ulTimeT = msgData.batteryLifetime.timestamp();
				aucAddress += ADD_BATTERY_LIFETIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.batteryLifetime.reset();
			}
			else if( msgData.targetVolume.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.targetVolume;
				object.sTime.ulTimeT = msgData.targetVolume.timestamp();
				aucAddress += ADD_TARGET_VOLUME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.targetVolume.reset();
			}
			else if( msgData.minFlow.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.minFlow;
				object.sTime.ulTimeT = msgData.minFlow.timestamp();
				aucAddress += ADD_MIN_FLOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.minFlow.reset();
			}
			else if( msgData.maxFlow.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.maxFlow;
				object.sTime.ulTimeT = msgData.maxFlow.timestamp();
				aucAddress += ADD_MAX_FLOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.maxFlow.reset();
			}
			else if( msgData.log.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.log;
				object.sTime.ulTimeT = msgData.log.timestamp();
				aucAddress += ADD_TRANS_INTERVAL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.log.reset();
			}
			else if( msgData.units.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.units;
				object.sTime.ulTimeT = msgData.units.timestamp();
				aucAddress += ADD_UNITS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.units.reset();
			}
			else if (msgData.burst.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.burst;
				object.sTime.ulTimeT = msgData.burst.timestamp();
				aucAddress += ADD_BURST;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.burst.reset();
			}
			else if (msgData.leak.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.leak;
				object.sTime.ulTimeT = msgData.leak.timestamp();
				aucAddress += ADD_LEAK;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.leak.reset();
			}
			else if (msgData.reverse.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.reverse;
				object.sTime.ulTimeT = msgData.reverse.timestamp();
				aucAddress += ADD_REVERSE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.reverse.reset();
			}
			else if (msgData.dry.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.dry;
				object.sTime.ulTimeT = msgData.dry.timestamp();
				aucAddress += ADD_DRY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.dry.reset();
			}
			else if (msgData.unitsDescription.valid()) // Cmi4140
			{
				object.usType = DEVIO_DATA_STRING;
				std::string unitsDescription = msgData.unitsDescription;

				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = (USHORT)(unitsDescription.size() * sizeof(USHORT));
				object.sValue.sBuffer.usLength = (USHORT)(unitsDescription.size() * sizeof(USHORT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << unitsDescription;
				object.sTime.ulTimeT = msgData.unitsDescription.timestamp();
				aucAddress += ADD_UNITS_DESCRIPTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.unitsDescription.reset();
			}
			else if (msgData.sMeterID.valid())
			{
				object.usType = DEVIO_DATA_STRING;
				std::string meterID = msgData.sMeterID;

				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLengthMax = (USHORT)(meterID.size() * sizeof(USHORT));
				object.sValue.sBuffer.usLength = (USHORT)(meterID.size() * sizeof(USHORT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << meterID;
				object.sTime.ulTimeT = msgData.sMeterID.timestamp();
				aucAddress += ADD_METER_ID_HEX;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.sMeterID.reset();
			}
			else if (msgData.meterID.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.meterID;
				object.sTime.ulTimeT = msgData.meterID.timestamp();
				aucAddress += ADD_METER_ID;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.meterID.reset();
			}
			else if (msgData.meterTime.valid())
			{
				object.usType = DEVIO_DATA_LONG;
				object.sValue.ul = msgData.meterTime;
				object.sTime.ulTimeT = msgData.meterTime.timestamp();
				aucAddress += ADD_METER_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.meterTime.reset();
			}
			else if (msgData.currentMeterTime.valid())
			{
			object.usType = DEVIO_DATA_LONG;
			object.sValue.ul = msgData.currentMeterTime;
			object.sTime.ulTimeT = msgData.currentMeterTime.timestamp();
			aucAddress += ADD_CURRENT_METER_TIME;
			strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
			msgData.currentMeterTime.reset();
			}
			else if (msgData.energyConsumption.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.energyConsumption;
				object.sTime.ulTimeT = msgData.energyConsumption.timestamp();
				aucAddress += ADD_ENERGY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.energyConsumption.reset();
			}
			else if (msgData.energyE8.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.energyE8;
				object.sTime.ulTimeT = msgData.energyE8.timestamp();
				aucAddress += ADD_ENERGY_E8;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.energyE8.reset();
			}
			else if (msgData.energyE9.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.energyE9;
				object.sTime.ulTimeT = msgData.energyE9.timestamp();
				aucAddress += ADD_ENERGY_E9;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.energyE9.reset();
			}
			else if (msgData.coolingEnergy.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.coolingEnergy;
				object.sTime.ulTimeT = msgData.coolingEnergy.timestamp();
				aucAddress += ADD_COOLING_ENERGY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.coolingEnergy.reset();
			}
			else if (msgData.heatEnergy.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.heatEnergy;
				object.sTime.ulTimeT = msgData.heatEnergy.timestamp();
				aucAddress += ADD_HEAT_ENERGY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.heatEnergy.reset();
			}
			else if (msgData.fwTemp.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.fwTemp;
				object.sTime.ulTimeT = msgData.fwTemp.timestamp();
				aucAddress += ADD_FW_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fwTemp.reset();
			}
			else if (msgData.rtTemp.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.rtTemp;
				object.sTime.ulTimeT = msgData.rtTemp.timestamp();
				aucAddress += ADD_RT_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.rtTemp.reset();
			}
			else if (msgData.flow.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.flow;
				object.sTime.ulTimeT = msgData.flow.timestamp();
				aucAddress += ADD_FLOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.flow.reset();
			}
			else if (msgData.power.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.power;
				object.sTime.ulTimeT = msgData.power.timestamp();
				aucAddress += ADD_POWER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.power.reset();
			}
			else if (msgData.volume.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.volume;
				object.sTime.ulTimeT = msgData.volume.timestamp();
				aucAddress += ADD_VOLUME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.volume.reset();
			}
			else if (msgData.errorFlags.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.errorFlags;
				object.sTime.ulTimeT = msgData.errorFlags.timestamp();
				aucAddress += ADD_ERROR_FLAGS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlags.reset();
			}
			else if (msgData.errorFlag1.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag1;
				object.sTime.ulTimeT = msgData.errorFlag1.timestamp();
				aucAddress += ADD_ERROR_FLAG_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag1.reset();
			}
			else if (msgData.errorFlag2.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag2;
				object.sTime.ulTimeT = msgData.errorFlag2.timestamp();
				aucAddress += ADD_ERROR_FLAG_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag2.reset();
			}
			else if (msgData.errorFlag3.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag3;
				object.sTime.ulTimeT = msgData.errorFlag3.timestamp();
				aucAddress += ADD_ERROR_FLAG_3;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag3.reset();
			}
			else if (msgData.errorFlag4.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag4;
				object.sTime.ulTimeT = msgData.errorFlag4.timestamp();
				aucAddress += ADD_ERROR_FLAG_4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag4.reset();
			}
			else if (msgData.errorFlag5.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag5;
				object.sTime.ulTimeT = msgData.errorFlag5.timestamp();
				aucAddress += ADD_ERROR_FLAG_5;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag5.reset();
			}
			else if (msgData.errorFlag6.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag6;
				object.sTime.ulTimeT = msgData.errorFlag6.timestamp();
				aucAddress += ADD_ERROR_FLAG_6;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag6.reset();
			}
			else if (msgData.errorFlag7.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag7;
				object.sTime.ulTimeT = msgData.errorFlag7.timestamp();
				aucAddress += ADD_ERROR_FLAG_7;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag7.reset();
			}
			else if (msgData.errorFlag8.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.errorFlag8;
				object.sTime.ulTimeT = msgData.errorFlag8.timestamp();
				aucAddress += ADD_ERROR_FLAG_8;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.errorFlag8.reset();
			}
			else if (msgData.manufacturerID.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.manufacturerID;
				object.sTime.ulTimeT = msgData.manufacturerID.timestamp();
				aucAddress += ADD_MANUFACTURER_ID;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.manufacturerID.reset();
			}
			else if (msgData.version.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.version;
				object.sTime.ulTimeT = msgData.version.timestamp();
				aucAddress += ADD_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.version.reset();
			}
			else if (msgData.deviceType.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.deviceType;
				object.sTime.ulTimeT = msgData.deviceType.timestamp();
				aucAddress += ADD_DEVICE_TYPE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.deviceType.reset();
			}
			else if (msgData.aceessNo.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.aceessNo;
				object.sTime.ulTimeT = msgData.aceessNo.timestamp();
				aucAddress += ADD_ACESS_NO;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.aceessNo.reset();
			}
			else if (msgData.status.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.status;
				object.sTime.ulTimeT = msgData.status.timestamp();
				aucAddress += ADD_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.status.reset();
			}
			else if (msgData.keyVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.keyVersion;
				object.sTime.ulTimeT = msgData.keyVersion.timestamp();
				aucAddress += ADD_KEY_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.keyVersion.reset();
			}
			else if (msgData.messageCounter.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.messageCounter;
				object.sTime.ulTimeT = msgData.messageCounter.timestamp();
				aucAddress += ADD_MESSAGE_COUNTER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.messageCounter.reset();
			}
			else if (msgData.moduleTypeConfigNumber.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				object.sValue.ui = msgData.moduleTypeConfigNumber;
				object.sTime.ulTimeT = msgData.moduleTypeConfigNumber.timestamp();
				aucAddress += ADD_MESSAGE_MODULE_CONFIG;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.moduleTypeConfigNumber.reset();
			}
			else if (msgData.infoWaterMeterFull.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.infoWaterMeterFull;
				object.sTime.ulTimeT = msgData.infoWaterMeterFull.timestamp();
				aucAddress += ADD_INFO_WM_FULL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.infoWaterMeterFull.reset();
			}
			else if (msgData.InfoColdWaterMeter.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.InfoColdWaterMeter;
				object.sTime.ulTimeT = msgData.InfoColdWaterMeter.timestamp();
				aucAddress += ADD_INFO_COLD_WM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.InfoColdWaterMeter.reset();
			}
			else if (msgData.infoWaterMeterFullAggregated.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.infoWaterMeterFullAggregated;
				object.sTime.ulTimeT = msgData.infoWaterMeterFullAggregated.timestamp();
				aucAddress += ADD_INFO_WM_FULL_AGGRE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.infoWaterMeterFullAggregated.reset();
			}
			else if (msgData.acousticNoise.valid())
			{
				object.usType = DEVIO_DATA_ULONG;
				object.sValue.ull = msgData.acousticNoise;
				object.sTime.ulTimeT = msgData.acousticNoise.timestamp();
				aucAddress += ADD_NOISE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.acousticNoise.reset();
			}
			else if (msgData.acousticNoiseLastDay.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.acousticNoiseLastDay;
				object.sTime.ulTimeT = msgData.acousticNoiseLastDay.timestamp();
				aucAddress += ADD_NOISE_LAST_DAY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.acousticNoiseLastDay.reset();
			}
			else if (msgData.volumeFlowMaximum.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.volumeFlowMaximum;
				object.sTime.ulTimeT = msgData.volumeFlowMaximum.timestamp();
				aucAddress += ADD_VOLUME_FLOW_MAX;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.volumeFlowMaximum.reset();
			}
			else if (msgData.volumeFlowMinimum.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.volumeFlowMinimum;
				object.sTime.ulTimeT = msgData.volumeFlowMinimum.timestamp();
				aucAddress += ADD_VOLUME_FLOW_MIN;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.volumeFlowMinimum.reset();
			}
			else if (msgData.flowTemperatureMinimum.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.flowTemperatureMinimum;
				object.sTime.ulTimeT = msgData.flowTemperatureMinimum.timestamp();
				aucAddress += ADD_FLOW_TEMP_MIN;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.flowTemperatureMinimum.reset();
			}
			else if (msgData.flowTemperatureMaximum.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.flowTemperatureMaximum;
				object.sTime.ulTimeT = msgData.flowTemperatureMaximum.timestamp();
				aucAddress += ADD_FLOW_TEMP_MAX;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.flowTemperatureMaximum.reset();
			}
			else if (msgData.tamper.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.tamper;
				object.sTime.ulTimeT = msgData.tamper.timestamp();
				aucAddress += ADD_TAMPER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.tamper.reset();
			}
			else if (msgData.lowBattery.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.lowBattery;
				object.sTime.ulTimeT = msgData.lowBattery.timestamp();
				aucAddress += ADD_LOW_BATTERY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.lowBattery.reset();
			}
			else if (msgData.lowAmbientTemperature.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.lowAmbientTemperature;
				object.sTime.ulTimeT = msgData.lowAmbientTemperature.timestamp();
				aucAddress += ADD_LOW_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.lowAmbientTemperature.reset();
			}
			else if (msgData.highAmbientTemperature.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.highAmbientTemperature;
				object.sTime.ulTimeT = msgData.highAmbientTemperature.timestamp();
				aucAddress += ADD_HIGH_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.highAmbientTemperature.reset();
			}
			else if (msgData.flowAboveQ4.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.flowAboveQ4;
				object.sTime.ulTimeT = msgData.flowAboveQ4.timestamp();
				aucAddress += ADD_FLOW_ABOVEQ4;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.flowAboveQ4.reset();
			}
			else if (msgData.ultrasonicInterruption.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.ultrasonicInterruption;
				object.sTime.ulTimeT = msgData.ultrasonicInterruption.timestamp();
				aucAddress += ADD_ULTRASONIC;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ultrasonicInterruption.reset();
			}
			else if (msgData.noConsumption.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.noConsumption;
				object.sTime.ulTimeT = msgData.noConsumption.timestamp();
				aucAddress += ADD_NO_CONSUMPTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.noConsumption.reset();
			}
			else if (msgData.hardwareFailure.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.hardwareFailure;
				object.sTime.ulTimeT = msgData.hardwareFailure.timestamp();
				aucAddress += ADD_HARDWARE_FAILURE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.hardwareFailure.reset();
			}
			else if (msgData.batteryCapacity.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.batteryCapacity;
				object.sTime.ulTimeT = msgData.batteryCapacity.timestamp();
				aucAddress += ADD_BATTERY_CAPACITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.batteryCapacity.reset();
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
void DecoderKamstrup::SendUnsollData(std::string parameter)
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

#define SET_HISTORICAL_RECORD_DV(address, value, timestamp)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = value; \
		devioHistoRecord.sTime.ulTimeT = timestamp; \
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

	if( lastValidMsgData.SNR.valid()) SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	if( lastValidMsgData.LinkQuality.valid()) SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	if( lastValidMsgData.SeqNumber.valid()) SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	if( lastValidMsgData.RSSI.valid()) SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	if( lastValidMsgData.SignalLevel.valid()) SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	if( lastValidMsgData.fcnt.valid()) SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	if( lastValidMsgData.Kind.valid()) SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);
	if( lastValidMsgData.minATemp.valid()) SET_HISTORICAL_RECORD(ADD_MIN_A_TEMP, DEVIO_DATA_USHORT, minATemp);
	if( lastValidMsgData.maxATemp.valid()) SET_HISTORICAL_RECORD(ADD_MAX_A_TEMP, DEVIO_DATA_USHORT, maxATemp);
	if( lastValidMsgData.minWTemp.valid()) SET_HISTORICAL_RECORD(ADD_MIN_W_TEMP, DEVIO_DATA_USHORT, minWTemp);
	if( lastValidMsgData.batteryLifetime.valid()) SET_HISTORICAL_RECORD(ADD_BATTERY_LIFETIME, DEVIO_DATA_USHORT, batteryLifetime);
	if( lastValidMsgData.targetVolume.valid()) SET_HISTORICAL_RECORD_D(ADD_TARGET_VOLUME, targetVolume);
	if( lastValidMsgData.minFlow.valid()) SET_HISTORICAL_RECORD_D(ADD_MIN_FLOW, minFlow);
	if( lastValidMsgData.maxFlow.valid()) SET_HISTORICAL_RECORD_D(ADD_MAX_FLOW, maxFlow);
	if( lastValidMsgData.log.valid()) SET_HISTORICAL_RECORD(ADD_TRANS_INTERVAL, DEVIO_DATA_BOOL, log);
	if( lastValidMsgData.units.valid()) SET_HISTORICAL_RECORD(ADD_UNITS, DEVIO_DATA_BYTE, units);
	if( lastValidMsgData.burst.valid()) SET_HISTORICAL_RECORD(ADD_BURST, DEVIO_DATA_BOOL, burst);
	if( lastValidMsgData.leak.valid()) SET_HISTORICAL_RECORD(ADD_LEAK, DEVIO_DATA_BOOL, leak);
	if( lastValidMsgData.reverse.valid()) SET_HISTORICAL_RECORD(ADD_REVERSE, DEVIO_DATA_BOOL, reverse);
	if( lastValidMsgData.dry.valid()) SET_HISTORICAL_RECORD(ADD_DRY, DEVIO_DATA_BOOL, dry);
	// Cmi4140
	if( lastValidMsgData.unitsDescription.valid()) SET_HISTORICAL_RECORD_S(ADD_UNITS_DESCRIPTION, unitsDescription);
	if (lastValidMsgData.meterID.valid()) SET_HISTORICAL_RECORD(ADD_METER_ID, DEVIO_DATA_UINT, meterID);
	if (lastValidMsgData.sMeterID.valid()) SET_HISTORICAL_RECORD_S(ADD_METER_ID_HEX, sMeterID);
	if (lastValidMsgData.meterTime.valid()) SET_HISTORICAL_RECORD(ADD_METER_TIME, DEVIO_DATA_ULONG, meterTime);
	if (lastValidMsgData.currentMeterTime.valid()) SET_HISTORICAL_RECORD(ADD_CURRENT_METER_TIME, DEVIO_DATA_ULONG, currentMeterTime);
	if (lastValidMsgData.energyConsumption.valid()) SET_HISTORICAL_RECORD(ADD_ENERGY, DEVIO_DATA_DOUBLE, energyConsumption);
	if (lastValidMsgData.energyE8 .valid()) SET_HISTORICAL_RECORD(ADD_ENERGY_E8, DEVIO_DATA_DOUBLE, energyE8);
	if (lastValidMsgData.energyE9.valid()) SET_HISTORICAL_RECORD(ADD_ENERGY_E8, DEVIO_DATA_DOUBLE, energyE9);
	if (lastValidMsgData.coolingEnergy.valid()) SET_HISTORICAL_RECORD(ADD_COOLING_ENERGY, DEVIO_DATA_DOUBLE, coolingEnergy);
	if (lastValidMsgData.heatEnergy.valid()) SET_HISTORICAL_RECORD(ADD_HEAT_ENERGY, DEVIO_DATA_DOUBLE, heatEnergy);
	if (lastValidMsgData.fwTemp.valid()) SET_HISTORICAL_RECORD(ADD_FW_TEMP, DEVIO_DATA_DOUBLE, fwTemp);
	if (lastValidMsgData.rtTemp.valid()) SET_HISTORICAL_RECORD(ADD_RT_TEMP, DEVIO_DATA_DOUBLE, rtTemp);
	if (lastValidMsgData.flow.valid()) SET_HISTORICAL_RECORD(ADD_FLOW, DEVIO_DATA_DOUBLE, flow);
	if (lastValidMsgData.power.valid()) SET_HISTORICAL_RECORD(ADD_POWER, DEVIO_DATA_DOUBLE, power);
	if (lastValidMsgData.volume.valid()) SET_HISTORICAL_RECORD(ADD_VOLUME, DEVIO_DATA_DOUBLE, volume);
	if (lastValidMsgData.errorFlags.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAGS, DEVIO_DATA_UINT, errorFlags);

	if (lastValidMsgData.errorFlag1.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_1, DEVIO_DATA_BYTE, errorFlag1);
	if (lastValidMsgData.errorFlag2.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_2, DEVIO_DATA_BYTE, errorFlag2);
	if (lastValidMsgData.errorFlag3.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_3, DEVIO_DATA_BYTE, errorFlag3);
	if (lastValidMsgData.errorFlag4.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_4, DEVIO_DATA_BYTE, errorFlag4);
	if (lastValidMsgData.errorFlag5.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_5, DEVIO_DATA_BYTE, errorFlag5);
	if (lastValidMsgData.errorFlag6.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_6, DEVIO_DATA_BYTE, errorFlag6);
	if (lastValidMsgData.errorFlag7.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_7, DEVIO_DATA_BYTE, errorFlag7);
	if (lastValidMsgData.errorFlag8.valid()) SET_HISTORICAL_RECORD(ADD_ERROR_FLAG_8, DEVIO_DATA_BYTE, errorFlag8);

	if (lastValidMsgData.manufacturerID.valid()) SET_HISTORICAL_RECORD(ADD_MANUFACTURER_ID, DEVIO_DATA_USHORT, manufacturerID);
	if (lastValidMsgData.version.valid()) SET_HISTORICAL_RECORD(ADD_VERSION, DEVIO_DATA_BYTE, version);
	if (lastValidMsgData.deviceType.valid()) SET_HISTORICAL_RECORD(ADD_DEVICE_TYPE, DEVIO_DATA_BYTE, deviceType);
	if (lastValidMsgData.aceessNo.valid()) SET_HISTORICAL_RECORD(ADD_ACESS_NO, DEVIO_DATA_BYTE, aceessNo);
	if (lastValidMsgData.status.valid()) SET_HISTORICAL_RECORD(ADD_STATUS, DEVIO_DATA_BYTE, status);
	if (lastValidMsgData.keyVersion.valid()) SET_HISTORICAL_RECORD(ADD_KEY_VERSION, DEVIO_DATA_BYTE, keyVersion);
	if (lastValidMsgData.messageCounter.valid()) SET_HISTORICAL_RECORD(ADD_MESSAGE_COUNTER, DEVIO_DATA_UINT, messageCounter);
	if (lastValidMsgData.moduleTypeConfigNumber.valid()) SET_HISTORICAL_RECORD(ADD_MESSAGE_MODULE_CONFIG, DEVIO_DATA_UINT, moduleTypeConfigNumber);

	if (lastValidMsgData.infoWaterMeterFull.valid()) SET_HISTORICAL_RECORD(ADD_INFO_WM_FULL, DEVIO_DATA_USHORT, infoWaterMeterFull);
	if (lastValidMsgData.InfoColdWaterMeter.valid()) SET_HISTORICAL_RECORD(ADD_INFO_COLD_WM, DEVIO_DATA_USHORT, InfoColdWaterMeter);
	if (lastValidMsgData.infoWaterMeterFullAggregated.valid()) SET_HISTORICAL_RECORD(ADD_INFO_WM_FULL_AGGRE, DEVIO_DATA_USHORT, infoWaterMeterFullAggregated);
	if (lastValidMsgData.acousticNoise.valid()) SET_HISTORICAL_RECORD(ADD_NOISE, DEVIO_DATA_ULONG, acousticNoise);
	if (lastValidMsgData.acousticNoiseLastDay.valid()) SET_HISTORICAL_RECORD(ADD_NOISE_LAST_DAY, DEVIO_DATA_USHORT, acousticNoiseLastDay);
	if (lastValidMsgData.volumeFlowMaximum.valid()) SET_HISTORICAL_RECORD(ADD_VOLUME_FLOW_MAX, DEVIO_DATA_DOUBLE, volumeFlowMaximum);
	if (lastValidMsgData.volumeFlowMinimum.valid()) SET_HISTORICAL_RECORD(ADD_VOLUME_FLOW_MIN, DEVIO_DATA_DOUBLE, volumeFlowMinimum);
	if (lastValidMsgData.flowTemperatureMinimum.valid()) SET_HISTORICAL_RECORD(ADD_FLOW_TEMP_MIN, DEVIO_DATA_DOUBLE, flowTemperatureMinimum);
	if (lastValidMsgData.flowTemperatureMaximum.valid()) SET_HISTORICAL_RECORD(ADD_FLOW_TEMP_MAX, DEVIO_DATA_DOUBLE, flowTemperatureMaximum);
	if (lastValidMsgData.tamper.valid()) SET_HISTORICAL_RECORD(ADD_TAMPER, DEVIO_DATA_BOOL, tamper);
	if (lastValidMsgData.lowBattery.valid()) SET_HISTORICAL_RECORD(ADD_LOW_BATTERY, DEVIO_DATA_BOOL, lowBattery);
	if (lastValidMsgData.lowAmbientTemperature.valid()) SET_HISTORICAL_RECORD(ADD_LOW_TEMP, DEVIO_DATA_BOOL, lowAmbientTemperature);
	if (lastValidMsgData.highAmbientTemperature.valid()) SET_HISTORICAL_RECORD(ADD_HIGH_TEMP, DEVIO_DATA_BOOL, highAmbientTemperature);
	if (lastValidMsgData.flowAboveQ4.valid()) SET_HISTORICAL_RECORD(ADD_FLOW_ABOVEQ4, DEVIO_DATA_BOOL, flowAboveQ4);
	if (lastValidMsgData.ultrasonicInterruption.valid()) SET_HISTORICAL_RECORD(ADD_ULTRASONIC, DEVIO_DATA_BOOL, ultrasonicInterruption);
	if (lastValidMsgData.noConsumption.valid()) SET_HISTORICAL_RECORD(ADD_NO_CONSUMPTION, DEVIO_DATA_BOOL, noConsumption);
	if (lastValidMsgData.hardwareFailure.valid()) SET_HISTORICAL_RECORD(ADD_HARDWARE_FAILURE, DEVIO_DATA_BOOL, hardwareFailure);
	if (lastValidMsgData.batteryCapacity.valid()) SET_HISTORICAL_RECORD(ADD_BATTERY_CAPACITY, DEVIO_DATA_USHORT, batteryCapacity);

	for (auto it = lastValidMsgData.periodicVolume.begin(); it != lastValidMsgData.periodicVolume.end(); ++it)
	{
		memset(&devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress));
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_VOLUME;
		itemDataAddress.copy((PSTR)devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord(m_historicalHandle, devioHistoRecord);
		devioHistoRecord.usState = DEVIO_OK;
	}
}

void DecoderKamstrup::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KIND, DEVIO_DATA_USHORT, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
	if (!boost::iequals(m_model, MODEL_KAMSTRUP_OMS_LORAWAN_WATER_METER))
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_UNITS, DEVIO_DATA_BYTE, isFr ? "Unites" : "Units", "", Model, deviceID, "", "", OneDevice);
	}

	if (boost::iequals(m_model, MODEL_KAMSTRUP_CMI4140))
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_UNITS_DESCRIPTION, DEVIO_DATA_STRING, isFr ? "DescriptionUnites" : "UnitsDescription", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_METER_ID, DEVIO_DATA_UINT, isFr ? "IdCompteur" : "MeterID", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_METER_ID_HEX, DEVIO_DATA_STRING, isFr ? "IdCompteur HEX" : "MeterID-HEX", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_METER_TIME, DEVIO_DATA_ULONG, isFr ? "HeureCompteur" : "MeterTime", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_CURRENT_METER_TIME, DEVIO_DATA_ULONG, isFr ? "HeureCompteurActuelle" : "CurrentMeterTime", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENERGY, DEVIO_DATA_DOUBLE, isFr ? "Energie" : "Energy", "", Model, deviceID, "", "kW/h", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENERGY_E8, DEVIO_DATA_DOUBLE, isFr ? "EnergieE8" : "EnergyE8", "", Model, deviceID, "", "m3*degC", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ENERGY_E9, DEVIO_DATA_DOUBLE, isFr ? "EnergieE9" : "EnergyE9", "", Model, deviceID, "", "m3*degC", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_COOLING_ENERGY, DEVIO_DATA_DOUBLE, isFr ? "EnergieFroid" : "CoolingEnergy", "", Model, deviceID, "", "kW/h", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HEAT_ENERGY, DEVIO_DATA_DOUBLE, isFr ? "EnergieThermique" : "HeatEnergy", "", Model, deviceID, "", "kW/h", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FW_TEMP, DEVIO_DATA_DOUBLE, isFr ? "TemperatureAller" : "ForwardTemperature", "", Model, deviceID, "", "degC", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_RT_TEMP, DEVIO_DATA_DOUBLE, isFr ? "TemperatureRetour" : "ReturnTemperature", "", Model, deviceID, "", "degC", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FLOW, DEVIO_DATA_DOUBLE, isFr ? "Debit" : "Flow", "", Model, deviceID, "", "m3/h", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_POWER, DEVIO_DATA_DOUBLE, isFr ? "Puissance" : "Power", "", Model, deviceID, "", "W", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VOLUME, DEVIO_DATA_DOUBLE, isFr ? "Volume" : "Volume", "", Model, deviceID, "", "m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAGS, DEVIO_DATA_UINT, isFr ? "CodesErreurs" : "ErrorFlags", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_1, DEVIO_DATA_BYTE, isFr ? "CodeErreur1" : "ErrorFlag1", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_2, DEVIO_DATA_BYTE, isFr ? "CodeErreur2" : "ErrorFlag2", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_3, DEVIO_DATA_BYTE, isFr ? "CodeErreur3" : "ErrorFlag3", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_4, DEVIO_DATA_BYTE, isFr ? "CodeErreur4" : "ErrorFlag4", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_5, DEVIO_DATA_BYTE, isFr ? "CodeErreur5" : "ErrorFlag5", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_6, DEVIO_DATA_BYTE, isFr ? "CodeErreur6" : "ErrorFlag6", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_7, DEVIO_DATA_BYTE, isFr ? "CodeErreur7" : "ErrorFlag7", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ERROR_FLAG_8, DEVIO_DATA_BYTE, isFr ? "CodeErreur8" : "ErrorFlag8", "", Model, deviceID, "", "", OneDevice);
		return;
	}

	if (boost::iequals(m_model, MODEL_KAMSTRUP_OMS_LORAWAN_WATER_METER))
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_METER_ID, DEVIO_DATA_UINT, isFr ? "IdCompteur" : "MeterID", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MANUFACTURER_ID, DEVIO_DATA_USHORT, isFr ? "IdFabricant" : "ManufacturerID", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VERSION, DEVIO_DATA_BYTE, isFr ? "Version" : "version", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DEVICE_TYPE, DEVIO_DATA_BYTE, isFr ? "TypeDevice" : "DeviceType", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ACESS_NO, DEVIO_DATA_BYTE, isFr ? "NumAcces" : "AcessNO", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_STATUS, DEVIO_DATA_BYTE, isFr ? "Statut" : "Status", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_KEY_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionCle" : "KeyVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MESSAGE_COUNTER, DEVIO_DATA_UINT, isFr ? "CompteurMessages" : "MessageCounter", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MESSAGE_MODULE_CONFIG, DEVIO_DATA_UINT, isFr ? "TypeModuleNumConfig" : "ModuleTypeConfigNumber", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VOLUME, DEVIO_DATA_DOUBLE, isFr ? "Volume" : "Volume", "", Model, deviceID, "", "m3", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_METER_TIME, DEVIO_DATA_ULONG, isFr ? "HeureCompteur" : "MeterTime", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TRANS_INTERVAL, DEVIO_DATA_BOOL, isFr ? "Intervalle transmission" : "Transmission interval", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INFO_WM_FULL, DEVIO_DATA_USHORT, isFr ? "InfoCompteurEeau":"InfoWaterMeterFull", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INFO_COLD_WM, DEVIO_DATA_USHORT, isFr ? "InfoCompteurEauFroide" : "InfoColdWaterMeter", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_INFO_WM_FULL_AGGRE, DEVIO_DATA_USHORT, isFr ? "InfoCompteurEauAgrege" : "InfoWaterMeterFullAggregated", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NOISE, DEVIO_DATA_ULONG, isFr ? "BruitAcoustique" : "AcousticNoise", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NOISE_LAST_DAY, DEVIO_DATA_USHORT, isFr ? "BruitAcoustiqueDernierJ" : "AcousticNoiseLastDay", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VOLUME_FLOW_MAX, DEVIO_DATA_DOUBLE, isFr ? "DebitVolumiqueMax" : "VolumeFlowMaximum", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_VOLUME_FLOW_MIN, DEVIO_DATA_DOUBLE, isFr ? "DebitVolumiqueMin" : "VolumeFlowMinimum", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FLOW_TEMP_MIN, DEVIO_DATA_DOUBLE, isFr ? "TempMinDebit" : "FlowTempMin", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FLOW_TEMP_MAX, DEVIO_DATA_DOUBLE, isFr ? "TempMaxDebit" : "FlowTempMax", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BURST, DEVIO_DATA_BOOL, isFr ? "Rafale" : "Burst", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LEAK, DEVIO_DATA_BOOL, isFr ? "Fuite" : "Leak", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVERSE, DEVIO_DATA_BOOL, isFr ? "Sens inverse" : "Reverse", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DRY, DEVIO_DATA_BOOL, isFr ? "Sec" : "Dry", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TAMPER, DEVIO_DATA_BOOL, isFr ? "Alterer" : "Tamper", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LOW_BATTERY, DEVIO_DATA_BOOL, isFr ? "BatterieFaible" : "LowBattery", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LOW_TEMP, DEVIO_DATA_BOOL, isFr ? "BasseTemperature" : "LowTemp", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HIGH_TEMP, DEVIO_DATA_BOOL, isFr ? "HauteTemperature" : "HighTemp", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_FLOW_ABOVEQ4, DEVIO_DATA_BOOL, isFr ? "FluxAuDessusQ4" : "flowAboveQ4", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_ULTRASONIC, DEVIO_DATA_BOOL, isFr ? "Ultrasonique" : "Ultrasonic", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NO_CONSUMPTION, DEVIO_DATA_BOOL, isFr ? "AucuneConsommation" : "NoConsumption", "", Model, deviceID, "inactive", "active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_HARDWARE_FAILURE, DEVIO_DATA_BOOL, isFr ? "PanneMaterielle" : "HardwareFailure", "", Model, deviceID, "inactive", "active", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_LIFETIME, DEVIO_DATA_USHORT, isFr ? "DureeBatterie" : "Batterylifetime", "", Model, deviceID, "", "Month", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_CAPACITY, DEVIO_DATA_USHORT, isFr ? "CapaciteBatterie" : "BatteryCapacity", "", Model, deviceID, "", "", OneDevice);

		return;
	}
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_TRANS_INTERVAL,	DEVIO_DATA_BOOL, isFr?"Intervalle transmission":"Transmission interval", "", Model, deviceID, "", "", OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BATTERY_LIFETIME, DEVIO_DATA_USHORT, isFr?"Duree batterie":"Battery lifetime", "", Model, deviceID, "", "Month", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MIN_A_TEMP,		DEVIO_DATA_USHORT, isFr?"Temperature ambiante min":"Min ambient temperature", "",Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAX_A_TEMP,		DEVIO_DATA_USHORT, isFr?"Temperature ambiante max":"Max ambient temperature", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MIN_W_TEMP,		DEVIO_DATA_USHORT, isFr?"Temperature eau min":"Min water temperature", "", Model, deviceID, "", "", OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo ,ADD_TARGET_VOLUME,	DEVIO_DATA_DOUBLE, isFr?"Volume":"Target volume ", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo ,ADD_MIN_FLOW,			DEVIO_DATA_DOUBLE, isFr?"Debit min":"Min flow", "", Model, deviceID, "", "", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_MAX_FLOW,			DEVIO_DATA_DOUBLE, isFr?"Debit max":"Max flow", "", Model, deviceID, "", "", OneDevice);

	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_BURST, DEVIO_DATA_BOOL, isFr ? "Rafale" : "Burst", "", Model, deviceID, "inactive", "active", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_LEAK, DEVIO_DATA_BOOL, isFr ? "Fuite" : "Leak", "", Model, deviceID, "inactive", "active", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_REVERSE, DEVIO_DATA_BOOL, isFr ? "Sens inverse" : "Reverse", "", Model, deviceID, "inactive", "active", OneDevice);
	DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_DRY, DEVIO_DATA_BOOL, isFr ? "Sec" : "Dry", "", Model, deviceID, "inactive", "active", OneDevice);
}
}}