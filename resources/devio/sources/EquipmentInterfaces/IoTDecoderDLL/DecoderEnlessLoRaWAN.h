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

#ifndef _DecoderEnlessLoRaWAN_h
#define _DecoderEnlessLoRaWAN_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO {
	namespace IoT
	{
		class DEVIO_IOT DecoderEnlessLoRaWAN : public IDecoder
		{
		public:
			enum MessageKind
			{
				TX_600_021 = 4,
				TX_600_022, //5
				TX_600_023, //6
				TX_600_031, //7
				TX_600_036, //8
				TX_600_037, //9
				TX_600_038, //10
				TX_600_039, //11
				TX_600_232, //12
				TX_600_035, //13
				TX_600_034, //14
				TX_600_032, //15
				TX_600_033, //16 (not used)
				TX_600_233, //17 (not used)
			};
			class MessageData : public CommonMsg
			{
			public:
				
				MessageData() : HasTimestamp(false), usDataNumber(0) {}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<unsigned int> port;

				Parameter<unsigned int>TransmitterID;
				Parameter<BYTE>  Kind;
				Parameter<BYTE>  SequentialCounter;
				Parameter<BYTE>  F_W;
				Parameter<BYTE>  Settings;
				Parameter<float> Temperature;
				Parameter<float> Humidity;
				Parameter<unsigned short> VOC;
				Parameter<unsigned short> CO2;
				Parameter<bool> Status;
				Parameter<BYTE> BatteryLevel;
				Parameter<bool> TEMP_HI;
				Parameter<bool> TEMP_LO;
				Parameter<bool> HUM_HI;
				Parameter<bool> HUM_LO;
				Parameter<bool> VOC_HI;
				Parameter<bool> VOC_LO;
				Parameter<bool> CO2_HI;
				Parameter<bool> CO2_LO;
				Parameter<float> Temperature2;
				Parameter<bool> TEMP2_HI;
				Parameter<bool> TEMP2_LO;
				Parameter<float> _4_20_ma;
				Parameter<bool> _4_20_ma_HI;
				Parameter<bool> _4_20_ma_LO;
				Parameter<unsigned int> Pulse_CH1;
				Parameter<unsigned int> Pulse_CH2;
				Parameter<unsigned int> Pulse_OC;
				Parameter<bool> Pulse_CH1_Leak;
				Parameter<bool> Pulse_CH1_LoFlow;
				Parameter<bool> Pulse_CH1_HiFlow;
				Parameter<bool> Pulse_CH2_Leak;
				Parameter<bool> Pulse_CH2_LoFlow;
				Parameter<bool> Pulse_CH2_HiFlow;
				Parameter<bool> Pulse_OC_Leak;
				Parameter<bool> Pulse_OC_LoFlow;
				Parameter<bool> Pulse_OC_HiFlow;
				Parameter<bool> CH1_State;
				Parameter<bool> CH2_State;
				Parameter<bool> OC_State;
				Parameter<bool> CH1_AlarmNoChange;
				Parameter<bool> CH2_AlarmNoChange;
				Parameter<bool> OC_AlarmNoChange;
				
				unsigned short	usDataNumber;
				virtual void setSnr(double aSnr, unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber, unsigned long aTime);
				virtual void setRssi(double aRssiValue, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel, unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue, unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue, unsigned long aTime);
			};

			DecoderEnlessLoRaWAN(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) { unsolicitedSend(lastValidMsgData, true); }
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc, DevIO::kit::DiscoveredHistorical &histo, DevIO::kit::DiscoveredBloc &blocDownlink, bool isFr, bool &isblocDownlink, std::string Model = "", bool isPayLoad = false, std::string deviceID = "", bool OneDevice = false, std::string coeff = "", std::set<byte> Slaves = std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp, CommonMsg& commonMsg);
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData, bool realunsoll = false);
		private:
			std::string m_model;
		};

	}
}
#endif