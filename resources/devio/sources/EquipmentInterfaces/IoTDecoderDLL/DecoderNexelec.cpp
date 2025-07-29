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

#include "DecoderNexelec.h"
#include "Nexelec.h"
#include <DevIOKitValue.h>
#include <DevIoKitMemory.h>
#include <bitset>

namespace DevIO { namespace IoT {

#define COPY_FIELD(f) do { if( msgData.f.validAndNewerThan(f) ) { if( !f.valid()) usDataNumber += 1; f = msgData.f ; } } while(0)

void DecoderNexelec::MessageData::operator=(const MessageData& msgData)
{
	if( msgData.HasTimestamp && (msgData.Timestamp > Timestamp ) )
	{
		Timestamp = msgData.Timestamp;
		HasTimestamp = msgData.HasTimestamp;
	}

	COPY_FIELD(SNR);
	COPY_FIELD(LinkQuality);
	COPY_FIELD(SeqNumber);
	COPY_FIELD(RSSI);
	COPY_FIELD(DownlinkAllowed);
	COPY_FIELD(SignalLevel);
	COPY_FIELD(fcnt);

	COPY_FIELD(Kind);
	if( msgData.Product.validAndNewerThan(Product) )
	{
		/*if( !Product.valid())
			usDataNumber += 1;*/

		Product = msgData.Product ;
	}
	
	COPY_FIELD(CO2);
	COPY_FIELD(IAQ_CO2);
	COPY_FIELD(IAQ_COV);
	COPY_FIELD(T_CO2_1);
	COPY_FIELD(T_CO2_2);
	COPY_FIELD(IsCO2Alerts);
	COPY_FIELD(IsLedQAI);
	COPY_FIELD(Conf_Delta_CO2);
	COPY_FIELD(Autocalibration_CO2);
	COPY_FIELD(Status_Year);
	COPY_FIELD(Status_Month);
	COPY_FIELD(Status_Day);
	COPY_FIELD(Status_Hour);
	COPY_FIELD(Status_Minute);
	COPY_FIELD(Conf_T_CO2_1);
	COPY_FIELD(Conf_T_CO2_2);
	COPY_FIELD(Start_Time_Period1);
	COPY_FIELD(Start_Time_Period2);
	COPY_FIELD(Duration_Period1);
	COPY_FIELD(Duration_Period2);
	COPY_FIELD(Period1_Activate);
	COPY_FIELD(Period2_Activate);
	COPY_FIELD(Altitude);

	COPY_FIELD(Humidity);
	COPY_FIELD(Temperature);
	COPY_FIELD(IAQ_GLOBAL);
	COPY_FIELD(IAQ_SRC);
	COPY_FIELD(IAQ_DRY);
	COPY_FIELD(IAQ_MOULD);
	COPY_FIELD(IAQ_DM);
	COPY_FIELD(HCI);
	COPY_FIELD(FRAME_INDEX);
	COPY_FIELD(T_TH1);
	COPY_FIELD(T_TH2);
	COPY_FIELD(Period);
	COPY_FIELD(Button);
	COPY_FIELD(BatteryLevel);
	COPY_FIELD(HWStatus);
	COPY_FIELD(IsNotifButton);
	COPY_FIELD(IsRealTimeData);
	COPY_FIELD(IsDatalog);
	COPY_FIELD(IsTempAlerts);
	COPY_FIELD(IsKeepalive);
	COPY_FIELD(IsOrangeLED);
	COPY_FIELD(Conf_Delta_Temp);
	COPY_FIELD(Conf_Delta_Hum);
	COPY_FIELD(Conf_Keepalive_Period);
	COPY_FIELD(Conf_Meas_Period);
	COPY_FIELD(Conf_T_Temp1);
	COPY_FIELD(Conf_T_Temp2);
	COPY_FIELD(Conf_Datalog_Decimation);
	COPY_FIELD(Product_Activation_Counter);

	if (msgData.CO2Map.size())
	{
		for (std::map<time_t, USHORT>::const_iterator it = msgData.CO2Map.begin(); it != msgData.CO2Map.end(); ++it)
		{
			CO2Map[it->first] = it->second;
		}
	}
	if (msgData.HumidityMap.size())
	{
		for(std::map<time_t, double>::const_iterator it = msgData.HumidityMap.begin(); it != msgData.HumidityMap.end(); ++it)
		{
			HumidityMap[it->first] = it->second;
		}
	}
	if (msgData.TemperatureMap.size())
	{	
		for (std::map<time_t, double>::const_iterator it = msgData.TemperatureMap.begin(); it != msgData.TemperatureMap.end(); ++it)
		{
			TemperatureMap[it->first] = it->second;
		}
	}

	COPY_FIELD(Conf_SW_Version);
	COPY_FIELD(Conf_NFC_Status);
	COPY_FIELD(Atmo_PM1);
	COPY_FIELD(Atmo_PM2_5);
	COPY_FIELD(Atmo_PM10);
	COPY_FIELD(Atmo_Temperature);
	COPY_FIELD(Atmo_Humidity);
	COPY_FIELD(Atmo_Formaldehyde);
	COPY_FIELD(Atmo_Pressure);
	COPY_FIELD(Atmo_FrameIndex);
	COPY_FIELD(Atmo_PMStatus);
	COPY_FIELD(Atmo_FormaldehydeStatus);
	COPY_FIELD(Atmo_PressureStatus);
	COPY_FIELD(Atmo_AccelerometerStatus);
	COPY_FIELD(Atmo_PendingJoin);
	COPY_FIELD(Atmo_ActivationTime);
	COPY_FIELD(Atmo_LEDEnabled);
	COPY_FIELD(Atmo_LEDFunction);
	COPY_FIELD(Atmo_IAQLevel);
	COPY_FIELD(Atmo_KeepAliveEnabled);
	COPY_FIELD(Atmo_KeepAlivePeriod);
	COPY_FIELD(Atmo_CO2Low);
	COPY_FIELD(Atmo_CO2High);
	
	COPY_FIELD(ProductType);
	COPY_FIELD(CO2);
	COPY_FIELD(COV);
	COPY_FIELD(Luminosity);
	COPY_FIELD(AverageNoise);
	COPY_FIELD(NoisePeak);
	COPY_FIELD(OccupancyRate);
	COPY_FIELD(HardwareVersion);
	COPY_FIELD(SoftwareVersion);
	COPY_FIELD(HardwareStatus);
	COPY_FIELD(TempHumStatus);
	COPY_FIELD(CO2Status);
	COPY_FIELD(COVStatus);
	COPY_FIELD(PIRStatus);
	COPY_FIELD(MicrophoneStatus);
	COPY_FIELD(LuminosityStatus);
	COPY_FIELD(Year);
	COPY_FIELD(Month);
	COPY_FIELD(Day);
	COPY_FIELD(Hour);
	COPY_FIELD(Minute);
	COPY_FIELD(ReconfigurationSource);
	COPY_FIELD(ReconfigurationStatus);
	COPY_FIELD(ButtonEnabled);
	COPY_FIELD(NFCStatus);
	COPY_FIELD(LoraRegion);
	COPY_FIELD(MeasurePeriod);
	COPY_FIELD(RepNbr);
	COPY_FIELD(RecordsNbr);
	COPY_FIELD(BatteryVoltage);
	COPY_FIELD(SdStatus);
	COPY_FIELD(CumulativeProductActivationTime);
	COPY_FIELD(TimeSinceLastManualCalibration);
	COPY_FIELD(AntiTearSensorStatus);
	COPY_FIELD(CO2Enabled);
	COPY_FIELD(COVEnabled);
	COPY_FIELD(PIREnabled);
	COPY_FIELD(MicrophoneEnabled);
	COPY_FIELD(SDEnabled);
	COPY_FIELD(AutomaticCalibrationEnabled);
	COPY_FIELD(MediumCO2Threshold);
	COPY_FIELD(HighCO2Threshold);
	COPY_FIELD(LedEnabled);
	COPY_FIELD(OrangeLEDEnabled);
	COPY_FIELD(BuzzerEnabled);
	COPY_FIELD(BuzzerConfirmationEnabled);
	COPY_FIELD(LedBuzzerSource);
	COPY_FIELD(ButtonNotificationEnabled);
	COPY_FIELD(PeriodicalDataEnabled);
	COPY_FIELD(DataTransmissionPeriod);
	COPY_FIELD(DeltaCO2);
	COPY_FIELD(DeltaTemperature);
	COPY_FIELD(HistoricalCO2DataEnabled);
	COPY_FIELD(HistoricalTemperatureDataEnabled);
	COPY_FIELD(ConfRecordsNbr);
	COPY_FIELD(ConfRepNbr);
	COPY_FIELD(TransmissionPeriodOfHistoricalMessage);
	COPY_FIELD(NetworkJoinStatus);
}

//////////////////////////////////////////////////////////////////////////////////////////////
DecoderNexelec::DecoderNexelec(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf)
	: IDecoder(piInterface,model,historicalRequest,serverName,intf)
	, m_model(model)
{
}
//Decoder le message
void DecoderNexelec::MessageData::setSnr(double aSNR,unsigned long aTime)
{
	this->SNR = makeParameter(aSNR, (long) aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setRssi(double aRssiValue,unsigned long aTime)
{
	this->RSSI = makeParameter(aRssiValue, (long) aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
{
	this->DownlinkAllowed = makeParameter((aDownlinkAllowedStr == "true") ? true : false, (long)aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
{
	this->LinkQuality = makeParameter(aLnkQuality, (long) aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
{
	this->SeqNumber = makeParameter((unsigned long) aSeqNumber, (long) aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
{
	this->SignalLevel = makeParameter(aSignalLevel, (long) aTime);
	this->usDataNumber++;
}
void DecoderNexelec::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
{
	this->fcnt = makeParameter(aFcntValue, (long) aTime);
	this->usDataNumber++;
}

bool DecoderNexelec::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
{
	MessageData& msgData= static_cast<MessageData&>(commonMsg); 
	if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
	{
		msgData.Timestamp = timestamp ;
		msgData.HasTimestamp = true;

		//Data
		std::vector<byte> data = HexStringToBytes(payload_cleartext);
		if (data.size() > 0) //-- Premier Octet (type de produit & type de message)
		{
			if(m_model == MODEL_NEXELEC_FEEL || m_model == MODEL_NEXELEC_RISE 
				|| m_model == MODEL_NEXELEC_MOVE || m_model == MODEL_NEXELEC_SIGN)
			{
				msgData.Product = makeParameter((ProductType)(data[0]), msgData.Timestamp); // byte 0
				msgData.Kind = makeParameter((byte)(data[1]), msgData.Timestamp);	// byte 1
				msgData.usDataNumber += 1;
			}
			else
			{
				msgData.Product = makeParameter((ProductType)((data[0] >> 4) &0x0F), msgData.Timestamp); // byte 0 : 4-7
				if (msgData.Product != Atmo_Lora)
				{
					msgData.Kind = makeParameter((byte)(data[0] & 0x0F), msgData.Timestamp); // byte 0 : 0-3
					msgData.usDataNumber += 1;
				}
			}
		}

		switch(msgData.Product)
		{
			case InsafeCarbon:
			case InsafeCarbon_LoRa:
				DecodeInsafeCarbonMessage(data, msgData);
				break;
			case InsafePilot:
			case InsafePilot_LoRa:
				DecodeInsafePilotMessage(data, msgData);
				break;
			case Atmo_Lora:
				DecodeAtmoLoraMessage(data, msgData);
				break;
			case FEEL:
			case RISE:
			case MOVE:
			case SIGN:
				DecodeFEELRISEMOVESIGNMessage(data, msgData);
				break;
			default:
				return false;
		}
	}

return true;
}

void DecoderNexelec::DecodeAlertesTemp(std::vector<byte> data, MessageData& msgData)
{
	if(data.size() < 3)
		return;

	msgData.Temperature = makeParameter( ((double)(data[1]) * 2/10), msgData.Timestamp);			// pas = 0.2 Degré Celsius
	msgData.T_TH1 = makeParameter( (data[2] & 0x80) != 0, msgData.Timestamp);						// byte 2 : 7
	msgData.T_TH2 = makeParameter( (data[2] & 0x40) != 0, msgData.Timestamp);						// byte 2 : 6
	msgData.FRAME_INDEX = makeParameter( (byte)((data[2] >> 3) & 0x07), msgData.Timestamp);			// byte 2 : 3-5
	msgData.usDataNumber+=4;
}

void DecoderNexelec::DecodeButton(std::vector<byte> data, MessageData& msgData)
{
	if(data.size() < 2)
		return;

	msgData.Button = makeParameter( (byte)((data[1] >> 5) & 0x07), msgData.Timestamp);				// byte 1 : 5-7
	msgData.FRAME_INDEX = makeParameter( (byte)((data[1] >> 2) & 0x07), msgData.Timestamp);			// byte 1 : 2-4
	msgData.usDataNumber+= 2;
}

void DecoderNexelec::DecodeGeneralConfig(std::vector<byte> data, MessageData& msgData)
{
	msgData.IsNotifButton = makeParameter( (data[1] & 0x40) != 0, msgData.Timestamp);				// byte 1 : 6
	msgData.IsRealTimeData = makeParameter( (data[1] & 0x20) != 0, msgData.Timestamp);				// byte 1 : 5
	msgData.IsDatalog = makeParameter( (data[1] & 0x10) != 0, msgData.Timestamp);					// byte 1 : 4
	msgData.IsTempAlerts = makeParameter( (data[1] & 0x08) != 0, msgData.Timestamp);				// byte 1 : 3
	msgData.Conf_Meas_Period = makeParameter( (USHORT)data[2], msgData.Timestamp);					// byte 2 : 0-7 minutes
	msgData.Conf_Datalog_Decimation = makeParameter((USHORT)data[3], msgData.Timestamp);			// byte 3 : 0-7
	msgData.Conf_T_Temp1 = makeParameter( ((double)(data[4]) * 2/10), msgData.Timestamp);			// byte 4 : 0-7 pas = 0.2 Degré Celsius
	msgData.Conf_T_Temp2 = makeParameter( ((double)(data[5]) * 2/10), msgData.Timestamp);			// byte 5 : 0-7 pas = 0.2 Degré Celsius
	msgData.Conf_Delta_Temp = makeParameter( ((double)(data[6]) / 10), msgData.Timestamp);			// byte 6 : 0-7 pas = 0.1 Degré Celsius
	msgData.Conf_Delta_Hum = makeParameter(( (double)(data[7]) * 5/10), msgData.Timestamp);			// byte 7 : 0-7 pas = 0.5 HR
	msgData.usDataNumber+= 10;
}

void DecoderNexelec::DecodeStatus(std::vector<byte> data, MessageData& msgData)
{
	msgData.BatteryLevel = makeParameter( (byte)((data[1] >> 6) & 0x03), msgData.Timestamp);		// byte 1 : 6-7
	msgData.HWStatus= makeParameter( (data[1] & 0x20) != 0, msgData.Timestamp);						// byte 1 : 5
	msgData.FRAME_INDEX = makeParameter( (byte)((data[1] >> 2) & 0x07), msgData.Timestamp);			// byte 1 : 2-4
	msgData.usDataNumber+=3;
}

void DecoderNexelec::DecodeInsafeCarbonMessage(std::vector<byte> data, MessageData& msgData)
{
	switch(msgData.Kind)
	{
		case 0: // Analyse hebdomadaire 
		case 1: // Analyse quotidienne 
			break;
		case 2: // Données temps reel 
			{
				if(data.size() < 7)
					return;

				msgData.CO2 = makeParameter( (USHORT)((USHORT)(data[1]) * 20), msgData.Timestamp);				// pas = 20ppm
				msgData.Temperature = makeParameter( ((double)(data[2]) * 2/10), msgData.Timestamp);			// pas = 0.2 Degré Celsius
				msgData.Humidity = makeParameter( ((double)(data[3]) * 5/10), msgData.Timestamp);				// pas = 0.5 HR
				msgData.IAQ_GLOBAL = makeParameter( (byte)((data[4] >> 5) & 0x07), msgData.Timestamp);			// byte 4 : 5-7
				msgData.IAQ_SRC	= makeParameter( (byte)((data[4] >> 1) & 0x0F), msgData.Timestamp);				// byte 4 : 1-4
				msgData.IAQ_CO2 = makeParameter( (BYTE)(((data[4] << 2) & 0x04) + ((data[5] >> 6) & 0x03)), msgData.Timestamp);// byte 4 : 0 , byte 5 : 6-7
				msgData.IAQ_DRY = makeParameter( (byte)((data[5] >> 3) & 0x07), msgData.Timestamp);				// byte 5 : 3-5
				msgData.IAQ_MOULD = makeParameter( (byte)(data[5] & 0x07), msgData.Timestamp);					// byte 5 : 0-2
				msgData.IAQ_DM = makeParameter( (byte)((data[6] >> 5) & 0x07), msgData.Timestamp);				// byte 6 : 5-7
				msgData.HCI = makeParameter( (byte)((data[6] >> 3) & 0x03), msgData.Timestamp);					// byte 6 : 3-4
				msgData.FRAME_INDEX = makeParameter( (byte)(data[6] & 0x07), msgData.Timestamp);				// byte 6 : 0-2
				msgData.usDataNumber+= 11;
			}
			break;
		case 3: // Statut produit 
			{
				if(data.size() < 8)
					return;

				DecodeStatus(data, msgData);
				msgData.Product_Activation_Counter = makeParameter( (USHORT)data[2], msgData.Timestamp);			// byte 2 : 0-7 - mois
				msgData.Autocalibration_CO2 = makeParameter( (USHORT)((USHORT)(data[3]) * 20), msgData.Timestamp);	// byte 3 : 0-7 - pas = 20ppm
				msgData.Status_Year = makeParameter( (byte)((data[4] >> 2) & 0x3F), msgData.Timestamp);				// byte 4 : 2-7
				msgData.Status_Month = makeParameter( (byte)(((data[4] << 2) & 0x0F) + ((data[5] >> 6) & 0x03)), msgData.Timestamp);	// byte 4: 1 byte 5: 6-7
				msgData.Status_Day = makeParameter( (byte)((data[5] >> 1) & 0x1F), msgData.Timestamp);				// byte 5: 1-5
				msgData.Status_Hour = makeParameter( (byte)(((data[5] << 4) & 0x08) + ((data[6] >> 4) & 0x0F)), msgData.Timestamp);		// byte 5: 0 byte 6: 4-7 
				msgData.Status_Minute = makeParameter( (byte)(((data[6] << 2) & 0x3F) + ((data[7] >> 6) & 0x03)), msgData.Timestamp);	// byte 6: 3 byte 7: 6-7
				msgData.usDataNumber+= 7;
			}
			break;
		case 4: // Appui bouton 
			DecodeButton(data, msgData);
			break;
		case 5: // Données datalog 
			{
				if(data.size() < 11)
					return;

				msgData.CO2 = makeParameter((USHORT)((USHORT)(data[7]) * 20), msgData.Timestamp);				// pas = 20ppm
				msgData.Temperature = makeParameter(((double)(data[8]) * 2 / 10), msgData.Timestamp);			// pas = 0.2 Degré Celsius
				msgData.Humidity = makeParameter(((double)(data[9]) * 5 / 10), msgData.Timestamp);				// pas = 0.5 HR
				msgData.usDataNumber += 3;
				time_t time = msgData.Timestamp;
													
				msgData.Period = makeParameter( (USHORT)((USHORT)((data[10] >> 4) &0x0F) * 10), msgData.Timestamp);//byte 10 : 4-7,pas = 10 min	
				time -= msgData.Period * 60;
				msgData.CO2Map[time] = (USHORT)(data[4]) * 20;													// pas = 20ppm
				msgData.TemperatureMap[time] = (double)(data[5]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[6]) * 5/10;											// pas = 0.5 HR

				time -= msgData.Period * 60;
				msgData.CO2Map[time] = (USHORT)(data[1]) * 20;													// pas = 20ppm
				msgData.TemperatureMap[time] = (double)(data[2]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[3]) * 5/10;											// pas = 0.5 HR
				
				msgData.FRAME_INDEX = makeParameter( (byte)((data[10]>> 1) & 0x07), msgData.Timestamp);			// byte 10 : 1-3
				msgData.usDataNumber+= 2;
			}
			break;
		case 6: // Alertes Température 
			DecodeAlertesTemp(data, msgData);
			break;
		case 7: // Alertes CO2 
			{
				if(data.size() < 3)
					return;

				msgData.CO2 = makeParameter( (USHORT)((USHORT)(data[1]) * 20), msgData.Timestamp);				// byte 1 pas = 20ppm
				msgData.T_CO2_1 = makeParameter( (data[2] & 0x10) != 0, msgData.Timestamp);						// byte 2 : 4
				msgData.T_CO2_2 = makeParameter( (data[2] & 0x08) != 0, msgData.Timestamp);						// byte 2 : 3
				msgData.FRAME_INDEX = makeParameter( (byte)((data[2]>> 5) & 0x07), msgData.Timestamp);			// byte 2 : 5-7
				msgData.usDataNumber+= 4;
			}
			break;
		case 8: // Configuration produit fonctions relatives au CO2 
			{
				if(data.size() < 9)
					return;

				msgData.Conf_T_CO2_1 = makeParameter( (USHORT)((USHORT)(data[1]) * 20), msgData.Timestamp);		// byte 1 pas = 20ppm
				msgData.Conf_T_CO2_2 = makeParameter( (USHORT)((USHORT)(data[2]) * 20), msgData.Timestamp);		// byte 2 pas = 20ppm
				msgData.Start_Time_Period1 = makeParameter( (USHORT)((data[3] >> 2) & 0x3F), msgData.Timestamp);// byte 3 : 2-7
				msgData.Duration_Period1 = makeParameter( (USHORT)(((data[3] << 4) & 0x3F) + ((data[4] >> 4) & 0x0F)), msgData.Timestamp);	// byte 3 : 1 byte 4 : 4-7
				msgData.Start_Time_Period2 = makeParameter( (USHORT)(((data[4] << 2) & 0x3F) + ((data[5] >> 6) & 0x03)), msgData.Timestamp);// byte 4 : 3 byte 5 : 6-7
				msgData.Duration_Period2 = makeParameter( (USHORT)(data[5] & 0x3F), msgData.Timestamp);			// byte 5 : 0-5
				msgData.Period1_Activate = makeParameter( (byte)data[6], msgData.Timestamp);					// byte 6 : 0-7
				msgData.Period2_Activate = makeParameter( (byte)data[7], msgData.Timestamp);					// byte 7 : 0-7
				msgData.Altitude = makeParameter( (USHORT)((USHORT)(data[8]) * 50), msgData.Timestamp);			// byte 8 : 0-7c pas = 50 m
				msgData.usDataNumber+= 9;
			}
			break;
		case 9: // Configuration produit fonctions générales 
			{
				if((m_model == MODEL_NEXELEC_INSAFE_CARBON && data.size() < 10) || 
					(m_model == MODEL_NEXELEC_INSAFE_CARBON_V2 && data.size() < 12))
					return;

				msgData.IsLedQAI = makeParameter( (data[1] & 0x80) != 0, msgData.Timestamp);					// byte 1 : 7
				msgData.IsCO2Alerts = makeParameter( (data[1] & 0x04) != 0, msgData.Timestamp);					// byte 1 : 2
				msgData.IsKeepalive = makeParameter( (data[1] & 0x02) != 0, msgData.Timestamp);					// byte 1 : 1
				msgData.Conf_Delta_CO2 = makeParameter( (USHORT)((USHORT)(data[8]) * 20), msgData.Timestamp);	// byte 8 : 0-7 pas = 20ppm
				msgData.Conf_Keepalive_Period = makeParameter( (USHORT)data[9], msgData.Timestamp);				// byte 9 : 0-7 heure
				msgData.usDataNumber+= 5;

				if( m_model == MODEL_NEXELEC_INSAFE_CARBON_V2)
				{
					msgData.IsOrangeLED = makeParameter( (data[1] & 0x01) != 0, msgData.Timestamp);					// byte 1 : 0
					msgData.Conf_SW_Version = makeParameter( (USHORT)data[10], msgData.Timestamp);					// byte 10 : 0-7
					msgData.Conf_NFC_Status = makeParameter( (byte)((data[11] >> 6) & 0x03), msgData.Timestamp);	// byte 11 : 6-7
					msgData.usDataNumber+= 3;
				}

				DecodeGeneralConfig(data, msgData);
			}
			break;
		case 10: //Keepalive
		default:
			break;
	}
}

void DecoderNexelec::DecodeInsafePilotMessage(std::vector<byte> data, MessageData& msgData)
{
	switch(msgData.Kind)
	{
		case 0: // Statut produit 
			{
				if(data.size() < 2)
					return;

				DecodeStatus(data, msgData);
			}
			break;
		case 1: // Données en temps réel 
			{
				if(data.size() < 6)
					return;

				msgData.Temperature = makeParameter( ((double)(data[1]) * 2/10), msgData.Timestamp);	// pas = 0.2 Degré Celsius
				msgData.Humidity = makeParameter( ((double)(data[2]) * 5/10), msgData.Timestamp);		// pas = 0.5 HR
				msgData.IAQ_GLOBAL = makeParameter( (byte)((data[3] >> 5) & 0x07), msgData.Timestamp);	// byte 3 : 5-7
				msgData.IAQ_SRC	= makeParameter( (byte)((data[3] >> 1) & 0x0F), msgData.Timestamp);		// byte 3 : 1-4
				msgData.IAQ_DRY = makeParameter( (BYTE)(((data[3] << 2) & 0x04) + ((data[4] >> 6) & 0x03)), msgData.Timestamp);// byte 3 : 0 , byte 4 : 6-7
				msgData.IAQ_MOULD = makeParameter( (byte)((data[4] >> 3) & 0x07), msgData.Timestamp);	// byte 4 : 3-5
				msgData.IAQ_DM = makeParameter( (byte)(data[4] & 0x07), msgData.Timestamp);				// byte 4 : 0-2
				msgData.HCI = makeParameter( (byte)((data[5] >> 6) & 0x03), msgData.Timestamp);			// byte 5 : 6-7
				msgData.FRAME_INDEX = makeParameter( (byte)((data[5] >> 3) & 0x07), msgData.Timestamp);	// byte 5 : 3-5
				msgData.usDataNumber+= 9;
			}
			break;
		case 2: // Données datalog 
			{
				if(data.size() < 12)
					return;

				msgData.Temperature = makeParameter(((double)(data[9]) * 2 / 10), msgData.Timestamp);	// pas = 0.2 Degré Celsius
				msgData.Humidity = makeParameter(((double)(data[10]) * 5 / 10), msgData.Timestamp);		// pas = 0.5 HR
				msgData.usDataNumber += 2;

				time_t time = msgData.Timestamp;

				msgData.Period = makeParameter( (USHORT)((USHORT)((data[11] >> 4) &0x0F) * 10), msgData.Timestamp);//byte 11 : 4-7,pas = 10 min	
				time -= msgData.Period * 60;
				msgData.TemperatureMap[time] = (double)(data[7]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[8]) * 5/10;											// pas = 0.5 HR

				time -= msgData.Period * 60;
				msgData.TemperatureMap[time] = (double)(data[5]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[6]) * 5/10;											// pas = 0.5 HR

				time -= msgData.Period * 60;
				msgData.TemperatureMap[time] = (double)(data[3]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[4]) * 5/10;											// pas = 0.5 HR

				time -= msgData.Period * 60;
				msgData.TemperatureMap[time] = (double)(data[1]) * 2/10;										// pas = 0.2 Degré Celsius
				msgData.HumidityMap[time] = (double)(data[2]) * 5/10;											// pas = 0.5 HR
				
				msgData.FRAME_INDEX = makeParameter( (byte)((data[11]>> 1) & 0x07), msgData.Timestamp);			// byte 11 : 1-3
				msgData.usDataNumber+= 2;
			}
			break;
		case 3: // Configuration fonctions produit 
			{
				if(data.size() < 9)
					return;

				msgData.IsKeepalive = makeParameter( (data[1] & 0x04) != 0, msgData.Timestamp);					// byte 1 : 2
				msgData.Conf_Keepalive_Period= makeParameter( (USHORT)data[8], msgData.Timestamp);				// byte 8 : 0-7 heure
				msgData.usDataNumber+= 2;

				DecodeGeneralConfig(data, msgData);
			}
			break;
		case 4 : // Appui bouton
			DecodeButton(data, msgData);
			break;
		case 5: // Alerte Température 
			DecodeAlertesTemp(data, msgData);
			break;
		case 6: // Keepalive
		default:
			break;

	}
}

float DecoderNexelec::GetAtmoHum(unsigned int value)
{
	float ret;
	ret = ((float)value) / 2;
	return (ret);
}

float DecoderNexelec::GetHum(unsigned int value)
{
	float ret;
	ret = ((float)value) / 10;
	return (ret);
}

float DecoderNexelec::GetTemp(unsigned int value)
{
	float ret;
	ret = ((float)value) / 10 - 30;
	return (ret);
}

float DecoderNexelec::GetDeltaTemp(unsigned int value)
{
	float ret;
	ret = ((float)value) / 10;
	return (ret);
}

bool DecoderNexelec::GetValueWithRangeOfBits(unsigned int offset, unsigned int size, unsigned int * value)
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

void DecoderNexelec::DecodeAtmoLoraMessage(std::vector<byte> data, MessageData& msgData)
{
	msgData.ProductType = makeParameter((byte)(data[0]), msgData.Timestamp); // byte 0 
	msgData.usDataNumber += 1;
	msgData.Kind = makeParameter((byte)(data[1]), msgData.Timestamp); // byte 1
	msgData.usDataNumber += 1;

	int currentbit = 0;
	databits.resize(8 * data.size());
	for (size_t i = 0; i < data.size(); ++i) {
		std::bitset<8> bs4(data[i]);
		databits[currentbit] = bs4[7];
		databits[currentbit + 1] = bs4[6];
		databits[currentbit + 2] = bs4[5];
		databits[currentbit + 3] = bs4[4];
		databits[currentbit + 4] = bs4[3];
		databits[currentbit + 5] = bs4[2];
		databits[currentbit + 6] = bs4[1];
		databits[currentbit + 7] = bs4[0];
		currentbit += 8;
	}
	unsigned int value = 0;
	switch (msgData.Kind)
	{
		case 0x01: // Real TIme
			if (GetValueWithRangeOfBits(16, 11, &value))
			{
				msgData.Atmo_PM1 = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(27, 11, &value))
			{
				msgData.Atmo_PM2_5= makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(38, 11, &value))
			{
				msgData.Atmo_PM10 = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(49, 10, &value))
			{
				msgData.Atmo_Temperature = makeParameter((float)GetTemp(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(59, 8, &value))
			{
				msgData.Atmo_Humidity = makeParameter((float)GetAtmoHum(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(67, 14, &value))
			{
				msgData.CO2 = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(81, 14, &value))
			{
				msgData.COV = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(95, 10, &value))
			{
				msgData.Atmo_Formaldehyde = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(133, 8, &value))
			{
				msgData.Luminosity = makeParameter((USHORT)(value*5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(141, 7, &value))
			{
				msgData.AverageNoise = makeParameter((USHORT)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(148, 7, &value))
			{
				msgData.NoisePeak = makeParameter((USHORT)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(155, 8, &value))
			{
				msgData.OccupancyRate = makeParameter((USHORT)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(163, 10, &value))
			{
				msgData.Atmo_Pressure = makeParameter((USHORT)(value + 300), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(224, 3, &value))
			{
				msgData.Atmo_FrameIndex = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 0x02: // Status FRame
			if (GetValueWithRangeOfBits(16, 8, &value))
			{
				msgData.HardwareVersion = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(24, 8, &value))
			{
				msgData.SoftwareVersion = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(52, 1, &value))
			{
				msgData.HardwareStatus = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(53, 2, &value))
			{
				msgData.Atmo_PMStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(55, 2, &value))
			{
				msgData.TempHumStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(55, 2, &value))
			{
				msgData.TempHumStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(57, 2, &value))
			{
				msgData.Atmo_FormaldehydeStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(59, 2, &value))
			{
				msgData.CO2Status = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(61, 2, &value))
			{
				msgData.COVStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(63, 2, &value))
			{
				msgData.PIRStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(65, 2, &value))
			{
				msgData.MicrophoneStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(67, 2, &value))
			{
				msgData.Atmo_PressureStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(69, 2, &value))
			{
				msgData.Atmo_AccelerometerStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(71, 2, &value))
			{
				msgData.LuminosityStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(73, 1, &value))
			{
				msgData.HardwareStatus = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(74, 8, &value))
			{
				msgData.Atmo_ActivationTime = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(82, 6, &value))
			{
				msgData.Year = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(88, 4, &value))
			{
				msgData.Month = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(92, 5, &value))
			{
				msgData.Day = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(97, 5, &value))
			{
				msgData.Hour = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(102, 6, &value))
			{
				msgData.Minute = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 0x03: // Product Configuration
			if (GetValueWithRangeOfBits(16, 2, &value))
			{
				msgData.ReconfigurationSource = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(18, 2, &value))
			{
				msgData.ReconfigurationStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(20, 1, &value))
			{
				msgData.Atmo_LEDEnabled = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(21, 2, &value))
			{
				msgData.Atmo_LEDFunction = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(23, 1, &value))
			{
				msgData.Atmo_IAQLevel = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(24, 1, &value))
			{
				msgData.ButtonEnabled = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(25, 1, &value))
			{
				msgData.Atmo_KeepAliveEnabled = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(26, 2, &value))
			{
				msgData.NFCStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(29, 3, &value))
			{
				msgData.LoraRegion = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(32, 8, &value))
			{
				msgData.MeasurePeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(40, 8, &value))
			{
				msgData.Atmo_KeepAlivePeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(56, 8, &value))
			{
				msgData.Atmo_CO2Low = makeParameter((USHORT)(value*20), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(64, 8, &value))
			{
				msgData.Atmo_CO2High = makeParameter((USHORT)(value * 20), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		default:
			break;
	}
}

void DecoderNexelec::DecodeFEELRISEMOVESIGNMessage(std::vector<byte> data, MessageData& msgData)
{
	msgData.ProductType = makeParameter((byte)(data[0]), msgData.Timestamp); // byte 0 
	msgData.usDataNumber += 1;

	int currentbit = 0;
	databits.resize(8 * data.size());
	for (size_t i = 0; i < data.size(); ++i) {
		std::bitset<8> bs4(data[i]);
		databits[currentbit] = bs4[7];
		databits[currentbit + 1] = bs4[6];
		databits[currentbit + 2] = bs4[5];
		databits[currentbit + 3] = bs4[4];
		databits[currentbit + 4] = bs4[3];
		databits[currentbit + 5] = bs4[2];
		databits[currentbit + 6] = bs4[1];
		databits[currentbit + 7] = bs4[0];
		currentbit += 8;
	}

	unsigned int value = 0;
	switch(msgData.Kind)
	{
		case 1: // Données périodiques - LORAWAN
			if (GetValueWithRangeOfBits(16, 10, &value))
			{
				msgData.Temperature = makeParameter((double)GetTemp(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(26, 10, &value)) // 0- 1000 -> 0-100 %RH
			{
				msgData.Humidity = makeParameter((double)GetHum(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(36, 14, &value)) // 0-10000 -> 0-10000 ppm
			{
				msgData.CO2 = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(50, 14, &value)) // 0-15000 -> 0-15000 µg/m3
			{
				msgData.COV = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(64, 10, &value)) // 0-1020 -> 0-5100 lux
			{
				msgData.Luminosity = makeParameter((USHORT)(value * 5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(74, 1, &value))
			{
				msgData.ButtonEnabled = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(75, 7, &value)) // 35-120 -> 35-120 dB
			{
				msgData.AverageNoise = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(82, 7, &value)) // 35-120 -> 35-120 dB
			{
				msgData.NoisePeak = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(89, 7, &value)) // 0-100 -> 0-100 %
			{
				msgData.OccupancyRate = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(96, 3, &value))
			{
				msgData.IAQ_GLOBAL = makeParameter((byte) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(99, 4, &value))
			{
				msgData.IAQ_SRC = makeParameter((byte) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(103, 3, &value))
			{
				msgData.IAQ_CO2 = makeParameter((byte) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(106, 3, &value))
			{
				msgData.IAQ_COV = makeParameter((byte) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 2: // Données historisées CO2 - LORAWAN & SIGFOX
			{
				if (GetValueWithRangeOfBits(16, 6, &value))
				{
					msgData.RecordsNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				
				if (GetValueWithRangeOfBits(22, 8, &value)) // plage valide : 1 –144 -> 10–1440
					msgData.Period = makeParameter((USHORT)(value *10), msgData.Timestamp);

				if (GetValueWithRangeOfBits(30, 6, &value))
				{
					msgData.RepNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}

				if (GetValueWithRangeOfBits(36, 10, &value))
				{
					msgData.CO2 = makeParameter((USHORT)(value*5), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}	

				time_t time = msgData.Timestamp;
				size_t index = 46;
				while(GetValueWithRangeOfBits(index, 10, &value))
				{
					time -= msgData.Period * 60;
					msgData.CO2Map[time] = (USHORT)(value*5);
					index += 10;
				}
			}
			break;
		case 3: // Données historisées température - LORAWAN & SIGFOX
			{
				if (GetValueWithRangeOfBits(16, 6, &value))
				{
					msgData.RecordsNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				
				if (GetValueWithRangeOfBits(22, 8, &value)) // plage valide : 1 –144 -> 10–1440
					msgData.Period = makeParameter((USHORT)(value * 10), msgData.Timestamp);

				if (GetValueWithRangeOfBits(30, 6, &value))
				{
					msgData.RepNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}

				if (GetValueWithRangeOfBits(36, 10, &value))
				{
					msgData.Temperature = makeParameter((double)GetTemp(value), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}	

				time_t time = msgData.Timestamp;
				size_t index = 46;
				while(GetValueWithRangeOfBits(index, 10, &value))
				{
					time -= msgData.Period * 60;
					msgData.TemperatureMap[time] = (double)GetTemp(value);
					index += 10;
				}
			}
			break;
		case 4: // Données historisées humidité - LORAWAN & SIGFOX
			{
				if (GetValueWithRangeOfBits(16, 6, &value))
				{
					msgData.RecordsNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}
				
				if (GetValueWithRangeOfBits(22, 8, &value)) // plage valide : 1 –144 -> 10–1440
					msgData.Period = makeParameter((USHORT)(value * 10), msgData.Timestamp);

				if (GetValueWithRangeOfBits(30, 6, &value))
				{
					msgData.RepNbr = makeParameter((BYTE)value, msgData.Timestamp);
					msgData.usDataNumber += 1;
				}

				if (GetValueWithRangeOfBits(36, 10, &value))
				{
					msgData.Humidity = makeParameter((double)GetHum(value), msgData.Timestamp);
					msgData.usDataNumber += 1;
				}	

				time_t time = msgData.Timestamp;
				size_t index = 46;
				while(GetValueWithRangeOfBits(index, 10, &value))
				{
					time -= msgData.Period * 60;
					msgData.HumidityMap[time] = (double)GetHum(value);
					index += 10;
				}
			}
			break;
		case 5: //  Statut produit - LORAWAN
			if (GetValueWithRangeOfBits(16, 8, &value))
			{
				msgData.HardwareVersion = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(24, 8, &value))
			{
				msgData.SoftwareVersion = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(32, 2, &value))
			{
				msgData.PowerSource = makeParameter((byte)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(34, 10, &value)) // 0-1000 -> 0-5000 mV
			{
				msgData.BatteryVoltage = makeParameter((USHORT)(value * 5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(44, 3, &value))
			{
				msgData.BatteryLevel = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(47, 1, &value))
			{
				msgData.HardwareStatus = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(48, 3, &value))
			{
				msgData.TempHumStatus = makeParameter((byte)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(51, 3, &value))
			{
				msgData.CO2Status = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(54, 3, &value))
			{
				msgData.COVStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(57, 3, &value))
			{
				msgData.PIRStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(60, 3, &value))
			{
				msgData.MicrophoneStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(63, 3, &value))
			{
				msgData.LuminosityStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(66, 3, &value))
			{
				msgData.SdStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(69, 10, &value)) // 0-1000 -> 0-1000 Mois
			{
				msgData.CumulativeProductActivationTime = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(79, 8, &value)) // 0-8 -> 0-8 Jours
			{
				msgData.TimeSinceLastManualCalibration = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(96, 2, &value))
			{
				msgData.AntiTearSensorStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 6: //  Configuration du produit - LORAWAN
			if (GetValueWithRangeOfBits(16, 3, &value))
			{
				msgData.ReconfigurationSource = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(19, 2, &value))
			{
				msgData.ReconfigurationStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(21, 5, &value)) // 5-30 -> 5-30 Minutes
			{
				msgData.MeasurePeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(26, 1, &value))
			{
				msgData.CO2Enabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(27, 1, &value))
			{
				msgData.COVEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(28, 1, &value))
			{
				msgData.PIREnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(29, 1, &value))
			{
				msgData.MicrophoneEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(30, 1, &value))
			{
				msgData.SDEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(31, 1, &value))
			{
				msgData.AutomaticCalibrationEnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(32, 10, &value)) // 0-1000 -> 0-5000 ppm
			{
				msgData.MediumCO2Threshold = makeParameter((USHORT)(value*5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(42, 10, &value)) // 0-1000 -> 0-5000 ppm
			{
				msgData.HighCO2Threshold = makeParameter((USHORT)(value*5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(52, 1, &value))
			{
				msgData.LedEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(53, 1, &value))
			{
				msgData.OrangeLEDEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(54, 1, &value))
			{
				msgData.BuzzerEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(55, 1, &value))
			{
				msgData.BuzzerConfirmationEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(56, 2, &value))
			{
				msgData.LedBuzzerSource = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(58, 1, &value))
			{
				msgData.ButtonNotificationEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(59, 4, &value))
			{
				msgData.LoraRegion = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(63, 1, &value))
			{
				msgData.PeriodicalDataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(64, 6, &value)) // 10-60 -> 10-60 Minutes
			{
				msgData.DataTransmissionPeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(70, 8, &value)) // 0-250 -> 0-1000 ppm
			{
				msgData.DeltaCO2 = makeParameter((USHORT)(value * 4), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(78, 7, &value)) // 
			{
				msgData.DeltaTemperature = makeParameter((double)GetDeltaTemp(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(85, 1, &value))
			{
				msgData.HistoricalCO2DataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(86, 1, &value))
			{
				msgData.HistoricalTemperatureDataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(87, 6, &value)) // 1-36 -> 1-36
			{
				msgData.ConfRecordsNbr = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(93, 5, &value)) // 1-24 -> 1-24
			{
				msgData.ConfRepNbr = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(98, 8, &value)) // 3-144 -> 30-1440 Minutes
			{
				msgData.TransmissionPeriodOfHistoricalMessage = makeParameter((USHORT)(value * 10), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(106, 1, &value))
			{
				msgData.NetworkJoinStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(107, 2, &value))
			{
				msgData.NFCStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(109, 6, &value))
			{
				msgData.Year = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(115, 4, &value))
			{
				msgData.Month = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(119, 5, &value))
			{
				msgData.Day = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(124, 5, &value))
			{
				msgData.Hour = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(129, 6, &value))
			{
				msgData.Minute = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 17: // Données périodiques - SIGFOX
			if (GetValueWithRangeOfBits(16, 10, &value))
			{
				msgData.Temperature = makeParameter((double)GetTemp(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(26, 8, &value)) // 0- 200 -> 0-100 %RH
			{
				msgData.Humidity = makeParameter((double)GetAtmoHum(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(34, 14, &value)) // 0-10000 -> 0-10000 ppm
			{
				msgData.CO2 = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(48, 10, &value)) // 0-1000 0-15000 µg/m3
			{
				msgData.COV = makeParameter((USHORT) (value * 15), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(58, 8, &value)) // 0-200 -> 0-4000 lux
			{
				msgData.Luminosity = makeParameter((USHORT)(value * 20), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(66, 1, &value)) 
			{
				msgData.ButtonEnabled = makeParameter((value ? true : false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(67, 7, &value)) // 35-120 -> 35-120 dB
			{
				msgData.AverageNoise = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(74, 7, &value)) // 35-120 -> 35-120 dB
			{
				msgData.NoisePeak = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(81, 7, &value)) // 0-100 -> 0-100 %
			{
				msgData.OccupancyRate = makeParameter((USHORT) value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 21: // Statut produit - SIGFOX
			if (GetValueWithRangeOfBits(16, 8, &value))
			{
				msgData.HardwareVersion = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(24, 8, &value))
			{
				msgData.SoftwareVersion = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(32, 2, &value))
			{
				msgData.PowerSource = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(34, 10, &value)) // 0-1000 -> 0-5000 mV
			{
				msgData.BatteryVoltage = makeParameter((USHORT)(value * 5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(44, 3, &value))
			{
				msgData.BatteryLevel = makeParameter((byte)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(47, 1, &value))
			{
				msgData.HardwareStatus = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(48, 3, &value))
			{
				msgData.TempHumStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(51, 3, &value))
			{
				msgData.CO2Status = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(54, 3, &value))
			{
				msgData.COVStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(57, 3, &value))
			{
				msgData.PIRStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(60, 3, &value))
			{
				msgData.MicrophoneStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(63, 3, &value))
			{
				msgData.LuminosityStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(66, 3, &value))
			{
				msgData.SdStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(69, 8, &value)) // 0–254 -> 0-254 Mois
			{
				msgData.CumulativeProductActivationTime = makeParameter((USHORT)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(77, 6, &value)) // 0-63 -> 0-63 Semaine
			{
				msgData.TimeSinceLastManualCalibration = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(83, 2, &value))
			{
				msgData.AntiTearSensorStatus = makeParameter((BYTE)value, msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 22: // Configuration du produit - SIGFOX ( trame 1)
			if (GetValueWithRangeOfBits(16, 3, &value))
			{
				msgData.ReconfigurationSource = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(19, 2, &value))
			{
				msgData.ReconfigurationStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(21, 5, &value)) // 5-30 -> 5-30 Min
			{
				msgData.MeasurePeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(26, 1, &value))
			{
				msgData.CO2Enabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(27, 1, &value))
			{
				msgData.COVEnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(28, 1, &value))
			{
				msgData.PIREnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(29, 1, &value))
			{
				msgData.MicrophoneEnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(30, 1, &value))
			{
				msgData.SDEnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(31, 1, &value))
			{
				msgData.AutomaticCalibrationEnabled =  makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(32, 10, &value))
			{
				msgData.MediumCO2Threshold = makeParameter((USHORT)(value*5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(42, 10, &value))
			{
				msgData.HighCO2Threshold = makeParameter((USHORT)(value*5), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(52, 1, &value))
			{
				msgData.LedEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(53, 1, &value))
			{
				msgData.OrangeLEDEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(54, 1, &value))
			{
				msgData.BuzzerEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(55, 1, &value))
			{
				msgData.BuzzerConfirmationEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(56, 2, &value))
			{
				msgData.LedBuzzerSource = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(58, 1, &value))
			{
				msgData.ButtonNotificationEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(59, 4, &value))
			{
				msgData.LoraRegion = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(63, 2, &value))
			{
				msgData.NFCStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		case 23: // Configuration du produit - SIGFOX ( trame 2)
			if (GetValueWithRangeOfBits(16, 1, &value))
			{
				msgData.PeriodicalDataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(17, 6, &value)) // 10-60 -> 10-60 Minutes
			{
				msgData.DataTransmissionPeriod = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(23, 8, &value)) // 0-250 -> 0-1000 ppm
			{
				msgData.DeltaCO2 = makeParameter((USHORT)(value*4), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(31, 7, &value))
			{
				msgData.DeltaTemperature = makeParameter((double)GetDeltaTemp(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(38, 1, &value))
			{
				msgData.HistoricalCO2DataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(39, 1, &value))
			{
				msgData.HistoricalTemperatureDataEnabled = makeParameter((value? true:false), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(40, 3, &value)) // 1-5
			{
				msgData.ConfRecordsNbr = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(43, 3, &value)) // 1-5
			{
				msgData.ConfRepNbr = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(46, 8, &value)) // 3-144 -> 30-1440 Minutes
			{
				msgData.TransmissionPeriodOfHistoricalMessage = makeParameter((USHORT)(value * 10), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(54, 1, &value))
			{
				msgData.NetworkJoinStatus = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(55, 6, &value))
			{
				msgData.Year = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(61, 4, &value))
			{
				msgData.Month = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(65, 5, &value))
			{
				msgData.Day = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			if (GetValueWithRangeOfBits(70, 5, &value))
			{
				msgData.Hour = makeParameter((BYTE)(value), msgData.Timestamp);
				msgData.usDataNumber += 1;
			}
			break;
		default:
			break;
	}
}
bool DecoderNexelec::DecodeMessage(const json_spirit::mArray& dataArray)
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
			long lastSampleDate = 0; // date (TimeStamp) de l'échantillion le plus récent dans le context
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

void DecoderNexelec::setRecord(MessageData& msgData)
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
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			
			do {
				if( boost::iequals(dataAddress, ADD_SNR) && msgData.SNR.valid()){sRecord.usState = devioValue << msgData.SNR; break;}
				if( boost::iequals(dataAddress, ADD_LNK_QUALITY) && msgData.LinkQuality.valid()){sRecord.usState = devioValue << msgData.LinkQuality; break;}
				if( boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && msgData.SeqNumber.valid()){sRecord.usState = devioValue <<  msgData.SeqNumber; break;}
				if( boost::iequals(dataAddress, ADD_RSSI) && msgData.RSSI.valid()){sRecord.usState = devioValue << msgData.RSSI; break;}
				if( boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && msgData.DownlinkAllowed.valid()){sRecord.usState = devioValue << msgData.DownlinkAllowed; break;}
				if( boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && msgData.SignalLevel.valid()){sRecord.usState = devioValue << msgData.SignalLevel; break;}
				if( boost::iequals(dataAddress, ADD_FCNT) && msgData.fcnt.valid()){sRecord.usState = devioValue << msgData.fcnt; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_KIND) &&  msgData.Kind.valid()){sRecord.usState = devioValue << (USHORT) msgData.Kind; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2) && msgData.CO2.valid())
				{
					if(msgData.CO2Map.size())
					{
						for (std::map<time_t, USHORT>::iterator it = msgData.CO2Map.begin(); it != msgData.CO2Map.end(); ++it)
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
					}
					sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;
					sRecord.usState = devioValue << msgData.CO2;
					break;
				}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_CO2) && msgData.IAQ_CO2.valid()){sRecord.usState = devioValue <<  msgData.IAQ_CO2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_COV) && msgData.IAQ_COV.valid()){sRecord.usState = devioValue <<  msgData.IAQ_COV; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_T_CO2_1) && msgData.T_CO2_1.valid()){sRecord.usState = devioValue << msgData.T_CO2_1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_T_CO2_2) && msgData.T_CO2_2.valid()){sRecord.usState = devioValue << msgData.T_CO2_2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2_ACTIVATE) && msgData.IsCO2Alerts.valid()){sRecord.usState = devioValue << msgData.IsCO2Alerts; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_LED_ACTIVATE) && msgData.IsLedQAI.valid()){sRecord.usState = devioValue << msgData.IsLedQAI; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_DELTA_CO2) && msgData.Conf_Delta_CO2.valid()){sRecord.usState = devioValue << msgData.Conf_Delta_CO2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PRODUCT_ACTIV_COUNTER) && msgData.Product_Activation_Counter.valid()){sRecord.usState = devioValue << msgData.Product_Activation_Counter; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_AUTOCALIBRATION_CO2) && msgData.Autocalibration_CO2.valid()){sRecord.usState = devioValue << msgData.Autocalibration_CO2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_STATUS_YEAR) && msgData.Status_Year.valid()){sRecord.usState = devioValue << msgData.Status_Year; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_STATUS_MONTH) && msgData.Status_Month.valid()){sRecord.usState = devioValue << msgData.Status_Month; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_STATUS_DAY) && msgData.Status_Day.valid()){sRecord.usState = devioValue << msgData.Status_Day; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_STATUS_HOUR) && msgData.Status_Hour.valid()){sRecord.usState = devioValue << msgData.Status_Hour; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_STATUS_MINUTE) && msgData.Status_Minute.valid()){sRecord.usState = devioValue << msgData.Status_Minute; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_T_CO2_1) && msgData.Conf_T_CO2_1.valid()){sRecord.usState = devioValue << msgData.Conf_T_CO2_1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_T_CO2_2) && msgData.Conf_T_CO2_2.valid()){sRecord.usState = devioValue << msgData.Conf_T_CO2_2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_START_TIME_PERIOD1) && msgData.Start_Time_Period1.valid()){sRecord.usState = devioValue << msgData.Start_Time_Period1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_START_TIME_PERIOD2) && msgData.Start_Time_Period2.valid()){sRecord.usState = devioValue << msgData.Start_Time_Period2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_DURATION_PERIOD1) && msgData.Duration_Period1.valid()){sRecord.usState = devioValue << msgData.Duration_Period1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_DURATION_PERIOD2) && msgData.Duration_Period2.valid()){sRecord.usState = devioValue << msgData.Duration_Period2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PERIOD1_ACTIVATE) && msgData.Period1_Activate.valid()){sRecord.usState = devioValue << msgData.Period1_Activate; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PERIOD2_ACTIVATE) && msgData.Period2_Activate.valid()){sRecord.usState = devioValue << msgData.Period2_Activate; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_ALTITUDE) && msgData.Altitude.valid()){sRecord.usState = devioValue << msgData.Altitude; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HUM) && msgData.Humidity.valid() )
				{			
					if(msgData.HumidityMap.size())
					{
						for (std::map<time_t, double>::iterator it = msgData.HumidityMap.begin(); it != msgData.HumidityMap.end(); ++it)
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
					}
					sRecord.sTime.ulTimeT = (ULONG) msgData.Timestamp;
					sRecord.usState = devioValue << msgData.Humidity;
					break;
				}
				if( boost::iequals(dataAddress, ADD_NEXELEC_TEMP) && msgData.Temperature.valid())
				{
					if(msgData.TemperatureMap.size())
					{
						for (std::map<time_t, double>::iterator it = msgData.TemperatureMap.begin(); it != msgData.TemperatureMap.end(); ++it)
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
					}
					sRecord.sTime.ulTimeT = (ULONG)msgData.Timestamp;
					sRecord.usState = devioValue << msgData.Temperature;
					break;
				}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_GLOBAL) && msgData.IAQ_GLOBAL.valid()){sRecord.usState = devioValue << msgData.IAQ_GLOBAL; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_SRC) && msgData.IAQ_SRC.valid()){sRecord.usState = devioValue << msgData.IAQ_SRC; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_DRY) && msgData.IAQ_DRY.valid()){sRecord.usState = devioValue << msgData.IAQ_DRY; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_MOULD) && msgData.IAQ_MOULD.valid()){sRecord.usState = devioValue << msgData.IAQ_MOULD; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_IAQ_DM) && msgData.IAQ_DM.valid()){sRecord.usState = devioValue << msgData.IAQ_DM; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HCI) && msgData.HCI.valid()){sRecord.usState = devioValue << msgData.HCI; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_FRAME_INDEX) && msgData.FRAME_INDEX.valid()){sRecord.usState = devioValue << msgData.FRAME_INDEX; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_T_TH1) && msgData.T_TH1.valid()){sRecord.usState = devioValue << msgData.T_TH1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_T_TH2) && msgData.T_TH2.valid()){sRecord.usState = devioValue << msgData.T_TH2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PERIOD) && msgData.Period.valid()){sRecord.usState = devioValue << msgData.Period; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_BUTTON) && msgData.Button.valid()){sRecord.usState = devioValue << msgData.Button; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_BATTERY) && msgData.BatteryLevel.valid()){sRecord.usState = devioValue << msgData.BatteryLevel; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HW) && msgData.HWStatus.valid()){sRecord.usState = devioValue << msgData.HWStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_BUTTON_ACTIVATE) && msgData.IsNotifButton.valid()){sRecord.usState = devioValue << msgData.IsNotifButton; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_DATALOG_ACTIVATE) && msgData.IsDatalog.valid()){sRecord.usState = devioValue << msgData.IsDatalog; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_REALTIME_ACTIVATE) && msgData.IsRealTimeData.valid()){sRecord.usState = devioValue << msgData.IsRealTimeData; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_TEMPALERTS_ACTIVATE) && msgData.IsTempAlerts.valid()){sRecord.usState = devioValue << msgData.IsTempAlerts; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_KEEPALIVE_ACTIVATE) && msgData.IsKeepalive.valid()){sRecord.usState = devioValue << msgData.IsKeepalive; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ORANGE_LED_ACTIVATE) && msgData.IsOrangeLED.valid()){sRecord.usState = devioValue << msgData.IsOrangeLED; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_DELTA_HUM) && msgData.Conf_Delta_Hum.valid()){sRecord.usState = devioValue << msgData.Conf_Delta_Hum; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_DELTA_TEMP) && msgData.Conf_Delta_Temp.valid()){sRecord.usState = devioValue << msgData.Conf_Delta_Temp; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_MEAS_PERIOD) && msgData.Conf_Meas_Period.valid()){sRecord.usState = devioValue << msgData.Conf_Meas_Period; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_KEEPALIVE_PERIOD) && msgData.Conf_Keepalive_Period.valid()){sRecord.usState = devioValue << msgData.Conf_Keepalive_Period; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_DATALOG_DECIMATION) && msgData.Conf_Datalog_Decimation.valid()){sRecord.usState = devioValue << msgData.Conf_Datalog_Decimation; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_T_TH1) && msgData.Conf_T_Temp1.valid()){sRecord.usState = devioValue << msgData.Conf_T_Temp1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_T_TH2) && msgData.Conf_T_Temp2.valid()){sRecord.usState = devioValue << msgData.Conf_T_Temp2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_SW_VERSION) && msgData.Conf_SW_Version.valid()){sRecord.usState = devioValue << msgData.Conf_SW_Version; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_NFC_STATUS) && msgData.Conf_NFC_Status.valid()){sRecord.usState = devioValue << msgData.Conf_NFC_Status; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PRODUCT_TYPE) && msgData.ProductType.valid()){sRecord.usState = devioValue << msgData.ProductType; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PM1) && msgData.Atmo_PM1.valid()){sRecord.usState = devioValue << msgData.Atmo_PM1; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PM2_5) && msgData.Atmo_PM2_5.valid()){sRecord.usState = devioValue << msgData.Atmo_PM2_5; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PM10) && msgData.Atmo_PM10.valid()){sRecord.usState = devioValue << msgData.Atmo_PM10; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_TEMPERATURE) && msgData.Atmo_Temperature.valid()){sRecord.usState = devioValue << msgData.Atmo_Temperature; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_HUMIDITY) && msgData.Atmo_Humidity.valid()){sRecord.usState = devioValue << msgData.Atmo_Humidity; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2) && msgData.CO2.valid()){sRecord.usState = devioValue << msgData.CO2; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_COV) && msgData.COV.valid()){sRecord.usState = devioValue << msgData.COV; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_FORMALDEHYDE) && msgData.Atmo_Formaldehyde.valid()){sRecord.usState = devioValue << msgData.Atmo_Formaldehyde; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_LUMINOSITY) && msgData.Luminosity.valid()){sRecord.usState = devioValue << msgData.Luminosity; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_AVERAGE_NOISE) && msgData.AverageNoise.valid()){sRecord.usState = devioValue << msgData.AverageNoise; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_NOISE_PEAK) && msgData.NoisePeak.valid()){sRecord.usState = devioValue << msgData.NoisePeak; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_OCCUPANCY_RATE) && msgData.OccupancyRate.valid()){sRecord.usState = devioValue << msgData.OccupancyRate; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PRESSURE) && msgData.Atmo_Pressure.valid()){sRecord.usState = devioValue << msgData.Atmo_Pressure; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_FRAME_INDEX) && msgData.Atmo_FrameIndex.valid()){sRecord.usState = devioValue << msgData.Atmo_FrameIndex; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HARDWARE_VERSION) && msgData.HardwareVersion.valid()){sRecord.usState = devioValue << msgData.HardwareVersion; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_SOFTWARE_VERSION) && msgData.SoftwareVersion.valid()){sRecord.usState = devioValue << msgData.SoftwareVersion; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HARDWARE_STATUS) && msgData.HardwareStatus.valid()){sRecord.usState = devioValue << msgData.HardwareStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PM_STATUS) && msgData.Atmo_PMStatus.valid()){sRecord.usState = devioValue << msgData.Atmo_PMStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_TEMP_HUM_STATUS) && msgData.TempHumStatus.valid()){sRecord.usState = devioValue << msgData.TempHumStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_FORMALDEHYDE_STATUS) && msgData.Atmo_FormaldehydeStatus.valid()){sRecord.usState = devioValue << msgData.Atmo_FormaldehydeStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2_STATUS) && msgData.CO2Status.valid()){sRecord.usState = devioValue << msgData.CO2Status; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_COV_STATUS) && msgData.COVStatus.valid()){sRecord.usState = devioValue << msgData.COVStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_PIR_STATUS) && msgData.PIRStatus.valid()){sRecord.usState = devioValue << msgData.PIRStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_MICROPHONE_STATUS) && msgData.MicrophoneStatus.valid()){sRecord.usState = devioValue << msgData.MicrophoneStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PRESSURE_STATUS) && msgData.Atmo_PressureStatus.valid()){sRecord.usState = devioValue << msgData.Atmo_PressureStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_ACCELEROMETER_STATUS) && msgData.Atmo_AccelerometerStatus.valid()){sRecord.usState = devioValue << msgData.Atmo_AccelerometerStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_LUMINOSITY_STATUS) && msgData.LuminosityStatus.valid()){sRecord.usState = devioValue << msgData.LuminosityStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_PENDING_JOIN) && msgData.Atmo_PendingJoin.valid()){sRecord.usState = devioValue << msgData.Atmo_PendingJoin; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_ACTIVATION_TIME) && msgData.Atmo_ActivationTime.valid()){sRecord.usState = devioValue << msgData.Atmo_ActivationTime; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_YEAR_TIME) && msgData.Year.valid()){sRecord.usState = devioValue << msgData.Year; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_MONTH_TIME) && msgData.Month.valid()){sRecord.usState = devioValue << msgData.Month; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_DAY_TIME) && msgData.Day.valid()){sRecord.usState = devioValue << msgData.Day; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_HOUR_TIME) && msgData.Hour.valid()){sRecord.usState = devioValue << msgData.Hour; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_MINUTE_TIME) && msgData.Minute.valid()){sRecord.usState = devioValue << msgData.Minute; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_RECONFIGURATION_SOURCE) && msgData.ReconfigurationSource.valid()){sRecord.usState = devioValue << msgData.ReconfigurationSource; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_RECONFIGURATION_STATUS) && msgData.ReconfigurationStatus.valid()){sRecord.usState = devioValue << msgData.ReconfigurationStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_LED_ENABLE) && msgData.Atmo_LEDEnabled.valid()){sRecord.usState = devioValue << msgData.Atmo_LEDEnabled; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_LED_FUNCTION) && msgData.Atmo_LEDFunction.valid()){sRecord.usState = devioValue << msgData.Atmo_LEDFunction; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_IAQ_LEVEL) && msgData.Atmo_IAQLevel.valid()){sRecord.usState = devioValue << msgData.Atmo_IAQLevel; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_BUTTON_NOTIF) && msgData.ButtonEnabled.valid()){sRecord.usState = devioValue << msgData.ButtonEnabled; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_KEEPALIVE_ENABLE) && msgData.Atmo_KeepAliveEnabled.valid()){sRecord.usState = devioValue << msgData.Atmo_KeepAliveEnabled; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_NFC_STATUS) && msgData.NFCStatus.valid()){sRecord.usState = devioValue << msgData.NFCStatus; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_LORA_REGION) && msgData.LoraRegion.valid()){sRecord.usState = devioValue << msgData.LoraRegion; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_MEASURING_PERIOD) && msgData.MeasurePeriod.valid()){sRecord.usState = devioValue << msgData.MeasurePeriod; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_KEEPALIVE_PERIOD) && msgData.Atmo_KeepAlivePeriod.valid()){sRecord.usState = devioValue << msgData.Atmo_KeepAlivePeriod; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_CO2_LOW) && msgData.Atmo_CO2Low.valid()){sRecord.usState = devioValue << msgData.Atmo_CO2Low; break;}
				if( boost::iequals(dataAddress, ADD_NEXELEC_ATMO_CO2_HIGH) && msgData.Atmo_CO2High.valid()){sRecord.usState = devioValue << msgData.Atmo_CO2High; break;}	
				if( boost::iequals(dataAddress, ADD_NEXELEC_RECORDS_NUMBER) &&  msgData.RecordsNbr.valid()) { sRecord.usState = devioValue << msgData.RecordsNbr; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_REP_NUMBER) &&  msgData.RepNbr.valid()) { sRecord.usState = devioValue << msgData.RepNbr; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_POWER_SOURCE) &&  msgData.PowerSource.valid()) { sRecord.usState = devioValue << msgData.PowerSource; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_BATTERY_VOLTAGE) &&  msgData.BatteryVoltage.valid()) { sRecord.usState = devioValue << msgData.BatteryVoltage; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_SD_STATUS) &&  msgData.SdStatus.valid()) { sRecord.usState = devioValue << msgData.SdStatus; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CUMULATIVE_PRODUCT_ACTIVATION_TIME) &&  msgData.CumulativeProductActivationTime.valid()) { sRecord.usState = devioValue << msgData.CumulativeProductActivationTime; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_TIME_SINCE_LAST_CALIBRATION) &&  msgData.TimeSinceLastManualCalibration.valid()) { sRecord.usState = devioValue << msgData.TimeSinceLastManualCalibration; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_ANTI_TEAR_SENSOR_STATUS) &&  msgData.AntiTearSensorStatus.valid()) { sRecord.usState = devioValue << msgData.AntiTearSensorStatus; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2_SENSOR_ENABLED) &&  msgData.CO2Enabled.valid()) { sRecord.usState = devioValue << msgData.CO2Enabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_COV_SENSOR_ENABLED) &&  msgData.COVEnabled.valid()) { sRecord.usState = devioValue << msgData.COVEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_PIR_SENSOR_ENABLED) &&  msgData.PIREnabled.valid()) { sRecord.usState = devioValue << msgData.PIREnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_MICROPHONE_SENSOR_ENABLED) &&  msgData.MicrophoneEnabled.valid()) { sRecord.usState = devioValue << msgData.MicrophoneEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_LOCAL_STORAGE_ENABLED) &&  msgData.SDEnabled.valid()) { sRecord.usState = devioValue << msgData.SDEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CALIBRATION_ENABLE) &&  msgData.AutomaticCalibrationEnabled.valid()) { sRecord.usState = devioValue << msgData.AutomaticCalibrationEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2_MEDIUM_THRESHOLD) && msgData.MediumCO2Threshold.valid()) {sRecord.usState = devioValue << msgData.MediumCO2Threshold; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CO2_HIGHT_THRESHOLD) && msgData.HighCO2Threshold.valid()) {sRecord.usState = devioValue << msgData.HighCO2Threshold; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_LED_ENABLED) && msgData.LedEnabled.valid()) {sRecord.usState = devioValue << msgData.LedEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_ORANGE_LED_ENABLED) && msgData.OrangeLEDEnabled.valid()) {sRecord.usState = devioValue << msgData.OrangeLEDEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_BUZZER_ENABLED) && msgData.BuzzerEnabled.valid()) {sRecord.usState = devioValue << msgData.BuzzerEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_BUZZER_CONFIRMATION_ENABLED) && msgData.BuzzerConfirmationEnabled.valid()) {sRecord.usState = devioValue << msgData.BuzzerConfirmationEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_LED_BUZZER_SOURCE) && msgData.LedBuzzerSource.valid()) {sRecord.usState = devioValue << msgData.LedBuzzerSource; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_PERIODIC_DATA_ENABLED) && msgData.PeriodicalDataEnabled.valid()) {sRecord.usState = devioValue << msgData.PeriodicalDataEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_DATA_TRANSMISSION_PERIOD) && msgData.DataTransmissionPeriod.valid()) {sRecord.usState = devioValue << msgData.DataTransmissionPeriod; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_DELTA_CO2) && msgData.DeltaCO2.valid()) {sRecord.usState = devioValue << msgData.DeltaCO2; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_DELTA_TEMP) && msgData.DeltaTemperature.valid()) {sRecord.usState = devioValue << msgData.DeltaTemperature; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_HISTORICAL_CO2_ENABLED) && msgData.HistoricalCO2DataEnabled.valid()){sRecord.usState = devioValue << msgData.HistoricalCO2DataEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_HISTORICAL_TEMP_ENABLED) && msgData.HistoricalTemperatureDataEnabled.valid()){sRecord.usState = devioValue << msgData.HistoricalTemperatureDataEnabled; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_RECORDS_NUMBER) && msgData.ConfRecordsNbr.valid()) {sRecord.usState = devioValue << msgData.ConfRecordsNbr; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_REP_NUMBER) && msgData.ConfRepNbr.valid()) {sRecord.usState = devioValue << msgData.ConfRepNbr; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_CONF_PERIOD_HISTORICAL_MESSAGE) && msgData.TransmissionPeriodOfHistoricalMessage.valid()) {sRecord.usState = devioValue << msgData.TransmissionPeriodOfHistoricalMessage; break; }
				if( boost::iequals(dataAddress, ADD_NEXELEC_NETWORK_JOINT_STATUS) && msgData.NetworkJoinStatus.valid()) {sRecord.usState = devioValue << msgData.NetworkJoinStatus; break; }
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
void DecoderNexelec::unsolicitedSend(MessageData& msgData,bool realunsoll)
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

			if( msgData.SNR.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SNR;
				object.sTime.ulTimeT = msgData.SNR.timestamp();
				aucAddress += ADD_SNR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SNR.reset();
				continue;
			}
			if( msgData.LinkQuality.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.LinkQuality;
				object.sTime.ulTimeT = msgData.LinkQuality.timestamp();
				aucAddress += ADD_LNK_QUALITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LinkQuality.reset();
				continue;
			}
			if( msgData.SeqNumber.valid())
			{
				object.usType = DEVIO_DATA_ULONG;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SeqNumber;
				object.sTime.ulTimeT = msgData.SeqNumber.timestamp();
				aucAddress += ADD_SEQUENCE_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SeqNumber.reset();
				continue;
			}
			if( msgData.RSSI.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.RSSI;
				object.sTime.ulTimeT = msgData.RSSI.timestamp();
				aucAddress += ADD_RSSI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RSSI.reset();
				continue;
			}
			if (msgData.DownlinkAllowed.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.DownlinkAllowed;
				object.sTime.ulTimeT = msgData.DownlinkAllowed.timestamp();
				aucAddress += ADD_DOWNLINK_ALLOWED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DownlinkAllowed.reset();
				continue;
			}
			if( msgData.SignalLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.SignalLevel;
				object.sTime.ulTimeT = msgData.SignalLevel.timestamp();
				aucAddress += ADD_SIGNAL_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SignalLevel.reset();
				continue;
			}
			if( msgData.fcnt.valid())
			{
				object.usType = DEVIO_DATA_UINT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.fcnt;
				object.sTime.ulTimeT = msgData.fcnt.timestamp();
				aucAddress += ADD_FCNT;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.fcnt.reset();
				continue;
			}
			if( msgData.Kind.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << (USHORT) msgData.Kind;
				object.sTime.ulTimeT = msgData.Kind.timestamp();
				aucAddress += ADD_NEXELEC_KIND;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Kind.reset();
				continue;
			}
			if( msgData.CO2.valid() ) // NEXELEC_INSAFE_CARBON
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.CO2;
				object.sTime.ulTimeT = msgData.CO2.timestamp();
				aucAddress += ADD_NEXELEC_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2.reset();
				continue;
			}
			if( msgData.IAQ_CO2.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_CO2;
				object.sTime.ulTimeT = msgData.IAQ_CO2.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_CO2.reset();
				continue;
			}
			if( msgData.IAQ_COV.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_COV;
				object.sTime.ulTimeT = msgData.IAQ_COV.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_COV;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_COV.reset();
				continue;
			}
			if( msgData.T_CO2_1.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.T_CO2_1;
				object.sTime.ulTimeT = msgData.T_CO2_1.timestamp();
				aucAddress += ADD_NEXELEC_T_CO2_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.T_CO2_1.reset();
				continue;
			}
			if( msgData.T_CO2_2.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.T_CO2_2;
				object.sTime.ulTimeT = msgData.T_CO2_2.timestamp();
				aucAddress += ADD_NEXELEC_T_CO2_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.T_CO2_2.reset();
				continue;
			}
			if( msgData.IsCO2Alerts.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsCO2Alerts;
				object.sTime.ulTimeT = msgData.IsCO2Alerts.timestamp();
				aucAddress += ADD_NEXELEC_CO2_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsCO2Alerts.reset();
				continue;
			}
			if( msgData.IsLedQAI.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsLedQAI;
				object.sTime.ulTimeT = msgData.IsLedQAI.timestamp();
				aucAddress += ADD_NEXELEC_LED_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsLedQAI.reset();
				continue;
			}
			if( msgData.Conf_Delta_CO2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Delta_CO2;
				object.sTime.ulTimeT = msgData.Conf_Delta_CO2.timestamp();
				aucAddress += ADD_NEXELEC_CONF_DELTA_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Delta_CO2.reset();
				continue;
			}
			if( msgData.Conf_T_CO2_1.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_T_CO2_1;
				object.sTime.ulTimeT = msgData.Conf_T_CO2_1.timestamp();
				aucAddress += ADD_NEXELEC_CONF_T_CO2_1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_T_CO2_1.reset();
				continue;
			}
			if( msgData.Conf_T_CO2_2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_T_CO2_2;
				object.sTime.ulTimeT = msgData.Conf_T_CO2_2.timestamp();
				aucAddress += ADD_NEXELEC_CONF_T_CO2_2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_T_CO2_2.reset();
				continue;
			}
			if( msgData.Product_Activation_Counter.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Product_Activation_Counter;
				object.sTime.ulTimeT = msgData.Product_Activation_Counter.timestamp();
				aucAddress += ADD_NEXELEC_PRODUCT_ACTIV_COUNTER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Product_Activation_Counter.reset();
				continue;
			}
			if( msgData.Autocalibration_CO2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Autocalibration_CO2;
				object.sTime.ulTimeT = msgData.Autocalibration_CO2.timestamp();
				aucAddress += ADD_NEXELEC_AUTOCALIBRATION_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Autocalibration_CO2.reset();
				continue;
			}
			if( msgData.Altitude.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Altitude;
				object.sTime.ulTimeT = msgData.Altitude.timestamp();
				aucAddress += ADD_NEXELEC_CONF_ALTITUDE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Altitude.reset();
				continue;
			}
			if( msgData.Start_Time_Period1.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Start_Time_Period1;
				object.sTime.ulTimeT = msgData.Start_Time_Period1.timestamp();
				aucAddress += ADD_NEXELEC_START_TIME_PERIOD1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Start_Time_Period1.reset();
				continue;
			}
			if( msgData.Start_Time_Period2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Start_Time_Period2;
				object.sTime.ulTimeT = msgData.Start_Time_Period2.timestamp();
				aucAddress += ADD_NEXELEC_START_TIME_PERIOD2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Start_Time_Period2.reset();
				continue;
			}
			if( msgData.Duration_Period1.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Duration_Period1;
				object.sTime.ulTimeT = msgData.Duration_Period1.timestamp();
				aucAddress += ADD_NEXELEC_DURATION_PERIOD1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Duration_Period1.reset();
				continue;
			}
			if( msgData.Duration_Period2.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Duration_Period2;
				object.sTime.ulTimeT = msgData.Duration_Period2.timestamp();
				aucAddress += ADD_NEXELEC_DURATION_PERIOD2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Duration_Period2.reset();
				continue;
			}
			if( msgData.Status_Year.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Status_Year;
				object.sTime.ulTimeT = msgData.Status_Year.timestamp();
				aucAddress += ADD_NEXELEC_STATUS_YEAR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Status_Year.reset();
				continue;
			}
			if( msgData.Status_Month.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Status_Month;
				object.sTime.ulTimeT = msgData.Status_Month.timestamp();
				aucAddress += ADD_NEXELEC_STATUS_MONTH;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Status_Month.reset();
				continue;
			}
			if( msgData.Status_Day.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Status_Day;
				object.sTime.ulTimeT = msgData.Status_Day.timestamp();
				aucAddress += ADD_NEXELEC_STATUS_DAY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Status_Day.reset();
				continue;
			}
			if( msgData.Status_Hour.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Status_Hour;
				object.sTime.ulTimeT = msgData.Status_Hour.timestamp();
				aucAddress += ADD_NEXELEC_STATUS_HOUR;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Status_Hour.reset();
				continue;
			}
			if( msgData.Status_Minute.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Status_Minute;
				object.sTime.ulTimeT = msgData.Status_Minute.timestamp();
				aucAddress += ADD_NEXELEC_STATUS_MINUTE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Status_Minute.reset();
				continue;
			}
			if( msgData.Period1_Activate.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Period1_Activate;
				object.sTime.ulTimeT = msgData.Period1_Activate.timestamp();
				aucAddress += ADD_NEXELEC_PERIOD1_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Period1_Activate.reset();
				continue;
			}
			if( msgData.Period2_Activate.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Period2_Activate;
				object.sTime.ulTimeT = msgData.Period2_Activate.timestamp();
				aucAddress += ADD_NEXELEC_PERIOD2_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Period2_Activate.reset();
				continue;
			}
			if( msgData.Humidity.valid() ) // NEXELEC_INSAFE_CARBON & NEXELEC_INSAFE_PILOT
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Humidity;
				object.sTime.ulTimeT = msgData.Humidity.timestamp();
				aucAddress += ADD_NEXELEC_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Humidity.reset();
				continue;
			}
			if( msgData.Temperature.valid() )
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Temperature;
				object.sTime.ulTimeT = msgData.Temperature.timestamp();
				aucAddress += ADD_NEXELEC_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Temperature.reset();
				continue;
			}
			if( msgData.IAQ_GLOBAL.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_GLOBAL;
				object.sTime.ulTimeT = msgData.IAQ_GLOBAL.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_GLOBAL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_GLOBAL.reset();
				continue;
			}
			if( msgData.IAQ_SRC.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_SRC;
				object.sTime.ulTimeT = msgData.IAQ_SRC.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_SRC;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_SRC.reset();
				continue;
			}
			if( msgData.IAQ_DRY.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_DRY;
				object.sTime.ulTimeT = msgData.IAQ_DRY.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_DRY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_DRY.reset();
				continue;
			}
			if( msgData.IAQ_MOULD.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_MOULD;
				object.sTime.ulTimeT = msgData.IAQ_MOULD.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_MOULD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_MOULD.reset();
				continue;
			}
			if( msgData.IAQ_DM.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IAQ_DM;
				object.sTime.ulTimeT = msgData.IAQ_DM.timestamp();
				aucAddress += ADD_NEXELEC_IAQ_DM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IAQ_DM.reset();
				continue;
			}
			if( msgData.HCI.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HCI;
				object.sTime.ulTimeT = msgData.HCI.timestamp();
				aucAddress += ADD_NEXELEC_HCI;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HCI.reset();
				continue;
			}
			if( msgData.FRAME_INDEX.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.FRAME_INDEX;
				object.sTime.ulTimeT = msgData.FRAME_INDEX.timestamp();
				aucAddress += ADD_NEXELEC_FRAME_INDEX;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.FRAME_INDEX.reset();
				continue;
			}
			if( msgData.T_TH1.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.T_TH1;
				object.sTime.ulTimeT = msgData.T_TH1.timestamp();
				aucAddress += ADD_NEXELEC_T_TH1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.T_TH1.reset();
				continue;
			}
			if( msgData.T_TH2.valid() )
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.T_TH2;
				object.sTime.ulTimeT = msgData.T_TH2.timestamp();
				aucAddress += ADD_NEXELEC_T_TH2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.T_TH2.reset();
				continue;
			}
			if( msgData.Period.valid() )
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Period;
				object.sTime.ulTimeT = msgData.Period.timestamp();
				aucAddress += ADD_NEXELEC_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Period.reset();
				continue;
			}
			if( msgData.Button.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Button;
				object.sTime.ulTimeT = msgData.Button.timestamp();
				aucAddress += ADD_NEXELEC_BUTTON;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Button.reset();
				continue;
			}
			if( msgData.BatteryLevel.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.BatteryLevel;
				object.sTime.ulTimeT = msgData.BatteryLevel.timestamp();
				aucAddress += ADD_NEXELEC_BATTERY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BatteryLevel.reset();
				continue;
			}
			if( msgData.HWStatus.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.HWStatus;
				object.sTime.ulTimeT = msgData.HWStatus.timestamp();
				aucAddress += ADD_NEXELEC_HW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HWStatus.reset();
				continue;
			}
			if( msgData.IsNotifButton.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsNotifButton;
				object.sTime.ulTimeT = msgData.IsNotifButton.timestamp();
				aucAddress += ADD_NEXELEC_BUTTON_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsNotifButton.reset();
				continue;
			}
			if( msgData.IsDatalog.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsDatalog;
				object.sTime.ulTimeT = msgData.IsDatalog.timestamp();
				aucAddress += ADD_NEXELEC_DATALOG_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsDatalog.reset();
				continue;
			}
			if( msgData.IsRealTimeData.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsRealTimeData;
				object.sTime.ulTimeT = msgData.IsRealTimeData.timestamp();
				aucAddress += ADD_NEXELEC_REALTIME_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsRealTimeData.reset();
				continue;
			}
			if( msgData.IsTempAlerts.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsTempAlerts;
				object.sTime.ulTimeT = msgData.IsTempAlerts.timestamp();
				aucAddress += ADD_NEXELEC_TEMPALERTS_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsTempAlerts.reset();
				continue;
			}
			if( msgData.IsKeepalive.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsKeepalive;
				object.sTime.ulTimeT = msgData.IsKeepalive.timestamp();
				aucAddress += ADD_NEXELEC_KEEPALIVE_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsKeepalive.reset();
				continue;
			}
			if( msgData.IsOrangeLED.valid()) // NEXELEC_INSAFE_CARBON
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.IsOrangeLED;
				object.sTime.ulTimeT = msgData.IsOrangeLED.timestamp();
				aucAddress += ADD_NEXELEC_ORANGE_LED_ACTIVATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.IsOrangeLED.reset();
				continue;
			}
			if( msgData.Conf_Delta_Hum.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Delta_Hum;
				object.sTime.ulTimeT = msgData.Conf_Delta_Hum.timestamp();
				aucAddress += ADD_NEXELEC_CONF_DELTA_HUM;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Delta_Hum.reset();
				continue;
			}
			if( msgData.Conf_Delta_Temp.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Delta_Temp;
				object.sTime.ulTimeT = msgData.Conf_Delta_Temp.timestamp();
				aucAddress += ADD_NEXELEC_CONF_DELTA_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Delta_Temp.reset();
				continue;
			}
			if( msgData.Conf_Meas_Period.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Meas_Period;
				object.sTime.ulTimeT = msgData.Conf_Meas_Period.timestamp();
				aucAddress += ADD_NEXELEC_CONF_MEAS_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Meas_Period.reset();
				continue;
			}
			if( msgData.Conf_Keepalive_Period.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Keepalive_Period;
				object.sTime.ulTimeT = msgData.Conf_Keepalive_Period.timestamp();
				aucAddress += ADD_NEXELEC_CONF_KEEPALIVE_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Keepalive_Period.reset();
				continue;
			}
			if( msgData.Conf_Datalog_Decimation.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_Datalog_Decimation;
				object.sTime.ulTimeT = msgData.Conf_Datalog_Decimation.timestamp();
				aucAddress += ADD_NEXELEC_CONF_DATALOG_DECIMATION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_Datalog_Decimation.reset();
				continue;
			}
			if( msgData.Conf_T_Temp1.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_T_Temp1;
				object.sTime.ulTimeT = msgData.Conf_T_Temp1.timestamp();
				aucAddress += ADD_NEXELEC_CONF_T_TH1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_T_Temp1.reset();
				continue;
			}
			if( msgData.Conf_T_Temp2.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_T_Temp2;
				object.sTime.ulTimeT = msgData.Conf_T_Temp2.timestamp();
				aucAddress += ADD_NEXELEC_CONF_T_TH2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_T_Temp2.reset();
				continue;
			}
			if( msgData.Conf_SW_Version.valid()) // NEXELEC_INSAFE_CARBON
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_SW_Version;
				object.sTime.ulTimeT = msgData.Conf_SW_Version.timestamp();
				aucAddress += ADD_NEXELEC_CONF_SW_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_SW_Version.reset();
				continue;
			}
			if( msgData.Conf_NFC_Status.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.Conf_NFC_Status;
				object.sTime.ulTimeT = msgData.Conf_NFC_Status.timestamp();
				aucAddress += ADD_NEXELEC_CONF_NFC_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Conf_NFC_Status.reset();
				continue;
			}
			if( msgData.ProductType.valid() )
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << msgData.ProductType;
				object.sTime.ulTimeT = msgData.ProductType.timestamp();
				aucAddress += ADD_NEXELEC_PRODUCT_TYPE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ProductType.reset();
				continue;
			}
			if (msgData.Atmo_PM1.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PM1;
				object.sTime.ulTimeT = msgData.Atmo_PM1.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PM1;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PM1.reset();
				continue;
			}
			if (msgData.Atmo_PM2_5.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PM2_5;
				object.sTime.ulTimeT = msgData.Atmo_PM2_5.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PM2_5;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PM2_5.reset();
				continue;
			}
			if (msgData.Atmo_PM10.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PM10;
				object.sTime.ulTimeT = msgData.Atmo_PM10.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PM10;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PM10.reset();
				continue;
			}
			if (msgData.Atmo_Temperature.valid())
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_Temperature;
				object.sTime.ulTimeT = msgData.Atmo_Temperature.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_TEMPERATURE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_Temperature.reset();
				continue;
			}
			if (msgData.Atmo_Humidity.valid())
			{
				object.usType = DEVIO_DATA_FLOAT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_Humidity;
				object.sTime.ulTimeT = msgData.Atmo_Humidity.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_HUMIDITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_Humidity.reset();
				continue;
			}
			if (msgData.CO2.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.CO2;
				object.sTime.ulTimeT = msgData.CO2.timestamp();
				aucAddress += ADD_NEXELEC_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2.reset();
				continue;
			}
			if (msgData.COV.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.COV;
				object.sTime.ulTimeT = msgData.COV.timestamp();
				aucAddress += ADD_NEXELEC_COV;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.COV.reset();
				continue;
			}
			if (msgData.Atmo_Formaldehyde.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_Formaldehyde;
				object.sTime.ulTimeT = msgData.Atmo_Formaldehyde.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_FORMALDEHYDE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_Formaldehyde.reset();
				continue;
			}
			if (msgData.Luminosity.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Luminosity;
				object.sTime.ulTimeT = msgData.Luminosity.timestamp();
				aucAddress += ADD_NEXELEC_LUMINOSITY;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Luminosity.reset();
				continue;
			}
			if (msgData.AverageNoise.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.AverageNoise;
				object.sTime.ulTimeT = msgData.AverageNoise.timestamp();
				aucAddress += ADD_NEXELEC_AVERAGE_NOISE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AverageNoise.reset();
				continue;
			}
			if (msgData.NoisePeak.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.NoisePeak;
				object.sTime.ulTimeT = msgData.NoisePeak.timestamp();
				aucAddress += ADD_NEXELEC_NOISE_PEAK;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.NoisePeak.reset();
				continue;
			}
			if (msgData.OccupancyRate.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.OccupancyRate;
				object.sTime.ulTimeT = msgData.OccupancyRate.timestamp();
				aucAddress += ADD_NEXELEC_OCCUPANCY_RATE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.OccupancyRate.reset();
				continue;
			}
			if (msgData.Atmo_Pressure.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_Pressure;
				object.sTime.ulTimeT = msgData.Atmo_Pressure.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PRESSURE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_Pressure.reset();
				continue;
			}
			if (msgData.Atmo_FrameIndex.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_FrameIndex;
				object.sTime.ulTimeT = msgData.Atmo_FrameIndex.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_FRAME_INDEX;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_FrameIndex.reset();
				continue;
			}
			if (msgData.HardwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.HardwareVersion;
				object.sTime.ulTimeT = msgData.HardwareVersion.timestamp();
				aucAddress += ADD_NEXELEC_HARDWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HardwareVersion.reset();
				continue;
			}
			if (msgData.SoftwareVersion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.SoftwareVersion;
				object.sTime.ulTimeT = msgData.SoftwareVersion.timestamp();
				aucAddress += ADD_NEXELEC_SOFTWARE_VERSION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SoftwareVersion.reset();
				continue;
			}
			if (msgData.HardwareStatus.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.HardwareStatus;
				object.sTime.ulTimeT = msgData.HardwareStatus.timestamp();
				aucAddress += ADD_NEXELEC_HARDWARE_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HardwareStatus.reset();
				continue;
			}
			if (msgData.Atmo_PMStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PMStatus;
				object.sTime.ulTimeT = msgData.Atmo_PMStatus.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PM_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PMStatus.reset();
				continue;
			}
			if (msgData.TempHumStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.TempHumStatus;
				object.sTime.ulTimeT = msgData.TempHumStatus.timestamp();
				aucAddress += ADD_NEXELEC_TEMP_HUM_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TempHumStatus.reset();
				continue;
			}
			if (msgData.Atmo_FormaldehydeStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_FormaldehydeStatus;
				object.sTime.ulTimeT = msgData.Atmo_FormaldehydeStatus.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_FORMALDEHYDE_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_FormaldehydeStatus.reset();
				continue;
			}
			if (msgData.CO2Status.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.CO2Status;
				object.sTime.ulTimeT = msgData.CO2Status.timestamp();
				aucAddress += ADD_NEXELEC_CO2_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2Status.reset();
				continue;
			}
			if (msgData.COVStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.COVStatus;
				object.sTime.ulTimeT = msgData.COVStatus.timestamp();
				aucAddress += ADD_NEXELEC_COV_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.COVStatus.reset();
				continue;
			}
			if (msgData.PIRStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.PIRStatus;
				object.sTime.ulTimeT = msgData.PIRStatus.timestamp();
				aucAddress += ADD_NEXELEC_PIR_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PIRStatus.reset();
				continue;
			}
			if (msgData.MicrophoneStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.MicrophoneStatus;
				object.sTime.ulTimeT = msgData.MicrophoneStatus.timestamp();
				aucAddress += ADD_NEXELEC_MICROPHONE_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MicrophoneStatus.reset();
				continue;
			}
			if (msgData.Atmo_PressureStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PressureStatus;
				object.sTime.ulTimeT = msgData.Atmo_PressureStatus.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PRESSURE_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PressureStatus.reset();
				continue;
			}
			if (msgData.Atmo_AccelerometerStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_AccelerometerStatus;
				object.sTime.ulTimeT = msgData.Atmo_AccelerometerStatus.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_ACCELEROMETER_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_AccelerometerStatus.reset();
				continue;
			}
			if (msgData.LuminosityStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.LuminosityStatus;
				object.sTime.ulTimeT = msgData.LuminosityStatus.timestamp();
				aucAddress += ADD_NEXELEC_LUMINOSITY_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LuminosityStatus.reset();
				continue;
			}
			if (msgData.Atmo_PendingJoin.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_PendingJoin;
				object.sTime.ulTimeT = msgData.Atmo_PendingJoin.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_PENDING_JOIN;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_PendingJoin.reset();
				continue;
			}
			if (msgData.Atmo_ActivationTime.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_ActivationTime;
				object.sTime.ulTimeT = msgData.Atmo_ActivationTime.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_ACTIVATION_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_ActivationTime.reset();
				continue;
			}
			if (msgData.Year.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Year;
				object.sTime.ulTimeT = msgData.Year.timestamp();
				aucAddress += ADD_NEXELEC_YEAR_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Year.reset();
				continue;
			}
			if (msgData.Month.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Month;
				object.sTime.ulTimeT = msgData.Month.timestamp();
				aucAddress += ADD_NEXELEC_MONTH_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Month.reset();
				continue;
			}
			if (msgData.Day.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Day;
				object.sTime.ulTimeT = msgData.Day.timestamp();
				aucAddress += ADD_NEXELEC_DAY_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Day.reset();
				continue;
			}
			if (msgData.Hour.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Hour;
				object.sTime.ulTimeT = msgData.Hour.timestamp();
				aucAddress += ADD_NEXELEC_HOUR_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Hour.reset();
				continue;
			}
			if (msgData.Minute.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Minute;
				object.sTime.ulTimeT = msgData.Minute.timestamp();
				aucAddress += ADD_NEXELEC_MINUTE_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Minute.reset();
				continue;
			}
			if (msgData.ReconfigurationSource.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.ReconfigurationSource;
				object.sTime.ulTimeT = msgData.ReconfigurationSource.timestamp();
				aucAddress += ADD_NEXELEC_RECONFIGURATION_SOURCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ReconfigurationSource.reset();
				continue;
			}
			if (msgData.ReconfigurationStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.ReconfigurationStatus;
				object.sTime.ulTimeT = msgData.ReconfigurationStatus.timestamp();
				aucAddress += ADD_NEXELEC_RECONFIGURATION_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ReconfigurationStatus.reset();
				continue;
			}
			if (msgData.Atmo_LEDEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_LEDEnabled;
				object.sTime.ulTimeT = msgData.Atmo_LEDEnabled.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_LED_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_LEDEnabled.reset();
				continue;
			}
			if (msgData.Atmo_LEDFunction.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_LEDFunction;
				object.sTime.ulTimeT = msgData.Atmo_LEDFunction.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_LED_FUNCTION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_LEDFunction.reset();
				continue;
			}
			if (msgData.Atmo_IAQLevel.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_IAQLevel;
				object.sTime.ulTimeT = msgData.Atmo_IAQLevel.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_IAQ_LEVEL;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_IAQLevel.reset();
				continue;
			}
			if (msgData.ButtonEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.ButtonEnabled;
				object.sTime.ulTimeT = msgData.ButtonEnabled.timestamp();
				aucAddress += ADD_NEXELEC_BUTTON_NOTIF;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ButtonEnabled.reset();
				continue;
			}
			if (msgData.Atmo_KeepAliveEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_KeepAliveEnabled;
				object.sTime.ulTimeT = msgData.Atmo_KeepAliveEnabled.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_KEEPALIVE_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_KeepAliveEnabled.reset();
				continue;
			}
			if (msgData.NFCStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.NFCStatus;
				object.sTime.ulTimeT = msgData.NFCStatus.timestamp();
				aucAddress += ADD_NEXELEC_NFC_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.NFCStatus.reset();
				continue;
			}
			if (msgData.LoraRegion.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.LoraRegion;
				object.sTime.ulTimeT = msgData.LoraRegion.timestamp();
				aucAddress += ADD_NEXELEC_LORA_REGION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LoraRegion.reset();
				continue;
			}
			if (msgData.MeasurePeriod.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.MeasurePeriod;
				object.sTime.ulTimeT = msgData.MeasurePeriod.timestamp();
				aucAddress += ADD_NEXELEC_MEASURING_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MeasurePeriod.reset();
				continue;
			}
			if (msgData.Atmo_KeepAlivePeriod.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_KeepAlivePeriod;
				object.sTime.ulTimeT = msgData.Atmo_KeepAlivePeriod.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_KEEPALIVE_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_KeepAlivePeriod.reset();
				continue;
			}
			if (msgData.Atmo_CO2Low.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_CO2Low;
				object.sTime.ulTimeT = msgData.Atmo_CO2Low.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_CO2_LOW;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_CO2Low.reset();
				continue;
			}
			if (msgData.Atmo_CO2High.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << msgData.Atmo_CO2High;
				object.sTime.ulTimeT = msgData.Atmo_CO2High.timestamp();
				aucAddress += ADD_NEXELEC_ATMO_CO2_HIGH;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.Atmo_CO2High.reset();
				continue;
			}
			if( msgData.RepNbr.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RepNbr;
				object.sTime.ulTimeT = msgData.RepNbr.timestamp();
				aucAddress += ADD_NEXELEC_REP_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RepNbr.reset();
				continue;
			}
			if( msgData.RecordsNbr.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.RecordsNbr;
				object.sTime.ulTimeT = msgData.RecordsNbr.timestamp();
				aucAddress += ADD_NEXELEC_RECORDS_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.RecordsNbr.reset();
				continue;
			}
			if( msgData.PowerSource.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.PowerSource;
				object.sTime.ulTimeT = msgData.PowerSource.timestamp();
				aucAddress += ADD_NEXELEC_POWER_SOURCE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PowerSource.reset();
				continue;
			}
			if( msgData.BatteryVoltage.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.BatteryVoltage;
				object.sTime.ulTimeT = msgData.BatteryVoltage.timestamp();
				aucAddress += ADD_NEXELEC_BATTERY_VOLTAGE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BatteryVoltage.reset();
				continue;
			}
			if( msgData.SdStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.SdStatus;
				object.sTime.ulTimeT = msgData.SdStatus.timestamp();
				aucAddress += ADD_NEXELEC_SD_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SdStatus.reset();
				continue;
			}
			if( msgData.CumulativeProductActivationTime.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.CumulativeProductActivationTime;
				object.sTime.ulTimeT = msgData.CumulativeProductActivationTime.timestamp();
				aucAddress += ADD_NEXELEC_CUMULATIVE_PRODUCT_ACTIVATION_TIME;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CumulativeProductActivationTime.reset();
				continue;
			}
			if( msgData.TimeSinceLastManualCalibration.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.TimeSinceLastManualCalibration;
				object.sTime.ulTimeT = msgData.TimeSinceLastManualCalibration.timestamp();
				aucAddress += ADD_NEXELEC_TIME_SINCE_LAST_CALIBRATION;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TimeSinceLastManualCalibration.reset();
				continue;
			}
			if( msgData.AntiTearSensorStatus.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.AntiTearSensorStatus;
				object.sTime.ulTimeT = msgData.AntiTearSensorStatus.timestamp();
				aucAddress += ADD_NEXELEC_ANTI_TEAR_SENSOR_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AntiTearSensorStatus.reset();
				continue;
			}
			if( msgData.CO2Enabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.CO2Enabled;
				object.sTime.ulTimeT = msgData.CO2Enabled.timestamp();
				aucAddress += ADD_NEXELEC_CO2_SENSOR_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.CO2Enabled.reset();
				continue;
			}
			if( msgData.COVEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.COVEnabled;
				object.sTime.ulTimeT = msgData.COVEnabled.timestamp();
				aucAddress += ADD_NEXELEC_COV_SENSOR_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.COVEnabled.reset();
				continue;
			}
			if( msgData.PIREnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PIREnabled;
				object.sTime.ulTimeT = msgData.PIREnabled.timestamp();
				aucAddress += ADD_NEXELEC_PIR_SENSOR_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PIREnabled.reset();
				continue;
			}
			if( msgData.MicrophoneEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.MicrophoneEnabled;
				object.sTime.ulTimeT = msgData.MicrophoneEnabled.timestamp();
				aucAddress += ADD_NEXELEC_MICROPHONE_SENSOR_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MicrophoneEnabled.reset();
				continue;
			}
			if( msgData.SDEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.SDEnabled;
				object.sTime.ulTimeT = msgData.SDEnabled.timestamp();
				aucAddress += ADD_NEXELEC_LOCAL_STORAGE_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.SDEnabled.reset();
				continue;
			}
			if( msgData.AutomaticCalibrationEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.AutomaticCalibrationEnabled;
				object.sTime.ulTimeT = msgData.AutomaticCalibrationEnabled.timestamp();
				aucAddress += ADD_NEXELEC_CALIBRATION_ENABLE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.AutomaticCalibrationEnabled.reset();
				continue;
			}
			if( msgData.MediumCO2Threshold.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.MediumCO2Threshold;
				object.sTime.ulTimeT = msgData.MediumCO2Threshold.timestamp();
				aucAddress += ADD_NEXELEC_CO2_MEDIUM_THRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.MediumCO2Threshold.reset();
				continue;
			}
			if( msgData.HighCO2Threshold.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.HighCO2Threshold;
				object.sTime.ulTimeT = msgData.HighCO2Threshold.timestamp();
				aucAddress += ADD_NEXELEC_CO2_HIGHT_THRESHOLD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HighCO2Threshold.reset();
				continue;
			}
			if( msgData.LedEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.LedEnabled;
				object.sTime.ulTimeT = msgData.LedEnabled.timestamp();
				aucAddress += ADD_NEXELEC_LED_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LedEnabled.reset();
				continue;
			}
			if( msgData.OrangeLEDEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.OrangeLEDEnabled;
				object.sTime.ulTimeT = msgData.OrangeLEDEnabled.timestamp();
				aucAddress += ADD_NEXELEC_ORANGE_LED_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.OrangeLEDEnabled.reset();
				continue;
			}
			if( msgData.BuzzerEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.BuzzerEnabled;
				object.sTime.ulTimeT = msgData.BuzzerEnabled.timestamp();
				aucAddress += ADD_NEXELEC_BUZZER_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BuzzerEnabled.reset();
				continue;
			}
			if( msgData.BuzzerConfirmationEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.BuzzerConfirmationEnabled;
				object.sTime.ulTimeT = msgData.BuzzerConfirmationEnabled.timestamp();
				aucAddress += ADD_NEXELEC_BUZZER_CONFIRMATION_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.BuzzerConfirmationEnabled.reset();
				continue;
			}
			if( msgData.LedBuzzerSource.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.LedBuzzerSource;
				object.sTime.ulTimeT = msgData.LedBuzzerSource.timestamp();
				aucAddress += ADD_NEXELEC_BUZZER_CONFIRMATION_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.LedBuzzerSource.reset();
				continue;
			}
			if( msgData.PeriodicalDataEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.PeriodicalDataEnabled;
				object.sTime.ulTimeT = msgData.PeriodicalDataEnabled.timestamp();
				aucAddress += ADD_NEXELEC_PERIODIC_DATA_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.PeriodicalDataEnabled.reset();
				continue;
			}
			if( msgData.DataTransmissionPeriod.valid())
			{
				object.usType = DEVIO_DATA_BYTE;
				object.sValue.by = msgData.DataTransmissionPeriod;
				object.sTime.ulTimeT = msgData.DataTransmissionPeriod.timestamp();
				aucAddress += ADD_NEXELEC_DATA_TRANSMISSION_PERIOD;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DataTransmissionPeriod.reset();
				continue;
			}
			if( msgData.DeltaCO2.valid())
			{
				object.usType = DEVIO_DATA_USHORT;
				object.sValue.us = msgData.DeltaCO2;
				object.sTime.ulTimeT = msgData.DeltaCO2.timestamp();
				aucAddress += ADD_NEXELEC_DELTA_CO2;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DeltaCO2.reset();
				continue;
			}
			if( msgData.DeltaTemperature.valid())
			{
				object.usType = DEVIO_DATA_DOUBLE;
				object.sValue.d = msgData.DeltaTemperature;
				object.sTime.ulTimeT = msgData.DeltaTemperature.timestamp();
				aucAddress += ADD_NEXELEC_DELTA_TEMP;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.DeltaTemperature.reset();
				continue;
			}
			if( msgData.HistoricalCO2DataEnabled.valid())
			{
				object.usType = DEVIO_DATA_BOOL;
				object.sValue.b = msgData.HistoricalCO2DataEnabled;
				object.sTime.ulTimeT = msgData.HistoricalCO2DataEnabled.timestamp();
				aucAddress += ADD_NEXELEC_HISTORICAL_CO2_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HistoricalCO2DataEnabled.reset();
				continue;
			}
			if( msgData.HistoricalTemperatureDataEnabled.valid())
			{
				object.usType =DEVIO_DATA_BOOL;
				object.sValue.b = msgData.HistoricalTemperatureDataEnabled;
				object.sTime.ulTimeT = msgData.HistoricalTemperatureDataEnabled.timestamp();
				aucAddress += ADD_NEXELEC_HISTORICAL_TEMP_ENABLED;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.HistoricalTemperatureDataEnabled.reset();
				continue;
			}
			if( msgData.ConfRecordsNbr.valid())
			{
				object.usType =DEVIO_DATA_BYTE;
				object.sValue.by = msgData.ConfRecordsNbr;
				object.sTime.ulTimeT = msgData.ConfRecordsNbr.timestamp();
				aucAddress += ADD_NEXELEC_CONF_PERIOD_HISTORICAL_MESSAGE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ConfRecordsNbr.reset();
				continue;
			}
			if( msgData.ConfRepNbr.valid())
			{
				object.usType =DEVIO_DATA_BYTE;
				object.sValue.by = msgData.ConfRepNbr;
				object.sTime.ulTimeT = msgData.ConfRepNbr.timestamp();
				aucAddress += ADD_NEXELEC_CONF_REP_NUMBER;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.ConfRepNbr.reset();
				continue;
			}
			if( msgData.TransmissionPeriodOfHistoricalMessage.valid())
			{
				object.usType =DEVIO_DATA_USHORT;
				object.sValue.us = msgData.TransmissionPeriodOfHistoricalMessage;
				object.sTime.ulTimeT = msgData.TransmissionPeriodOfHistoricalMessage.timestamp();
				aucAddress += ADD_NEXELEC_CONF_PERIOD_HISTORICAL_MESSAGE;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.TransmissionPeriodOfHistoricalMessage.reset();
				continue;
			}
			if( msgData.NetworkJoinStatus.valid())
			{
				object.usType =DEVIO_DATA_BYTE;
				object.sValue.by = msgData.NetworkJoinStatus;
				object.sTime.ulTimeT = msgData.NetworkJoinStatus.timestamp();
				aucAddress += ADD_NEXELEC_NETWORK_JOINT_STATUS;
				strcpy(reinterpret_cast<char*>(object.aucAddress), aucAddress.c_str());
				msgData.NetworkJoinStatus.reset();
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
void DecoderNexelec::SendUnsollData(std::string parameter)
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
		devioHistoRecord.sValue.ui = (UINT) lastValidMsgData.param; \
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

#define SET_HISTORICAL_RECORD_TIME_and_US(address, time, value )						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_USHORT; \
		devioHistoRecord.sValue.us = value; \
		devioHistoRecord.sTime.ulTimeT = time; \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

#define SET_HISTORICAL_RECORD_TIME_and_D(address, time, value )						\
	do { \
		memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
		std::string itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address; \
		itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
		devioHistoRecord.usObjectType = DEVIO_DATA_DOUBLE; \
		devioHistoRecord.sValue.d = value; \
		devioHistoRecord.sTime.ulTimeT = time; \
		DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
	} while(0)

	if(lastValidMsgData.SNR.valid())
		SET_HISTORICAL_RECORD_D(ADD_SNR, SNR);
	if(lastValidMsgData.LinkQuality.valid())
		SET_HISTORICAL_RECORD(ADD_LNK_QUALITY, DEVIO_DATA_BYTE, LinkQuality);
	if(lastValidMsgData.SeqNumber.valid())
		SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER, DEVIO_DATA_ULONG, SeqNumber);
	if(lastValidMsgData.RSSI.valid())
		SET_HISTORICAL_RECORD_D(ADD_RSSI, RSSI);
	if (lastValidMsgData.DownlinkAllowed.valid())
		SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, DownlinkAllowed);
	if(lastValidMsgData.SignalLevel.valid())
		SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL, DEVIO_DATA_BYTE, SignalLevel);
	if(lastValidMsgData.fcnt.valid())
		SET_HISTORICAL_RECORD(ADD_FCNT, DEVIO_DATA_UINT, fcnt);
	if(lastValidMsgData.Kind.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_KIND, DEVIO_DATA_USHORT, Kind);
	if(lastValidMsgData.CO2Map.size())
	{
		for (std::map<time_t, USHORT>::iterator it = lastValidMsgData.CO2Map.begin(); it != lastValidMsgData.CO2Map.end(); ++it)
		{
			SET_HISTORICAL_RECORD_TIME_and_US(ADD_NEXELEC_CO2, it->first, it->second);
		}
	}
	if(lastValidMsgData.CO2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2, DEVIO_DATA_USHORT, CO2);
	if(lastValidMsgData.IAQ_CO2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_CO2, DEVIO_DATA_BYTE, IAQ_CO2);
	if(lastValidMsgData.IAQ_COV.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_COV, DEVIO_DATA_BYTE, IAQ_COV);
	if(lastValidMsgData.T_CO2_1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_T_CO2_1, DEVIO_DATA_BOOL, T_CO2_1);
	if(lastValidMsgData.T_CO2_2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_T_CO2_2, DEVIO_DATA_BOOL, T_CO2_2);
	if(lastValidMsgData.IsCO2Alerts.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2_ACTIVATE, DEVIO_DATA_BOOL, IsCO2Alerts);
	if(lastValidMsgData.IsLedQAI.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LED_ACTIVATE, DEVIO_DATA_BOOL, IsLedQAI);
	if(lastValidMsgData.Conf_Delta_CO2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_DELTA_CO2, DEVIO_DATA_USHORT, Conf_Delta_CO2);
	if (lastValidMsgData.Product_Activation_Counter.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PRODUCT_ACTIV_COUNTER, DEVIO_DATA_USHORT, Product_Activation_Counter);
	if (lastValidMsgData.Autocalibration_CO2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_AUTOCALIBRATION_CO2, DEVIO_DATA_USHORT, Autocalibration_CO2);
	if (lastValidMsgData.Status_Year.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_STATUS_YEAR, DEVIO_DATA_BYTE, Status_Year);
	if (lastValidMsgData.Status_Month.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_STATUS_MONTH, DEVIO_DATA_BYTE, Status_Month);
	if (lastValidMsgData.Status_Day.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_STATUS_DAY, DEVIO_DATA_BYTE, Status_Day);
	if (lastValidMsgData.Status_Hour.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_STATUS_HOUR, DEVIO_DATA_BYTE, Status_Hour);
	if (lastValidMsgData.Status_Minute.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_STATUS_MINUTE, DEVIO_DATA_BYTE, Status_Minute);
	if (lastValidMsgData.Conf_T_CO2_1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_T_CO2_1, DEVIO_DATA_USHORT, Conf_T_CO2_1);
	if (lastValidMsgData.Conf_T_CO2_2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_T_CO2_2, DEVIO_DATA_USHORT, Conf_T_CO2_2);
	if (lastValidMsgData.Start_Time_Period1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_START_TIME_PERIOD1, DEVIO_DATA_USHORT, Start_Time_Period1);
	if (lastValidMsgData.Start_Time_Period2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_START_TIME_PERIOD2, DEVIO_DATA_USHORT, Start_Time_Period2);
	if (lastValidMsgData.Duration_Period1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DURATION_PERIOD1, DEVIO_DATA_USHORT, Duration_Period1);
	if (lastValidMsgData.Duration_Period2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DURATION_PERIOD2, DEVIO_DATA_USHORT, Duration_Period2);
	if (lastValidMsgData.Period1_Activate.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PERIOD1_ACTIVATE, DEVIO_DATA_BYTE, Period1_Activate);
	if (lastValidMsgData.Period2_Activate.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PERIOD2_ACTIVATE, DEVIO_DATA_BYTE, Period2_Activate);
	if (lastValidMsgData.Altitude.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_ALTITUDE, DEVIO_DATA_USHORT, Altitude);
	if (lastValidMsgData.HumidityMap.size())
	{
		for (std::map<time_t, double>::iterator it = lastValidMsgData.HumidityMap.begin(); it != lastValidMsgData.HumidityMap.end(); ++it)
		{
			SET_HISTORICAL_RECORD_TIME_and_D(ADD_NEXELEC_HUM, it->first, it->second);
		}
	}
	if (lastValidMsgData.Humidity.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_HUM, Humidity);
	if (lastValidMsgData.TemperatureMap.size())
	{
		for (std::map<time_t, double>::iterator it = lastValidMsgData.TemperatureMap.begin(); it != lastValidMsgData.TemperatureMap.end(); ++it)
		{
			SET_HISTORICAL_RECORD_TIME_and_D(ADD_NEXELEC_TEMP, it->first, it->second);
		}
	}
	if (lastValidMsgData.Temperature.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_TEMP, Temperature);
	if (lastValidMsgData.IAQ_GLOBAL.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_GLOBAL, DEVIO_DATA_BYTE, IAQ_GLOBAL);
	if (lastValidMsgData.IAQ_SRC.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_SRC, DEVIO_DATA_BYTE, IAQ_SRC);
	if (lastValidMsgData.IAQ_DRY.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_DRY, DEVIO_DATA_BYTE, IAQ_DRY);
	if (lastValidMsgData.IAQ_MOULD.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_MOULD, DEVIO_DATA_BYTE, IAQ_MOULD);
	if (lastValidMsgData.IAQ_DM.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_IAQ_DM, DEVIO_DATA_BYTE, IAQ_DM);
	if (lastValidMsgData.HCI.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HCI, DEVIO_DATA_BYTE, HCI);
	if (lastValidMsgData.FRAME_INDEX.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_FRAME_INDEX, DEVIO_DATA_BYTE, FRAME_INDEX);
	if (lastValidMsgData.T_TH1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_T_TH1, DEVIO_DATA_BOOL, T_TH1);
	if (lastValidMsgData.T_TH2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_T_TH2, DEVIO_DATA_BOOL, T_TH2);
	if (lastValidMsgData.Period.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PERIOD, DEVIO_DATA_USHORT, Period);
	if (lastValidMsgData.Button.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUTTON, DEVIO_DATA_BYTE, Button);
	if (lastValidMsgData.BatteryLevel.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BATTERY, DEVIO_DATA_BYTE, BatteryLevel);
	if (lastValidMsgData.HWStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HW, DEVIO_DATA_BOOL, HWStatus);
	if (lastValidMsgData.IsNotifButton.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUTTON_ACTIVATE, DEVIO_DATA_BOOL, IsNotifButton);
	if (lastValidMsgData.IsDatalog.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DATALOG_ACTIVATE, DEVIO_DATA_BOOL, IsDatalog);
	if (lastValidMsgData.IsRealTimeData.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_REALTIME_ACTIVATE, DEVIO_DATA_BOOL, IsRealTimeData);
	if (lastValidMsgData.IsTempAlerts.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_TEMPALERTS_ACTIVATE, DEVIO_DATA_BOOL, IsTempAlerts);
	if (lastValidMsgData.IsKeepalive.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_KEEPALIVE_ACTIVATE, DEVIO_DATA_BOOL, IsKeepalive);
	if (lastValidMsgData.IsOrangeLED.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ORANGE_LED_ACTIVATE, DEVIO_DATA_BOOL, IsOrangeLED);
	if (lastValidMsgData.Conf_Delta_Hum.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_CONF_DELTA_HUM, Conf_Delta_Hum);
	if (lastValidMsgData.Conf_Delta_Temp.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_CONF_DELTA_TEMP, Conf_Delta_Temp);
	if (lastValidMsgData.Conf_Meas_Period.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_MEAS_PERIOD, DEVIO_DATA_USHORT, Conf_Meas_Period);
	if (lastValidMsgData.Conf_Keepalive_Period.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_KEEPALIVE_PERIOD, DEVIO_DATA_USHORT, Conf_Keepalive_Period);
	if (lastValidMsgData.Conf_Datalog_Decimation.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_DATALOG_DECIMATION, DEVIO_DATA_USHORT, Conf_Datalog_Decimation);
	if (lastValidMsgData.Conf_T_Temp1.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_CONF_T_TH1, Conf_T_Temp1);
	if (lastValidMsgData.Conf_T_Temp2.valid())
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_CONF_T_TH2, Conf_T_Temp2);
	if (lastValidMsgData.Conf_SW_Version.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_SW_VERSION, DEVIO_DATA_USHORT, Conf_SW_Version);
	if (lastValidMsgData.Conf_NFC_Status.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_NFC_STATUS, DEVIO_DATA_BYTE, Conf_NFC_Status);
	if (lastValidMsgData.ProductType.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PRODUCT_TYPE, DEVIO_DATA_BYTE, ProductType);
	if (lastValidMsgData.Atmo_PM1.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PM1, DEVIO_DATA_BYTE, Atmo_PM1);
	if (lastValidMsgData.Atmo_PM2_5.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PM2_5, DEVIO_DATA_BYTE, Atmo_PM2_5);
	if (lastValidMsgData.Atmo_PM10.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PM10, DEVIO_DATA_BYTE, Atmo_PM10);
	if (lastValidMsgData.Atmo_Temperature.valid())
		SET_HISTORICAL_RECORD_F(ADD_NEXELEC_ATMO_TEMPERATURE, Atmo_Temperature);
	if (lastValidMsgData.Atmo_Humidity.valid())
		SET_HISTORICAL_RECORD_F(ADD_NEXELEC_ATMO_HUMIDITY, Atmo_Humidity);
	if(lastValidMsgData.CO2.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2, DEVIO_DATA_USHORT, CO2);
	if (lastValidMsgData.COV.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_COV, DEVIO_DATA_USHORT, COV);
	if (lastValidMsgData.Atmo_Formaldehyde.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_FORMALDEHYDE, DEVIO_DATA_USHORT, Atmo_Formaldehyde);
	if (lastValidMsgData.Luminosity.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LUMINOSITY, DEVIO_DATA_USHORT, Luminosity);
	if (lastValidMsgData.AverageNoise.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_AVERAGE_NOISE, DEVIO_DATA_USHORT, AverageNoise);
	if (lastValidMsgData.NoisePeak.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_NOISE_PEAK, DEVIO_DATA_USHORT, NoisePeak);
	if (lastValidMsgData.OccupancyRate.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_OCCUPANCY_RATE, DEVIO_DATA_USHORT, OccupancyRate);
	if (lastValidMsgData.Atmo_Pressure.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PRESSURE, DEVIO_DATA_USHORT, Atmo_Pressure);
	if (lastValidMsgData.Atmo_FrameIndex.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_FRAME_INDEX, DEVIO_DATA_BYTE, Atmo_FrameIndex);
	if (lastValidMsgData.HardwareVersion.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HARDWARE_VERSION, DEVIO_DATA_BYTE, HardwareVersion);
	if (lastValidMsgData.SoftwareVersion.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_SOFTWARE_VERSION, DEVIO_DATA_BYTE, SoftwareVersion);
	if (lastValidMsgData.HardwareStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HARDWARE_STATUS, DEVIO_DATA_BOOL, HardwareStatus);
	if (lastValidMsgData.Atmo_PMStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PM_STATUS, DEVIO_DATA_BYTE, Atmo_PMStatus);
	if (lastValidMsgData.TempHumStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_TEMP_HUM_STATUS, DEVIO_DATA_BYTE, TempHumStatus);
	if (lastValidMsgData.Atmo_FormaldehydeStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_FORMALDEHYDE_STATUS, DEVIO_DATA_BYTE, Atmo_FormaldehydeStatus);
	if (lastValidMsgData.CO2Status.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2_STATUS, DEVIO_DATA_BYTE, CO2Status);
	if (lastValidMsgData.COVStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_COV_STATUS, DEVIO_DATA_BYTE, COVStatus);
	if (lastValidMsgData.PIRStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PIR_STATUS, DEVIO_DATA_BYTE, PIRStatus);
	if (lastValidMsgData.MicrophoneStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_MICROPHONE_STATUS, DEVIO_DATA_BYTE, MicrophoneStatus);
	if (lastValidMsgData.Atmo_PressureStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PRESSURE_STATUS, DEVIO_DATA_BYTE, Atmo_PressureStatus);
	if (lastValidMsgData.Atmo_AccelerometerStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_ACCELEROMETER_STATUS, DEVIO_DATA_BYTE, Atmo_AccelerometerStatus);
	if (lastValidMsgData.LuminosityStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LUMINOSITY_STATUS, DEVIO_DATA_BYTE, LuminosityStatus);
	if (lastValidMsgData.Atmo_PendingJoin.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_PENDING_JOIN, DEVIO_DATA_BOOL, Atmo_PendingJoin);
	if (lastValidMsgData.Atmo_ActivationTime.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_ACTIVATION_TIME, DEVIO_DATA_BYTE, Atmo_ActivationTime);
	if (lastValidMsgData.Year.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_YEAR_TIME, DEVIO_DATA_BYTE, Year);
	if (lastValidMsgData.Month.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_MONTH_TIME, DEVIO_DATA_BYTE, Month);
	if (lastValidMsgData.Day.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DAY_TIME, DEVIO_DATA_BYTE, Day);
	if (lastValidMsgData.Hour.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HOUR_TIME, DEVIO_DATA_BYTE, Hour);
	if (lastValidMsgData.Minute.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_MINUTE_TIME, DEVIO_DATA_BYTE, Minute);
	if (lastValidMsgData.ReconfigurationSource.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_RECONFIGURATION_SOURCE, DEVIO_DATA_BYTE, ReconfigurationSource);
	if (lastValidMsgData.ReconfigurationStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_RECONFIGURATION_STATUS, DEVIO_DATA_BYTE, ReconfigurationStatus);
	if (lastValidMsgData.Atmo_LEDEnabled.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_LED_ENABLE, DEVIO_DATA_BOOL, Atmo_LEDEnabled);
	if (lastValidMsgData.Atmo_LEDFunction.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_LED_FUNCTION, DEVIO_DATA_BYTE, Atmo_LEDFunction);
	if (lastValidMsgData.Atmo_IAQLevel.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_IAQ_LEVEL, DEVIO_DATA_BOOL, Atmo_IAQLevel);
	if (lastValidMsgData.ButtonEnabled.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUTTON_NOTIF, DEVIO_DATA_BOOL, ButtonEnabled);
	if (lastValidMsgData.Atmo_KeepAliveEnabled.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_KEEPALIVE_ENABLE, DEVIO_DATA_BOOL, Atmo_KeepAliveEnabled);
	if (lastValidMsgData.NFCStatus.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_NFC_STATUS, DEVIO_DATA_BYTE, NFCStatus);
	if (lastValidMsgData.LoraRegion.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LORA_REGION, DEVIO_DATA_BYTE, LoraRegion);
	if (lastValidMsgData.MeasurePeriod.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_MEASURING_PERIOD, DEVIO_DATA_BYTE, MeasurePeriod);
	if (lastValidMsgData.Atmo_KeepAlivePeriod.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_KEEPALIVE_PERIOD, DEVIO_DATA_BYTE, Atmo_KeepAlivePeriod);
	if (lastValidMsgData.Atmo_CO2Low.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_CO2_LOW, DEVIO_DATA_USHORT, Atmo_CO2Low);
	if (lastValidMsgData.Atmo_CO2High.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ATMO_CO2_HIGH, DEVIO_DATA_USHORT, Atmo_CO2High);
	if( lastValidMsgData.RepNbr.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_REP_NUMBER, DEVIO_DATA_BYTE, RepNbr);
	if( lastValidMsgData.RecordsNbr.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_RECORDS_NUMBER, DEVIO_DATA_BYTE, RecordsNbr);
	if( lastValidMsgData.PowerSource.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_POWER_SOURCE, DEVIO_DATA_BYTE, PowerSource);
	if( lastValidMsgData.BatteryVoltage.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BATTERY_VOLTAGE, DEVIO_DATA_USHORT, BatteryVoltage);
	if( lastValidMsgData.SdStatus.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_SD_STATUS, DEVIO_DATA_BYTE, SdStatus);
	if( lastValidMsgData.CumulativeProductActivationTime.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CUMULATIVE_PRODUCT_ACTIVATION_TIME, DEVIO_DATA_USHORT, CumulativeProductActivationTime);
	if( lastValidMsgData.TimeSinceLastManualCalibration.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_TIME_SINCE_LAST_CALIBRATION, DEVIO_DATA_BYTE, TimeSinceLastManualCalibration);
	if( lastValidMsgData.AntiTearSensorStatus.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ANTI_TEAR_SENSOR_STATUS, DEVIO_DATA_BYTE, AntiTearSensorStatus);
	if( lastValidMsgData.CO2Enabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2_SENSOR_ENABLED, DEVIO_DATA_BOOL, CO2Enabled);
	if( lastValidMsgData.COVEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_COV_SENSOR_ENABLED, DEVIO_DATA_BOOL, COVEnabled);
	if( lastValidMsgData.PIREnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PIR_SENSOR_ENABLED, DEVIO_DATA_BOOL, PIREnabled);
	if( lastValidMsgData.MicrophoneEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_MICROPHONE_SENSOR_ENABLED, DEVIO_DATA_BOOL, MicrophoneEnabled);
	if( lastValidMsgData.SDEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LOCAL_STORAGE_ENABLED, DEVIO_DATA_BOOL, SDEnabled);
	if( lastValidMsgData.AutomaticCalibrationEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CALIBRATION_ENABLE, DEVIO_DATA_BOOL, AutomaticCalibrationEnabled);
	if( lastValidMsgData.MediumCO2Threshold.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2_MEDIUM_THRESHOLD, DEVIO_DATA_USHORT, MediumCO2Threshold);
	if( lastValidMsgData.HighCO2Threshold.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CO2_HIGHT_THRESHOLD, DEVIO_DATA_USHORT, HighCO2Threshold);
	if( lastValidMsgData.LedEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LED_ENABLED, DEVIO_DATA_BOOL, LedEnabled);
	if( lastValidMsgData.OrangeLEDEnabled.valid())
		SET_HISTORICAL_RECORD(ADD_NEXELEC_ORANGE_LED_ENABLED, DEVIO_DATA_BOOL, OrangeLEDEnabled);
	if( lastValidMsgData.BuzzerEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUZZER_ENABLED, DEVIO_DATA_BOOL, BuzzerEnabled);
	if( lastValidMsgData.BuzzerConfirmationEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUZZER_CONFIRMATION_ENABLED, DEVIO_DATA_BOOL, BuzzerConfirmationEnabled);
	if( lastValidMsgData.LedBuzzerSource.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_LED_BUZZER_SOURCE, DEVIO_DATA_BYTE, LedBuzzerSource);
	if( lastValidMsgData.ButtonNotificationEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_BUTTON_ENABLED, DEVIO_DATA_BOOL, ButtonNotificationEnabled);
	if( lastValidMsgData.PeriodicalDataEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_PERIODIC_DATA_ENABLED, DEVIO_DATA_BOOL, PeriodicalDataEnabled);
	if( lastValidMsgData.DataTransmissionPeriod.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DATA_TRANSMISSION_PERIOD, DEVIO_DATA_BYTE, DataTransmissionPeriod);
	if( lastValidMsgData.DeltaCO2.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_DELTA_CO2, DEVIO_DATA_USHORT, DeltaCO2);
	if( lastValidMsgData.DeltaTemperature.valid()) 
		SET_HISTORICAL_RECORD_D(ADD_NEXELEC_DELTA_TEMP, DeltaTemperature);
	if( lastValidMsgData.HistoricalCO2DataEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HISTORICAL_CO2_ENABLED, DEVIO_DATA_BOOL, HistoricalCO2DataEnabled);
	if( lastValidMsgData.HistoricalTemperatureDataEnabled.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_HISTORICAL_TEMP_ENABLED, DEVIO_DATA_BOOL, HistoricalTemperatureDataEnabled);
	if( lastValidMsgData.ConfRecordsNbr.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_RECORDS_NUMBER, DEVIO_DATA_BYTE, ConfRecordsNbr);
	if( lastValidMsgData.ConfRepNbr.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_REP_NUMBER, DEVIO_DATA_BYTE, ConfRepNbr);
	if( lastValidMsgData.TransmissionPeriodOfHistoricalMessage.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_CONF_PERIOD_HISTORICAL_MESSAGE, DEVIO_DATA_USHORT, TransmissionPeriodOfHistoricalMessage);
	if( lastValidMsgData.NetworkJoinStatus.valid()) 
		SET_HISTORICAL_RECORD(ADD_NEXELEC_NETWORK_JOINT_STATUS, DEVIO_DATA_BYTE, NetworkJoinStatus);
}
void DecoderNexelec::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
{
	if (Model == MODEL_NEXELEC_ATMO_LORA)
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PRODUCT_TYPE, DEVIO_DATA_BYTE, isFr ? "TypeProduit" : "ProductKind", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_KIND, DEVIO_DATA_USHORT, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PM1, DEVIO_DATA_USHORT, isFr ? "PM1" : "PM1", "", Model, deviceID, "", "microgrammes/m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PM2_5, DEVIO_DATA_USHORT, isFr ? "PM2_5" : "PM2_5", "", Model, deviceID, "", "microgrammes/m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PM10, DEVIO_DATA_USHORT, isFr ? "PM10" : "PM10", "", Model, deviceID, "", "microgrammes/m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_TEMPERATURE, DEVIO_DATA_FLOAT, isFr ? "Temperature" : "Temperature", "", Model, deviceID, "", "degrés Celsuis", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_HUMIDITY, DEVIO_DATA_FLOAT, isFr ? "Humidite" : "Humidity", "", Model, deviceID, "", "%", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2, DEVIO_DATA_USHORT, isFr ? "CO2" : "CO2", "", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_COV, DEVIO_DATA_USHORT, isFr ? "COV" : "COV", "", Model, deviceID, "", "microgrammes/m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_FORMALDEHYDE, DEVIO_DATA_USHORT, isFr ? "Formaldehyde" : "Formaldehyde", "", Model, deviceID, "", "ppb", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LUMINOSITY, DEVIO_DATA_USHORT, isFr ? "Luminosite" : "Luminosity", "", Model, deviceID, "", "lux", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_AVERAGE_NOISE, DEVIO_DATA_USHORT, isFr ? "BruitMoyen" : "AverageNoise", "", Model, deviceID, "", "dB", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_NOISE_PEAK, DEVIO_DATA_USHORT, isFr ? "PicDeBruit" : "NoisePeak", "", Model, deviceID, "", "dB", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_OCCUPANCY_RATE, DEVIO_DATA_USHORT, isFr ? "TauxOccupation" : "OccupencyRate", "", Model, deviceID, "", "%", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PRESSURE, DEVIO_DATA_USHORT, isFr ? "Pression" : "Pressure", "", Model, deviceID, "", "hPa", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_FRAME_INDEX, DEVIO_DATA_BYTE, isFr ? "IndexTrame" : "FrameIndex", "", Model, deviceID, "", "0..7", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HARDWARE_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionMaterielle" : "HardwareVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_SOFTWARE_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionLogicielle" : "SoftwareVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HARDWARE_STATUS, DEVIO_DATA_BOOL, isFr ? "StatutMaterielle" : "HardwareStatus", "", Model, deviceID, "OK", "Fault", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PM_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutPM" : "PMStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TEMP_HUM_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutTempHum" : "TempHumStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_FORMALDEHYDE_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutFormaldehyde" : "FormaldehydeStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutCO2" : "CO2Status", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_COV_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutCOV" : "COVStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PIR_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutPIR" : "PIRStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MICROPHONE_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutMicrophone" : "MicrophoneStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PRESSURE_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutPression" : "PressureStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_ACCELEROMETER_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutAccelerometre" : "AccelerometerStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LUMINOSITY_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutLuminosite" : "LuminosityStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_PENDING_JOIN, DEVIO_DATA_BOOL, isFr ? "DemandePlanifiee" : "PendingJoin", "", Model, deviceID, "No", "yes", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_ACTIVATION_TIME, DEVIO_DATA_BYTE, isFr ? "DureeActivationCapteur" : "SensorActivationTime", "", Model, deviceID, "", "month", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_YEAR_TIME, DEVIO_DATA_BYTE, isFr ? "Annee" : "year", "", Model, deviceID, "", "0..63", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MONTH_TIME, DEVIO_DATA_BYTE, isFr ? "Mois" : "Month", "", Model, deviceID, "", "1..12", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DAY_TIME, DEVIO_DATA_BYTE, isFr ? "Jour" : "Day", "", Model, deviceID, "", "1..31", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HOUR_TIME, DEVIO_DATA_BYTE, isFr ? "Heure" : "Hour", "", Model, deviceID, "", "0..23", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MINUTE_TIME, DEVIO_DATA_BYTE, isFr ? "Minute" : "Minute", "", Model, deviceID, "", "0..59", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_RECONFIGURATION_SOURCE, DEVIO_DATA_BYTE, isFr ? "SourceReconfiguration" : "ReconfigurationSource", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_RECONFIGURATION_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutReconfiguration" : "ReconfigurationStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_LED_ENABLE, DEVIO_DATA_BOOL, isFr ? "LEDActive" : "LEDEnabled", "", Model, deviceID, "Non-active", "Active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_LED_FUNCTION, DEVIO_DATA_BYTE, isFr ? "FonctionLED" : "LEDFunction", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_IAQ_LEVEL, DEVIO_DATA_BOOL, isFr ? "NiveauIAQ" : "IAQLevel", "", Model, deviceID, "No", "yes", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUTTON_NOTIF, DEVIO_DATA_BOOL, isFr ? "" : "BoutonActif", "ButtonEnabled", Model, deviceID, "Non-active", "Active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_KEEPALIVE_ENABLE, DEVIO_DATA_BOOL, isFr ? "" : "TrameDeVieActive", "KeepAliveEnabled", Model, deviceID, "Non-active", "Active", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_NFC_STATUS, DEVIO_DATA_BYTE, isFr ? "" : "StatutNFC", "NFCStatus", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LORA_REGION, DEVIO_DATA_BYTE, isFr ? "" : "RegionLora", "LoraRegion", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MEASURING_PERIOD, DEVIO_DATA_BYTE, isFr ? "" : "PeriodeMesure", "MeasurePeriod", Model, deviceID, "", "5-60 minutes", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_KEEPALIVE_PERIOD, DEVIO_DATA_BYTE, isFr ? "" : "PeriodeTrameDeVie", "KeepAlivePeriod", Model, deviceID, "", "0-99 Hours", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_CO2_LOW, DEVIO_DATA_USHORT, isFr ? "" : "NiveauBasCO2", "CO2Low", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ATMO_CO2_HIGH, DEVIO_DATA_USHORT, isFr ? "" : "NiveauHautCO2", "CO2High", Model, deviceID, "", "ppm", OneDevice);
		
	}
	else if(Model == MODEL_NEXELEC_FEEL || Model == MODEL_NEXELEC_RISE || Model == MODEL_NEXELEC_MOVE || Model == MODEL_NEXELEC_SIGN )
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PRODUCT_TYPE, DEVIO_DATA_BYTE, isFr ? "TypeProduit" : "ProductKind", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_KIND, DEVIO_DATA_USHORT, isFr ? "TypeMessage" : "MessageKind", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_REP_NUMBER, DEVIO_DATA_BYTE,isFr? "NombreRepititions" : "RepetitionNumber", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_RECORDS_NUMBER, DEVIO_DATA_BYTE, isFr ? "NombreEchantillons" : "RecordsNumber", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2, DEVIO_DATA_USHORT, isFr ? "CO2" : "CO2", "", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HUM,	DEVIO_DATA_DOUBLE, isFr? "Humidite":"Humidity", "", Model ,deviceID , "", "%", OneDevice);
		// Données périodiques	
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_COV, DEVIO_DATA_USHORT, isFr ? "COV" : "COV", "", Model, deviceID, "", "microgrammes/m3", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LUMINOSITY, DEVIO_DATA_USHORT, isFr ? "Luminosite" : "Luminosity", "", Model, deviceID, "", "lux", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_AVERAGE_NOISE, DEVIO_DATA_USHORT, isFr ? "BruitMoyen" : "AverageNoise", "", Model, deviceID, "", "dB", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_NOISE_PEAK, DEVIO_DATA_USHORT, isFr ? "PicDeBruit" : "NoisePeak", "", Model, deviceID, "", "dB", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_OCCUPANCY_RATE, DEVIO_DATA_USHORT, isFr ? "TauxOccupation" : "OccupencyRate", "", Model, deviceID, "", "%", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_POWER_SOURCE, DEVIO_DATA_BYTE, isFr ? "SourceAlimentation" : "PowerSource", "", Model, deviceID, "", "", OneDevice); // 0 : Batterie 1 : 5V externe
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_GLOBAL, DEVIO_DATA_BYTE, isFr? "NiveauiZiAIR" : "IZiAIRlevel", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_SRC, DEVIO_DATA_BYTE, isFr? "PolluantPrincipalIZiAIR" : "MaiNpollutantIZiAIR", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_CO2, DEVIO_DATA_BYTE, isFr? "NiveauIZiAIRCO2" : "IZiAIRCO2Level", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_COV, DEVIO_DATA_BYTE, isFr? "NiveauIZiAIRCOV" : "IZiAIRVOClevel", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TEMP,	DEVIO_DATA_DOUBLE, "Temperature", "", Model, deviceID , "", "degrés Celsuis" ,OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUTTON_NOTIF, DEVIO_DATA_BOOL, isFr ? "BoutonActif" : "ButtonEnabled", "", Model, deviceID, "Non-active", "Active", OneDevice);
		// Statut du produit
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HARDWARE_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionMaterielle" : "HardwareVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_SOFTWARE_VERSION, DEVIO_DATA_BYTE, isFr ? "VersionLogicielle" : "SoftwareVersion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BATTERY_VOLTAGE, DEVIO_DATA_USHORT, isFr ? "TensionBatterie" : "BatteryVoltage", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BATTERY, DEVIO_DATA_BYTE, isFr? "NiveauBatterie":"BatteryLevel", "",Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HARDWARE_STATUS, DEVIO_DATA_BOOL, isFr ? "StatutMaterielle" : "HardwareStatus", "", Model, deviceID, "OK", "Fault", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TEMP_HUM_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutTempHum" : "TempHumStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutCO2" : "CO2Status", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_COV_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutCOV" : "COVStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PIR_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutPIR" : "PIRStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MICROPHONE_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutMicrophone" : "MicrophoneStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LUMINOSITY_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutLuminosite" : "LuminosityStatus", "", Model, deviceID, "", "", OneDevice);	
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_SD_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutCarteSD" : "SDCarteStatus", "", Model, deviceID, "", "", OneDevice);	
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CUMULATIVE_PRODUCT_ACTIVATION_TIME, DEVIO_DATA_USHORT, isFr ? "DureeCumuleeActivationProduit" : "CumulativeProductActivationTime", "", Model, deviceID, "", "", OneDevice);	
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TIME_SINCE_LAST_CALIBRATION, DEVIO_DATA_BYTE, isFr ? "DureeDepuisDerniereCalibration" : "TimeSinceLastManualCalibration", "", Model, deviceID, "", "", OneDevice);	
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ANTI_TEAR_SENSOR_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutAntiArrachement" : "AntiTearSensorStatus", "", Model, deviceID, "", "", OneDevice);
		// Configuration du produit
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_RECONFIGURATION_SOURCE, DEVIO_DATA_BYTE, isFr ? "SourceReconfiguration" : "ReconfigurationSource", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_RECONFIGURATION_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutReconfiguration" : "ReconfigurationStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MEASURING_PERIOD, DEVIO_DATA_BYTE, isFr ? "PeriodeMesure" : "MeasurePeriod", "", Model, deviceID, "", "5-30 minutes", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_SENSOR_ENABLED, DEVIO_DATA_BOOL, isFr ? "CO2Active" : "CO2Enabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_COV_SENSOR_ENABLED, DEVIO_DATA_BOOL, isFr ? "COVActive" : "COVEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PIR_SENSOR_ENABLED, DEVIO_DATA_BOOL, isFr ? "PIRActive" : "PIREnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MICROPHONE_SENSOR_ENABLED, DEVIO_DATA_BOOL, isFr ? "MicrophoneActive" : "MicrophoneEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LOCAL_STORAGE_ENABLED, DEVIO_DATA_BOOL, isFr ? "StockageLocalActive" : "LocalStorageEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CALIBRATION_ENABLE, DEVIO_DATA_BOOL, isFr ? "CalibrationAutomatiqueActif" : "AutomaticCalibrationEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_MEDIUM_THRESHOLD, DEVIO_DATA_USHORT, isFr ? "CO2SeuilMoyen" : "MediumCO2Threshold", "", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_HIGHT_THRESHOLD, DEVIO_DATA_USHORT, isFr ? "CO2SeuilEleve" : "HighCO2Threshold", "", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LED_ENABLED, DEVIO_DATA_BOOL, isFr ? "LEDActive" : "LEDActivation", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ORANGE_LED_ENABLED, DEVIO_DATA_BOOL, isFr ? "LEDOrangeActive" : "OrangeLEDEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUZZER_ENABLED, DEVIO_DATA_BOOL, isFr ? "BuzzerActif" : "BuzzerEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUZZER_CONFIRMATION_ENABLED, DEVIO_DATA_BOOL, isFr ? "ActiverConfirmationBuzzer" : "BuzzerConfirmationEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LED_BUZZER_SOURCE, DEVIO_DATA_BYTE, isFr ? "SourceLedBuzzer" : "LedBuzzerSource", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUTTON_ENABLED, DEVIO_DATA_BOOL, isFr ? "BoutonNotificationActive" : "ButtonNotificationEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LORA_REGION, DEVIO_DATA_BYTE, isFr ? "RegionLora" : "LoraRegion", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PERIODIC_DATA_ENABLED, DEVIO_DATA_BYTE, isFr ? "DonneesPeriodiquesActive" : "PeriodicalDataEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DATA_TRANSMISSION_PERIOD, DEVIO_DATA_BYTE, isFr ? "PeriodeEnvoiMesures" : "DataTransmissionPeriod", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DELTA_CO2, DEVIO_DATA_USHORT, "DeltaCO2", "", Model, deviceID, "", "ppm", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DELTA_TEMP, DEVIO_DATA_DOUBLE, "DeltaTemperature", "", Model, deviceID, "", "degrés Celsuis", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HISTORICAL_CO2_ENABLED, DEVIO_DATA_BYTE, isFr ? "HistoriqueCO2Active" : "HistoricalCO2Enabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HISTORICAL_TEMP_ENABLED, DEVIO_DATA_BYTE, isFr ? "HistoriqueTempActive" : "HistoricalTempEnabled", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_RECORDS_NUMBER, DEVIO_DATA_BYTE, isFr ? "ConfNombreEchantillons" : "ConfRecordsNumber", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_REP_NUMBER, DEVIO_DATA_BYTE, isFr ? "ConfNombreRepititions" : "ConfRepetitionNumber", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_PERIOD_HISTORICAL_MESSAGE, DEVIO_DATA_USHORT, isFr ? "ConfPeriodeMessageHistorique" : "ConfPeriodHistoricalMessage", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_NETWORK_JOINT_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutConnexionReseau" : "NetworkJoinStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_NFC_STATUS, DEVIO_DATA_BYTE, isFr ? "StatutNFC" : "NFCStatus", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_YEAR_TIME, DEVIO_DATA_BYTE, isFr ? "Annee" : "Year", "", Model, deviceID, "", "0..63", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MONTH_TIME, DEVIO_DATA_BYTE, isFr ? "Mois" : "Month", "", Model, deviceID, "", "1..12", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DAY_TIME, DEVIO_DATA_BYTE, isFr ? "Jour" : "Day", "", Model, deviceID, "", "1..31", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HOUR_TIME, DEVIO_DATA_BYTE, isFr ? "Heure" : "Hour", "", Model, deviceID, "", "0..23", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_MINUTE_TIME, DEVIO_DATA_BYTE, isFr ? "Minute" : "Minute", "", Model, deviceID, "", "0..59", OneDevice);
	}
	else
	{
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_KIND, DEVIO_DATA_USHORT, isFr? "TypeMessage":"MessageKind","", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PERIOD, DEVIO_DATA_USHORT, isFr? "Periode":"Period", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_MEAS_PERIOD, DEVIO_DATA_USHORT, isFr? "Conf Periode mesure":"Conf Measurement period", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_KEEPALIVE_PERIOD, DEVIO_DATA_USHORT, isFr? "Conf Periode trame de vie":"Conf Keepalive period", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_DATALOG_DECIMATION, DEVIO_DATA_USHORT, "Conf Datalog decimation", "", Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TEMP, DEVIO_DATA_DOUBLE, "Temperature", "", Model, deviceID , "", "degrés Celsuis",OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HUM, DEVIO_DATA_DOUBLE, isFr? "Humidite":"Humidity", "", Model ,deviceID , "", "%", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_DELTA_TEMP, DEVIO_DATA_DOUBLE, isFr? "Delta temperature":"Temperature delta", "", Model, deviceID , "", "degrés Celsuis" ,OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_DELTA_HUM, DEVIO_DATA_DOUBLE, isFr? "Delta humidite":"Humidity delta", "", Model ,deviceID , "", "%", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_T_TH1, DEVIO_DATA_DOUBLE, "Conf_T_TH1", "", Model, deviceID , "", "degrés Celsuis" ,OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_T_TH2, DEVIO_DATA_DOUBLE, "Conf_T_TH2", "", Model ,deviceID , "", "%", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_GLOBAL, DEVIO_DATA_BYTE, isFr? "Indice IZIAIR":"IZIAIR index", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_SRC, DEVIO_DATA_BYTE, isFr? "Source IZIAIR":"IZIAIR source", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_DRY, DEVIO_DATA_BYTE, "IAQ DRY", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_MOULD, DEVIO_DATA_BYTE, "IAQ MOULD", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_DM, DEVIO_DATA_BYTE, "IAQ DM", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HCI, DEVIO_DATA_BYTE, "HCI", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_FRAME_INDEX, DEVIO_DATA_BYTE, isFr? "Indice de trame":"Frame index", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUTTON, DEVIO_DATA_BYTE, isFr? "Appui bouton":"Button", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BATTERY, DEVIO_DATA_BYTE, isFr? "Niveau de batterie":"Battery level", "",Model, deviceID, "", "", OneDevice);

		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_T_TH1, DEVIO_DATA_BOOL, isFr? "Temperature seuil_1":"Temperature threshold_1", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_T_TH2, DEVIO_DATA_BOOL, isFr? "Temperature seuil_2":"Temperature threshold_2", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_HW, DEVIO_DATA_BOOL, "HW", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_BUTTON_ACTIVATE, DEVIO_DATA_BOOL, isFr? "Bouton activer":"Button activate", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DATALOG_ACTIVATE, DEVIO_DATA_BOOL, isFr? "Datalog activer":"Datalog activate", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_REALTIME_ACTIVATE, DEVIO_DATA_BOOL, isFr? "TempsReel activer":"RealTime activate", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_TEMPALERTS_ACTIVATE, DEVIO_DATA_BOOL, isFr? "AlertesTemp activer":"TempAlerts activate", "", Model, deviceID, "", "", OneDevice);
		DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_KEEPALIVE_ACTIVATE, DEVIO_DATA_BOOL, isFr? "Trame de vie activer":"KeepAlive activate", "", Model, deviceID, "", "", OneDevice);

		if(Model == MODEL_NEXELEC_INSAFE_CARBON || Model == MODEL_NEXELEC_INSAFE_CARBON_V2)
		{
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2, DEVIO_DATA_USHORT, "Co2", "", Model, deviceID, "", "ppm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_DELTA_CO2, DEVIO_DATA_USHORT, "Delta Co2", "", Model, deviceID, "", "ppm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PRODUCT_ACTIV_COUNTER, DEVIO_DATA_USHORT, isFr? "Compteur activation produit":"Product activation counter", "", Model, deviceID, "", "mois", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_AUTOCALIBRATION_CO2, DEVIO_DATA_USHORT, isFr? "Auto-calibration CO2":"CO2 self-calibration", "", Model, deviceID, "", "ppm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_T_CO2_1, DEVIO_DATA_USHORT, "Conf_T_CO2_1", "", Model, deviceID, "", "ppm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_T_CO2_2, DEVIO_DATA_USHORT, "Conf_T_CO2_2", "", Model, deviceID, "", "ppm", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_START_TIME_PERIOD1, DEVIO_DATA_USHORT, isFr? "Heure debut periode1":"Start time period1", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_START_TIME_PERIOD2, DEVIO_DATA_USHORT, isFr? "Heure debut periode2":"Start time period2", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DURATION_PERIOD1, DEVIO_DATA_USHORT, isFr? "Duree periode1":"Duration period1", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_DURATION_PERIOD2, DEVIO_DATA_USHORT, isFr? "Duree periode2":"Duration period2", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_ALTITUDE, DEVIO_DATA_USHORT, "Conf altitude", "", Model, deviceID, "", "", OneDevice);

			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_IAQ_CO2, DEVIO_DATA_BYTE, "IAQ Co2", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_STATUS_YEAR, DEVIO_DATA_BYTE, isFr? "ANNEE statut":"Status year", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_STATUS_MONTH, DEVIO_DATA_BYTE, isFr? "Mois statut":"Status month", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_STATUS_DAY, DEVIO_DATA_BYTE, isFr? "Jour statut":"Status day", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_STATUS_HOUR, DEVIO_DATA_BYTE, isFr? "Heure statut":"Status hour", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_STATUS_MINUTE, DEVIO_DATA_BYTE, isFr? "Minute statut":"Status minute", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PERIOD1_ACTIVATE, DEVIO_DATA_BYTE, isFr? "Periode1 activer":"Period1 activate", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_PERIOD2_ACTIVATE,	DEVIO_DATA_BYTE, isFr? "Periode2 activer":"Period2 activate", "", Model, deviceID, "", "", OneDevice);

			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_T_CO2_1, DEVIO_DATA_BOOL, isFr? "Co2 seuil_1":"Co2 threshold_1", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_T_CO2_2, DEVIO_DATA_BOOL, isFr? "Co2 seuil_2":"Co2 threshold_2", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CO2_ACTIVATE, DEVIO_DATA_BOOL, isFr? "Co2 activer":"Co2 activate", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_LED_ACTIVATE, DEVIO_DATA_BOOL, isFr? "LED activer":"LED activate", "", Model, deviceID, "", "", OneDevice);
		}

		if( Model == MODEL_NEXELEC_INSAFE_CARBON_V2)
		{
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_NFC_STATUS, DEVIO_DATA_BYTE, isFr? "Conf statut NFC":"Conf NFC status", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_CONF_SW_VERSION, DEVIO_DATA_USHORT, isFr? "Conf version SW":"Conf SW version", "", Model, deviceID, "", "", OneDevice);
			DecodeTools::insertBlocData(m_interface, bloc, histo, ADD_NEXELEC_ORANGE_LED_ACTIVATE, DEVIO_DATA_BOOL, isFr? "LED orange activer":"Orange LED activate", "", Model, deviceID, "", "", OneDevice);
		}
	}
}
}}