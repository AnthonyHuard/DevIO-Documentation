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

#ifndef _DecoderSmilioAction_h
#define _DecoderSmilioAction_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO {
	namespace IoT
	{
		class DEVIO_IOT DecoderSmilioAction : public IDecoder
		{
		public:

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

				Parameter<BYTE>  Kind;
				Parameter<unsigned short>  Battery_Idle;
				Parameter<unsigned short>  Battery_Tx;
				Parameter<unsigned short>  Counter1;
				Parameter<unsigned short>  Counter2;
				Parameter<unsigned short>  Counter3;
				Parameter<unsigned short>  Counter4;
				Parameter<unsigned short>  Counter5;
				Parameter<bool>  Button1;
				Parameter<bool>  Button2;
				Parameter<bool>  Button3;
				Parameter<bool>  Button4;
				Parameter<bool>  Button5;
				Parameter<bool>  lastButton1;
				Parameter<bool>  lastButton2;
				Parameter<bool>  lastButton3;
				Parameter<bool>  lastButton4;
				Parameter<bool>  lastButton5;
				Parameter<bool>  MagneticBadge;
				Parameter<int>   EnteredCode;
				Parameter<int>   PreviousCode;

				Parameter<unsigned short>  R_CFG_dtx;
				Parameter<BYTE>  R_CFG_tpb;
				Parameter<BYTE>  R_CFG_tpbq;
				Parameter<bool>  R_CFG_csc;
				Parameter<BYTE>  R_CFG_eat;
				Parameter<BYTE>  R_CFG_rnm;
				Parameter<BYTE>  R_CFG_Lwf;
				Parameter<bool>  R_CFG_a;
				Parameter<bool>  R_CFG_b;
				Parameter<bool>  R_CFG_c;
				Parameter<bool>  R_CFG_d;
				Parameter<bool>  R_CFG_e;

				unsigned short	usDataNumber;
				virtual void setSnr(double aSnr, unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality, unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber, unsigned long aTime);
				virtual void setRssi(double aRssiValue, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel, unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue, unsigned long aTime);
				virtual void setPort(unsigned int aFcntValue, unsigned long aTime);
			};

			DecoderSmilioAction(IInterface *piInterface, std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf);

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
			time_t toMinuteTime(time_t in);
		};

	}
}
#endif