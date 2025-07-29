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

#ifndef _DecoderATIM_ACW_DA_h
#define _DecoderATIM_ACW_DA_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderATIM_ACW_DA : public IDecoder
	{
	public:

		class MessageData:public CommonMsg
		{
			public:
			MessageData(){ HasTimestamp = false ; usDataNumber = 0;}
						
			void operator=(const MessageData& msgData);
			
			long Timestamp;
			bool HasTimestamp;
			Parameter<double> Value;
			Parameter<double> SNR;
			Parameter<LinkQuality> LinkQuality;
			Parameter<unsigned long> SeqNumber;
			Parameter<double> RSSI;
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			Parameter<bool> Mesure;
			Parameter<bool> LowAlert;
			Parameter<bool> HighAlert;
			Parameter<bool> LowBattery;
			Parameter<byte> FrameCounter;
			Parameter<bool> Di1;
			Parameter<bool> Di2;
			Parameter<bool> Di1Level;
			Parameter<bool> Di2Level;
			std::string UNITE;
			unsigned short usDataNumber;
			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};

		DecoderATIM_ACW_DA(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf, bool DAv);

		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
		virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
	private:
		MessageData lastValidMsgData;
		void setRecord(const MessageData& msgData);
		void unsolicitedSend(MessageData& msgData,bool realunsoll=false);

		bool m_DAv;
	};

}}
#endif

