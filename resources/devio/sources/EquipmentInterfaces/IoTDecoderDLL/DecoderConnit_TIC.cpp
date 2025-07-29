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

#include "DecoderConnit_TIC.h"
#include "CONNIT.h"
#include <set>
#include <boost/algorithm/string.hpp>
#include <boost/regex.hpp>
#include <DevIOKitValue.h>


namespace DevIO {
	namespace IoT {

		DecoderConnit_TIC::DecoderConnit_TIC(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarm,time_t oldestRecord)
			: IDecoder(piInterface,model, historicalRequest, serverName,intf)
			, m_msgConfig(new MsgConfig)
			, m_boolAreAlarms(bAlarm)
			, m_oldestRecord(oldestRecord)
		{
			m_indexFlag = false;
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TIC::MsgInit::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_countRestart = m_commonInfos.m_countRestart;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasCountRestart = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TIC::MsgInit::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			
			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if ( boost::iequals(dataAddress, ADD_KIND) )
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_COUNT_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_countRestart;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VDD0) && this->m_commonInfos.m_isRestarted)
					{
						sRecord.usState = devioValue << this->m_noLoadVoltage;
					}
					else if (boost::iequals(dataAddress, ADD_VDD) && !this->m_commonInfos.m_isRestarted)
					{
						sRecord.usState = devioValue << this->m_fullVoltage;
					}
					else if (boost::iequals(dataAddress, ADD_TMAX) && this->m_Tflag)
					{
						sRecord.usState = devioValue << this->m_Tmax;
					}
					else if (boost::iequals(dataAddress, ADD_TMIN) &&  !this->m_Tflag)
					{
						sRecord.usState = devioValue << this->m_Tmin;
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TIC::MsgInit::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNT_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_countRestart;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;

			if (this->m_commonInfos.m_isRestarted)
			{
				dataAddress = ADD_VDD0;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_noLoadVoltage;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
			else
			{
				dataAddress = ADD_VDD;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_fullVoltage;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}

			if (this->m_Tflag)
			{
				dataAddress = ADD_TMAX;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_Tmax;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
			else
			{
				dataAddress = ADD_TMIN;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.d = this->m_Tmin;
				sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
				sRecord.usObjectType = DEVIO_DATA_DOUBLE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
			}
		}

		void DecoderConnit_TIC::MsgData::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TIC::MsgData::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TIC::MsgData::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TIC::MsgEvent::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_countRestart = m_commonInfos.m_countRestart;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasCountRestart = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TIC::MsgEvent::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_COUNT_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_countRestart;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_EVENT))
					{
						sRecord.usState = devioValue << this->m_eventValue;
					}
					else if (boost::iequals(dataAddress, ADD_USERACTION))
					{
						if (this->m_eventValue == 1)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTH))
					{
						if (this->m_eventValue == 3)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTH))
					{
						if (this->m_eventValue == 4)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTL))
					{
						if (this->m_eventValue == 5)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_TEMPINTL))
					{
						if (this->m_eventValue == 6)
						{
							sRecord.usState = devioValue << false;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_NEWTARIF))
					{
						if (this->m_eventValue == 20)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TIC::MsgEvent::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNT_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_countRestart;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_EVENT;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_eventValue;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;

			switch (this->m_eventValue)
			{
			case 1:
				dataAddress = ADD_USERACTION;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 3:
				dataAddress = ADD_TEMPINTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 4:
				dataAddress = ADD_TEMPINTH;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 5:
				dataAddress = ADD_TEMPINTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 6:
				dataAddress = ADD_TEMPINTL;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = FALSE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			case 20:
				dataAddress = ADD_NEWTARIF;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			}
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TIC::MsgConfig::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
		}

		void DecoderConnit_TIC::MsgConfig::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					if (this->m_isFirst || (!this->m_isFirst && this->m_timeStamp > object.sTime.ulTimeT))
						sRecord.sTime.ulTimeT = this->m_timeStamp;
					else
						continue;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_AES))
					{
						sRecord.usState = devioValue << this->m_isAES;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_SPEED))
					{
						sRecord.usState = devioValue << this->m_speed;
					}
					else if (boost::iequals(dataAddress, ADD_PERIODDL))
					{
						sRecord.usState = devioValue << this->m_periodDL;
					}
					else if (boost::iequals(dataAddress, ADD_INFOTIC))
					{
						sRecord.usState = devioValue << this->m_infosTIC;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_SCENARIO))
					{
						sRecord.usState = devioValue << this->m_scenario;
					}
					else if (boost::iequals(dataAddress, ADD_NETWORK))
					{
						sRecord.usState = devioValue << this->m_network;
					}
					else if (boost::iequals(dataAddress, ADD_ACCINDEX))
					{
						sRecord.usState = devioValue << this->m_indexAcc;
					}
					else if (boost::iequals(dataAddress, ADD_ACCDELTA))
					{
						sRecord.usState = devioValue << this->m_deltaAcc;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPLOW))
					{
						sRecord.usState = devioValue << this->m_tempExtLow;
					}
					else if (boost::iequals(dataAddress, ADD_TEMPHIGH))
					{
						sRecord.usState = devioValue << this->m_tempExtHigh;
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TIC::MsgConfig::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_AES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_isAES;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_SPEED;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_speed;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_PERIODDL;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_periodDL;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_INFOTIC;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_infosTIC;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_SCENARIO;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_scenario;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_NETWORK;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_network;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_ACCINDEX;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_indexAcc;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_ACCDELTA;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_deltaAcc;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPLOW;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_tempExtLow;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_TEMPHIGH;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_tempExtHigh;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_TIC::MsgGoldPlatineFull::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_protocolVersion = m_commonInfos.m_protocolVersion;
			commonInfos.m_countRestart = m_commonInfos.m_countRestart;
			commonInfos.m_isRestarted = m_commonInfos.m_isRestarted;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
			commonInfos.m_hasProtocolVersion = true;
			commonInfos.m_hasCountRestart = true;
			commonInfos.m_hasIsRestarted = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_TIC::MsgGoldPlatineFull::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
		{
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;

			m_errorCode = DecodeFrames();

			for (DEVIO_OBJECT_NUMBER i = 0; i < historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

					strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
					strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
					sRecord.usObjectType = object.usType;
					sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
					sRecord.usState = DEVIO_NO_OK;

					sRecord.sTime.ulTimeT = this->m_timeStamp;

					if (boost::iequals(dataAddress, ADD_KIND))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_msgKind;
					}
					else if (boost::iequals(dataAddress, ADD_COUNTER_FRAMES))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_counterFrames;
					}
					else if (boost::iequals(dataAddress, ADD_RETRY))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_retryFlag;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_VERS))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_protocolVersion;
					}
					else if (boost::iequals(dataAddress, ADD_COUNT_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_countRestart;
					}
					else if (boost::iequals(dataAddress, ADD_RESTART))
					{
						sRecord.usState = devioValue << this->m_commonInfos.m_isRestarted;
						if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
					}
					else if (boost::iequals(dataAddress, ADD_ERROR))
					{
						sRecord.usState = devioValue << this->m_errorCode;
					}
					else if (boost::iequals(dataAddress, ADD_DebP) || boost::iequals(dataAddress, ADD_DebP_1) || boost::iequals(dataAddress, ADD_FinP_1) || boost::iequals(dataAddress, ADD_DebP_2) || boost::iequals(dataAddress, ADD_DebP_1_2)
						|| boost::iequals(dataAddress, ADD_FinP_1_2))
					{
						std::map<std::string, time_t>::iterator it = m_mapDates.find(dataAddress);

						if (it != m_mapDates.end())
						{
							sRecord.usState = devioValue << (ULONG)it->second; // TODO: 64bit alert
						}
					}
					else if (boost::iequals(dataAddress, ADD_EA_s) || boost::iequals(dataAddress, ADD_ER_POS_s) || boost::iequals(dataAddress, ADD_ER_NEG_s) || boost::iequals(dataAddress, ADD_EAPP_s))
					{
						std::map<std::string, std::string>::iterator it = m_mapInfos.find(dataAddress);
						std::map<std::string, time_t>::iterator it2 = m_mapDates.find("DATE");

						if (it != m_mapInfos.end() && it2 != m_mapDates.end())
						{
							DevIO::kit::AutoValue timeValue(DEVIO_DATA_ULONG);
							sRecord.usState = devioValue << it->second;
							timeValue << (ULONG)it2->second; // TODO: 64bit alert
							sRecord.sTime.ulTimeT = timeValue.value().ul;
						}
					}
					else if (boost::iequals(dataAddress, ADD_PA1_s) || boost::iequals(dataAddress, ADD_PA2_s) || boost::iequals(dataAddress, ADD_PA3_s) || boost::iequals(dataAddress, ADD_PA4_s) || boost::iequals(dataAddress, ADD_PA5_s) || boost::iequals(dataAddress, ADD_PA6_s))
					{
						std::map<std::string, std::string>::iterator it = m_mapInfos.find(dataAddress);
						std::string dateAddress = std::string("DATE") + dataAddress;
						dateAddress = dateAddress.substr(0, 7);
						std::map<std::string, time_t>::iterator it2 = m_mapDates.find(dateAddress);

						if (it != m_mapInfos.end() && it2 != m_mapDates.end())
						{
							DevIO::kit::AutoValue timeValue(DEVIO_DATA_ULONG);
							sRecord.usState = devioValue << it->second;
							timeValue << (ULONG)it2->second; // TODO: 64bit alert
							sRecord.sTime.ulTimeT = timeValue.value().ul;
						}
					}
					else if (boost::iequals(dataAddress, ADD_SNR) && this->m_commonInfos.HasSNR)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SNR;
					}
					else if (boost::iequals(dataAddress, ADD_LNK_QUALITY) && this->m_commonInfos.hasLinkQuality)
					{
						sRecord.usState = devioValue << this->m_commonInfos.LinkQuality;
					}
					else if (boost::iequals(dataAddress, ADD_SEQUENCE_NUMBER) && this->m_commonInfos.hasSeqNumber)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SeqNumber;
					}
					else if (boost::iequals(dataAddress, ADD_RSSI) && this->m_commonInfos.HasRSSI)
					{
						sRecord.usState = devioValue << this->m_commonInfos.RSSI;
					}
					else if (boost::iequals(dataAddress, ADD_DOWNLINK_ALLOWED) && this->m_commonInfos.HasDownlinkAllowed)
					{
						sRecord.usState = devioValue << this->m_commonInfos.DownlinkAllowed;
					}
					else if (boost::iequals(dataAddress, ADD_SIGNAL_LEVEL) && this->m_commonInfos.HasSignalLevel)
					{
						sRecord.usState = devioValue << this->m_commonInfos.SignalLevel;
					}
					else if (boost::iequals(dataAddress, ADD_FCNT) && this->m_commonInfos.Hasfcnt)
					{
						sRecord.usState = devioValue << this->m_commonInfos.fcnt;
					}
					else
					{
						std::map<std::string, std::string>::iterator it = m_mapInfos.find(dataAddress);

						if (it != m_mapInfos.end())
						{
							sRecord.usState = devioValue << it->second;
						}
					}

					if (sRecord.usState == DEVIO_OK)
					{
						sRecord.sValue = devioValue.value();
						if((oldestRecord == 0)||(sRecord.sTime.ulTimeT >= oldestRecord)) 
							DevIOSetHistoricalRecord(historicalHandle, sRecord);
					}
				}
			}
		}

		// Send Record for unsollicited history
		void DecoderConnit_TIC::MsgGoldPlatineFull::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
		{
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			sRecord.sTime.ulTimeT = this->m_timeStamp;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);

			dataAddress = ADD_KIND;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_msgKind;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNTER_FRAMES;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_counterFrames;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RETRY;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_retryFlag;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_VERS;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_protocolVersion;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_COUNT_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_commonInfos.m_countRestart;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_RESTART;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.b = this->m_commonInfos.m_isRestarted;
			sRecord.usRecordType = bAlarm ? HISTO_RECORD_TYPE_ALARM : HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_BOOL;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);
		}
		
		int DecoderConnit_TIC::MsgGoldPlatineFull::DecodeFrames()
		{
			if (m_mapFrames.size() == 0)
			{
				return DecoderConnit_TIC::NO_FRAMES;
			}

			if (m_isLastFrame == false)
			{
				return DecoderConnit_TIC::NO_LAST_FRAME;
			}

			int count = 0;
			std::string sFrame;

			for (std::map<int, std::vector<byte>>::iterator it = m_mapFrames.begin(); it != m_mapFrames.end(); ++it)
			{
				if (it->first != count)
					return DecoderConnit_TIC::MISS_FRAMES;

				std::string s(it->second.begin(), it->second.end());
				sFrame += s;
				++count;
			}

			return getInfos(sFrame);
		}

		int DecoderConnit_TIC::MsgGoldPlatineFull::getInfos(std::string& s)
		{
			std::string sep1(1, '\xFE');
			std::string sep2(1, '\xFF');
			std::vector<std::string> fields;
			DecodeTools::tokenize(fields, s, sep1);
			std::map<std::string, std::string> mapInfos;
			int m_error = DecoderConnit_TIC::SUCCESS;

			if (fields.size() == 0)
				return DecoderConnit_TIC::MISS_SEPARATOR;

			for (size_t i = 0; i < fields.size(); ++i)
			{
				size_t found2 = fields[i].find(sep2);

				if (found2 == std::string::npos)
					return DecoderConnit_TIC::MISS_SEPARATOR;

				mapInfos[fields[i].substr(0, found2)] = fields[i].substr(found2 + 1);
			}

			for (std::map<std::string, std::string>::iterator it = mapInfos.begin(); it != mapInfos.end(); ++it)
			{ 
				if (	it->first == ADD_ADS		|| it->first == ADD_PS				|| it->first == ADD_PMAX_s		|| it->first == ADD_ER_POS_P_s	|| it->first == ADD_ER_NEG_P_s	|| it->first == ADD_TGPHI_s || it->first == ADD_EA_s	|| it->first == ADD_ER_POS_s
					||		it->first == ADD_ER_NEG_s	|| it->first == ADD_EAPP_s			|| it->first == ADD_PA1_s		|| it->first == ADD_PA2_s		|| it->first == ADD_PA3_s		|| it->first == ADD_PA4_s	|| it->first == ADD_PA5_s	|| it->first == ADD_PA6_s	|| it->first == ADD_EAP_s
					||		it->first == ADD_EaP_1_s	|| it->first == ADD_ER_POS_P_1_s	|| it->first == ADD_ER_NEG_P_1_s|| it->first == ADD_PA1MN		|| it->first == ADD_PMAX_s		|| it->first == ADD_EaP_s2	|| it->first == ADD_ISOUSC	|| it->first == ADD_INST1
					||		it->first == ADD_INST2		|| it->first == ADD_INST3			|| it->first == ADD_INST		|| it->first == ADD_IMAX1		|| it->first == ADD_IMAX2		|| it->first == ADD_IMAX3	|| it->first == ADD_IMAX	|| it->first == ADD_PAPP)
				{
					std::string sValue = getValue(it->second);

					if (sValue.length())
						m_mapInfos[it->first] = sValue;
					else
						m_error = DecoderConnit_TIC::MISS_DATA;
				}
				else if (	it->first == "DATE"		|| it->first == "DATEPA1"	|| it->first == "DATEPA2"	|| it->first == "DATEPA3"	|| it->first == "DATEPA4"		|| it->first == "DATEPA5" || it->first == "DATEPA6"
						||	it->first == ADD_DebP	|| it->first == ADD_DebP_1	|| it->first == ADD_FinP_1	|| it->first == ADD_DebP_2	|| it->first == ADD_DebP_1_2	|| it->first == ADD_FinP_1_2)
				{
					time_t time = DecodeTools::getTimeStampInDateTime2(it->second);

					if (time != 0)
					{
						m_mapDates[it->first] = time;
					}
					else
						m_error = DecoderConnit_TIC::MISS_DATA;
				}
				else
				{
					m_mapInfos[it->first] = it->second;
				}
			}

			return m_error;
		}

		std::string  DecoderConnit_TIC::MsgGoldPlatineFull::getValue(const std::string& sValue)
		{
			const boost::regex itemInfoFilter("[-]?[0-9]+([.][0-9]+)?");
			boost::smatch what;
			std::string value;
			if (boost::regex_search(sValue, what, itemInfoFilter))
			{
				return what[0].str();
			}

			return "";
		}
		bool DecoderConnit_TIC::MessageIsComplete(const std::string payload_cleartext)
		{
			//Data
			std::vector<byte> data = HexStringToBytes(payload_cleartext);
			if (data.size() > 0)
			{
				DecoderConnit_TIC::MessageKind kind = (DecoderConnit_TIC::MessageKind)((data[0] & 0xF0) >> 4);
				if((kind == DecoderConnit_TIC::APP_GOLD || kind == DecoderConnit_TIC::APP_PLATINE || kind == DecoderConnit_TIC::APP_FULL )&& data.size() >= 3)
					return((data[2] & 0x80) != 0);
			}
			return true;
		}
		//Decoder le message
		void DecoderConnit_TIC::MessageData::setSnr(double aSNR,unsigned long aTime)
		{	
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SNR = aSNR;
				this->m_msgList[aTime].get()->m_commonInfos.HasSNR = true;
				this->m_msgList[aTime].get()->m_commonInfos.SNRTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setRssi(double aRssiValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.RSSI = aRssiValue;
				this->m_msgList[aTime].get()->m_commonInfos.HasRSSI = true;
				this->m_msgList[aTime].get()->m_commonInfos.RSSITimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
		{
			if (this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowed = (aDownlinkAllowedStr == "true") ? true : false;
				this->m_msgList[aTime].get()->m_commonInfos.HasDownlinkAllowed = true;
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowedTimestamp = (long)aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.LinkQuality = aLnkQuality;
				this->m_msgList[aTime].get()->m_commonInfos.hasLinkQuality = true;
				this->m_msgList[aTime].get()->m_commonInfos.LinkQualityTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumber = aSeqNumber;
				this->m_msgList[aTime].get()->m_commonInfos.hasSeqNumber = true;
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumberTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevel = aSignalLevel;
				this->m_msgList[aTime].get()->m_commonInfos.HasSignalLevel = true;
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevelTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_TIC::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.fcnt = aFcntValue;
				this->m_msgList[aTime].get()->m_commonInfos.Hasfcnt = true;
				this->m_msgList[aTime].get()->m_commonInfos.fcntTimestamp = (long) aTime;
			}
		}
		bool DecoderConnit_TIC::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp,CommonMsg& commonMsg)
		{
			Msg::Ptr msg;
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
			{
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);

				if (data.size() > 0)
				{
					DecoderConnit_TIC::MessageKind kind = (DecoderConnit_TIC::MessageKind)((data[0] & 0xF0) >> 4);
					int counterFrames = (data[0] & 0x0E) >> 1;

					if (kind == DecoderConnit_TIC::APP_INIT && data.size() >= 10 && m_msgConfig->m_hasValue)
					{
						MsgInit::Ptr msgInit(new MsgInit());
						msgInit->m_isFirst = m_bFlagInit;
						msgInit->m_hasValue = true;
						msgInit->m_commonInfos.m_msgKind = kind;
						msgInit->m_commonInfos.m_counterFrames = counterFrames;
						msgInit->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1 
						msgInit->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						msgInit->m_commonInfos.m_countRestart = (data[1] & 0x0E) >> 1;
						msgInit->m_commonInfos.m_isRestarted = (data[1] & 0x01) != 0;
						//Byte 2
						unsigned int vdd = (unsigned int)(data[2] & 0x7F);

						if ((data[2] & 0x80) == 0)
						{
							if (msgInit->m_commonInfos.m_isRestarted)
							{
								msgInit->m_noLoadVoltage = vdd * 0.01 + 2;
							}
							else
							{
								msgInit->m_fullVoltage = vdd * 0.01 + 2;
							}
						}
						else
						{
							if (msgInit->m_commonInfos.m_isRestarted)
							{
								msgInit->m_noLoadVoltage = vdd * 0.01 + 3;
							}
							else
							{
								msgInit->m_fullVoltage = vdd * 0.01 + 3;
							}
						}
						//Byte 3
						if ((data[3] & 0x80) == 0)
						{
							msgInit->m_Tflag = false;
							msgInit->m_Tmin = (data[3] & 0x7F) * 1 - 30;
						}
						else
						{
							msgInit->m_Tflag = true;
							msgInit->m_Tmax = (data[3] & 0x7F) * 1 - 30;
						}
						time_t timeMesure = timestamp;
						double index, delta11, delta12;
						//Byte 4 -- 6
						index = ((data[4] << 16) + (data[5] << 8) + data[6]) * getRealAccuracy(m_msgConfig->m_indexAcc);
						//Byte 7--8
						delta11 = (((data[8] & 0xF0) << 4) + data[7]) * getRealAccuracy(m_msgConfig->m_deltaAcc);
						//Byte 8--9
						delta12 = (((data[8] & 0x0F) << 8) + data[9]) * getRealAccuracy(m_msgConfig->m_deltaAcc);

						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (8 * 3600) / m_msgConfig->m_speed;
						index = index - delta12;
						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (7 * 3600) / m_msgConfig->m_speed;
						index = index - delta11;
						m_msgData.m_indexMap[timeMesure] = index;

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgInit->updateCommonInfos(m_commonInfos);
						msgInit->m_timeStamp = timestamp;
						msg = msgInit;
					}
					else if (kind == DecoderConnit_TIC::APP_DATA && data.size() >= 12 && m_msgConfig->m_hasValue)
					{
						MsgData::Ptr msgData(new MsgData());
						msgData->m_isFirst = m_bFlagData;
						msgData->m_hasValue = true;
						time_t timeMesure = timestamp;
						msgData->m_commonInfos.m_msgKind = DecoderConnit_TIC::APP_DATA;
						//Byte 0
						msgData->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgData->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;

						double index, delta21, delta22, delta23, delta24, delta25;
						//Byte 1 -- 3
						index = ((data[1] << 16) + (data[2] << 8) + data[3]) * getRealAccuracy(m_msgConfig->m_indexAcc);
						//Byte 4-- 6
						delta21 = (((data[5] & 0xF0) << 4) + data[4]) * getRealAccuracy(m_msgConfig->m_deltaAcc);
						delta22 = (((data[5] & 0x0F) << 8) + data[6]) * getRealAccuracy(m_msgConfig->m_deltaAcc);
						//Byte 7-- 9
						delta23 = (((data[8] & 0xF0) << 4) + data[7]) * getRealAccuracy(m_msgConfig->m_deltaAcc);
						delta24 = (((data[8] & 0x0F) << 8) + data[9]) * getRealAccuracy(m_msgConfig->m_deltaAcc);
						//Byte 10-- 11
						delta25 = (((data[11] & 0xF0) << 4) + data[10]) * getRealAccuracy(m_msgConfig->m_deltaAcc);

						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (6 * 3600) / m_msgConfig->m_speed;
						index = index - delta25;
						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (3 * 3600) / m_msgConfig->m_speed;
						index = index - delta24;
						m_msgData.m_indexMap[timeMesure] = index;

						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (6 * 3600) / m_msgConfig->m_speed;
						index = index - delta23;
						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (3 * 3600) / m_msgConfig->m_speed;
						index = index - delta22;
						m_msgData.m_indexMap[timeMesure] = index;

						m_msgData.m_indexMap[timeMesure] = index;

						timeMesure = timeMesure - (3 * 3600) / m_msgConfig->m_speed;
						index = index - delta21;
						m_msgData.m_indexMap[timeMesure] = index;

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgData->updateCommonInfos(m_commonInfos);
						msgData->m_timeStamp = timestamp;
						msg = msgData;
					}
					else if (kind == DecoderConnit_TIC::APP_EVENT && data.size() >= 6 && m_msgConfig->m_hasValue)
					{
						MsgEvent::Ptr msgEvent(new MsgEvent());
						msgEvent->m_isFirst = m_bFlagEvent;
						msgEvent->m_hasValue = true;
						msgEvent->m_commonInfos.m_msgKind = DecoderConnit_TIC::APP_EVENT;
						//Byte 0
						msgEvent->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgEvent->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgEvent->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						msgEvent->m_commonInfos.m_countRestart = (data[1] & 0x0E) >> 1;
						msgEvent->m_commonInfos.m_isRestarted = (data[1] & 0x01) != 0;
						//Byte 2
						msgEvent->m_eventValue = data[2];
						//Byte 3 - 5
						if (msgEvent->m_eventValue == 1) // USER_ACTION
						{
							double index = ((data[3] << 16) + (data[4] << 8) + data[5]) * 100;
							m_msgData.m_indexMap[timestamp] = index;
						}

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgEvent->updateCommonInfos(m_commonInfos);
						msgEvent->m_timeStamp = timestamp;
						msg = msgEvent;
					}
					else if (kind == DecoderConnit_TIC::APP_CONFIG && data.size() >= 8)
					{
						MsgConfig::Ptr msgConfig(new MsgConfig());
						msgConfig->m_isFirst = m_bFlagConfig;
						msgConfig->m_hasValue = true;
						msgConfig->m_commonInfos.m_msgKind = DecoderConnit_TIC::APP_CONFIG;
						//Byte 0
						msgConfig->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgConfig->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgConfig->m_isAES = (data[1] & 0x80) != 0;
						msgConfig->m_speed = data[1] & 0x7F;

						//Byte 2 -- 7
						msgConfig->m_periodDL = data[2];
						msgConfig->m_scenario = data[3] & 0x03;
						msgConfig->m_infosTIC = (data[3] & 0x04) != 0;
						msgConfig->m_network = (data[3] & 0xF8) >> 3;
						msgConfig->m_indexAcc = (data[4] & 0xF0) >> 4;
						msgConfig->m_deltaAcc = data[4] & 0x0F;
						msgConfig->m_tempExtLow = data[5] * 0.5 - 30;
						msgConfig->m_tempExtHigh = data[6] * 0.5 - 30;
						msgConfig->m_crc = data[7];

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgConfig->updateCommonInfos(m_commonInfos);
						msgConfig->m_timeStamp = timestamp;
						m_msgConfig = msgConfig;
						msg = msgConfig;
					}
					else if ((kind == DecoderConnit_TIC::APP_GOLD || kind == DecoderConnit_TIC::APP_PLATINE || kind == DecoderConnit_TIC::APP_FULL )&& data.size() >= 3)
					{
						MsgGoldPlatineFull::Ptr msgGPF(new MsgGoldPlatineFull());
						msgGPF->m_isFirst = m_bFlagEvent;
						msgGPF->m_hasValue = true;
						msgGPF->m_commonInfos.m_msgKind = kind;
						//Byte 0
						msgGPF->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgGPF->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgGPF->m_commonInfos.m_protocolVersion = (data[1] & 0xF0) >> 4;
						msgGPF->m_commonInfos.m_countRestart = (data[1] & 0x0E) >> 1;
						msgGPF->m_commonInfos.m_isRestarted = (data[1] & 0x01) != 0;
						//Byte 2
						msgGPF->m_isLastFrame = (data[2] & 0x80) != 0;
						msgGPF->m_countFrame = data[2] & 0x7F;

						data.erase(data.begin(), data.begin() + 3); // supprimer les 3 premiers élements
						bool bFound = false;

						for (std::map<time_t, boost::shared_ptr<Msg>>::iterator it = m_msgData.m_msgList.begin(); it != m_msgData.m_msgList.end(); ++it)
						{
							if (it->second->m_commonInfos.m_msgKind == msgGPF->m_commonInfos.m_msgKind)
							{
								MsgGoldPlatineFull* msgGPFTemp = (reinterpret_cast<MsgGoldPlatineFull*>(it->second.get()));

								if (msgGPFTemp->m_isLastFrame == false && timestamp - msgGPFTemp->m_timeStamp < 10*60) // on suppose que les trames d'un scénario s'envoie sous 10 minutes
								{
									msgGPFTemp->m_isLastFrame = msgGPF->m_isLastFrame;
									msgGPFTemp->m_countFrame = msgGPF->m_countFrame;
									msgGPFTemp->m_mapFrames[msgGPF->m_countFrame] = data;
									bFound = true;
									break;
								}
							}
						}

						if (!bFound)
						{
							while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
							{
								timestamp = timestamp - 1;
							}

							msgGPF->m_mapFrames[msgGPF->m_countFrame] = data;
							msgGPF->updateCommonInfos(m_commonInfos);
							msgGPF->m_timeStamp = timestamp;
							msg = msgGPF;
						}
					}
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeMessageTIC for MSG(Payload:%s Time:%s) :: Kind of frame unknown or config message not received yet !!")% payload_cleartext % type;
					}
				}
			}
			if (!msg.get())
				return false;
			m_msgData.m_msgList[timestamp] = msg;
			
			return true;
		}

		bool DecoderConnit_TIC::DecodeMessage(const json_spirit::mArray& dataArray)
		{
			std::vector<std::string> vContextFied;
			DevIO::IoT::DecodeTools::getContextInfos(m_historicalRequest, vContextFied);
			m_bFlagInit		= checkFlag(vContextFied, FLAG_INIT);
			m_bFlagData		= checkFlag(vContextFied, FLAG_DATA);
			m_bFlagEvent		= checkFlag(vContextFied, FLAG_EVENT);
			m_bFlagConfig	= checkFlag(vContextFied, FLAG_CONFIG);
			m_bFlagParam 	= checkFlag(vContextFied, FLAG_PARAM);
			m_indexFlag			= checkFlag(vContextFied, FLAG_INDEX);

			getMsgConfig(m_bFlagParam);

			for (size_t i = dataArray.size(); i-- > 0; )
			{
				if (dataArray[i].type() != json_spirit::obj_type)
					return false;

				json_spirit::mObject obj = dataArray[i].get_obj();

				m_piInterface->PrepareDecode(obj,this,m_msgData);
			}

			return SendUHisto();
		}

		// Send Sollicited History
		bool DecoderConnit_TIC::SendUHisto()
		{
			if (m_msgConfig->m_hasValue)
			{
				if (!m_msgData.m_msgList.size())
					return false;

				std::set<std::string> flags;

				for (std::map<time_t, boost::shared_ptr<Msg>>::iterator it = m_msgData.m_msgList.begin(); it != m_msgData.m_msgList.end(); ++it)
				{
					it->second->setRecord(m_historicalRequest, m_historicalHandle, m_boolAreAlarms,m_oldestRecord);
					flags.insert(it->second->getFlag());
				}

				std::ostringstream oss;
				oss << ((--m_msgData.m_msgList.end())->first + 1);
				m_contextHistory = oss.str(); // date derniere trame


				for (std::set<std::string>::iterator it = flags.begin(); it != flags.end(); ++it) // sauvegarde des flags des trames reçues
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += *it;
				}

				sendHistoIndex();
				updateContextHistory();
				return true;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUHistoTIC:: Config message not received yet !!");
				return false;
			}
		}

		// Send Unsollicited History
		void  DecoderConnit_TIC::SendUnsollData(std::string parameter)
		{
			if (m_msgConfig->m_hasValue)
			{
					std::set<std::string> flags;
					m_contextHistory = "";

				for (std::map<time_t, boost::shared_ptr<Msg>>::iterator it = m_msgData.m_msgList.begin(); it != m_msgData.m_msgList.end(); ++it)
				{
					it->second->SendUnsollData(parameter, m_historicalHandle, m_boolAreAlarms);
					flags.insert(it->second->getFlag());
				}

				std::ostringstream oss;
				oss << ((--m_msgData.m_msgList.end())->first + 1);
				m_contextHistory = oss.str(); // date derniere trame

				for (std::set<std::string>::iterator it = flags.begin(); it != flags.end(); ++it) // sauvegarde des flags des trames reçues
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += *it;
				}

				sendUnsollIndex();
				updateContextHistory();
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUnsollDataTIC:: Config message not received yet !!");
			}
		}

		//Send Sollicited History des compteurs
		void DecoderConnit_TIC::sendHistoIndex()
		{
			
			if (!m_msgData.m_indexMap.size())
				return;

			bool bFound = false;
			std::set<std::string> flags;

			for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					if (boost::iequals(dataAddress, ADD_INDEX))
					{

						for (std::map<time_t, double>::iterator it = m_msgData.m_indexMap.begin(); it != m_msgData.m_indexMap.end(); ++it)
						{
							if (m_indexFlag || (!m_indexFlag && it->first > object.sTime.ulTimeT))
							{
								_DEVIO_HISTO_RECORD sRecord;
								memset(&sRecord, 0, sizeof(sRecord));
								sRecord.usState = DEVIO_OK;
								strcpy(reinterpret_cast<char*>(sRecord.aucBlocAddress), blocAddress.c_str());
								strcpy( reinterpret_cast<char*>(sRecord.aucDataAddress), fullAddress.c_str());
								sRecord.usObjectType = object.usType;
								sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
								sRecord.sTime.ulTimeT = it->first;
								sRecord.sValue.d = it->second;
								if((m_oldestRecord == 0)||(sRecord.sTime.ulTimeT >= m_oldestRecord))
									DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
								bFound = true;
							}
							else
								continue;
						}
					}
				}

				if (bFound)
				{
					flags.insert(FLAG_INDEX);
				}
			}

			for (std::set<std::string>::iterator it = flags.begin(); it != flags.end(); ++it) // sauvegarde des flags des trames reçues
			{
				m_contextHistory += FLAG_SEPARATOR;
				m_contextHistory += *it;
			}
		}

		//Send Unsollicited History des compteurs
		void DecoderConnit_TIC::sendUnsollIndex()
		{
			double indexTemp = 0;
			std::string blocAddress = ADD_BLOC;
			std::string dataAddress = ADD_INDEX;
			_DEVIO_HISTO_RECORD sRecord;
			memset(&sRecord, 0, sizeof(sRecord));
			sRecord.usState = DEVIO_OK;
			blocAddress.copy((PSTR)sRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;

			for (std::map<time_t, double>::iterator it = m_msgData.m_indexMap.begin(); it != m_msgData.m_indexMap.end(); ++it)
			{
				if (it->second >= indexTemp)
				{
					indexTemp = it->second;
					sRecord.sTime.ulTimeT = it->first;
					sRecord.sValue.d = it->second;
					DevIOSetHistoricalRecord(m_historicalHandle, sRecord);
				}
			}

			if (m_msgData.m_indexMap.size())
			{
				m_contextHistory += FLAG_SEPARATOR;
				m_contextHistory += FLAG_INDEX;
			}
		}

		//tirer les infos de configuration pour avoir des valeurs réelles et les bons horodatage
		bool DecoderConnit_TIC::getMsgConfig(bool bConfigNotReceived)
		{
			m_msgConfig->m_periodDL = 0;
			m_msgConfig->m_indexAcc = 0;
			m_msgConfig->m_deltaAcc = 0;
			m_msgConfig->m_speed = 0;

			for (DEVIO_OBJECT_NUMBER i = 0; i < m_historicalRequest->usNumberOfData; i++)
			{
				DEVIO_SRV_OBJECT& object = m_historicalRequest->sObject[i];
				std::string blocAddress;
				std::string fullAddress;
				std::string dataAddress;
				std::string deviceId;

				if (DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
				{
					if (boost::iequals(dataAddress, ADD_PERIODDL))
					{
						m_msgConfig->m_periodDL = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_ACCINDEX))
					{
						m_msgConfig->m_indexAcc = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_ACCDELTA))
					{
						m_msgConfig->m_deltaAcc = object.sValue.us;
					}
					else if (boost::iequals(dataAddress, ADD_SPEED))
					{
						m_msgConfig->m_speed = object.sValue.us;
					}
				}
			}

			// paramètres config par defaut en dur si le paramètre est a 0
			if(bConfigNotReceived) //le 0 peut être le vrai paramètre d'un message CONFIG
			{
				if(m_msgConfig->m_periodDL == 0)
					m_msgConfig->m_periodDL = 3;
				if(m_msgConfig->m_indexAcc == 0)
					m_msgConfig->m_indexAcc = 6;
				if(m_msgConfig->m_deltaAcc == 0)
					m_msgConfig->m_deltaAcc = 6;
			}
			if(m_msgConfig->m_speed	   == 0)
				m_msgConfig->m_speed    = 1;
			m_msgConfig->m_hasValue = true;
			return true;
		}

		double DecoderConnit_TIC::getRealAccuracy(int accuracy)
		{
			switch (accuracy)
			{
			case 0:				return 1;
			case 1:				return 2;
			case 2:				return 5;
			case 3:				return 10;
			case 4:				return 20;
			case 5:				return 50;
			case 6:				return 100;
			case 7:				return 200;
			case 8:				return 500;
			case 9:				return 1000;
			default:			return 0;
			}
		}

		void DecoderConnit_TIC::updateContextHistory()
		{
			if (m_contextHistory.length())
			{
				std::string old = std::string((PSZ) m_historicalRequest->sHistorical.achIEContext);
				size_t found = old.find(FLAG_PARAM);
				if( found != std::string::npos )
				{
					m_contextHistory += FLAG_SEPARATOR;
					m_contextHistory += FLAG_PARAM;
				}
				else
				{
					found = m_contextHistory.find(FLAG_CONFIG);
					if( found != std::string::npos )
					{
						m_contextHistory += FLAG_SEPARATOR;
						m_contextHistory += FLAG_PARAM;
					}
				}	
				strcpy(m_historicalRequest->sHistorical.achIEContext, m_contextHistory.c_str());
			}
		}

		void DecoderConnit_TIC::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
		{
			isblocDownlink = true;
			if (isPayLoad)
			{
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_PAY_LOAD_W,	ADD_PAY_LOAD_W,		DEVIO_DATA_ARRAY,deviceID,OneDevice);
			}
			else
			{
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_AES_W,		ADD_AES_W,		DEVIO_DATA_BOOL,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_SPEED_W,		ADD_SPEED_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_PERIODDL_W,	ADD_PERIODDL_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_NETWORK_W,	ADD_NETWORK_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_INFOTIC_W,	ADD_INFOTIC_W,	DEVIO_DATA_BOOL,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_SCENARIO_W,	ADD_SCENARIO_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_ACCINDEX_W,	ADD_ACCINDEX_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_ACCDELTA_W,	ADD_ACCDELTA_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_TEMPLOW_W,	ADD_TEMPLOW_W,	DEVIO_DATA_USHORT,deviceID,OneDevice);
				DecodeTools::addDataToBlock(m_interface,blocDownlink, ADD_TEMPHIGH_W,	ADD_TEMPHIGH_W, DEVIO_DATA_USHORT,deviceID,OneDevice);
			}
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_RETRY,			DEVIO_DATA_BOOL,	ADD_RETRY, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_KIND,			DEVIO_DATA_USHORT,	isFr? "TypeMessage":"MessageKind", "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_COUNTER_FRAMES,	DEVIO_DATA_USHORT,	ADD_COUNTER_FRAMES, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VERS,			DEVIO_DATA_USHORT,	ADD_VERS, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_COUNT_RESTART,	DEVIO_DATA_USHORT,	ADD_COUNT_RESTART, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_RESTART,		DEVIO_DATA_BOOL,	ADD_RESTART, "",Model,deviceID, "","",OneDevice);
		

			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TMAX,			DEVIO_DATA_DOUBLE,	ADD_TMAX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TMIN,			DEVIO_DATA_DOUBLE,	ADD_TMIN, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VDD0,			DEVIO_DATA_DOUBLE,	ADD_VDD0, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_VDD,			DEVIO_DATA_DOUBLE,	ADD_VDD, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INDEX,			DEVIO_DATA_DOUBLE,	ADD_INDEX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_USERACTION,		DEVIO_DATA_BOOL,	ADD_USERACTION, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTH,		DEVIO_DATA_BOOL,	ADD_TEMPINTH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTL,		DEVIO_DATA_BOOL,	ADD_TEMPINTL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_NEWTARIF,		DEVIO_DATA_BOOL,	ADD_NEWTARIF, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EVENT,			DEVIO_DATA_USHORT,	ADD_EVENT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ERROR,			DEVIO_DATA_USHORT,	ADD_ERROR, "",Model,deviceID, "","",OneDevice);


			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_SPEED,			DEVIO_DATA_USHORT,	ADD_SPEED, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PERIODDL,		DEVIO_DATA_USHORT,	ADD_PERIODDL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_NETWORK,		DEVIO_DATA_USHORT,	ADD_NETWORK, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INFOTIC,		DEVIO_DATA_BOOL,	ADD_INFOTIC, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_SCENARIO,		DEVIO_DATA_USHORT,	ADD_SCENARIO, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ACCINDEX,		DEVIO_DATA_USHORT,	ADD_ACCINDEX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ACCDELTA,		DEVIO_DATA_USHORT,	ADD_ACCDELTA, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPLOW,		DEVIO_DATA_USHORT,	ADD_TEMPLOW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPHIGH,		DEVIO_DATA_USHORT,	ADD_TEMPHIGH, "",Model,deviceID, "","",OneDevice);


			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_MESURES1,		DEVIO_DATA_STRING,	ADD_MESURES1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PTCOUR1,		DEVIO_DATA_STRING,	ADD_PTCOUR1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TARIFDYN,		DEVIO_DATA_STRING,	ADD_TARIFDYN, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ETATDYN1,		DEVIO_DATA_STRING,	ADD_ETATDYN1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_CONFIG,			DEVIO_DATA_STRING,	ADD_CONFIG, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_MESURES2,		DEVIO_DATA_STRING,	ADD_MESURES2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PTCOUR2,		DEVIO_DATA_STRING,	ADD_PTCOUR2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ETATDYN2,		DEVIO_DATA_STRING,	ADD_ETATDYN2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_OPTARIF,		DEVIO_DATA_STRING,	ADD_OPTARIF, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PTEC,			DEVIO_DATA_STRING,	ADD_PTEC, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_DebP,			DEVIO_DATA_STRING,	ADD_DebP, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_DebP_1,		DEVIO_DATA_STRING,	MNEMO_DebP_1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_FinP_1,		DEVIO_DATA_STRING,	MNEMO_FinP_1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_DebP_2,			DEVIO_DATA_STRING,	ADD_DebP_2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_DebP_1_2,		DEVIO_DATA_STRING,	MNEMO_DebP_1_2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_FinP_1_2,		DEVIO_DATA_STRING,	MNEMO_FinP_1_2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EA_s,			DEVIO_DATA_DOUBLE,	ADD_EA_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_POS_s,		DEVIO_DATA_DOUBLE,	MNEMO_ER_POS_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_NEG_s,		DEVIO_DATA_DOUBLE,	MNEMO_ER_NEG_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EAPP_s,			DEVIO_DATA_DOUBLE,	ADD_EAPP_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA1_s,			DEVIO_DATA_DOUBLE,	ADD_PA1_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA2_s,			DEVIO_DATA_DOUBLE,	ADD_PA2_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA3_s,			DEVIO_DATA_DOUBLE,	ADD_PA3_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA4_s,			DEVIO_DATA_DOUBLE,	ADD_PA4_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA5_s,			DEVIO_DATA_DOUBLE,	ADD_PA5_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA6_s,			DEVIO_DATA_DOUBLE,	ADD_PA6_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ADS,			DEVIO_DATA_DOUBLE,	ADD_ADS, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PS,				DEVIO_DATA_DOUBLE,	ADD_PS, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PMAX_s,			DEVIO_DATA_DOUBLE,	ADD_PMAX_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TGPHI_s,		DEVIO_DATA_DOUBLE,	ADD_TGPHI_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EAP_s,			DEVIO_DATA_DOUBLE,	ADD_EAP_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_POS_P_s,	DEVIO_DATA_DOUBLE,	MNEMO_ER_POS_P_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_NEG_P_s,	DEVIO_DATA_DOUBLE,	MNEMO_ER_NEG_P_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EaP_1_s,		DEVIO_DATA_DOUBLE,	MNEMO_EaP_1_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_POS_P_1_s,	DEVIO_DATA_DOUBLE,	MNEMO_ER_POS_P_1_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ER_NEG_P_1_s,	DEVIO_DATA_DOUBLE,	MNEMO_ER_NEG_P_1_s, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PA1MN,			DEVIO_DATA_DOUBLE,	ADD_PA1MN, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EaP_s2,			DEVIO_DATA_DOUBLE,	ADD_EaP_s2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ISOUSC,			DEVIO_DATA_DOUBLE,	ADD_ISOUSC, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INST1,			DEVIO_DATA_DOUBLE,	ADD_INST1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INST2,			DEVIO_DATA_DOUBLE,	ADD_INST2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INST3,			DEVIO_DATA_DOUBLE,	ADD_INST3, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_INST,			DEVIO_DATA_DOUBLE,	ADD_INST, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_IMAX1,			DEVIO_DATA_DOUBLE,	ADD_IMAX1, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_IMAX2,			DEVIO_DATA_DOUBLE,	ADD_IMAX2, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_IMAX3,			DEVIO_DATA_DOUBLE,	ADD_IMAX3, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_IMAX,			DEVIO_DATA_DOUBLE,	ADD_IMAX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PAPP,			DEVIO_DATA_DOUBLE,	ADD_PAPP, "",Model,deviceID, "","",OneDevice);
		}	
	}
}