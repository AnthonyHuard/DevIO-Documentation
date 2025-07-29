//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _DecoderNKE_h
#define _DecoderNKE_h

#include "IDecoder.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT
{
	class DEVIO_IOT DecoderNKE : public IDecoder
	{
		public:		
			enum MessageDescriptor
			{
				VAR_BIT_FIELD,
				VAR_INDEXES
				
			};

			// champs TIC reportés ---> ads, mesures1, date, ptcour1, debp, eap_s, eap_i, ps
			enum TICPMEPMIData
			{
				ADS = 1,
				MESURES1,
				DATE,
				PTCOUR1 = 12,
				DEBP = 40,
				EAP_S,
				EAP_I,
				PS = 55
			};

			class MessageData : public CommonMsg
			{
				public:
				MessageData(){	HasTimestamp = false ; usDataNumber = 0;}
				void operator=(const MessageData& msgData);
				long Timestamp;
				bool HasTimestamp;
				Parameter<MessageDescriptor>  Descriptor;
				Parameter<double> SNR;
				Parameter<LinkQuality> LinkQuality;
				Parameter<unsigned long> SeqNumber;
				Parameter<double> RSSI;
				Parameter<BYTE>  SignalLevel;
				Parameter<unsigned int> fcnt;
				Parameter<byte>		ModeStatus;
				Parameter<bool>		DIx[10];
				Parameter<bool>		RelayxStatus[4];
				Parameter<std::string> s_ADS;
				Parameter<std::string> s_DATE;
				Parameter<unsigned long> ul_Debp;
				Parameter<byte> by_Mesures1;
				Parameter<byte> by_Ptcour1;
				Parameter<UINT> ui_Eap_s;
				Parameter<UINT> ui_Eap_i;
				Parameter<UINT> ui_PS;
				unsigned short	usDataNumber;

				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			DecoderNKE(IInterface *piInterface,std::string model,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName,const std::string& intf);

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
			UINT U24_TO_U32(byte first, byte second, byte third);
			ULONG get_timestamp(byte first, byte second, byte third, byte fourth);
			time_t get_timestamp_ref() ;

			void getDataValue(TICPMEPMIData data, std::vector<byte> tic_pmepmi_data, USHORT& pos, MessageData& msgData);
			void getDataList(std::vector<byte> descriptorData, USHORT descriptorDataSize);

			std::string m_model;
			std::list<TICPMEPMIData> m_tic_pmepmi_data_list;
		};

}}
#endif