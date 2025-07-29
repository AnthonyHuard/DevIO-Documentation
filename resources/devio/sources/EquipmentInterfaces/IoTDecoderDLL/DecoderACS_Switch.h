//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _DecoderACS_Switch_h
#define _DecoderACS_Switch_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderACS_Switch : public IDecoder
	{
		public:		
			
			enum MessageKind
			{
				ALARM_V2 = 0x60,
				PRESENCE_V2 = 0x62
			};

			enum MessageAlarm
			{
				MEMS = 0x03,
				HUMIDITY  = 0xFE,
				TEMPERATURE= 0xFF
			};

			enum AlarmState
			{
				LOW_THRESHOLD = 0,
				HIGH_THRESHOLD,
				MEMS_ERROR= 0x03,
				MEMS_REFERENCE 
			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<MessageKind>  Kind;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<bool> SwitchState;
				Parameter<bool> HighTemperature;	
				Parameter<bool> LowTemperature;	
				Parameter<bool> HighHygrometry;	
				Parameter<bool> LowHygrometry;	
				Parameter<bool> MemsError;	
				Parameter<bool> MensRefference;
				Parameter<UINT> ActiveStateCount;		
				Parameter<UINT> InactiveStateCount;
				Parameter<double> Temperature;	
				Parameter<double> Hygrometry;
				Parameter<byte> SrcManaged;		
				Parameter<byte> SrcConf;
				Parameter<byte> EvtSrc;		
				Parameter<byte> EvtSrcConf;
				Parameter<byte> Battery;	
				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderACS_Switch(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
		
		protected:
			MessageData lastValidMsgData;
			void setRecord(MessageData& msgData);
			void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		private:
			std::string m_model;
			double GetTemperatureAndHum(byte first, byte second);
		};

}}
#endif