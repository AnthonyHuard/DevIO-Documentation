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

#ifdef _MSC_VER
#pragma warning( disable : 4244 4275 4786 4251)
#endif

#include "DecoderConnit_LiveYellowTIC.h"
#include "CONNIT.h"
#include <set>
#include <boost/algorithm/string.hpp>
#include <boost/regex.hpp>
#include <DevIOKitValue.h>


namespace DevIO {
	namespace IoT {

		DecoderConnit_LiveYellowTIC::DecoderConnit_LiveYellowTIC(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarm,time_t oldestRecord)
			: IDecoder(piInterface,model, historicalRequest, serverName,intf)
			, m_boolAreAlarms(bAlarm)
			, m_oldestRecord(oldestRecord)
			, m_LastRecord(0)
		{
			m_Dico.clear();	
		}
		bool DecoderConnit_LiveYellowTIC::DecodeMessage(const json_spirit::mArray& dataArray)
		{
			std::vector<std::string> vContextFied;	
			DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied); // context sous forme : timestamp;INIT_FLAG;DATA_FLAG;EVENT_FLAG;CONFIG_FLAG
			if (vContextFied.size() > 0)
			{
				std::istringstream ss(vContextFied[0]); // premier champs ---> timestamp dernier message reçu
				ss >> m_LastRecord;
			}
			for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;
				if( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId) )
				{
					std::string address = (m_interface == "sigfox")? dataAddress:fullAddress;
					m_Dico.insert(Dico_Pair(address,i));
					if (boost::iequals(address, ADD_YELLOW_SPEED))
					{
						if(object.sValue.by ==0) //SPEED ne peut pas valoir 0 
							m_msgData.m_Speed.insert(timeByte_Pair(0,1));
						else
							m_msgData.m_Speed.insert(timeByte_Pair(0,object.sValue.by));
					}
					else if(boost::iequals(address, ADD_YELLOW_ACCURACY))
					{
						if(object.sValue.us == 0) //ACCURACY ne peut pas valoir 0
							m_msgData.m_Accuracy.insert(timeUshort_Pair(0,10));
						else
							m_msgData.m_Accuracy.insert(timeUshort_Pair(0,object.sValue.us));
					}
				}
			}
			for(size_t i = dataArray.size(); i-- > 0; )
			{
				json_spirit::mObject obj = dataArray[i].get_obj();
				m_piInterface->PrepareDecode(obj,this,m_msgData);
			}
			SetRecord(false);
			SendLastValue(false);
			if(m_LastRecord)
			{
				unsigned long lastrecord=m_LastRecord;
				strcpy(m_historicalRequest->sHistorical.achIEContext, ValueToString<unsigned long>(lastrecord).c_str());
			}
			return true;
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setSnr(double aSNR,unsigned long aTime)
		{			
			this->m_SNR.insert(timeDouble_Pair(static_cast<time_t>(aTime),aSNR));	
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setRssi(double aRssiValue,unsigned long aTime)
		{
			this->m_RSSI.insert(timeDouble_Pair(static_cast<time_t>(aTime),aRssiValue));
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
		{
			this->m_DownlinkAllowed.insert(timeBool_Pair(static_cast<time_t>(aTime), (aDownlinkAllowedStr == "true") ? true : false));
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
		{
			this->m_LinkQuality.insert(timeLinkQuality_Pair(static_cast<time_t>(aTime),aLnkQuality));
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
		{
			this->m_SeqNumber.insert(timeULong_Pair(static_cast<time_t>(aTime),aSeqNumber));
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
		{
			this->m_SignalLevel.insert(timeByte_Pair(static_cast<time_t>(aTime),aSignalLevel));
		}
		void DecoderConnit_LiveYellowTIC::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
		{
			this->m_SignalLevel.insert(timeUInt_Pair(static_cast<time_t>(aTime),aFcntValue));
		}
		bool DecoderConnit_LiveYellowTIC::DecodeOneMessage(const std::string& type,const std::string& payload_cleartext,time_t& timestamp,CommonMsg& commonMsg)
		{
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp > m_LastRecord)
			{
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);
				if (data.size() > 0)
				{
					DecoderConnit_LiveYellowTIC::MessageKind Kind = (DecoderConnit_LiveYellowTIC::MessageKind)((data[0] & 0xF0) >> 4);
					m_msgData.m_msgKind.insert(timeKind_Pair(timestamp,Kind));
					if (Kind == DecoderConnit_LiveYellowTIC::APP_HISTO_SUBIDX && data.size() >= 12 && m_msgData.m_Speed.size() && m_msgData.m_Accuracy.size())
					{
						bool connectCpt = ((data[0] & 0x08)==0x08)?true:false;
						m_msgData.m_Connect.insert(timeBool_Pair(timestamp,connectCpt));
						BYTE CounterType = (data[0] & 0x07);
						m_msgData.m_CounterType.insert(timeByte_Pair(timestamp,CounterType));
						BYTE Version = ((data[1] & 0xF0) >> 4);
						m_msgData.m_Version.insert(timeByte_Pair(timestamp,Version));
						BYTE TariOption = ((data[1] & 0x0E) >> 1);
						m_msgData.m_TariOption.insert(timeByte_Pair(timestamp,TariOption));

						BYTE PeriodTarif16	=	((data[1] & 0x01) << 2)+((data[2] & 0xC0) >> 6);
						BYTE PeriodTarif8	=	((data[2] & 0x38) >> 3);
						BYTE PeriodTarif	=   (data[2] & 0x07);

						double subIndex16 = ((data[3] * 0x10000) + (data[4] * 0x100) + data[5])*m_msgData.m_Accuracy.rbegin()->second;
						double subIndex8 =  ((data[6] * 0x10000) + (data[7] * 0x100) + data[8])*m_msgData.m_Accuracy.rbegin()->second;
						double subIndex =   ((data[9] * 0x10000) + (data[10] * 0x100) + data[11])*m_msgData.m_Accuracy.rbegin()->second;

						SetGoodSubIndex(CounterType,TariOption,PeriodTarif16,(timestamp - (16*3600/m_msgData.m_Speed.rbegin()->second)),subIndex16);
						SetGoodSubIndex(CounterType,TariOption,PeriodTarif8,(timestamp - (8*3600/m_msgData.m_Speed.rbegin()->second)),subIndex8);
						SetGoodSubIndex(CounterType,TariOption,PeriodTarif,timestamp,subIndex);
					}
					else if( Kind == DecoderConnit_LiveYellowTIC::APP_OVERVIEW_SUBIDX && data.size() >= 6 && m_msgData.m_Accuracy.size())
					{
						bool connectCpt = ((data[0] & 0x08)==0x08)?true:false;
						m_msgData.m_Connect.insert(timeBool_Pair(timestamp,connectCpt));
						BYTE CounterType = (data[0] & 0x07);
						m_msgData.m_CounterType.insert(timeByte_Pair(timestamp,CounterType));
						BYTE Version = ((data[1] & 0xF0) >> 4);
						m_msgData.m_Version.insert(timeByte_Pair(timestamp,Version));
						BYTE TariOption = ((data[1] & 0x0E) >> 1);
						m_msgData.m_TariOption.insert(timeByte_Pair(timestamp,TariOption));

						BYTE subId1	=	((data[1] & 0x01) << 2)+((data[2] & 0xC0) >> 6);
						BYTE subId2	=	((data[2] & 0x38) >> 3);
						BYTE subId3	=   (data[2] & 0x07);

						double subIndex1 = ((data[3] * 0x10000) + (data[4] * 0x100) + data[5])*m_msgData.m_Accuracy.rbegin()->second;
						SetGoodSubIndex(CounterType,TariOption,subId1,timestamp,subIndex1);
						if(data.size() >= 9)
						{
							double subIndex2 = ((data[6] * 0x10000) + (data[7] * 0x100) + data[8])*m_msgData.m_Accuracy.rbegin()->second;
							SetGoodSubIndex(CounterType,TariOption,subId2,timestamp,subIndex2);
						}
						if(data.size() >= 12)
						{
							double subIndex3 = ((data[9] * 0x10000) + (data[10] * 0x100) + data[11])*m_msgData.m_Accuracy.rbegin()->second;
							SetGoodSubIndex(CounterType,TariOption,subId3,timestamp,subIndex3);
						}
					}
					else if( Kind == DecoderConnit_LiveYellowTIC::APP_EVENT && data.size() >= 7 && m_msgData.m_Accuracy.size())
					{
						bool connectCpt = ((data[0] & 0x08)==0x08)?true:false;
						m_msgData.m_Connect.insert(timeBool_Pair(timestamp,connectCpt));
						BYTE CounterType = (data[0] & 0x07);
						m_msgData.m_CounterType.insert(timeByte_Pair(timestamp,CounterType));
						BYTE Version = ((data[1] & 0xF0) >> 4);
						m_msgData.m_Version.insert(timeByte_Pair(timestamp,Version));
						BYTE TariOption = ((data[1] & 0x0E) >> 1);
						m_msgData.m_TariOption.insert(timeByte_Pair(timestamp,TariOption));
						BYTE subId	=	((data[2] & 0x07));
						BYTE Event =  data[3];
						m_msgData.m_Event.insert(timeByte_Pair(timestamp,Event));
						double subIndex = ((data[4] * 0x10000) + (data[5] * 0x100) + data[6])*m_msgData.m_Accuracy.rbegin()->second;
						SetGoodSubIndex(CounterType,TariOption,subId,timestamp,subIndex);		
					}
					else if( Kind == DecoderConnit_LiveYellowTIC::APP_CONFIG && data.size() >= 9 )
					{				
						BYTE Version = (data[0] & 0x07);
						m_msgData.m_Version.insert(timeByte_Pair(timestamp,Version));
						BYTE Speed = data[1];
						m_msgData.m_Speed.insert(timeByte_Pair(timestamp,Speed));
						BYTE NbDl = ((data[2] & 0xF0) >> 4);
						m_msgData.m_NbDl.insert(timeUshort_Pair(timestamp,GetNbFrame(NbDl)));
						BYTE NbUl = (data[2] & 0x0F);
						m_msgData.m_NbUl.insert(timeUshort_Pair(timestamp,GetNbFrame(NbUl)));
						BYTE RefreshPeriod = ((data[3] & 0x3C) >> 2);
						m_msgData.m_RefreshPeriod.insert(timeUshort_Pair(timestamp,GetRefreshPeriod(RefreshPeriod)));			
						bool SFEnable = ((data[3] & 0x02)==0x02)?true:false;
						m_msgData.m_SigFoxEnable.insert(timeBool_Pair(timestamp,SFEnable));
						bool LoraEnable = ((data[3] & 0x01)==0x01)?true:false;
						m_msgData.m_LoraEnable.insert(timeBool_Pair(timestamp,SFEnable));
						BYTE Accuracy = ((data[4] & 0xF0) >> 4);
						m_msgData.m_Accuracy.insert(timeUshort_Pair(timestamp,GetAccuracy(Accuracy)));
						BYTE NbAckLora = (data[4] & 0x0F);
						m_msgData.m_NbAckLora.insert(timeUshort_Pair(timestamp,GetNbFrame(NbAckLora)));
						m_msgData.m_TempLow.insert(timeDouble_Pair(timestamp,data[5] * 0.5 - 30));
						m_msgData.m_TempHigh.insert(timeDouble_Pair(timestamp,data[6] * 0.5 - 30));
						bool Reset = ((data[8] & 0x80)==0x80)?true:false;
						m_msgData.m_Reset.insert(timeBool_Pair(timestamp,Reset));
						BYTE ResetCause = ((data[8] & 0x60) >> 5);
						m_msgData.m_ResetCause.insert(timeByte_Pair(timestamp,ResetCause));
						BYTE Vdd0 = (data[8] & 0x0F);
						m_msgData.m_Vdd0.insert(timeDouble_Pair(timestamp,Vdd0 * 0.125 +1.8));
					}
				}
			}
			return true;
		}
		void  DecoderConnit_LiveYellowTIC::SetRecord(bool Unsoll)
		{
			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );
			std::string deviceId="";
			std::string itemBlocAddress=ADD_BLOC;
			if(m_interface=="sigfox" || m_interface=="orange" || m_interface=="LoRaWan")
			{
				std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
				size_t found = Address.find(ADD_RESS_SEPARATOR);
				if( found == std::string::npos )
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSetRecord Invalid address:%s ") % Address;
					return ;
				}
				deviceId = Address.substr(0,found);
				itemBlocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
			}	
			itemBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usState = DEVIO_OK;

			#define SET_HISTORICAL_RECORD(address, type, sValue, ultime,recordtype)						\
			do { \
				memset( &devioHistoRecord.aucDataAddress, 0, sizeof(devioHistoRecord.aucDataAddress) ); \
				std::string itemDataAddress = address; \
				if(m_interface=="sigfox" || m_interface=="orange" || m_interface=="LoRaWan"){itemDataAddress = deviceId + ADD_RESS_SEPARATOR + address;}\
				itemDataAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);\
				devioHistoRecord.usObjectType = type; \
				devioHistoRecord.usRecordType = recordtype;\
				devioHistoRecord.sValue = sValue; \
				devioHistoRecord.sTime.ulTimeT = ultime; \
				DevIOSetHistoricalRecord( m_historicalHandle, devioHistoRecord ); \
				if(ultime > m_LastRecord){m_LastRecord = ultime;}\
			} while(0)
			
			if(m_msgData.m_msgKind.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_KIND)!= m_Dico.end()))
			{
				for(std::map<time_t,DecoderConnit_LiveYellowTIC::MessageKind>::iterator it=m_msgData.m_msgKind.begin();it != m_msgData.m_msgKind.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_KIND,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_Connect.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_CONNECT)!= m_Dico.end()))
			{
				for(std::map<time_t, bool>::iterator it = m_msgData.m_Connect.begin();it != m_msgData.m_Connect.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.b = it->second? TRUE:FALSE;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_CONNECT,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_CounterType.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_COUNTER_TYPE)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_CounterType.begin();it != m_msgData.m_CounterType.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_COUNTER_TYPE,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_Version.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_VERSION)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_Version.begin();it != m_msgData.m_Version.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_VERSION,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_TariOption.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TARIF_OPTION)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_TariOption.begin();it != m_msgData.m_TariOption.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_TARIF_OPTION,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_Speed.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SPEED)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_Speed.begin();it != m_msgData.m_Speed.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first > 0)//filtre valeur d'intitialisation
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_SPEED,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_NbDl.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_DL)!= m_Dico.end()))
			{
				for(std::map<time_t,USHORT>::iterator it=m_msgData.m_NbDl.begin();it != m_msgData.m_NbDl.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.us = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_NB_DL,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_NbUl.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_UL)!= m_Dico.end()))
			{
				for(std::map<time_t,USHORT>::iterator it=m_msgData.m_NbUl.begin();it != m_msgData.m_NbUl.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.us = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_NB_UL,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_RefreshPeriod.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_REFRESH_PERIOD)!= m_Dico.end()))
			{
				for(std::map<time_t,USHORT>::iterator it=m_msgData.m_RefreshPeriod.begin();it != m_msgData.m_RefreshPeriod.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.us = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_REFRESH_PERIOD,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_SigFoxEnable.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SIGFOX_ENABLE)!= m_Dico.end()))
			{
				for(std::map<time_t,bool>::iterator it=m_msgData.m_SigFoxEnable.begin();it != m_msgData.m_SigFoxEnable.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.b = it->second? TRUE:FALSE;
					SET_HISTORICAL_RECORD(ADD_YELLOW_SIGFOX_ENABLE,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_LoraEnable.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_LORA_ENABLE)!= m_Dico.end()))
			{
				for(std::map<time_t,bool>::iterator it=m_msgData.m_LoraEnable.begin();it != m_msgData.m_LoraEnable.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.b = it->second? TRUE:FALSE;
					SET_HISTORICAL_RECORD(ADD_YELLOW_LORA_ENABLE,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_Accuracy.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_ACCURACY)!= m_Dico.end()))
			{
				for(std::map<time_t,USHORT>::iterator it=m_msgData.m_Accuracy.begin();it != m_msgData.m_Accuracy.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.us = it->second;
					if(it->first > 0)//filtre valeur d'intitialisation
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_ACCURACY,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_NbAckLora.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_ACK_LORA)!= m_Dico.end()))
			{
				for(std::map<time_t,USHORT>::iterator it=m_msgData.m_NbAckLora.begin();it != m_msgData.m_NbAckLora.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.us = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_NB_ACK_LORA,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_TempLow.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TEMP_LOW)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_TempLow.begin();it != m_msgData.m_TempLow.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_TEMP_LOW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_TempHigh.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TEMP_HIGH)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_TempHigh.begin();it != m_msgData.m_TempHigh.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_TEMP_HIGH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_Reset.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_RESET)!= m_Dico.end()))
			{
				for(std::map<time_t,bool>::iterator it=m_msgData.m_Reset.begin();it != m_msgData.m_Reset.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.b = it->second? TRUE:FALSE;
					SET_HISTORICAL_RECORD(ADD_YELLOW_RESET,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_ResetCause.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_RESET_CAUSE)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_ResetCause.begin();it != m_msgData.m_ResetCause.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_RESET_CAUSE,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
				}
			}
			if(m_msgData.m_Vdd0.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_VDD0)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_Vdd0.begin();it != m_msgData.m_Vdd0.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					SET_HISTORICAL_RECORD(ADD_YELLOW_VDD0,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_Event.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EVENT)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_Event.begin();it != m_msgData.m_Event.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_EVENT,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_ALARM);
					}
				}
			}
			if(m_msgData.m_Base.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BASE)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_Base.begin();it != m_msgData.m_Base.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BASE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HCHC.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCHC)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HCHC.begin();it != m_msgData.m_HCHC.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HCHC,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HCHP.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCHP)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HCHP.begin();it != m_msgData.m_HCHP.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HCHP,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_EJPHN.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EJPHN)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_EJPHN.begin();it != m_msgData.m_EJPHN.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_EJPHN,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_EJPHPM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EJPHPM)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_EJPHPM.begin();it != m_msgData.m_EJPHPM.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_EJPHPM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHCJB.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJB)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHCJB.begin();it != m_msgData.m_BBRHCJB.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHCJB,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHPJB.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJB)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHPJB.begin();it != m_msgData.m_BBRHPJB.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHPJB,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHCJW.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJW)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHCJW.begin();it != m_msgData.m_BBRHCJW.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHCJW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHPJW.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJW)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHPJW.begin();it != m_msgData.m_BBRHPJW.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHPJW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHCJR.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJR)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHCJR.begin();it != m_msgData.m_BBRHCJR.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHCJR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_BBRHPJR.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJR)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_BBRHPJR.begin();it != m_msgData.m_BBRHPJR.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_BBRHPJR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HPH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPH)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HPH.begin();it != m_msgData.m_HPH.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HPH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HCH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCH)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HCH.begin();it != m_msgData.m_HCH.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HCH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HPE.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPE)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HPE.begin();it != m_msgData.m_HPE.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HPE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HCE.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCE)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HCE.begin();it != m_msgData.m_HCE.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HCE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_P.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_P)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_P.begin();it != m_msgData.m_P.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_P,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_PM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_PM)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_PM.begin();it != m_msgData.m_PM.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_PM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HH)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HH.begin();it != m_msgData.m_HH.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HPD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPD)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HPD.begin();it != m_msgData.m_HPD.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HPD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HCD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCD)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HCD.begin();it != m_msgData.m_HCD.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HCD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_JA.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_JA)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_JA.begin();it != m_msgData.m_JA.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_JA,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HD)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HD.begin();it != m_msgData.m_HD.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HM)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HM.begin();it != m_msgData.m_HM.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_DSM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_DSM)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_DSM.begin();it != m_msgData.m_DSM.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_DSM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_SCM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SCM)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_SCM.begin();it != m_msgData.m_SCM.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_SCM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_HPH_and_P.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPH_P)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_HPH_and_P.begin();it != m_msgData.m_HPH_and_P.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_YELLOW_HPH_P,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_SNR.size()&&(Unsoll || m_Dico.find(ADD_SNR)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_SNR.begin();it != m_msgData.m_SNR.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_SNR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_LinkQuality.size()&&(Unsoll || m_Dico.find(ADD_LNK_QUALITY)!= m_Dico.end()))
			{
				for(std::map<time_t,LinkQuality>::iterator it=m_msgData.m_LinkQuality.begin();it != m_msgData.m_LinkQuality.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_LNK_QUALITY,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_SeqNumber.size()&&(Unsoll || m_Dico.find(ADD_SEQUENCE_NUMBER)!= m_Dico.end()))
			{
				for(std::map<time_t,unsigned long>::iterator it=m_msgData.m_SeqNumber.begin();it != m_msgData.m_SeqNumber.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.ul = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_SEQUENCE_NUMBER,DEVIO_DATA_ULONG,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_RSSI.size()&&(Unsoll || m_Dico.find(ADD_RSSI)!= m_Dico.end()))
			{
				for(std::map<time_t,double>::iterator it=m_msgData.m_RSSI.begin();it != m_msgData.m_RSSI.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.d = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_RSSI,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if (m_msgData.m_DownlinkAllowed.size() && (Unsoll || m_Dico.find(ADD_DOWNLINK_ALLOWED) != m_Dico.end()))
			{
				for (std::map<time_t, bool>::iterator it = m_msgData.m_DownlinkAllowed.begin(); it != m_msgData.m_DownlinkAllowed.end(); it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.b = it->second;
					if (it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, sValue, it->first, HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_SignalLevel.size()&&(Unsoll || m_Dico.find(ADD_SIGNAL_LEVEL)!= m_Dico.end()))
			{
				for(std::map<time_t,BYTE>::iterator it=m_msgData.m_SignalLevel.begin();it != m_msgData.m_SignalLevel.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.by = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_SIGNAL_LEVEL,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
			if(m_msgData.m_fcnt.size()&&(Unsoll || m_Dico.find(ADD_FCNT)!= m_Dico.end()))
			{
				for(std::map<time_t,unsigned int>::iterator it=m_msgData.m_fcnt.begin();it != m_msgData.m_fcnt.end() ;it++)
				{
					_DEVIO_VALUE		sValue;
					sValue.ui = it->second;
					if(it->first >= m_oldestRecord)
					{
						SET_HISTORICAL_RECORD(ADD_FCNT,DEVIO_DATA_UINT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
					}
				}
			}
		}
		void  DecoderConnit_LiveYellowTIC::SendLastValue(bool Unsoll)
		{
			PDEVIO_SRV_READ pSrvRead;
			ULONG usLen = sizeof(DEVIO_SRV_READ) + 50 * sizeof( DEVIO_SRV_OBJECT );//on a 48 données au grand MAX, comme chez le boucher:J'en rajoute un petit plus!
			pSrvRead = (PDEVIO_SRV_READ)DevIOMemAlloc(usLen);
			memset(pSrvRead,0,usLen);
			pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
			pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), reinterpret_cast<char*>(m_historicalRequest->aucEquipmentAddress));
			pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
			pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
			pSrvRead->usNumberOfData = 0; 
			std::string deviceId = "";
			std::string blocAddress = ADD_BLOC;
			if(m_interface=="sigfox" || m_interface=="orange" || m_interface=="LoRaWan")
			{
				std::string Address((PSZ)m_historicalRequest->sHistorical.aucDirFileEquipment);
				size_t found = Address.find(ADD_RESS_SEPARATOR);
			
				if( found == std::string::npos )
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nSendLastValue Invalid address:%s ") % Address;
					return ;
				}
				deviceId = Address.substr(0,found);
				blocAddress = deviceId + ADD_RESS_SEPARATOR + m_model;
			}
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());
			#define SET_OBJECT(address, type, sValue, ultime,recordtype)						\
			do { \
				std::string aucAddress = address;\
				if(m_interface=="sigfox" || m_interface=="orange" || m_interface=="LoRaWan"){aucAddress = deviceId + ADD_RESS_SEPARATOR + address; }\
				strcpy(reinterpret_cast<char*>(pSrvRead->sObject[pSrvRead->usNumberOfData].aucAddress), aucAddress.c_str());\
				pSrvRead->sObject[pSrvRead->usNumberOfData].usTypeIO = DEVIO_INPUT;\
				pSrvRead->sObject[pSrvRead->usNumberOfData].usState = DEVIO_OK;\
				pSrvRead->sObject[pSrvRead->usNumberOfData].usType = type;\
				pSrvRead->sObject[pSrvRead->usNumberOfData].sValue = sValue;\
				pSrvRead->sObject[pSrvRead->usNumberOfData].sTime.ulTimeT = ultime;\
				pSrvRead->usNumberOfData++;\
				itDico itd = m_Dico.find(address);\
				if(itd  != m_Dico.end()){\
				 m_historicalRequest->sObject[itd->second].sValue = sValue;\
				 m_historicalRequest->sObject[itd->second].sTime.ulTimeT = ultime;\
				}\
			} while(0)

			if(m_msgData.m_msgKind.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_KIND)!= m_Dico.end()))
			{
				std::map<time_t,DecoderConnit_LiveYellowTIC::MessageKind>::reverse_iterator it=m_msgData.m_msgKind.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;	
				SET_OBJECT(ADD_YELLOW_KIND,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);			
			}
			if(m_msgData.m_Connect.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_CONNECT)!= m_Dico.end()))
			{
				std::map<time_t, bool>::reverse_iterator it = m_msgData.m_Connect.rbegin();	
				_DEVIO_VALUE		sValue;
				sValue.b = it->second? TRUE:FALSE;	
				SET_OBJECT(ADD_YELLOW_CONNECT,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_CounterType.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_COUNTER_TYPE)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_CounterType.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;
				SET_OBJECT(ADD_YELLOW_COUNTER_TYPE,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_Version.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_VERSION)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_Version.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;		
				SET_OBJECT(ADD_YELLOW_VERSION,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_TariOption.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TARIF_OPTION)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_TariOption.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;	
				SET_OBJECT(ADD_YELLOW_TARIF_OPTION,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);		
			}
			if(m_msgData.m_Speed.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SPEED)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_Speed.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;
				if(it->first > 0)//filtre valeur d'intitialisation
				{
					SET_OBJECT(ADD_YELLOW_SPEED,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
				}
			}
			if(m_msgData.m_NbDl.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_DL)!= m_Dico.end()))
			{
				std::map<time_t,USHORT>::reverse_iterator it=m_msgData.m_NbDl.rbegin();			
				_DEVIO_VALUE		sValue;
				sValue.us = it->second;
				SET_OBJECT(ADD_YELLOW_NB_DL,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);			
			}
			if(m_msgData.m_NbUl.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_UL)!= m_Dico.end()))
			{
				std::map<time_t,USHORT>::reverse_iterator it=m_msgData.m_NbUl.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.us = it->second;
				SET_OBJECT(ADD_YELLOW_NB_UL,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);		
			}
			if(m_msgData.m_RefreshPeriod.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_REFRESH_PERIOD)!= m_Dico.end()))
			{
				std::map<time_t,USHORT>::reverse_iterator it=m_msgData.m_RefreshPeriod.rbegin();	
				_DEVIO_VALUE		sValue;
				sValue.us = it->second;
				SET_OBJECT(ADD_YELLOW_REFRESH_PERIOD,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_SigFoxEnable.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SIGFOX_ENABLE)!= m_Dico.end()))
			{
				std::map<time_t,bool>::reverse_iterator it=m_msgData.m_SigFoxEnable.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.b = it->second? TRUE:FALSE;
				SET_OBJECT(ADD_YELLOW_SIGFOX_ENABLE,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_LoraEnable.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_LORA_ENABLE)!= m_Dico.end()))
			{
				std::map<time_t,bool>::reverse_iterator it=m_msgData.m_LoraEnable.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.b = it->second? TRUE:FALSE;
				SET_OBJECT(ADD_YELLOW_LORA_ENABLE,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_Accuracy.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_ACCURACY)!= m_Dico.end()))
			{
				std::map<time_t,USHORT>::reverse_iterator it=m_msgData.m_Accuracy.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.us = it->second;
				if(it->first > 0)//filtre valeur d'intitialisation
				{
					SET_OBJECT(ADD_YELLOW_ACCURACY,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
				}	
			}
			if(m_msgData.m_NbAckLora.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_NB_ACK_LORA)!= m_Dico.end()))
			{
				std::map<time_t,USHORT>::reverse_iterator it=m_msgData.m_NbAckLora.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.us = it->second;
				SET_OBJECT(ADD_YELLOW_NB_ACK_LORA,DEVIO_DATA_USHORT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);			
			}
			if(m_msgData.m_TempLow.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TEMP_LOW)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_TempLow.rbegin();			
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;
				SET_OBJECT(ADD_YELLOW_TEMP_LOW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);			
			}
			if(m_msgData.m_TempHigh.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_TEMP_HIGH)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_TempHigh.rbegin();		
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;
				SET_OBJECT(ADD_YELLOW_TEMP_HIGH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);				
			}
			if(m_msgData.m_Reset.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_RESET)!= m_Dico.end()))
			{
				std::map<time_t,bool>::reverse_iterator it=m_msgData.m_Reset.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.b = it->second? TRUE:FALSE;
				SET_OBJECT(ADD_YELLOW_RESET,DEVIO_DATA_BOOL,sValue,it->first,m_boolAreAlarms?HISTO_RECORD_TYPE_ALARM:HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_ResetCause.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_RESET_CAUSE)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_ResetCause.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;
				SET_OBJECT(ADD_YELLOW_RESET_CAUSE,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_Vdd0.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_VDD0)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_Vdd0.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;
				SET_OBJECT(ADD_YELLOW_VDD0,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);		
			}
			if(m_msgData.m_Event.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EVENT)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_Event.rbegin();	
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;				
				SET_OBJECT(ADD_YELLOW_EVENT,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_ALARM);		
			}
			if(m_msgData.m_Base.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BASE)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_Base.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BASE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);		
			}
			if(m_msgData.m_HCHC.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCHC)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HCHC.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HCHC,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_HCHP.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCHP)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HCHP.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HCHP,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_EJPHN.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EJPHN)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_EJPHN.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_EJPHN,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_EJPHPM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_EJPHPM)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_EJPHPM.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_EJPHPM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_BBRHCJB.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJB)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHCJB.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHCJB,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_BBRHPJB.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJB)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHPJB.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHPJB,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_BBRHCJW.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJW)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHCJW.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHCJW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_BBRHPJW.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJW)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHPJW.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHPJW,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_BBRHCJR.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHCJR)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHCJR.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHCJR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_BBRHPJR.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_BBRHPJR)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_BBRHPJR.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_BBRHPJR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HPH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPH)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HPH.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HPH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HCH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCH)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HCH.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HCH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HPE.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPE)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HPE.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HPE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HCE.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCE)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HCE.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HCE,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_P.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_P)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_P.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_P,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_PM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_PM)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_PM.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_PM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HH.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HH)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HH.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HH,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HPD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPD)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HPD.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HPD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HCD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HCD)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HCD.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HCD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_JA.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_JA)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_JA.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_JA,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HD.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HD)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HD.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HD,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HM)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HM.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_DSM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_DSM)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_DSM.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_DSM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_SCM.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_SCM)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_SCM.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_SCM,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_HPH_and_P.size()&&(Unsoll || m_Dico.find(ADD_YELLOW_HPH_P)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_HPH_and_P.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_YELLOW_HPH_P,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_SNR.size()&&(Unsoll || m_Dico.find(ADD_SNR)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_SNR.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_SNR,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_LinkQuality.size()&&(Unsoll || m_Dico.find(ADD_LNK_QUALITY)!= m_Dico.end()))
			{
				std::map<time_t,LinkQuality>::reverse_iterator it=m_msgData.m_LinkQuality.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;
				SET_OBJECT(ADD_LNK_QUALITY,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_SeqNumber.size()&&(Unsoll || m_Dico.find(ADD_SEQUENCE_NUMBER)!= m_Dico.end()))
			{
				std::map<time_t,unsigned long>::reverse_iterator it=m_msgData.m_SeqNumber.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.ul = it->second;
				SET_OBJECT(ADD_SEQUENCE_NUMBER,DEVIO_DATA_ULONG,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);	
			}
			if(m_msgData.m_RSSI.size()&&(Unsoll || m_Dico.find(ADD_RSSI)!= m_Dico.end()))
			{
				std::map<time_t,double>::reverse_iterator it=m_msgData.m_RSSI.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.d = it->second;	
				SET_OBJECT(ADD_RSSI,DEVIO_DATA_DOUBLE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if (m_msgData.m_DownlinkAllowed.size() && (Unsoll || m_Dico.find(ADD_DOWNLINK_ALLOWED) != m_Dico.end()))
			{
				std::map<time_t,bool>::reverse_iterator it = m_msgData.m_DownlinkAllowed.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.b = it->second;
				SET_OBJECT(ADD_DOWNLINK_ALLOWED, DEVIO_DATA_BOOL, sValue, it->first, HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_SignalLevel.size()&&(Unsoll || m_Dico.find(ADD_SIGNAL_LEVEL)!= m_Dico.end()))
			{
				std::map<time_t,BYTE>::reverse_iterator it=m_msgData.m_SignalLevel.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.by = it->second;	
				SET_OBJECT(ADD_SIGNAL_LEVEL,DEVIO_DATA_BYTE,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}
			if(m_msgData.m_fcnt.size()&&(Unsoll || m_Dico.find(ADD_FCNT)!= m_Dico.end()))
			{
				std::map<time_t,unsigned int>::reverse_iterator it=m_msgData.m_fcnt.rbegin();
				_DEVIO_VALUE		sValue;
				sValue.ui = it->second;	
				SET_OBJECT(ADD_FCNT,DEVIO_DATA_UINT,sValue,it->first,HISTO_RECORD_TYPE_MEASURE_STATE);
			}

			if(pSrvRead->usNumberOfData)
			{
				ULONG usLen = sizeof(DEVIO_SRV_READ) + (pSrvRead->usNumberOfData -1) * sizeof( DEVIO_SRV_OBJECT );
				DevIOReqSendL( (char*)m_serverName.c_str(),
						DEVIO_RID_UNSOLLICITED_READ,
						pSrvRead,
						usLen,
						DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead);
			}
			DevIOMemFree( (PCHAR)pSrvRead );
		}
		void  DecoderConnit_LiveYellowTIC::SetGoodSubIndex(BYTE typeIntProt,BYTE OptTarif,BYTE PeriodTarif,time_t timestamp,double subIndex)
		{
			if((typeIntProt == CBEMM)||(typeIntProt == CBETM))
			{
				if(OptTarif == CBE_BASE)	
					m_msgData.m_Base.insert(timeDouble_Pair(timestamp,subIndex));
				else if(OptTarif == CBE_HC)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HCHC.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCHP.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == CBE_EJP)
				{
					if(PeriodTarif == 0)
						m_msgData.m_EJPHN.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_EJPHPM.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == CBE_BBRx)
				{
					if(PeriodTarif == 0)
						m_msgData.m_BBRHCJB.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_BBRHPJB.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_BBRHCJW.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_BBRHPJW.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_BBRHCJR.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 5)
						m_msgData.m_BBRHPJR.insert(timeDouble_Pair(timestamp,subIndex));
				}
			}
			else if(typeIntProt == PME_PMI)
			{
				if((OptTarif == TJ_MU)||(OptTarif == BT_4_SUP36))
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if((OptTarif == TJ_LU_aa)||(OptTarif == TV_A5_BASE)||(OptTarif ==BT_5_SUP36))
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == TJ_EJP_aa)
				{
					if(PeriodTarif == 0)
						m_msgData.m_PM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == TV_A8_BASE)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 5)
						m_msgData.m_HPD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 6)
						m_msgData.m_HCD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 7)
						m_msgData.m_JA.insert(timeDouble_Pair(timestamp,subIndex));
				}
			}
			else if(typeIntProt == ICE)
			{
				if(OptTarif == ICE_BASE_A5)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == ICE_BASE_A8)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 5)
						m_msgData.m_HPD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 6)
						m_msgData.m_HCD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 7)
						m_msgData.m_JA.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == ICE_EJP_A5)
				{
					if(PeriodTarif == 0)
						m_msgData.m_PM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == ICE_EJP_A8)
				{
					if(PeriodTarif == 0)
						m_msgData.m_PM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_HD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 5)
						m_msgData.m_JA.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == ICE_MOD)
				{
					if(PeriodTarif == 0)
						m_msgData.m_PM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_DSM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_SCM.insert(timeDouble_Pair(timestamp,subIndex));
				}
			}
			else if(typeIntProt == CJE)
			{
				if(OptTarif == CJE_BASE)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH_and_P.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == CJE_EJP)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_PM.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
				}
			}
			else if(typeIntProt == SAPHIR)
			{
				if(OptTarif == HTA5)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
				}
				else if(OptTarif == HTA8)
				{
					if(PeriodTarif == 0)
						m_msgData.m_HPH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 1)
						m_msgData.m_HCH.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 2)
						m_msgData.m_HPE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 3)
						m_msgData.m_HCE.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 4)
						m_msgData.m_P.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 5)
						m_msgData.m_HPD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 6)
						m_msgData.m_HCD.insert(timeDouble_Pair(timestamp,subIndex));
					else if(PeriodTarif == 7)
						m_msgData.m_JA.insert(timeDouble_Pair(timestamp,subIndex));
				}
			}
		}
		USHORT  DecoderConnit_LiveYellowTIC::GetNbFrame(BYTE nb)
		{
			USHORT ret=0;
			switch(nb)
			{
				case 0:
					ret=0;
					break;
				case 1:
					ret=1;
					break;
				case 2:
					ret=2;
					break;
				case 3:
					ret=4;
					break;
				case 4:
					ret=6;
					break;
				case 5:
					ret=12;
					break;
				case 6:
					ret=24;
					break;
				case 7:
					ret=50;
					break;
				case 8:
					ret=100;
					break;
				case 9:
					ret=140;
					break;
				case 10:
					ret=200;
					break;
				case 11:
					ret=300;
					break;
				case 12:
					ret=400;
					break;
				case 13:
					ret=600;
					break;
				case 14:
					ret=800;
					break;
				case 15:
					ret=1000;
					break;
				default:
					break;
			}
			return(ret);
		}
		USHORT  DecoderConnit_LiveYellowTIC::GetRefreshPeriod(BYTE nb)
		{
			USHORT ret=0;
			switch(nb)
			{
				case 0:
					ret=30;
					break;
				case 1:
					ret=60;
					break;
				case 2:
					ret=120;
					break;
				case 3:
					ret=180;
					break;
				case 4:
					ret=240;
					break;
				case 5:
					ret=300;
					break;
				case 6:
					ret=360;
					break;
				case 7:
					ret=600;
					break;
				case 8:
					ret=900;
					break;
				case 9:
					ret=1200;
					break;
				case 10:
					ret=1800;
					break;
				case 11:
					ret=2400;
					break;
				case 12:
					ret=2700;
					break;
				case 13:
					ret=3000;
					break;
				case 14:
					ret=3600;
					break;
				case 15:
					ret=5400;
					break;
				default:
					break;
			}
			return(ret);
		}
		USHORT  DecoderConnit_LiveYellowTIC::GetAccuracy(BYTE nb)
		{
			USHORT ret=0;
			switch(nb)
			{
				case 0:
					ret=1;
					break;
				case 1:
					ret=2;
					break;
				case 2:
					ret=5;
					break;
				case 3:
					ret=10;
					break;
				case 4:
					ret=20;
					break;
				case 5:
					ret=50;
					break;
				case 6:
					ret=100;
					break;
				case 7:
					ret=200;
					break;
				case 8:
					ret=500;
					break;
				case 9:
					ret=1000;
					break;
				default:
					break;
			}
			return(ret);
		}
		// Send Unsollicited History
		void  DecoderConnit_LiveYellowTIC::SendUnsollData(std::string parameter)
		{
			SetRecord(true);
		}
		void DecoderConnit_LiveYellowTIC::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
		{		
			if (isPayLoad)
			{
				isblocDownlink = true;
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_PAY_LOAD_W,	ADD_PAY_LOAD_W,		DEVIO_DATA_ARRAY,deviceID,OneDevice);
			}
			
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_KIND,			DEVIO_DATA_BYTE,	isFr? "TypeMessage":"MessageKind", "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_CONNECT,		DEVIO_DATA_BOOL,	ADD_YELLOW_CONNECT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_COUNTER_TYPE,	DEVIO_DATA_BYTE,	ADD_YELLOW_COUNTER_TYPE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_VERSION,		DEVIO_DATA_BYTE,	ADD_YELLOW_VERSION, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_TARIF_OPTION,DEVIO_DATA_BYTE,	ADD_YELLOW_TARIF_OPTION, "",Model,deviceID, "","",OneDevice);

			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_SPEED,		DEVIO_DATA_BYTE,	ADD_YELLOW_SPEED, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_NB_DL,		DEVIO_DATA_USHORT,	ADD_YELLOW_NB_DL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_NB_UL,		DEVIO_DATA_USHORT,	ADD_YELLOW_NB_UL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_REFRESH_PERIOD,DEVIO_DATA_USHORT,	ADD_YELLOW_REFRESH_PERIOD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_SIGFOX_ENABLE,DEVIO_DATA_BOOL,	ADD_YELLOW_SIGFOX_ENABLE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_LORA_ENABLE,	DEVIO_DATA_BOOL,	ADD_YELLOW_LORA_ENABLE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_ACCURACY,		DEVIO_DATA_USHORT,	ADD_YELLOW_ACCURACY, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_NB_ACK_LORA,	DEVIO_DATA_USHORT,	ADD_YELLOW_NB_ACK_LORA, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_TEMP_LOW,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_TEMP_LOW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_TEMP_HIGH,	DEVIO_DATA_DOUBLE,	ADD_YELLOW_TEMP_HIGH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_RESET,		DEVIO_DATA_BOOL,	ADD_YELLOW_RESET, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_RESET_CAUSE,	DEVIO_DATA_BYTE,	ADD_YELLOW_RESET_CAUSE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_EVENT,		DEVIO_DATA_BYTE,	ADD_YELLOW_EVENT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_VDD0,			DEVIO_DATA_DOUBLE,	ADD_YELLOW_VDD0, "",Model,deviceID, "","",OneDevice);

			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BASE,			DEVIO_DATA_DOUBLE,	ADD_YELLOW_BASE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HCHC,			DEVIO_DATA_DOUBLE,	ADD_YELLOW_HCHC, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HCHP,			DEVIO_DATA_DOUBLE,	ADD_YELLOW_HCHP, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_EJPHN,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_EJPHN, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_EJPHPM,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_EJPHPM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHCJB,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHCJB, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHPJB,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHPJB, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHCJW,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHCJW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHPJW,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHPJW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHCJR,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHCJR, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_BBRHPJR,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_BBRHPJR, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HPH,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HPH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HCH,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HCH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HPE,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HPE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HCE,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HCE, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_P,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_P, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_PM,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_PM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HH,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HPD,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HPD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HCD,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HCD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_JA,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_JA, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HD,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HM,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_HM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_DSM,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_DSM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_SCM,		DEVIO_DATA_DOUBLE,	ADD_YELLOW_SCM, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo,ADD_YELLOW_HPH_P,	DEVIO_DATA_DOUBLE,	ADD_YELLOW_HPH_P, "",Model,deviceID, "","",OneDevice);
		}	
	}
}