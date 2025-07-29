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

#ifndef _DecoderMCF_h
#define _DecoderMCF_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderMCF : public IDecoder
	{
		public:
		
			enum MessageKind
			{
				T_P_rH_Voc_Lux_Co2 = 14

			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
				void operator=(const MessageData& msgData);
				long MsgTimestamp;
				long Timestamp;
				bool HasTimestamp;		
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<MessageKind>  Kind;
				Parameter<double> Temperature;
				Parameter<double> Temperature_2;
				Parameter<double>	Humidity;
				Parameter<double>	Humidity_2;
				Parameter<double>	Pressure;
				Parameter<double>	Pressure_2;
				Parameter<USHORT>	Luminosity;
				Parameter<USHORT>	Luminosity_2;
				Parameter<USHORT>	Co2;
				Parameter<USHORT>	Co2_2;
				Parameter<USHORT>	Voc;
				Parameter<USHORT>	Voc_2;
				Parameter<USHORT>	Battery;
				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderMCF(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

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
			double GetTemperature(byte first, byte second);
			double GetPressure(byte first, byte second, byte third);
			double GetHumidity(byte low);
			long GetTimestamp(byte first, byte second, byte third, byte firth);
			USHORT GetUshort(byte low, byte High);

			std::string m_model;
		};

}}
#endif