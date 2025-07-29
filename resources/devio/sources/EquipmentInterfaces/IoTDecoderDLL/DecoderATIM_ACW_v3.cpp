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

#include "DecoderATIM_ACW_v3.h"
#include "ATIM.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>

#include <boost/assign.hpp>

namespace DevIO { namespace IoT {

const std::map<unsigned short, std::string> DecoderATIM_ACW_v3::m_errorMessageMap = boost::assign::map_list_of<unsigned short, std::string>(0x81, "ERR_UNKNOWN")
	(0x82, "ERR_BUF_SMALLER")
	(0x83, "ERR_DEPTH_HISTORIC_OUT_OF_RANGE")
	(0x84, "ERR_NB_SAMPLE_OUT_OF_RANGE")
	(0x85, "ERR_NWAY_OUT_OF_RANGE")
	(0x86, "ERR_TYPEWAY_OUT_OF_RANGE")
	(0x87, "ERR_SAMPLING_PERIOD")
	(0x88, "ERR_SUBTASK_END")
	(0x89, "ERR_NULL_POINTER")
	(0x8A, "ERR_BATTERY_LEVEL_DEAD")
	(0x8B, "ERR_EEPROM")
	(0x8C, "ERR_ROM")
	(0x8D, "ERR_RAM")
	(0x8E, "ERR_ARM_INIT_FAIL")
	(0x8F, "ERR_ARM_BUSY")
	(0x90, "ERR_ARM_BRIDGE_ENABLE")
	(0x91, "ERR_RADIO_QUEUE_FULL")
	(0x92, "ERR_CFG_BOX_INIT_FAIL")
	(0x93, "ERR_KEEP_ALIVE_PERIOD")
	(0x94, "ERR_ENTER_DEEP_SLEEP")
	(0x95, "ERR_BATTERY_LEVEL_LOW")
	(0x96, "ERR_ARM_TRANSMISSION")
	(0x97, "ERR_ARM_PAYLOAD_BIGGER")
	(0x98, "ERR_RADIO_PAIRING_TIMEOUT")
	(0x99, "ERR_SENSORS_TIMEOUT")
	(0x9A, "ERR_SENSOR_STOP")
	(0x9B, "ERR_SENSORS_FAIL")
	(0x9C, "ERR_BOX_OPENED")
	(0x9D, "ERR_BOX_CLOSED");

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)
#define COPY_FIELD_RESP(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usResponseNumber += 1; f = msgData.f ; } } while(0)

void DecoderATIM_ACW_v3::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	COPY_FIELD(SNR);
	COPY_FIELD(RSSI);
	COPY_FIELD(DownlinkAllowed);
	COPY_FIELD(Kind);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(fcnt);
	// generique data
	COPY_FIELD(bTmp);
	COPY_FIELD(bMeasureFrame);
	COPY_FIELD(bNewGeneration);
	// measurement frame data
	COPY_FIELD(samplesNbr);
	COPY_FIELD(historyDepth);
	COPY_FIELD(transmissionPriod);
	// keep alive data
	COPY_FIELD(VoltageTx);
	COPY_FIELD(VoltageIdle);
	// mr4 specific frame
	COPY_FIELD(wirecut);
	COPY_FIELD(wirecutCurrentState);
	// Response frames
	COPY_FIELD_RESP(iRespParam);
	COPY_FIELD_RESP(iRespDefaultSetting);
	COPY_FIELD_RESP(iRespWrongFrame);
	COPY_FIELD_RESP(byRespACWType);
	COPY_FIELD_RESP(byRespARMType);
	COPY_FIELD_RESP(usRespACWVersion);
	COPY_FIELD_RESP(usRespARMVersion);
	COPY_FIELD_RESP(ulRespARMID);
	COPY_FIELD_RESP(ulParamDate);
	COPY_FIELD_RESP(byParamKeepAlive);
	// error&alarm frame data
	COPY_FIELD(messageLength);
	COPY_FIELD(messageIndex);
	//COPY_FIELD(messageText);
	COPY_FIELD(codeError);
	COPY_FIELD(highThresholdIndex1);
	COPY_FIELD(highThresholdIndex2);
	COPY_FIELD(highThresholdIndex3);
	COPY_FIELD(highThresholdIndex4);
	COPY_FIELD(lowThresholdIndex1);
	COPY_FIELD(lowThresholdIndex2);
	COPY_FIELD(lowThresholdIndex3);
	COPY_FIELD(lowThresholdIndex4);
	COPY_FIELD(highThresholdTemp);
	COPY_FIELD(highThresholdTemp2);
	COPY_FIELD(highThresholdVOC);
	COPY_FIELD(highThresholdHR);
	COPY_FIELD(highThresholdCO2);
	COPY_FIELD(lowThresholdTemp);
	COPY_FIELD(lowThresholdTemp2);
	COPY_FIELD(lowThresholdVOC);
	COPY_FIELD(lowThresholdHR);
	COPY_FIELD(lowThresholdCO2);

	COPY_FIELD(alarmTOR1);
	COPY_FIELD(alarmTOR2);
	COPY_FIELD(alarmTOR3);
	COPY_FIELD(alarmTOR4);

	bool periodicDone = false;
	for (PeriodicDataMapTOR::const_iterator it = msgData.periodicTOR1.begin(); it != msgData.periodicTOR1.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTOR1[it->first]) )
		{
			if( !periodicDone && !periodicTOR1[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTOR1[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapTOR::const_iterator it = msgData.periodicTOR2.begin(); it != msgData.periodicTOR2.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTOR2[it->first]) )
		{
			if( !periodicDone && !periodicTOR2[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTOR2[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapTOR::const_iterator it = msgData.periodicTOR3.begin(); it != msgData.periodicTOR3.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTOR3[it->first]) )
		{
			if( !periodicDone && !periodicTOR3[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTOR3[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapTOR::const_iterator it = msgData.periodicTOR4.begin(); it != msgData.periodicTOR4.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTOR4[it->first]) )
		{
			if( !periodicDone && !periodicTOR4[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTOR4[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCounter::const_iterator it = msgData.periodicCounter1.begin(); it != msgData.periodicCounter1.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCounter1[it->first]) )
		{
			if( !periodicDone && !periodicCounter1[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCounter1[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCounter::const_iterator it = msgData.periodicCounter2.begin(); it != msgData.periodicCounter2.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCounter2[it->first]) )
		{
			if( !periodicDone && !periodicCounter2[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCounter2[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCounter::const_iterator it = msgData.periodicCounter3.begin(); it != msgData.periodicCounter3.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCounter3[it->first]) )
		{
			if( !periodicDone && !periodicCounter3[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCounter3[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCounter::const_iterator it = msgData.periodicCounter4.begin(); it != msgData.periodicCounter4.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCounter4[it->first]) )
		{
			if( !periodicDone && !periodicCounter4[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCounter4[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapTemp::const_iterator it = msgData.periodicTemp.begin(); it != msgData.periodicTemp.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTemp[it->first]) )
		{
			if( !periodicDone && !periodicTemp[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTemp[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapTemp::const_iterator it = msgData.periodicTemp2.begin(); it != msgData.periodicTemp2.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicTemp2[it->first]) )
		{
			if( !periodicDone && !periodicTemp2[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicTemp2[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapHR::const_iterator it = msgData.periodicHR.begin(); it != msgData.periodicHR.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicHR[it->first]) )
		{
			if( !periodicDone && !periodicHR[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicHR[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapVOC::const_iterator it = msgData.periodicVOC.begin(); it != msgData.periodicVOC.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicVOC[it->first]) )
		{
			if( !periodicDone && !periodicVOC[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicVOC[it->first] = it->second;
		}
	}

	periodicDone = false;
	for (PeriodicDataMapCO2::const_iterator it = msgData.periodicCO2.begin(); it != msgData.periodicCO2.end(); ++it)
	{
		if( it->second.validAndNewerThan(periodicCO2[it->first]) )
		{
			if( !periodicDone && !periodicCO2[it->first].valid())
			{
				usDataNumber += 1;
				periodicDone = true;
			}
			periodicCO2[it->first] = it->second;
		}
	}
} 

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderATIM_ACW_v3::DecoderATIM_ACW_v3(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
{
}
//Decoder le message
void DecoderATIM_ACW_v3::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr=="true") ? true:false, (long)aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderATIM_ACW_v3::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderATIM_ACW_v3::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg);
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;
		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);

		unsigned int currentOctet = 0;
		if (data.size() > 0)
		{
			msgData.bNewGeneration =  makeParameter( (data[currentOctet] & 0x80) != 0, msgData.Timestamp); // New generation  byte 0 : 7
			msgData.bTmp =  makeParameter( (data[currentOctet] & 0x40) != 0, msgData.Timestamp); // Timestamp byte 0 : 6
			msgData.bMeasureFrame = makeParameter( (data[currentOctet] & 0x20) != 0, msgData.Timestamp); // Measurement frame byte 0 : 5
			msgData.usDataNumber += 3;

			if(msgData.bMeasureFrame)
			{
				// The number of samples and the depth of history are in common for all channels in the frame.
				msgData.samplesNbr = makeParameter( (byte)(data[currentOctet] & 0x07), msgData.Timestamp); // Number of samples (-1) byte 0 : 0-2(Max : 8)
				msgData.historyDepth = makeParameter( (byte)((data[currentOctet] >> 3) & 0x03), msgData.Timestamp); // History depth  (-1) byte 0 : 3-4(Max : 4) -> data redundancy.
				msgData.usDataNumber += 2;
			}
			
			if(msgData.bTmp && ((currentOctet +4) < data.size()))
			{
				// 4 bytes with the value of the Timestamp will be preceded by the header.
				msgData.tmp = makeParameter(long(data[currentOctet +1] * 0x1000000U + data[currentOctet +2] * 0x10000U + data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
				currentOctet += 4;
				msgData.usDataNumber++;
			}

			if(msgData.bMeasureFrame)
			{
				return DecodeMeasureFrameData(data, msgData, currentOctet, timestamp);
			}
			else
			{
				msgData.Kind = makeParameter((MessageKind)(data[currentOctet] & 0x0F), msgData.Timestamp); // byte 0 : 0-3
				msgData.usDataNumber++;
			}
		}

		if (msgData.Kind == KeepAlive && ((currentOctet +4) < data.size()))
		{
			msgData.VoltageIdle = makeParameter(SupplyVoltage(data[currentOctet +1], data[currentOctet +2]), msgData.Timestamp);
			msgData.VoltageTx = makeParameter(SupplyVoltage(data[currentOctet +3], data[currentOctet +4]), msgData.Timestamp);
			currentOctet += 4;
			msgData.usDataNumber += 2;
		}
		else if(msgData.Kind == MeasurementAlert) // measurement alert
		{
			byte measureType = (byte)(data[currentOctet +1] & 0x0F); // type of measurement : 0-3
			byte channelNumber =(byte)((data[currentOctet +1] >> 4) & 0x03); // Channel number : 4-5
			byte alertType = (byte)((data[currentOctet +1] >> 6) & 0x03); //alert type : 6-7. 
			currentOctet ++;
			if(measureType == Counters) // les alertes ne s’appliquent qu’au dépassement de valeur pour un compteur
			{
				byte counterNumber = channelNumber +1;
				if(counterNumber == 1)
				{
					periodicCounter1(data, msgData, currentOctet, timestamp);
					// 8d 44 00 00 05 cc dépassement seuil haut compteur 1.
					msgData.highThresholdIndex1 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
					msgData.lowThresholdIndex1 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					msgData.usDataNumber += 2;
				}
				else if(counterNumber == 2)
				{
					periodicCounter2(data, msgData, currentOctet, timestamp);
					// 8d 54 00 00 38 29 dépassement seuil haut compteur 2.
					msgData.highThresholdIndex2 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
					msgData.lowThresholdIndex2 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					msgData.usDataNumber += 2;
				}
				else if(counterNumber == 3)
				{
					periodicCounter3(data, msgData, currentOctet, timestamp);
					msgData.highThresholdIndex3 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
					msgData.lowThresholdIndex3 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					msgData.usDataNumber += 2;
				}
				else if(counterNumber == 4)
				{
					periodicCounter4(data, msgData, currentOctet, timestamp);
					msgData.highThresholdIndex4 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
					msgData.lowThresholdIndex4 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					msgData.usDataNumber += 2;
				}
			}
			else if(measureType == Temp)
			{
				periodicTemp(data, msgData, currentOctet, timestamp);
				switch(channelNumber)
				{
				case 0:
					{
						msgData.highThresholdTemp = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
						msgData.lowThresholdTemp = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					}
					break;
				case 1:
					{
						msgData.highThresholdTemp2 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
						msgData.lowThresholdTemp2 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
					}
					break;
				default:
					break;
				}
				msgData.usDataNumber += 2;
			}
			else if(measureType == HR)
			{
				periodicHR(data, msgData, currentOctet, timestamp);
				msgData.highThresholdHR = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
				msgData.lowThresholdHR = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
			else if(measureType == VOC)
			{
				periodicVOC(data, msgData, currentOctet, timestamp);
				msgData.highThresholdVOC = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
				msgData.lowThresholdVOC = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
			else if(measureType == CO2)
			{
				periodicCO2(data, msgData, currentOctet, timestamp);
				msgData.highThresholdCO2 = makeParameter(alertType == HIGH_THRESHOLD, msgData.Timestamp);
				msgData.lowThresholdCO2 = makeParameter(alertType == LOW_THRESHOLD, msgData.Timestamp);
				msgData.usDataNumber += 2;
			}
		}
		else if(msgData.Kind == ErrorAlarmFrame && ((currentOctet +2) < data.size())) // General error and alarm frame
		{
			DecodeErrorFrame(data, msgData, currentOctet);
		}
		else if(msgData.Kind == AcwFrame && boost::iequals(m_model, MODEL_ACW_V3_MR4) && ((currentOctet +2) < data.size())) // ACW frame, according to ACW
		{
			msgData.wirecut = makeParameter( (byte)(data[currentOctet +1]), msgData.Timestamp);
			msgData.wirecutCurrentState = makeParameter( (byte)(data[currentOctet +2]), msgData.Timestamp);
			currentOctet += 2;
			msgData.usDataNumber += 2;
		}
		else if (msgData.Kind == ResponseParam && ((currentOctet +1) < data.size()))
		{
			msgData.iRespParam = makeParameter((int) data[currentOctet +1], msgData.Timestamp);
			currentOctet ++;
			msgData.usResponseNumber++;
		}
		else if (msgData.Kind == WrongFrame && ((currentOctet +1) < data.size()))
		{
			msgData.iRespWrongFrame = makeParameter((int) data[currentOctet +1], msgData.Timestamp);
			currentOctet ++;
			msgData.usResponseNumber++;
		}
		else if (msgData.Kind == ResponseCmd && data.size() >= 2)
		{
			if((data[currentOctet +1] == 0x02)&&((currentOctet +11) < data.size())) // A propos 
			{
				msgData.byRespACWType = makeParameter( data[currentOctet +2], msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.usRespACWVersion = makeParameter( (unsigned short)( data[currentOctet +4] * 0x100U + data[currentOctet +3]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.byRespARMType = makeParameter( data[currentOctet +5], msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.usRespARMVersion = makeParameter( (unsigned short)( data[currentOctet +7] * 0x100U + data[currentOctet +6]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
				msgData.ulRespARMID = makeParameter( (unsigned long)( data[currentOctet +8] * 0x1000000U + data[currentOctet +9] * 0x10000U + data[currentOctet +10] * 0x100U + data[currentOctet +11]) , msgData.Timestamp);
				msgData.usResponseNumber += 1;
				currentOctet += 11;
			}
			else if((data[currentOctet +1] == 0x03)&&((currentOctet +2) < data.size())) // Reconfiguration avec les paramètres par défaut
			{
				msgData.iRespDefaultSetting = makeParameter( (int) data[currentOctet +2], msgData.Timestamp);
				currentOctet += 2;
				msgData.usResponseNumber += 1;
			}
			else if((data[currentOctet +1] == 0x04)) // Obtenir la configuration complète
			{
				currentOctet++;
				while(currentOctet + 1 < data.size())
				{ 
					if(( data[currentOctet +1] == 0x03)&&((currentOctet +2) < data.size())) // Trame de vie.
					{
						msgData.byParamKeepAlive = makeParameter( data[currentOctet +2], msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 2;
					}
					else if(( data[currentOctet +1] == 0x82)&&( (currentOctet +4) < data.size())) // Date.
					{
						msgData.ulParamDate = makeParameter( (unsigned long) (data[currentOctet +4] * 0x1000000U + data[currentOctet +3] * 0x10000U + data[currentOctet +2] * 0x100U + data[currentOctet +1])/10, msgData.Timestamp);
						msgData.usResponseNumber += 1;
						currentOctet += 5;
					}
					else
						break;
				}
			}
		}
	}
	return true;
}

void DecoderATIM_ACW_v3::DecodeErrorFrame(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet)
{
	msgData.messageLength = makeParameter((USHORT)(data[currentOctet +1] & 0x3F), msgData.Timestamp);	// error message length : 0-5
	msgData.messageIndex = makeParameter((USHORT)((data[currentOctet +1] >> 5) & 0x07), msgData.Timestamp);	//  message index : 5-7
	// Code d’erreur
	msgData.codeError =  makeParameter((USHORT)(data[currentOctet +2]), msgData.Timestamp);
	currentOctet += 2;
	msgData.usDataNumber += 3;

	// Nature of the error
	/*auto it = m_errorMessageMap.find(msgData.codeError);
	if(it != m_errorMessageMap.end())
	{
		msgData.messageText = makeParameter(it->second, msgData.Timestamp);
		msgData.usDataNumber++;
	}*/	
}

bool DecoderATIM_ACW_v3::DecodeMeasureFrameData(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t& timestamp)
{
	// Transmission period of a frame(min) : history depth or Number of samples > 1
	// When a frame has more than one sample per channel (number of samples>= 1 or history depth>= 1), the samples are organized from newest to oldest.
	if(msgData.samplesNbr >= 1 || msgData.historyDepth >= 1)
	{
		if((currentOctet +2) >= data.size())
			return false;

		// the time interval between each sending of a measurement frame, Big Endian.
		// for example for a period of 60 minutes and 2 samples: one sample is measured every 30 minutes.
		msgData.transmissionPriod = makeParameter(period(data[currentOctet +1], data[currentOctet +2]), msgData.Timestamp);
		currentOctet += 2;
		msgData.usDataNumber++;
	}

	while(currentOctet < data.size())
	{
		time_t time = timestamp; 
		if(msgData.tmp.valid()) time = msgData.tmp;

		if((currentOctet +1) >= data.size())
			break;

		byte measureType = (byte)(data[currentOctet +1] & 0x0F); // type of measurement : 0-3
		byte channelNumber = (byte)((data[currentOctet +1] >> 4) & 0x03); // Channel number : 4-5
		currentOctet++;

		// (Configuration du ACW-MR4 => min nbr of samples 1& depth of historic 1) 
		// only measure (Configuration du ACW-MR4 => min nbr of samples 2 - samples will be sent in a single frame every transmissionPriod/minutes)
		// only history (Configuration du ACW-MR4 => min depth of historic 2 - samples having been sent in frame n-1, n-2 or n-3 can be sent again in frame n following the new measurement samples)
		if(measureType == Inputs)
		{
			// the state of inputs is on 1 bytes.
			// the channel number is always 0 -> MR4
			measureTOR(msgData, data, currentOctet, time);
		}
		else if(measureType == Counters)
		{
			// the value of a counter is on 4 bytes, Big Endian.
			// the counter number = channel number +1.
			measureCounter(msgData, data, currentOctet, time, channelNumber +1);
		}
		else if(measureType == Temp)
		{
			// the temp is on 2 bytes.
			measureTemp(msgData, data, currentOctet, time, channelNumber);
		}
		else if(measureType == HR)
		{
			// the HR is on 2 bytes.
			measureHR(msgData, data, currentOctet, time);
		}
		else if(measureType == VOC)
		{
			// the VOC is on 2 bytes.
			measureVOC(msgData, data, currentOctet, time);
		}
		else if(measureType == CO2)
		{
			// the CO2 is on 2 bytes.
			measureCO2(msgData, data, currentOctet, time);
		}
		else
			break;
	}
	return true;
}

void DecoderATIM_ACW_v3::measureTOR(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 1 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		periodicTOR(data, msgData, currentOctet, timeSamples);
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicStateTOR1(MessageData& msgData, bool stateTOR, time_t time)
{
	if(msgData.periodicTOR1.size() == 0)
		msgData.usDataNumber +=1;
	
	PeriodicDataMapTOR::iterator it = msgData.periodicTOR1.find(time);
	if(it != msgData.periodicTOR1.end()) 
		it->second = makeParameter(stateTOR!= 0, msgData.Timestamp);
	else
		msgData.periodicTOR1.insert(std::pair<time_t,Parameter<bool>>(time, makeParameter(stateTOR!= 0, msgData.Timestamp)));	
}

void DecoderATIM_ACW_v3::periodicStateTOR2(MessageData& msgData, bool stateTOR, time_t time)
{
	if(msgData.periodicTOR2.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapTOR::iterator it = msgData.periodicTOR2.find(time);
	if(it != msgData.periodicTOR2.end()) 
		it->second = makeParameter(stateTOR!= 0, msgData.Timestamp);
	else
		msgData.periodicTOR2.insert(std::pair<time_t,Parameter<bool>>(time, makeParameter(stateTOR!= 0, msgData.Timestamp)));	
}

void DecoderATIM_ACW_v3::periodicStateTOR3(MessageData& msgData, bool stateTOR, time_t time)
{
	if(msgData.periodicTOR3.size() == 0)
		msgData.usDataNumber +=1;
	
	PeriodicDataMapTOR::iterator it = msgData.periodicTOR3.find(time);
	if(it != msgData.periodicTOR3.end()) 
		it->second = makeParameter(stateTOR!= 0, msgData.Timestamp);
	else
		msgData.periodicTOR3.insert(std::pair<time_t,Parameter<bool>>(time, makeParameter(stateTOR!= 0, msgData.Timestamp)));	
}

void DecoderATIM_ACW_v3::periodicStateTOR4(MessageData& msgData, bool stateTOR, time_t time)
{
	if(msgData.periodicTOR4.size() == 0) 
		msgData.usDataNumber +=1;

	PeriodicDataMapTOR::iterator it = msgData.periodicTOR4.find(time);
	if(it != msgData.periodicTOR4.end()) 
		it->second = makeParameter(stateTOR!= 0, msgData.Timestamp);
	else
		msgData.periodicTOR4.insert(std::pair<time_t,Parameter<bool>>(time, makeParameter(stateTOR!= 0, msgData.Timestamp)));	
}

void DecoderATIM_ACW_v3::periodicTOR(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +1) >= data.size())
		return;

	Parameter<bool> stateTOR1 = makeParameter( (data[currentOctet +1] & 0x01) != 0, msgData.Timestamp);
	periodicStateTOR1(msgData, stateTOR1, time);
	if((data[currentOctet +1] & 0x10) != 0)
	{
		msgData.alarmTOR1 = makeParameter((data[currentOctet +1] & 0x01) != 0, msgData.Timestamp);
		msgData.usDataNumber += 1;
	}
	Parameter<bool> stateTOR2 = makeParameter( (data[currentOctet +1] & 0x02) != 0, msgData.Timestamp);
	periodicStateTOR2(msgData, stateTOR2, time);
	if((data[currentOctet +1] & 0x20) != 0)
	{
		msgData.alarmTOR2 = makeParameter((data[currentOctet +1] & 0x02) != 0, msgData.Timestamp);
		msgData.usDataNumber += 1;
	}
	Parameter<bool> stateTOR3 = makeParameter( (data[currentOctet +1] & 0x04) != 0, msgData.Timestamp);
	periodicStateTOR3(msgData, stateTOR3, time);
	if((data[currentOctet +1] & 0x40) != 0)
	{
		msgData.alarmTOR3 = makeParameter((data[currentOctet +1] & 0x04) != 0, msgData.Timestamp);
		msgData.usDataNumber += 1;
	}
	Parameter<bool> stateTOR4 = makeParameter( (data[currentOctet +1] & 0x08) != 0, msgData.Timestamp);
	periodicStateTOR4(msgData, stateTOR4, time);
	if((data[currentOctet +1] & 0x80) != 0)
	{
		msgData.alarmTOR4 = makeParameter((data[currentOctet +1] & 0x08) != 0, msgData.Timestamp);
		msgData.usDataNumber += 1;
	}
	currentOctet++;
}

void DecoderATIM_ACW_v3::measureCounter(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time, byte counterNumber)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 4 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		periodicCounter(data, msgData, currentOctet, timeSamples, counterNumber);
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicCounter(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time, byte counterNumber)
{
	switch(counterNumber)
	{
	case 1:
		periodicCounter1(data, msgData, currentOctet, time);
		break;
	case 2:
		periodicCounter2(data, msgData, currentOctet, time);
		break;
	case 3:
		periodicCounter3(data, msgData, currentOctet, time);
		break;
	case 4:
		periodicCounter4(data, msgData, currentOctet, time);
		break;
	default:
		return;
	}
}

void DecoderATIM_ACW_v3::periodicCounter1(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +4) >= data.size())
		return;
	
	Parameter<unsigned int> counter = makeParameter(unsigned int (data[currentOctet +1] * 0x1000000U + data[currentOctet +2] * 0x10000U + data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
	currentOctet += 4;	

	if(msgData.periodicCounter1.size() == 0) 
		msgData.usDataNumber +=1;

	PeriodicDataMapCounter::iterator it = msgData.periodicCounter1.find(time);
	if(it != msgData.periodicCounter1.end()) 
		it->second = counter;
	else
		msgData.periodicCounter1.insert(std::pair<time_t,Parameter<unsigned int>>(time, counter));
}

void DecoderATIM_ACW_v3::periodicCounter2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +4) >= data.size())
		return;
	
	Parameter<unsigned int> counter = makeParameter(unsigned int (data[currentOctet +1] * 0x1000000U + data[currentOctet +2] * 0x10000U + data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
	currentOctet += 4;	

	if(msgData.periodicCounter2.size() == 0)
		msgData.usDataNumber +=1;
	
	PeriodicDataMapCounter::iterator it = msgData.periodicCounter2.find(time);
	if(it != msgData.periodicCounter2.end()) 
		it->second = counter;
	else
		msgData.periodicCounter2.insert(std::pair<time_t,Parameter<unsigned int>>(time, counter));	
}

void DecoderATIM_ACW_v3::periodicCounter3(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +4) >= data.size())
		return;
	
	Parameter<unsigned int> counter = makeParameter(unsigned int (data[currentOctet +1] * 0x1000000U + data[currentOctet +2] * 0x10000U + data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
	currentOctet += 4;

	if(msgData.periodicCounter3.size() == 0) 
		msgData.usDataNumber +=1;

	PeriodicDataMapCounter::iterator it = msgData.periodicCounter3.find(time);
	if(it != msgData.periodicCounter3.end()) 
		it->second = counter;
	else
		msgData.periodicCounter3.insert(std::pair<time_t,Parameter<unsigned int>>(time, counter));
}

void DecoderATIM_ACW_v3::periodicCounter4(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +4) >= data.size())
		return;
	
	Parameter<unsigned int> counter = makeParameter(unsigned int (data[currentOctet +1] * 0x1000000U + data[currentOctet +2] * 0x10000U + data[currentOctet +3] * 0x100U + data[currentOctet +4]), msgData.Timestamp);
	currentOctet += 4;	

	if(msgData.periodicCounter4.size() == 0) 
		msgData.usDataNumber +=1;

	PeriodicDataMapCounter::iterator it = msgData.periodicCounter4.find(time);
	if(it != msgData.periodicCounter4.end()) 
		it->second = counter;
	else
		msgData.periodicCounter4.insert(std::pair<time_t,Parameter<unsigned int>>(time, counter));
}

void DecoderATIM_ACW_v3::measureTemp(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time, byte channelNumber)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 1 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		// ACW-TMxP : two temperature sensors can be connected and configured
		switch(channelNumber)
		{
		case 0:
			periodicTemp(data, msgData, currentOctet, timeSamples);
			break;
		case 1:
			periodicTemp2(data, msgData, currentOctet, timeSamples);
			break;
		default:
			break;
		}
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicTemp(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +2) >= data.size())
		return;

	unsigned short res = 1; // Résolution = 0.01°C
	// encodage en Big Endian
	Parameter<double> temp = makeParameter((double(data[currentOctet +1] * 0x100U + data[currentOctet +2]) *1/100), msgData.Timestamp); 
	currentOctet += 2;

	if(msgData.periodicTemp.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapTemp::iterator it = msgData.periodicTemp.find(time);
	if(it != msgData.periodicTemp.end())
		it->second = temp;
	else
		msgData.periodicTemp.insert(std::pair<time_t,Parameter<double>>(time, temp));
}

void DecoderATIM_ACW_v3::periodicTemp2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +2) >= data.size())
		return;

	unsigned short res = 1; // Résolution = 0.01°C
	// encodage en Big Endian
	Parameter<double> temp = makeParameter((double(data[currentOctet +1] * 0x100U + data[currentOctet +2]) *1/100), msgData.Timestamp); 
	currentOctet += 2;

	if(msgData.periodicTemp2.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapTemp::iterator it = msgData.periodicTemp2.find(time);
	if(it != msgData.periodicTemp2.end())
		it->second = temp;
	else
		msgData.periodicTemp2.insert(std::pair<time_t,Parameter<double>>(time, temp));
}

void DecoderATIM_ACW_v3::measureHR(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 1 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		periodicHR(data, msgData, currentOctet, timeSamples);
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicHR(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +2) >= data.size())
		return;
	
	Parameter<double> hr = makeParameter((double(data[currentOctet +1] * 0x100U + data[currentOctet +2]) *1/100), msgData.Timestamp); // Résolution = 0.01%RH
	currentOctet += 2;

	if(msgData.periodicHR.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapTemp::iterator it = msgData.periodicHR.find(time);
	if(it != msgData.periodicHR.end())
		it->second = hr;
	else
		msgData.periodicHR.insert(std::pair<time_t,Parameter<double>>(time, hr));
}

void DecoderATIM_ACW_v3::measureVOC(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 1 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		periodicVOC(data, msgData, currentOctet, timeSamples);
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicVOC(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +2) >= data.size())
		return;
	
	Parameter<unsigned int> voc = makeParameter(unsigned int (data[currentOctet +1] * 0x100U + data[currentOctet +2]), msgData.Timestamp);
	currentOctet += 2;

	if(msgData.periodicVOC.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapVOC::iterator it = msgData.periodicVOC.find(time);
	if(it != msgData.periodicVOC.end())
		it->second = voc;
	else
		msgData.periodicVOC.insert(std::pair<time_t,Parameter<unsigned int>>(time, voc));
}

void DecoderATIM_ACW_v3::measureCO2(MessageData& msgData, std::vector<byte> data, unsigned int& currentOctet, time_t time)
{
	unsigned int totalNbr = (msgData.samplesNbr + 1) * (msgData.historyDepth + 1);
	unsigned int samplesCmp = 0;
	unsigned int period = msgData.transmissionPriod * 60;
	while(samplesCmp < totalNbr && currentOctet + 1 < data.size())
	{
		time_t timeSamples = time - (samplesCmp * (period/(msgData.samplesNbr +1)));
		periodicCO2(data, msgData, currentOctet, timeSamples);
		samplesCmp += 1;
	}
}

void DecoderATIM_ACW_v3::periodicCO2(std::vector<byte> data, MessageData& msgData, unsigned int& currentOctet, time_t time)
{
	if((currentOctet +2) >= data.size())
		return;
	
	Parameter<unsigned int> co2 = makeParameter(unsigned int (data[currentOctet +1] * 0x100U + data[currentOctet +2]), msgData.Timestamp);
	currentOctet += 2;

	if(msgData.periodicCO2.size() == 0)
		msgData.usDataNumber +=1;

	PeriodicDataMapCO2::iterator it = msgData.periodicCO2.find(time);
	if(it != msgData.periodicCO2.end())
		it->second = co2;
	else
		msgData.periodicCO2.insert(std::pair<time_t,Parameter<unsigned int>>(time, co2));
}

bool DecoderATIM_ACW_v3::DecodeMessage(const json_spirit::mArray& dataArray)
{
	for( auto i = dataArray.size(); i-- > 0; )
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

void DecoderATIM_ACW_v3::setRecord(MessageData& msgData)
{
	_DEVIO_HISTO_RECORD sRecord;
	memset(&sRecord,0,sizeof(sRecord));
	sRecord.usState = DEVIO_OK;	
	sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;

	for(int i=0; i < m_historicalRequest->usNumberOfData; i++)
	{
		sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;	
		DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
		std::string blocAddress;
		std::string fullAddress;
		std::string dataAddress;
		std::string deviceId;
		bool ok = false;
		int RecordNumber = 0;

		if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

			strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
			strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
			sRecord.usObjectType = object.usType;
			sRecord.usState = DEVIO_NO_OK;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	
			do {
				if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()) { sRecord.usState = devioValue << msgData.SNR; break;}
				if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()) { sRecord.usState = devioValue <<  msgData.LinkQuality; break;}
				if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid()) { sRecord.usState = devioValue << msgData.DownlinkAllowed; break;}
				if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()) { sRecord.usState = devioValue <<  msgData.SeqNumber; break;}
				if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()) { sRecord.usState = devioValue << msgData.RSSI; break;}
				if( boost::iequals(dataAddress, ADD_KIND) &&  msgData.Kind.valid()) { sRecord.usState = devioValue << msgData.Kind; break;}
				if( boost::iequals(dataAddress, ADD_FCNT) &&  msgData.fcnt.valid()) { sRecord.usState = devioValue << msgData.fcnt; break;}
				if( boost::iequals(dataAddress, ADD_IS_TMP) &&  msgData.bTmp.valid()) { sRecord.usState = devioValue << msgData.bTmp; break;} // generique data
				if( boost::iequals(dataAddress, ADD_IS_MEASURE) &&  msgData.bMeasureFrame.valid()) { sRecord.usState = devioValue << msgData.bMeasureFrame; break;}
				if( boost::iequals(dataAddress, ADD_IS_NEW_GENERATION) &&  msgData.bNewGeneration.valid()) { sRecord.usState = devioValue << msgData.bNewGeneration; break;}
				if( boost::iequals(dataAddress, ADD_SAMPLES_NBR) &&  msgData.samplesNbr.valid()) { sRecord.usState = devioValue << msgData.samplesNbr; break;} // measurement frame data
				if( boost::iequals(dataAddress, ADD_HISTORY_DEPTH) &&  msgData.historyDepth.valid()) { sRecord.usState = devioValue << msgData.historyDepth; break;}
				if( boost::iequals(dataAddress, ADD_TRANSMISSION_PERIOD) &&  msgData.transmissionPriod.valid()) { sRecord.usState = devioValue << msgData.transmissionPriod; break;}
				if( boost::iequals(dataAddress, ADD_VIDLE) && msgData.VoltageIdle.valid()) { sRecord.usState = devioValue << msgData.VoltageIdle; break;} // keep alive data
				if( boost::iequals(dataAddress, ADD_VTX) && msgData.VoltageTx.valid()) { sRecord.usState = devioValue << msgData.VoltageTx; break;}
				if( boost::iequals(dataAddress, ADD_WIRECUT) && msgData.wirecut.valid()) { sRecord.usState = devioValue << msgData.wirecut; break;} // mr4 specific frame
				if( boost::iequals(dataAddress, ADD_WIRECUT_CURRENT_STATE) && msgData.wirecutCurrentState.valid()) { sRecord.usState = devioValue << msgData.wirecutCurrentState; break;}
				if( boost::iequals(dataAddress, ADD_MESSAGE_INDEX) && msgData.messageIndex.valid()) { sRecord.usState = devioValue << msgData.messageIndex; break;} // error&alarm frame data
				if( boost::iequals(dataAddress, ADD_MESSAGE_LENGTH) && msgData.messageLength.valid()) { sRecord.usState = devioValue << msgData.messageLength; break;}
				if( boost::iequals(dataAddress, ADD_CODE_ERROR) && msgData.codeError.valid()) { sRecord.usState = devioValue << msgData.codeError; break;}
				//if( boost::iequals(dataAddress, ADD_MESSAGE_TEXT) && msgData.messageText.valid()) { sRecord.usState = devioValue << msgData.messageText; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_HIGHTHRESHOLD) %1).str()) && msgData.highThresholdIndex1.valid()) { sRecord.usState = devioValue << msgData.highThresholdIndex1; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_HIGHTHRESHOLD) %2).str()) && msgData.highThresholdIndex2.valid()) { sRecord.usState = devioValue << msgData.highThresholdIndex2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_HIGHTHRESHOLD) %3).str()) && msgData.highThresholdIndex3.valid()) { sRecord.usState = devioValue << msgData.highThresholdIndex3; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_HIGHTHRESHOLD) %4).str()) && msgData.highThresholdIndex4.valid()) { sRecord.usState = devioValue << msgData.highThresholdIndex4; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_LOWTHRESHOLD) %1).str()) && msgData.lowThresholdIndex1.valid()) { sRecord.usState = devioValue << msgData.lowThresholdIndex1; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_LOWTHRESHOLD) %2).str()) && msgData.lowThresholdIndex2.valid()) { sRecord.usState = devioValue << msgData.lowThresholdIndex2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_LOWTHRESHOLD) %3).str()) && msgData.lowThresholdIndex3.valid()) { sRecord.usState = devioValue << msgData.lowThresholdIndex3; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_IDXx_LOWTHRESHOLD) %4).str()) && msgData.lowThresholdIndex4.valid()) { sRecord.usState = devioValue << msgData.lowThresholdIndex4; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}

				if( boost::iequals(dataAddress, (boost::format(ADD_ALARM_TORx) %1).str()) && msgData.alarmTOR1.valid()) { sRecord.usState = devioValue << msgData.alarmTOR1; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_ALARM_TORx) %2).str()) && msgData.alarmTOR2.valid()) { sRecord.usState = devioValue << msgData.alarmTOR2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_ALARM_TORx) %3).str()) && msgData.alarmTOR3.valid()) { sRecord.usState = devioValue << msgData.alarmTOR3; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, (boost::format(ADD_ALARM_TORx) %4).str()) && msgData.alarmTOR4.valid()) { sRecord.usState = devioValue << msgData.alarmTOR4; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}

				if( boost::iequals(dataAddress, ADD_TEMP_LOWTHRESHOLD) && msgData.lowThresholdTemp.valid()) { sRecord.usState = devioValue << msgData.lowThresholdTemp; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_TEMP2_LOWTHRESHOLD) && msgData.lowThresholdTemp2.valid()) { sRecord.usState = devioValue << msgData.lowThresholdTemp2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_HR_LOWTHRESHOLD) && msgData.lowThresholdHR.valid()) { sRecord.usState = devioValue << msgData.lowThresholdHR; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_VOC_LOWTHRESHOLD) && msgData.lowThresholdVOC.valid()) { sRecord.usState = devioValue << msgData.lowThresholdVOC; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_CO2_LOWTHRESHOLD) && msgData.lowThresholdCO2.valid()) { sRecord.usState = devioValue << msgData.lowThresholdCO2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}

				if( boost::iequals(dataAddress, ADD_TEMP_HIGHTHRESHOLD) && msgData.highThresholdTemp.valid()) { sRecord.usState = devioValue << msgData.highThresholdTemp; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_TEMP2_HIGHTHRESHOLD) && msgData.highThresholdTemp2.valid()) { sRecord.usState = devioValue << msgData.highThresholdTemp2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_HR_HIGHTHRESHOLD) && msgData.highThresholdHR.valid()) { sRecord.usState = devioValue << msgData.highThresholdHR; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_VOC_HIGHTHRESHOLD) && msgData.highThresholdVOC.valid()) { sRecord.usState = devioValue << msgData.highThresholdVOC; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}
				if( boost::iequals(dataAddress, ADD_CO2_HIGHTHRESHOLD) && msgData.highThresholdCO2.valid()) { sRecord.usState = devioValue << msgData.highThresholdCO2; sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM; break;}


				boost::smatch mr;
				boost::regex reTor(ADD_TORx_RE);
				boost::regex reIdx(ADD_IDXx_RE);

				int torNumber = 0;
				if(boost::regex_match(dataAddress, mr, reTor)) torNumber = atoi(mr.str(1).c_str());

				if(torNumber == 1 && msgData.periodicTOR1.size())
				{
					for (PeriodicDataMapTOR::iterator it = msgData.periodicTOR1.begin(); it != msgData.periodicTOR1.end(); ++it)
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
					
				if(torNumber == 2 && msgData.periodicTOR2.size())
				{
					for (PeriodicDataMapTOR::iterator it = msgData.periodicTOR2.begin(); it != msgData.periodicTOR2.end(); ++it)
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

				if(torNumber == 3 && msgData.periodicTOR3.size())
				{
					for (PeriodicDataMapTOR::iterator it = msgData.periodicTOR3.begin(); it != msgData.periodicTOR3.end(); ++it)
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

				if(torNumber == 4 && msgData.periodicTOR4.size())
				{
					for (PeriodicDataMapTOR::iterator it = msgData.periodicTOR4.begin(); it != msgData.periodicTOR4.end(); ++it)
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

				int counterNumber = 0;
				if(boost::regex_match(dataAddress, mr, reIdx)) counterNumber = atoi(mr.str(1).c_str());
				if(counterNumber == 1 && msgData.periodicCounter1.size())
				{
					for (PeriodicDataMapCounter::iterator it = msgData.periodicCounter1.begin(); it != msgData.periodicCounter1.end(); ++it)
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

				if(counterNumber == 2 && msgData.periodicCounter2.size())
				{
					for (PeriodicDataMapCounter::iterator it = msgData.periodicCounter2.begin(); it != msgData.periodicCounter2.end(); ++it)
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

				if(counterNumber == 3 && msgData.periodicCounter3.size())
				{
					for (PeriodicDataMapCounter::iterator it = msgData.periodicCounter3.begin(); it != msgData.periodicCounter3.end(); ++it)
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

				if(counterNumber == 4 && msgData.periodicCounter4.size())
				{
					for (PeriodicDataMapCounter::iterator it = msgData.periodicCounter4.begin(); it != msgData.periodicCounter4.end(); ++it)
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

				if(boost::iequals(dataAddress, ADD_TEMP) && msgData.periodicTemp.size())
				{
					for (PeriodicDataMapTemp::iterator it = msgData.periodicTemp.begin(); it != msgData.periodicTemp.end(); ++it)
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

				if(boost::iequals(dataAddress, ADD_TEMP2) && msgData.periodicTemp2.size())
				{
					for (PeriodicDataMapTemp::iterator it = msgData.periodicTemp2.begin(); it != msgData.periodicTemp2.end(); ++it)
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

				if(boost::iequals(dataAddress, ADD_HR) && msgData.periodicHR.size())
				{
					for (PeriodicDataMapHR::iterator it = msgData.periodicHR.begin(); it != msgData.periodicHR.end(); ++it)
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

				if(boost::iequals(dataAddress, ADD_VOC) && msgData.periodicVOC.size())
				{
					for (PeriodicDataMapVOC::iterator it = msgData.periodicVOC.begin(); it != msgData.periodicVOC.end(); ++it)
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

				if(boost::iequals(dataAddress, ADD_CO2) && msgData.periodicCO2.size())
				{
					for (PeriodicDataMapCO2::iterator it = msgData.periodicCO2.begin(); it != msgData.periodicCO2.end(); ++it)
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

			} while (false);

			if (sRecord.usState == DEVIO_OK)
			{
				sRecord.sValue = devioValue.value();
				DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
			}
		}
	}
}

void DecoderATIM_ACW_v3::unsolicitedSend(MessageData& msgData,bool realunsoll)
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
			return;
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
			std::string aucAddress= deviceId + ((deviceId != "")?ADD_RESS_SEPARATOR:"");
			pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			bool ok = false;
			for (PeriodicDataMapTOR::reverse_iterator it = msgData.periodicTOR1.rbegin(); it != msgData.periodicTOR1.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_TORx) %1).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTOR1.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapTOR::reverse_iterator it = msgData.periodicTOR2.rbegin(); it != msgData.periodicTOR2.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_TORx) %2).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTOR2.clear();
				continue;
			}


			ok = false;	
			for (PeriodicDataMapTOR::reverse_iterator it = msgData.periodicTOR3.rbegin(); it != msgData.periodicTOR3.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_TORx) %3).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTOR3.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapTOR::reverse_iterator it = msgData.periodicTOR4.rbegin(); it != msgData.periodicTOR4.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_TORx) %4).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTOR4.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapCounter::reverse_iterator it = msgData.periodicCounter1.rbegin(); it != msgData.periodicCounter1.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_IDXx) %1).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCounter1.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapCounter::reverse_iterator it = msgData.periodicCounter2.rbegin(); it != msgData.periodicCounter2.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_IDXx) %2).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCounter2.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapCounter::reverse_iterator it = msgData.periodicCounter3.rbegin(); it != msgData.periodicCounter3.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_IDXx) %3).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCounter3.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapCounter::reverse_iterator it = msgData.periodicCounter4.rbegin(); it != msgData.periodicCounter4.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += (boost::format(ADD_IDXx) %4).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCounter4.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapTemp::reverse_iterator it = msgData.periodicTemp.rbegin(); it != msgData.periodicTemp.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_TEMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTemp.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapTemp::reverse_iterator it = msgData.periodicTemp2.rbegin(); it != msgData.periodicTemp2.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_TEMP2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicTemp2.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapHR::reverse_iterator it = msgData.periodicHR.rbegin(); it != msgData.periodicHR.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_DOUBLE;
				pSrvRead->sObject[usCmp].sValue.d = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_HR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicHR.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapVOC::reverse_iterator it = msgData.periodicVOC.rbegin(); it != msgData.periodicVOC.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_VOC;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicVOC.clear();
				continue;
			}

			ok = false;	
			for (PeriodicDataMapCO2::reverse_iterator it = msgData.periodicCO2.rbegin(); it != msgData.periodicCO2.rend(); ++it)
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_UINT;
				pSrvRead->sObject[usCmp].sValue.ui = it->second;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = it->first;
				aucAddress += ADD_CO2;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				ok = true;
				break;
			}
			if (ok)
			{
				msgData.periodicCO2.clear();
				continue;
			}

			if( msgData.Kind.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.Kind;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_KIND;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
				continue;
			}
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
			if (msgData.DownlinkAllowed.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.DownlinkAllowed;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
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
			if( msgData.bTmp.valid()) // generique data
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.us = msgData.bTmp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.bTmp.timestamp();
				aucAddress += ADD_IS_TMP;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.bTmp.reset();
				continue;
			}
			if( msgData.bNewGeneration.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.us = msgData.bNewGeneration;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.bNewGeneration.timestamp();
				aucAddress += ADD_IS_NEW_GENERATION;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.bNewGeneration.reset();
				continue;
			}
			if( msgData.bMeasureFrame.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.us = msgData.bMeasureFrame;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.bMeasureFrame.timestamp();
				aucAddress += ADD_IS_MEASURE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.bMeasureFrame.reset();
				continue;
			}
			if( msgData.samplesNbr.valid()) // measurement frame data
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.us = msgData.samplesNbr;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.samplesNbr.timestamp();
				aucAddress += ADD_SAMPLES_NBR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.samplesNbr.reset();
				continue;
			}
			if( msgData.historyDepth.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.us = msgData.historyDepth;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.historyDepth.timestamp();
				aucAddress += ADD_HISTORY_DEPTH;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.historyDepth.reset();
				continue;
			}
			if( msgData.transmissionPriod.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.transmissionPriod;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.transmissionPriod.timestamp();
				aucAddress += ADD_TRANSMISSION_PERIOD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.transmissionPriod.reset();
				continue;
			}
			if( msgData.VoltageIdle.valid()) // keep alive data
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.VoltageIdle;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VoltageIdle.timestamp();
				aucAddress += ADD_VIDLE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.VoltageIdle.reset();
				continue;
			}
			if( msgData.VoltageTx.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.VoltageTx;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.VoltageTx.timestamp();
				aucAddress += ADD_VTX;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.VoltageTx.reset();
				continue;
			}
			if( msgData.wirecut.valid()) // mr4 specific frame
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.us = msgData.wirecut;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.wirecut.timestamp();
				aucAddress += ADD_WIRECUT;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.wirecut.reset();
				continue;
			}
			if( msgData.wirecutCurrentState.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.us = msgData.wirecutCurrentState;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.wirecutCurrentState.timestamp();
				aucAddress += ADD_WIRECUT_CURRENT_STATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.wirecutCurrentState.reset();
				continue;
			}
			if( msgData.messageLength.valid()) 
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.messageLength;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.messageLength.timestamp();
				aucAddress += ADD_MESSAGE_LENGTH;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.messageLength.reset();
				continue;
			}
			if( msgData.messageIndex.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.messageIndex;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.messageIndex.timestamp();
				aucAddress += ADD_MESSAGE_INDEX;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.messageIndex.reset();
				continue;
			}
			if( msgData.codeError.valid()) 
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.codeError;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.codeError.timestamp();
				aucAddress += ADD_CODE_ERROR;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.codeError.reset();
				continue;
			}
			if( msgData.highThresholdIndex1.valid()) // alert data
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdIndex1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdIndex1.timestamp();
				aucAddress += (boost::format(ADD_IDXx_HIGHTHRESHOLD) %1).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdIndex1.reset();
				continue;
			}
			if( msgData.lowThresholdIndex1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdIndex1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdIndex1.timestamp();
				aucAddress += (boost::format(ADD_IDXx_LOWTHRESHOLD) %1).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdIndex1.reset();
				continue;
			}
			if( msgData.highThresholdIndex2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdIndex2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdIndex2.timestamp();
				aucAddress += (boost::format(ADD_IDXx_HIGHTHRESHOLD) %2).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdIndex2.reset();
				continue;
			}
			if( msgData.lowThresholdIndex2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdIndex2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdIndex2.timestamp();
				aucAddress += (boost::format(ADD_IDXx_LOWTHRESHOLD) %2).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdIndex2.reset();
				continue;
			}
			if( msgData.highThresholdIndex3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdIndex3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdIndex3.timestamp();
				aucAddress += (boost::format(ADD_IDXx_HIGHTHRESHOLD) %3).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdIndex3.reset();
				continue;
			}
			if( msgData.lowThresholdIndex3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdIndex3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdIndex3.timestamp();
				aucAddress += (boost::format(ADD_IDXx_LOWTHRESHOLD) %3).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdIndex3.reset();
				continue;
			}
			if( msgData.highThresholdIndex4.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdIndex4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdIndex4.timestamp();
				aucAddress += (boost::format(ADD_IDXx_HIGHTHRESHOLD) %4).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdIndex4.reset();
				continue;
			}
			if( msgData.lowThresholdIndex4.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdIndex4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdIndex4.timestamp();
				aucAddress += (boost::format(ADD_IDXx_LOWTHRESHOLD) %4).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdIndex4.reset();
				continue;
			}
			if( msgData.alarmTOR1.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.alarmTOR1;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.alarmTOR1.timestamp();
				aucAddress += (boost::format(ADD_ALARM_TORx) %1).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.alarmTOR1.reset();
				continue;
			}
			if( msgData.alarmTOR2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.alarmTOR2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.alarmTOR2.timestamp();
				aucAddress += (boost::format(ADD_ALARM_TORx) %2).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.alarmTOR2.reset();
				continue;
			}
			if( msgData.alarmTOR3.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.alarmTOR3;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.alarmTOR3.timestamp();
				aucAddress += (boost::format(ADD_ALARM_TORx) %3).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.alarmTOR3.reset();
				continue;
			}
			if( msgData.alarmTOR4.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.alarmTOR4;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.alarmTOR4.timestamp();
				aucAddress += (boost::format(ADD_ALARM_TORx) %4).str();
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.alarmTOR4.reset();
				continue;
			}
			if( msgData.lowThresholdTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdTemp.timestamp();
				aucAddress += ADD_TEMP_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdTemp.reset();
				continue;
			}
			if( msgData.lowThresholdTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdTemp2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdTemp2.timestamp();
				aucAddress += ADD_TEMP2_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdTemp2.reset();
				continue;
			}
			if( msgData.lowThresholdHR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdHR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdHR.timestamp();
				aucAddress += ADD_HR_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdHR.reset();
				continue;
			}
			if( msgData.lowThresholdVOC.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdVOC;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdVOC.timestamp();
				aucAddress += ADD_VOC_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdVOC.reset();
				continue;
			}
			if( msgData.lowThresholdCO2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.lowThresholdCO2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.lowThresholdCO2.timestamp();
				aucAddress += ADD_CO2_LOWTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.lowThresholdCO2.reset();
				continue;
			}
			if( msgData.highThresholdTemp.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdTemp;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdTemp.timestamp();
				aucAddress += ADD_TEMP_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdTemp.reset();
				continue;
			}
			if( msgData.highThresholdTemp2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdTemp2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdTemp2.timestamp();
				aucAddress += ADD_TEMP2_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdTemp2.reset();
				continue;
			}
			if( msgData.highThresholdHR.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdHR;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdHR.timestamp();
				aucAddress += ADD_HR_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdHR.reset();
				continue;
			}
			if( msgData.highThresholdVOC.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdVOC;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdVOC.timestamp();
				aucAddress += ADD_VOC_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdVOC.reset();
				continue;
			}
			if( msgData.highThresholdCO2.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BOOL;
				pSrvRead->sObject[usCmp].sValue.b = msgData.highThresholdCO2;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.highThresholdCO2.timestamp();
				aucAddress += ADD_CO2_HIGHTHRESHOLD;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.highThresholdCO2.reset();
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

	if(msgData.usResponseNumber)
		unsolicitedRespDownlinkSend(msgData);
}

void DecoderATIM_ACW_v3::unsolicitedRespDownlinkSend(MessageData& msgData)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (msgData.usResponseNumber-1) * sizeof( DEVIO_SRV_OBJECT );
	PDEVIO_SRV_READ pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
	memset(pSrvRead,0,usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;

	pSrvRead->usNumberOfData = msgData.usResponseNumber;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentCallAddress));

	std::string deviceId;
	std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
	size_t found = Address.find(ADD_RESS_SEPARATOR);
	if( found != std::string::npos ) deviceId = Address.substr(0,found);

	std::string blocAddress;
	if(!deviceId.empty()) blocAddress = deviceId + ADD_RESS_SEPARATOR;
	blocAddress += "DOWNLINK";

	if(blocAddress.length())
	{
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
		for(int usCmp=0; usCmp < msgData.usResponseNumber; usCmp++)
		{
			std::string aucAddress = !deviceId.empty()? (deviceId + ADD_RESS_SEPARATOR) : std::string();
			pSrvRead->sObject[usCmp].usState = DEVIO_OK;

			if( msgData.iRespParam.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespParam;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespParam.timestamp();
				aucAddress += ADD_RESPONSE_PARAM;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespParam.reset();
			}
			else if( msgData.iRespDefaultSetting.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespDefaultSetting;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespDefaultSetting.timestamp();
				aucAddress += ADD_RESP_DEFAULT_SETTING;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespDefaultSetting.reset();
			}
			else if( msgData.iRespWrongFrame.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_INT;
				pSrvRead->sObject[usCmp].sValue.i = msgData.iRespWrongFrame;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.iRespWrongFrame.timestamp();
				aucAddress += ADD_WRONG_FRAME;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.iRespWrongFrame.reset();
			}
			else if( msgData.byRespACWType.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byRespACWType;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byRespACWType.timestamp();
				aucAddress += ADD_ACW_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byRespACWType.reset();
			}
			else if( msgData.byRespARMType.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byRespARMType;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byRespARMType.timestamp();
				aucAddress += ADD_ARM_TYPE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byRespARMType.reset();
			}
			else if( msgData.usRespACWVersion.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usRespACWVersion;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usRespACWVersion.timestamp();
				aucAddress += ADD_ACW_REV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usRespACWVersion.reset();
			}
			else if( msgData.usRespARMVersion.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_USHORT;
				pSrvRead->sObject[usCmp].sValue.us = msgData.usRespARMVersion;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.usRespARMVersion.timestamp();
				aucAddress += ADD_ARM_REV;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.usRespARMVersion.reset();
			}
			else if( msgData.ulRespARMID.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.ulRespARMID;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ulRespARMID.timestamp();
				aucAddress += ADD_ARM_ID;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ulRespARMID.reset();
			}
			else if( msgData.ulParamDate.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_ULONG;
				pSrvRead->sObject[usCmp].sValue.ul = msgData.ulParamDate;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.ulParamDate.timestamp();
				aucAddress += ADD_PARAM_DATE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.ulParamDate.reset();
			}
			else if( msgData.byParamKeepAlive.valid())
			{
				pSrvRead->sObject[usCmp].usType = DEVIO_DATA_BYTE;
				pSrvRead->sObject[usCmp].sValue.by = msgData.byParamKeepAlive;
				pSrvRead->sObject[usCmp].usTypeIO = DEVIO_INPUT_OUTPUT;
				pSrvRead->sObject[usCmp].sTime.ulTimeT = msgData.byParamKeepAlive.timestamp();
				aucAddress += ADD_PARAM_KEEPALIVE;
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[usCmp].aucAddress), aucAddress.c_str());
				msgData.byParamKeepAlive.reset();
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

unsigned short DecoderATIM_ACW_v3::period(byte first, byte second)
{
	return (unsigned short)(first * 0x100U + second);
}

unsigned short DecoderATIM_ACW_v3::SupplyVoltage(byte first, byte second)
{
	return (unsigned short)(first * 0x100U + second);
}

void DecoderATIM_ACW_v3::SendUnsollData(std::string parameter) // sigfox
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

#define SET_HISTORICAL_ALARM_RECORD(address, type, param)						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = type; \
		devioHistoRecord.sValue.ui = (UINT)lastValidMsgData.param; \
		devioHistoRecord.sTime.ulTimeT = lastValidMsgData.param.timestamp(); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;\
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
		devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;\
	} while(0)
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

	if( lastValidMsgData.Kind.valid()){SET_HISTORICAL_RECORD(ADD_KIND, DEVIO_DATA_USHORT, Kind);}
	if( lastValidMsgData.SNR.valid()){SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);}
	if( lastValidMsgData.DownlinkAllowed.valid()){SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed);}
	if( lastValidMsgData.LinkQuality.valid()){SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);}
	if( lastValidMsgData.SeqNumber.valid()){SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);}
	if( lastValidMsgData.RSSI.valid()){SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);}
	if( lastValidMsgData.SignalLevel.valid()){SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);}
	if( lastValidMsgData.fcnt.valid()){SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);}
	// generique data
	if( lastValidMsgData.bTmp.valid()){SET_HISTORICAL_RECORD(ADD_IS_TMP, DEVIO_DATA_BOOL, bTmp);}
	if( lastValidMsgData.bNewGeneration.valid()){SET_HISTORICAL_RECORD(ADD_IS_NEW_GENERATION, DEVIO_DATA_BOOL, bNewGeneration);}
	if( lastValidMsgData.bMeasureFrame.valid()){SET_HISTORICAL_RECORD(ADD_IS_MEASURE, DEVIO_DATA_BOOL, bMeasureFrame);}
	// measurement frame data
	if( lastValidMsgData.samplesNbr.valid()){SET_HISTORICAL_RECORD(ADD_SAMPLES_NBR, DEVIO_DATA_BYTE, samplesNbr);}
	if( lastValidMsgData.historyDepth.valid()){SET_HISTORICAL_RECORD(ADD_HISTORY_DEPTH, DEVIO_DATA_BYTE, historyDepth);}
	if( lastValidMsgData.transmissionPriod.valid()){SET_HISTORICAL_RECORD(ADD_TRANSMISSION_PERIOD, DEVIO_DATA_USHORT, transmissionPriod);}
	// keep alive data
	if( lastValidMsgData.VoltageIdle.valid()){SET_HISTORICAL_RECORD(ADD_VIDLE, DEVIO_DATA_USHORT, VoltageIdle);}
	if( lastValidMsgData.VoltageTx.valid()){SET_HISTORICAL_RECORD(ADD_VTX, DEVIO_DATA_USHORT, VoltageTx);}
	// mr4 specific data
	if( lastValidMsgData.wirecut.valid()){SET_HISTORICAL_RECORD(ADD_WIRECUT, DEVIO_DATA_BYTE, wirecut);}
	if( lastValidMsgData.wirecutCurrentState.valid()){SET_HISTORICAL_RECORD(ADD_WIRECUT_CURRENT_STATE, DEVIO_DATA_BYTE, wirecutCurrentState);}
	// error data
	if( lastValidMsgData.messageLength.valid()){SET_HISTORICAL_RECORD(ADD_MESSAGE_INDEX, DEVIO_DATA_USHORT, messageLength);}
	if( lastValidMsgData.messageIndex.valid()){SET_HISTORICAL_RECORD(ADD_MESSAGE_LENGTH, DEVIO_DATA_USHORT, messageIndex);}	
	if( lastValidMsgData.codeError.valid()){SET_HISTORICAL_RECORD(ADD_CODE_ERROR, DEVIO_DATA_USHORT, codeError);}
	//if( lastValidMsgData.messageText.valid()){SET_HISTORICAL_RECORD_S(ADD_MESSAGE_TEXT, messageText);}
	// alert data
	if( lastValidMsgData.highThresholdIndex1.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_HIGHTHRESHOLD) %1).str(), DEVIO_DATA_BOOL, highThresholdIndex1);}
	if( lastValidMsgData.highThresholdIndex2.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_HIGHTHRESHOLD) %2).str(), DEVIO_DATA_BOOL, highThresholdIndex2);}
	if( lastValidMsgData.highThresholdIndex3.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_HIGHTHRESHOLD) %3).str(), DEVIO_DATA_BOOL, highThresholdIndex3);}
	if( lastValidMsgData.highThresholdIndex4.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_HIGHTHRESHOLD) %4).str(), DEVIO_DATA_BOOL, highThresholdIndex4);}
	if( lastValidMsgData.lowThresholdIndex1.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_LOWTHRESHOLD) %1).str(), DEVIO_DATA_BOOL, lowThresholdIndex1);}
	if( lastValidMsgData.lowThresholdIndex2.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_LOWTHRESHOLD) %2).str(), DEVIO_DATA_BOOL, lowThresholdIndex2);}
	if( lastValidMsgData.lowThresholdIndex3.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_LOWTHRESHOLD) %3).str(), DEVIO_DATA_BOOL, lowThresholdIndex3);}
	if( lastValidMsgData.lowThresholdIndex4.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_IDXx_LOWTHRESHOLD) %4).str(), DEVIO_DATA_BOOL, lowThresholdIndex4);}

	if( lastValidMsgData.alarmTOR1.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_ALARM_TORx) %1).str(), DEVIO_DATA_BOOL, alarmTOR1);}
	if( lastValidMsgData.alarmTOR2.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_ALARM_TORx) %2).str(), DEVIO_DATA_BOOL, alarmTOR2);}
	if( lastValidMsgData.alarmTOR3.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_ALARM_TORx) %3).str(), DEVIO_DATA_BOOL, alarmTOR3);}
	if( lastValidMsgData.alarmTOR4.valid()){SET_HISTORICAL_ALARM_RECORD((boost::format(ADD_ALARM_TORx) %4).str(), DEVIO_DATA_BOOL, alarmTOR4);}

	if( lastValidMsgData.highThresholdTemp.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_TEMP_HIGHTHRESHOLD, DEVIO_DATA_BOOL, highThresholdTemp);}
	if( lastValidMsgData.highThresholdTemp2.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_TEMP2_HIGHTHRESHOLD, DEVIO_DATA_BOOL, highThresholdTemp2);}
	if( lastValidMsgData.highThresholdHR.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_HR_HIGHTHRESHOLD, DEVIO_DATA_BOOL, highThresholdHR);}
	if( lastValidMsgData.highThresholdVOC.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_VOC_HIGHTHRESHOLD, DEVIO_DATA_BOOL, highThresholdVOC);}
	if( lastValidMsgData.highThresholdCO2.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_CO2_HIGHTHRESHOLD, DEVIO_DATA_BOOL, highThresholdCO2);}
	if( lastValidMsgData.lowThresholdTemp.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_TEMP_LOWTHRESHOLD, DEVIO_DATA_BOOL, lowThresholdTemp);}
	if( lastValidMsgData.lowThresholdTemp2.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_TEMP2_LOWTHRESHOLD, DEVIO_DATA_BOOL, lowThresholdTemp2);}
	if( lastValidMsgData.lowThresholdHR.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_HR_LOWTHRESHOLD, DEVIO_DATA_BOOL, lowThresholdHR);}
	if( lastValidMsgData.lowThresholdVOC.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_VOC_LOWTHRESHOLD, DEVIO_DATA_BOOL, lowThresholdVOC);}
	if( lastValidMsgData.lowThresholdCO2.valid()){SET_HISTORICAL_ALARM_RECORD(ADD_CO2_LOWTHRESHOLD, DEVIO_DATA_BOOL, lowThresholdCO2);}
	// measure Frame
	
	for (PeriodicDataMapTOR::iterator it = lastValidMsgData.periodicTOR1.begin(); it != lastValidMsgData.periodicTOR1.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_TORx) %1).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapTOR::iterator it = lastValidMsgData.periodicTOR2.begin(); it != lastValidMsgData.periodicTOR2.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_TORx) %2).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapTOR::iterator it = lastValidMsgData.periodicTOR3.begin(); it != lastValidMsgData.periodicTOR3.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_TORx) %3).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapTOR::iterator it = lastValidMsgData.periodicTOR4.begin(); it != lastValidMsgData.periodicTOR4.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_TORx) %4).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_BOOL;
		devioHistoRecord.sValue.b = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCounter::iterator it = lastValidMsgData.periodicCounter1.begin(); it != lastValidMsgData.periodicCounter1.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_IDXx) %1).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCounter::iterator it = lastValidMsgData.periodicCounter2.begin(); it != lastValidMsgData.periodicCounter2.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_IDXx) %2).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCounter::iterator it = lastValidMsgData.periodicCounter3.begin(); it != lastValidMsgData.periodicCounter3.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_IDXx) %3).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCounter::iterator it = lastValidMsgData.periodicCounter4.begin(); it != lastValidMsgData.periodicCounter4.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + (boost::format(ADD_IDXx) %4).str();
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapTemp::iterator it = lastValidMsgData.periodicTemp.begin(); it != lastValidMsgData.periodicTemp.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_TEMP;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapTemp::iterator it = lastValidMsgData.periodicTemp2.begin(); it != lastValidMsgData.periodicTemp2.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_TEMP2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapHR::iterator it = lastValidMsgData.periodicHR.begin(); it != lastValidMsgData.periodicHR.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_HR;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE;
		devioHistoRecord.sValue.d = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapVOC::iterator it = lastValidMsgData.periodicVOC.begin(); it != lastValidMsgData.periodicVOC.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_VOC;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}

	for (PeriodicDataMapCO2::iterator it = lastValidMsgData.periodicCO2.begin(); it != lastValidMsgData.periodicCO2.end(); ++it)
	{
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) );
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + ADD_CO2;
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
		devioHistoRecord.usObjectType = DEVIO_DATA_UINT;
		devioHistoRecord.sValue.ui = it->second;
		devioHistoRecord.sTime.ulTimeT = it->first;
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord );
		devioHistoRecord.usState = DEVIO_OK;
	}
}

void DecoderATIM_ACW_v3::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_KIND,DEVIO_DATA_USHORT,isFr? "TypeMessage":"MessageKind","",Model,deviceID, "","",OneDevice);
	
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_TMP, DEVIO_DATA_BOOL,"IsTmp","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_MEASURE, DEVIO_DATA_BOOL,isFr? "TrameMesure":"MeasureFrame","",Model,deviceID, "","",OneDevice);		
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_IS_NEW_GENERATION, DEVIO_DATA_BOOL,isFr? "NouvelleGeneration":"NewGeneration","",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_SAMPLES_NBR, DEVIO_DATA_BYTE,isFr? "NombreEchantillons":"SamplesNbr","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HISTORY_DEPTH, DEVIO_DATA_BYTE,isFr? "ProfondeurHistorique":"HistoryDepth","",Model,deviceID, "","",OneDevice);		
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TRANSMISSION_PERIOD,	DEVIO_DATA_USHORT,isFr? "PeriodeEmission":"TransmissionPeriod","",Model,deviceID, "","",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VIDLE, DEVIO_DATA_USHORT,isFr? "TensionAlimRepos":"IdleSupplyVoltage","",Model,deviceID, "","mV",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VTX,	DEVIO_DATA_USHORT,isFr? "TensionAlimEmis":"TxSupplyVoltage","",Model,deviceID, "","mV",OneDevice);

	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MESSAGE_INDEX, DEVIO_DATA_USHORT,isFr? "IndexMessageErreur":"ErrorMessageIndex","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MESSAGE_LENGTH, DEVIO_DATA_USHORT,isFr? "LongueurMessageErreur":"ErrorMessageLength","",Model,deviceID, "","",OneDevice);
	DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CODE_ERROR, DEVIO_DATA_USHORT,isFr? "CodeErreur":"ErrorCode","",Model,deviceID, "","",OneDevice);
	//DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_MESSAGE_TEXT, DEVIO_DATA_STRING,isFr? "MessageErreur":"ErrorMessage","",Model,deviceID, "","",OneDevice);

	if(Model == MODEL_ACW_V3_MR4)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WIRECUT,	DEVIO_DATA_BYTE,isFr? "EntreeWIRECUT":"WIRECUTInput","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_WIRECUT_CURRENT_STATE, DEVIO_DATA_BYTE,isFr? "EtatActuelWIRECUT":"WIRECUTCurrentState","",Model,deviceID, "","",OneDevice);		
	}
	if(Model == MODEL_ACW_V3_MR4 || MODEL_ACW_V3_TMxP)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx) %1).str(), DEVIO_DATA_UINT,"Index1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx) %2).str(), DEVIO_DATA_UINT,"Index2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx) %3).str(), DEVIO_DATA_UINT,"Index3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx) %4).str(), DEVIO_DATA_UINT,"Index4","",Model,deviceID, "","",OneDevice);

		// Trame d’alerte
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_HIGHTHRESHOLD) %1).str(), DEVIO_DATA_BOOL,isFr? "HighThresholdIndex1":"SeuilHautIndex1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_LOWTHRESHOLD) %1).str(), DEVIO_DATA_BOOL,isFr? "LowThresholdIndex1":"SeuilBasIndex1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_HIGHTHRESHOLD) %2).str(), DEVIO_DATA_BOOL,isFr? "HighThresholdIndex2":"SeuilHautIndex2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_LOWTHRESHOLD) %2).str(), DEVIO_DATA_BOOL,isFr? "LowThresholdIndex2":"SeuilBasIndex2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_HIGHTHRESHOLD) %3).str(), DEVIO_DATA_BOOL,isFr? "HighThresholdIndex3":"SeuilHautIndex3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_LOWTHRESHOLD) %3).str(), DEVIO_DATA_BOOL,isFr? "LowThresholdIndex3":"SeuilBasIndex3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_HIGHTHRESHOLD) %4).str(), DEVIO_DATA_BOOL,isFr? "HighThresholdIndex4":"SeuilHautIndex4","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_IDXx_LOWTHRESHOLD) %4).str(), DEVIO_DATA_BOOL,isFr? "LowThresholdIndex4":"SeuilBasIndex4","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_TORx) %1).str(), DEVIO_DATA_BOOL,"TOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_TORx) %2).str(), DEVIO_DATA_BOOL,"TOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_TORx) %3).str(), DEVIO_DATA_BOOL,"TOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_TORx) %4).str(), DEVIO_DATA_BOOL,"TOR4","",Model,deviceID, "","",OneDevice);

		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_ALARM_TORx) %1).str(), DEVIO_DATA_BOOL,"ALARM_TOR1","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_ALARM_TORx) %2).str(), DEVIO_DATA_BOOL,"ALARM_TOR2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_ALARM_TORx) %3).str(), DEVIO_DATA_BOOL,"ALARM_TOR3","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,(boost::format(ADD_ALARM_TORx) %4).str(), DEVIO_DATA_BOOL,"ALARM_TOR4","",Model,deviceID, "","",OneDevice);
	}

	if(Model == MODEL_ACW_V3_THAQ)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP, DEVIO_DATA_DOUBLE,"TEMP","",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR, DEVIO_DATA_DOUBLE,"HR","",Model,deviceID, "","Humidite",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOC, DEVIO_DATA_UINT,"VOC","",Model,deviceID, "","ppb",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2, DEVIO_DATA_UINT,"CO2","",Model,deviceID, "","ppm",OneDevice);

		// Trame d’alerte
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdTemp":"SeuilHautTemp","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdTemp":"SeuilBasTemp","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdHR":"SeuilHautRH","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_HR_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdHR":"SeuilBasRH","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOC_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdVOC":"SeuilHautCOV","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_VOC_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdVOC":"SeuilBasCOV","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdCO2":"SeuilHautCO2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_CO2_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdCO2":"SeuilBasCO2","",Model,deviceID, "","",OneDevice);
	}

	if(Model == MODEL_ACW_V3_TMxP)
	{
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP, DEVIO_DATA_DOUBLE,"TEMP","TEMP",Model,deviceID, "","Temperature",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP2, DEVIO_DATA_DOUBLE,"TEMP2","TEMP",Model,deviceID, "","Temperature",OneDevice);

		// Trame d’alerte -> A threshold alert can only be triggered by a temperature channel.
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdTemp":"SeuilHautTemp","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdTemp":"SeuilBasTemp","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP2_HIGHTHRESHOLD, DEVIO_DATA_BOOL,isFr? "HighThresholdTemp2":"SeuilHautTemp2","",Model,deviceID, "","",OneDevice);
		DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_TEMP2_LOWTHRESHOLD, DEVIO_DATA_BOOL,isFr? "LowThresholdTemp2":"SeuilBasTemp2","",Model,deviceID, "","",OneDevice);
	}
}
}}