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

#include "DecoderConnit_Pulse.h"
#include "CONNIT.h"
#include <set>
#include <DevIOKitValue.h>


namespace DevIO {
	namespace IoT {

		DecoderConnit_Pulse::DecoderConnit_Pulse(IInterface *piInterface,std::string model, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, const std::string& serverName, const std::string& intf, bool bAlarm,time_t oldestRecord)
			: IDecoder(piInterface,model, historicalRequest, serverName,intf)
			, m_msgConfig(new MsgConfig)
			, m_boolAreAlarms(bAlarm)
			, m_oldestRecord(oldestRecord)
		{
			m_indexFlag = false;
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_Pulse::MsgInit::updateCommonInfos(CommonInfos& commonInfos)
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
		void DecoderConnit_Pulse::MsgInit::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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
					else if (boost::iequals(dataAddress, ADD_TMIN) && !this->m_Tflag)
					{
						sRecord.usState = devioValue << this->m_Tmin;
					}
					else if (boost::iequals(dataAddress, ADD_FLOWMAX))
					{
						sRecord.usState = devioValue << this->m_outFlowMax;
					}
					else if (boost::iequals(dataAddress, ADD_FLOWMIN))
					{
						sRecord.usState = devioValue << this->m_outFlowMin;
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
		void DecoderConnit_Pulse::MsgInit::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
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

			dataAddress = ADD_FLOWMAX;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_outFlowMax;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

			dataAddress = ADD_FLOWMIN;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.d = this->m_outFlowMin;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_DOUBLE;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);

		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_Pulse::MsgData::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_Pulse::MsgData::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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

		void DecoderConnit_Pulse::MsgData::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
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
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_Pulse::MsgEvent::updateCommonInfos(CommonInfos& commonInfos)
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
		void DecoderConnit_Pulse::MsgEvent::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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
					else if (boost::iequals(dataAddress, ADD_LEAK))
					{
						if (this->m_eventValue == 7)
						{
							sRecord.usState = devioValue << true;
							if (bAlarm) sRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;
						}
					}
					else if (boost::iequals(dataAddress, ADD_LEAKLEVEL))
					{
						sRecord.usState = devioValue << this->m_leakLevel;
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
		void DecoderConnit_Pulse::MsgEvent::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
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
			case 7:
				dataAddress = ADD_LEAK;
				dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				sRecord.sValue.b = TRUE;
				DevIOSetHistoricalRecord(historicalHandle, sRecord);
				break;
			}

			dataAddress = ADD_LEAKLEVEL;
			dataAddress.copy((PSTR)sRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			sRecord.sValue.us = this->m_leakLevel;
			sRecord.usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
			sRecord.usObjectType = DEVIO_DATA_USHORT;
			DevIOSetHistoricalRecord(historicalHandle, sRecord);
		}

		// Update des infos communues pour pouvoir envoyer dernière valeur en unsollicitedRead
		void DecoderConnit_Pulse::MsgConfig::updateCommonInfos(CommonInfos& commonInfos)
		{
			commonInfos.m_msgKind = m_commonInfos.m_msgKind;
			commonInfos.m_counterFrames = m_commonInfos.m_counterFrames;
			commonInfos.m_retryFlag = m_commonInfos.m_retryFlag;
			commonInfos.m_hasCountFrames = true;
			commonInfos.m_hasRetryFlag = true;
		}

		// Send Record for sollicited history
		void DecoderConnit_Pulse::MsgConfig::setRecord(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, HANDLE historicalHandle, bool bAlarm,time_t oldestRecord)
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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
		void DecoderConnit_Pulse::MsgConfig::SendUnsollData(std::string parameter, HANDLE historicalHandle, bool bAlarm)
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

		//Decoder le message
		void DecoderConnit_Pulse::MessageData::setSnr(double aSNR,unsigned long aTime)
		{	
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SNR = aSNR;
				this->m_msgList[aTime].get()->m_commonInfos.HasSNR = true;
				this->m_msgList[aTime].get()->m_commonInfos.SNRTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setRssi(double aRssiValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.RSSI = aRssiValue;
				this->m_msgList[aTime].get()->m_commonInfos.HasRSSI = true;
				this->m_msgList[aTime].get()->m_commonInfos.RSSITimestamp = (long) aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setDownlinkAllowed(std::string aDownlinkAllowedStr, unsigned long aTime)
		{
			if (this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowed = (aDownlinkAllowedStr == "true") ? true : false;
				this->m_msgList[aTime].get()->m_commonInfos.HasDownlinkAllowed = true;
				this->m_msgList[aTime].get()->m_commonInfos.DownlinkAllowedTimestamp = (long)aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setLinkQuality(IDecoder::LinkQuality aLnkQuality,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.LinkQuality = aLnkQuality;
				this->m_msgList[aTime].get()->m_commonInfos.hasLinkQuality = true;
				this->m_msgList[aTime].get()->m_commonInfos.LinkQualityTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setSeqNumber(unsigned int aSeqNumber,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumber = aSeqNumber;
				this->m_msgList[aTime].get()->m_commonInfos.hasSeqNumber = true;
				this->m_msgList[aTime].get()->m_commonInfos.SeqNumberTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setSignalLevel(BYTE aSignalLevel,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevel = aSignalLevel;
				this->m_msgList[aTime].get()->m_commonInfos.HasSignalLevel = true;
				this->m_msgList[aTime].get()->m_commonInfos.SignalLevelTimestamp = (long) aTime;
			}
		}
		void DecoderConnit_Pulse::MessageData::setFcnt(unsigned int aFcntValue,unsigned long aTime)
		{
			if(this->m_msgList.find(aTime) != this->m_msgList.end())
			{
				this->m_msgList[aTime].get()->m_commonInfos.fcnt = aFcntValue;
				this->m_msgList[aTime].get()->m_commonInfos.Hasfcnt = true;
				this->m_msgList[aTime].get()->m_commonInfos.fcntTimestamp = (long) aTime;
			}
		}
		bool DecoderConnit_Pulse::DecodeOneMessage(const std::string& type, const std::string& payload_cleartext, time_t& timestamp,CommonMsg& commonMsg)
		{
			Msg::Ptr msg;
			if (type == "uplink" && payload_cleartext.length() > 0 && timestamp)
			{
				//Data
				std::vector<byte> data = HexStringToBytes(payload_cleartext);

				if (data.size() > 0)
				{
					DecoderConnit_Pulse::MessageKind kind = (DecoderConnit_Pulse::MessageKind)((data[0] & 0xF0) >> 4);
					int counterFrames = (data[0] & 0x0E) >> 1;

					if (kind == DecoderConnit_Pulse::APP_INIT && data.size() >= 12 && m_msgConfig->m_hasValue)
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

						//Byte 10
						msgInit->m_outFlowMax = data[10];
						//Byte 11
						msgInit->m_outFlowMin = data[11];

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgInit->updateCommonInfos(m_commonInfos);
						msgInit->m_timeStamp = timestamp;
						msg = msgInit;
					}
					else if (kind == DecoderConnit_Pulse::APP_DATA && data.size() >= 12 && m_msgConfig->m_hasValue)
					{
						MsgData::Ptr msgData(new MsgData());
						msgData->m_isFirst = m_bFlagData;
						msgData->m_hasValue = true;
						time_t timeMesure = timestamp;
						msgData->m_commonInfos.m_msgKind = DecoderConnit_Pulse::APP_DATA;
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
					else if (kind == DecoderConnit_Pulse::APP_EVENT && data.size() >= 6 && m_msgConfig->m_hasValue)
					{
						MsgEvent::Ptr msgEvent(new MsgEvent());
						msgEvent->m_isFirst = m_bFlagEvent;
						msgEvent->m_hasValue = true;
						msgEvent->m_commonInfos.m_msgKind = DecoderConnit_Pulse::APP_EVENT;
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
						msgEvent->m_index = ((data[3] << 16) + (data[4] << 8) + data[5]) * getRealAccuracy(m_msgConfig->m_indexAcc);
						m_msgData.m_indexMap[timestamp] = msgEvent->m_index;
						//Byte 6
						msgEvent->m_leakLevel = data[6];

						while (m_msgData.m_msgList.find(timestamp) != m_msgData.m_msgList.end())
						{
							timestamp = timestamp - 1;
						}

						msgEvent->updateCommonInfos(m_commonInfos);
						msgEvent->m_timeStamp = timestamp;
						msg = msgEvent;
					}
					else if (kind == DecoderConnit_Pulse::APP_CONFIG && data.size() >= 8)
					{
						MsgConfig::Ptr msgConfig(new MsgConfig());
						msgConfig->m_isFirst = m_bFlagConfig;
						msgConfig->m_hasValue = true;
						msgConfig->m_commonInfos.m_msgKind = DecoderConnit_Pulse::APP_CONFIG;
						//Byte 0
						msgConfig->m_commonInfos.m_counterFrames = (data[0] & 0x0E) >> 1;
						msgConfig->m_commonInfos.m_retryFlag = (data[0] & 0x01) != 0;
						//Byte 1
						msgConfig->m_isAES = (data[1] & 0x80) != 0;
						msgConfig->m_speed = data[1] & 0x7F;

						//Byte 2
						msgConfig->m_periodDL = data[2];
						//Byte 3
						msgConfig->m_network = data[3];
						//Byte 4 -- 7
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
					else
					{
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeMessagePULSE for MSG(Payload:%s Time:%s) :: Kind of frame unknown or config message not received yet !!")% payload_cleartext % type;
					}
				}
			}
			if (!msg.get())
					return false;
			
			m_msgData.m_msgList[timestamp] = msg;
			
			return true;
		}
		bool DecoderConnit_Pulse::DecodeMessage(const json_spirit::mArray& dataArray)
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
		bool DecoderConnit_Pulse::SendUHisto()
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
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUHistoPulse:: Config message not received yet !!");
				return false;
			}
		}

		// Send Unsollicited History
		void  DecoderConnit_Pulse::SendUnsollData(std::string parameter)
		{
			if (m_msgConfig->m_hasValue)
			{
				std::set<std::string> flags;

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
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SendUnsollDataPulse:: Config message not received yet !!");
			}
		}

		//Send Sollicited History des compteurs
		void DecoderConnit_Pulse::sendHistoIndex()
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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
		void DecoderConnit_Pulse::sendUnsollIndex()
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
		bool DecoderConnit_Pulse::getMsgConfig(bool bConfigNotReceived)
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

				if ( DecodeTools::tokenizeItemAddress((PSZ)object.aucAddress, blocAddress, fullAddress, dataAddress, deviceId))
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
					m_msgConfig->m_indexAcc = 3;
				if(m_msgConfig->m_deltaAcc == 0)
				    m_msgConfig->m_deltaAcc = 3;
			}
			if(m_msgConfig->m_speed    == 0)
				m_msgConfig->m_speed    = 1;
			m_msgConfig->m_hasValue = true;
			return true;
		}

		double DecoderConnit_Pulse::getRealAccuracy(int accuracy)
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

		void DecoderConnit_Pulse::updateContextHistory()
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

		void DecoderConnit_Pulse::DataDiscovery(DevIO::kit::DiscoveredBloc &bloc,DevIO::kit::DiscoveredHistorical &histo,DevIO::kit::DiscoveredBloc &blocDownlink,bool isFr,bool &isblocDownlink,std::string Model,bool isPayLoad,std::string deviceID,bool OneDevice,std::string coeff,std::set<byte> Slaves)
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
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_FLOWMAX,		DEVIO_DATA_DOUBLE,	ADD_FLOWMAX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_FLOWMIN,		DEVIO_DATA_DOUBLE,	ADD_FLOWMIN, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTH,		DEVIO_DATA_BOOL,	ADD_TEMPINTH, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPINTL,		DEVIO_DATA_BOOL,	ADD_TEMPINTL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_EVENT,			DEVIO_DATA_USHORT,	ADD_EVENT, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_USERACTION,		DEVIO_DATA_BOOL,	ADD_USERACTION, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_LEAKLEVEL,		DEVIO_DATA_USHORT,	ADD_LEAKLEVEL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_LEAK,			DEVIO_DATA_BOOL,	ADD_LEAK, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ERROR,			DEVIO_DATA_USHORT,	ADD_ERROR, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_AES,			DEVIO_DATA_BOOL,	ADD_AES, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_SPEED,			DEVIO_DATA_USHORT,	ADD_SPEED, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_PERIODDL,		DEVIO_DATA_USHORT,	ADD_PERIODDL, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_NETWORK,		DEVIO_DATA_USHORT,	ADD_NETWORK, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ACCINDEX,		DEVIO_DATA_USHORT,	ADD_ACCINDEX, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_ACCDELTA,		DEVIO_DATA_USHORT,	ADD_ACCDELTA, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPLOW,		DEVIO_DATA_USHORT,	ADD_TEMPLOW, "",Model,deviceID, "","",OneDevice);
			DecodeTools::insertBlocData(m_interface,bloc,histo, ADD_TEMPHIGH,		DEVIO_DATA_USHORT,	ADD_TEMPHIGH, "",Model,deviceID, "","",OneDevice);
		}
	}
}