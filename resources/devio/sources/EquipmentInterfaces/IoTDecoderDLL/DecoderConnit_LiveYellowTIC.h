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

#ifndef _DecoderConnit_LiveYellowTIC_h
#define _DecoderConnit_LiveYellowTIC_h

#include "IDecoder.h"
#include "CONNIT.h"
#include "CommonMessage.h"

namespace DevIO { namespace IoT{

		class DEVIO_IOT DecoderConnit_LiveYellowTIC : public IDecoder
		{
		public:

			enum MessageKind
			{
				APP_HISTO_SUBIDX,
				APP_OVERVIEW_SUBIDX,
				APP_EVENT,
				APP_CONFIG,
				APP_ERROR=15,
				APP_UNKNOW
			};

			enum ErrorCode
			{
				NO_ERROR_DL,
				ERROR_CRC_DL,
				ERROR_TYPE_FRAME_DL,
				ERROR_UNKNOWN_PROTOCOL_DL,
				ERROR_SPEED_DL,
				ERROR_MODE_DL,
				ERROR_SIZE_DL,
				ERROR_NETWORK_DL,
				ERROR_PERIOD_DL,
				ERROR_PARAM_DL,
				ERROR_UNKNOWN_ORDER
			};

			enum typeIntProt{
				CBEMM, //0
				CBETM, //1
				PME_PMI, //2
				ICE, //3
				SAPHIR, //4
				CJE, //5
				not_used,
				unknown
			};
			enum CBE_optTarif{
				CBE_BASE, //0
				CBE_HC, //1
				CBE_EJP, //2
				CBE_BBRx //3
			};
			enum PM_optTarif{
				TJ_MU, //0
				TJ_LU_aa, //1
				TJ_EJP_aa, //2
				TV_A5_BASE, //3
				TV_A8_BASE, //4
				BT_4_SUP36, //5
				BT_5_SUP36 //6
			};
			enum ICE_optTarif{
				ICE_BASE_A5, //0
				ICE_BASE_A8, //1
				ICE_EJP_A5, //2
				ICE_EJP_A8, //3
				ICE_MOD //4
			};
			enum CJE_optTarif{
				CJE_BASE, //0
				CJE_EJP, //1
				CJE_unknown =7 //2
			};
			enum SAPHIR_optTarif{
				HTA5, //0
				HTA8 //1
			};
			class MessageData : public CommonMsg
			{
				public:
				std::map<time_t,DecoderConnit_LiveYellowTIC::MessageKind> m_msgKind;
				std::map<time_t, bool> m_Connect;
				std::map<time_t, BYTE> m_CounterType;
				std::map<time_t, BYTE> m_Version;
				std::map<time_t, BYTE> m_TariOption;
				std::map<time_t, BYTE> m_Speed;
				std::map<time_t, USHORT> m_NbDl;
				std::map<time_t, USHORT> m_NbUl;
				std::map<time_t, USHORT> m_RefreshPeriod;
				std::map<time_t, bool> m_SigFoxEnable;
				std::map<time_t, bool> m_LoraEnable;
				std::map<time_t, USHORT> m_Accuracy;
				std::map<time_t, USHORT> m_NbAckLora;
				std::map<time_t, double> m_TempLow;
				std::map<time_t, double> m_TempHigh;
				std::map<time_t, bool> m_Reset;
				std::map<time_t, BYTE> m_ResetCause;
				std::map<time_t, BYTE> m_Event;
				std::map<time_t, double> m_Vdd0;
				std::map<time_t, double> m_Base;
				std::map<time_t, double> m_HCHC;
				std::map<time_t, double> m_HCHP;
				std::map<time_t, double> m_EJPHN;
				std::map<time_t, double> m_EJPHPM;
				std::map<time_t, double> m_BBRHCJB;
				std::map<time_t, double> m_BBRHPJB;
				std::map<time_t, double> m_BBRHCJW;
				std::map<time_t, double> m_BBRHPJW;
				std::map<time_t, double> m_BBRHCJR;
				std::map<time_t, double> m_BBRHPJR;
				std::map<time_t, double> m_HPH;
				std::map<time_t, double> m_HCH;
				std::map<time_t, double> m_HPE;
				std::map<time_t, double> m_HCE;
				std::map<time_t, double> m_P;
				std::map<time_t, double> m_PM;
				std::map<time_t, double> m_HH;
				std::map<time_t, double> m_HPD;
				std::map<time_t, double> m_HCD;
				std::map<time_t, double> m_JA;
				std::map<time_t, double> m_HD;
				std::map<time_t, double> m_HM;
				std::map<time_t, double> m_DSM;
				std::map<time_t, double> m_SCM;
				std::map<time_t, double> m_HPH_and_P;
				//IE
				std::map<time_t,double> m_SNR;
				std::map<time_t,LinkQuality> m_LinkQuality;	
				std::map<time_t,unsigned long> m_SeqNumber;
				std::map<time_t,double> m_RSSI;
				std::map<time_t, bool> m_DownlinkAllowed;
				std::map<time_t,BYTE>  m_SignalLevel;
				std::map<time_t,unsigned int> m_fcnt;
				virtual void setSnr(double aSnr,unsigned long aTime);
				virtual void setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime);
				virtual void setSeqNumber(unsigned int aSeqNumber,unsigned long aTime);
				virtual void setRssi(double aRssiValue,unsigned long aTime);
				virtual void setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime);
				virtual void setSignalLevel(BYTE aSignalLevel,unsigned long aTime);
				virtual void setFcnt(unsigned int aFcntValue,unsigned long aTime);
			};

			typedef std::map<std::string,int> DicoMap;
			typedef std::map<std::string,int>::iterator itDico;
			typedef std::pair<std::string,int> Dico_Pair;
			typedef std::pair<time_t,byte> timeByte_Pair;
			typedef std::pair<time_t,USHORT> timeUshort_Pair;
			typedef std::pair<time_t,double> timeDouble_Pair;
			typedef std::pair<time_t,bool>   timeBool_Pair;
			typedef std::pair<time_t,unsigned int>  timeUInt_Pair;
			typedef std::pair<time_t,unsigned long>  timeULong_Pair;
			typedef std::pair<time_t,LinkQuality>   timeLinkQuality_Pair;
			typedef std::pair<time_t,DecoderConnit_LiveYellowTIC::MessageKind> timeKind_Pair;

			DecoderConnit_LiveYellowTIC(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarms,time_t oldestRecord=0);
			virtual bool DecodeMessage(const json_spirit::mArray& dataArray);
			virtual void SendUnsollData(std::string parameter);
			virtual void SendUnsollRealTimeData(void){SendLastValue(true);}
			virtual void DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink ,std::string Model="",bool isPayLoad=false,std::string deviceID="",bool OneDevice=false,std::string coeff="",std::set<byte> Slaves= std::set<byte>());
			virtual bool DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg);
			MessageData m_msgData;

		protected:
			void    SetGoodSubIndex(BYTE typeIntProt,BYTE OptTarif,BYTE PeriodTarif,time_t timestamp,double subIndex);
			void    SetRecord(bool Unsoll);
			void    SendLastValue(bool Unsoll);
			USHORT  GetNbFrame(BYTE nb);
			USHORT  GetRefreshPeriod(BYTE nb);
			USHORT  GetAccuracy(BYTE nb);
			
			//request
			time_t m_LastRecord;
			bool m_boolAreAlarms;
			time_t m_oldestRecord;
			DicoMap m_Dico;
			bool m_FlagParam;
			
		};
	}
}
#endif