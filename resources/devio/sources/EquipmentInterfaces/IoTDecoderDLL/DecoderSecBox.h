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

#ifndef _sigfoxie_DecoderSecBox_h
#define _sigfoxie_DecoderSecBox_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{

	class DEVIO_IOT DecoderSecBox : public IDecoder
	{
	public:
		enum MessageKind
        {
            SecBoxV1 = 1,
        };

		class MessageData : public CommonMsg
		{
			public:
			MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
			void operator=(const MessageData& msgData);
			long Timestamp;
			bool HasTimestamp;
			Parameter<double> SNR;
			Parameter<LinkQuality> LinkQuality;
			Parameter<unsigned long> SeqNumber;
			Parameter<double> RSSI;
			Parameter<bool> DownlinkAllowed;
			Parameter<BYTE>  SignalLevel;
			Parameter<unsigned int> fcnt;
			Parameter<MessageKind>  Kind;
			Parameter<double> Temperature1;
			Parameter<double> Temperature2;
			Parameter<double> Temperature3;
			Parameter<double> Temperature4;
			Parameter<double> Temperature5;
			Parameter<bool>	  Etat1;
			Parameter<bool>	  Etat2;
			Parameter<bool>	  Etat3;
			Parameter<bool>	  Etat4;
			Parameter<bool>	  Alarm1;
			unsigned short usDataNumber;	
			virtual void setSnr(double aSnr,unsigned long aTime);
			virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
			virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
			virtual void setRssi(double aRssiValue,unsigned long aTime);
			virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
			virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
			virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
		};
		DecoderSecBox(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest,const std::string& serverName,const std::string& intf);

		virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
		virtual void SendUnsollData(std::string parameter);
		virtual void SendUnsollRealTimeData(void) {unsolicitedSend(lastValidMsgData,true);}
		virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
		bool	DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
	protected:
		MessageData lastValidMsgData;
		void setRecord(MessageData& msgData);
		void unsolicitedSend(MessageData& msgData,bool realunsoll=false);
		MessageData msgRequest;
		double GetTemperature(char mesure,byte decimal=0);
	};

}}
#endif