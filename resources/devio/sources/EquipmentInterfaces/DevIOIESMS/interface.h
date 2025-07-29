//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IESMS_interface_h_
#define _IESMS_interface_h_

#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOKitParameter.h"
#include "DevIOKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "Error.h"
#include "EventManager.h"
#include "DevIoKitTime.h"
#include "Equipments.h"

#ifndef SMS_XILOG
	#include "sms.h"
	#include "smsIjinus.h"
	#include "EventTimerInterface.h"
#endif

#include <string>
#include <map>

#define BEGIN_END_CONTER 245 // num sms
#define NUM_MAX 10 // num sms
#define MAX_NUMSMS 255
#define NBR_SEC_DAY 86400 //secondes
#define DEFAULT_TIMER_BEGINNING 300000 //temps d'attente de tous les Sms au début ( cas de la premiére réception bcp de Sms sont envoyés en méme temps)
#define DEFAULT_TIMER_END_COUNTER 300000 //temps d'attente des Sms de (J-1) avant de remettre le compteur a zéro (cas IJINUS)

#define PATH_FILE_SAVE_SMS "\\savedSMS.txt"
#define PATH_FILE_BACKUP_SAVE_SMS "\\savedSMS.txt.bak"

#define TAG_SMS_SAVED		"IS PENDING"
#define TAG_SMS_DELETED		"IS DELETED AND CANT BE SENT"
#define TAG_SMS_SEND		"IS READY TO BE SENT"
#define TAG_SMS_LATE		"IS LATE SMS READY TO BE SENT"

namespace DevIO { namespace IESMS {

/// @brief Représente l'interface
#ifndef SMS_XILOG

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorStructFile )

	struct Data 
	{
		time_t time;
		USHORT usType;
		std::string address;
		_DEVIO_VALUE val;
	};

	typedef std::map< unsigned short, std::vector<Data> > HLVMap;

	class infosSMS
	{
		public:
			std::string callAdress; //0 champ
			std::string numSite; // 1 champ 
			std::string numSMS; // 2 champ
			std::string timeReceive; // 3 champ
			std::string smsPdu; // 4 champ
		
	};typedef std::auto_ptr<infosSMS> infosSMSPtr;
	//**************************************************

	class Interface;

	class waitSMS
	{
		public:
			waitSMS() : m_nextSms(256), m_timeLastSms(0), m_firstReceive(true){}
			//**************
			void reset()
			{
				m_nextSms =1;
				m_firstReceive = false;
			}
			//*******************************************************
			bool rechercheSms(std::string numSms, bool sendLateSms)
			{
				for(size_t i=0; i<m_infosSms.size(); ++i)
				{
					if(numSms == m_infosSms[i].numSMS)
					{
						traceSms(TAG_SMS_SEND, m_infosSms[i].numSMS, m_infosSms[i].smsPdu, m_infosSms[i].numSite);
						std::string strPdu;
						BaseSmsPtr msgSms;
						const char *c = m_infosSms[i].smsPdu.c_str();
						unsigned int x;

						while(*c != 0) 
						{
							sscanf(c, "%2X", &x);
							strPdu += x;
							c += 2;
						}
						try
						{
							PduIterator pdu( strPdu ), pduTmp( strPdu);
							int version, constructeur;
							pduTmp.get(version, 4);

							switch (version)
							{
							case 0:
								break;
							case 1:
							case 2:
							case 3:
								pduTmp.decal(6);
								break;
							default:
								throw ErrorType("EventChannel::getConstructeur. Erreur de version %i ") %version; 
								break;
							}

							pduTmp.get(constructeur, 4);
							if (constructeur == IJINUS)
							{
								msgSms = BaseSmsPtr( new smsIjinus() );
							}
							else
							{
								msgSms = BaseSmsPtr( new sms() );
							}
							msgSms->decodePdu( pdu );
							msgSms->unsolicitedSend( m_infosSms[i].callAdress );
							m_timeLastSms = atol( m_infosSms[i].timeReceive.c_str() );
							USHORT numSMS = atoi(numSms.c_str());
							supprimSmsV1(numSms);

							if( !sendLateSms )
								supprimSmsV3(numSMS);

							return true;
						}
						catch( ErrorEndOfPdu &e )
						{
							supprimSmsV1(numSms);
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
							return true;
						}
						catch( ErrorType &e)
						{
							supprimSmsV1(numSms);
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
							return true;
						}
						catch( ErrorUnsupported &e )
						{
							supprimSmsV1(numSms);
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
							return true;
						}
						catch( ... )
						{
							supprimSmsV1(numSms);
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "EventChannel::process: Erreur !!");
							return true;
						}
					}
				}
				return false;
			}
			//*********************
			void sendLateSms(USHORT numSMS)
			{
				for(size_t i=0; i<m_infosSms.size(); ++i)
				{
					USHORT numSmsTmp = atoi(m_infosSms[i].numSMS.c_str());
					
					if(numSMS >= numSmsTmp)
					{
						if( ! rechercheSms(m_infosSms[i].numSMS, true))
						{
							traceSms(TAG_SMS_LATE, m_infosSms[i].numSMS, m_infosSms[i].smsPdu, m_infosSms[i].numSite);
							m_infosSms.erase(m_infosSms.begin()+i);
						}
					}
				}
			}
			//***********************************
			void supprimSmsV1(std::string numSms)
			{
				std::vector<infosSMS> infosSmsToKeep;
				for(size_t i=0; i<m_infosSms.size(); ++i)
				{	
					if(numSms != m_infosSms[i].numSMS)
					{
						infosSmsToKeep.push_back(m_infosSms[i]);
					}
				}
				m_infosSms = infosSmsToKeep;
			}
			//****************************
			void supprimSmsV3(USHORT numSmsAttendu)
			{
				std::vector<infosSMS> infosSmsToKeep;
				for(size_t i=0; i<m_infosSms.size(); ++i)
				{
					USHORT numSMS = atoi(m_infosSms[i].numSMS.c_str());

					if ( !( ((numSmsAttendu > BEGIN_END_CONTER ) && (numSMS > NUM_MAX && numSMS <= BEGIN_END_CONTER)) 
							|| ((numSmsAttendu <= BEGIN_END_CONTER && numSmsAttendu > NUM_MAX  ) && (numSmsAttendu > numSMS))
							|| ((numSmsAttendu <= NUM_MAX ) && (numSmsAttendu > numSMS && numSMS > BEGIN_END_CONTER)) ))
					{
						infosSmsToKeep.push_back(m_infosSms[i]);
					}
					else
					{
						traceSms(TAG_SMS_DELETED, m_infosSms[i].numSMS, m_infosSms[i].smsPdu, m_infosSms[i].numSite);
					}
				}
				m_infosSms = infosSmsToKeep;

			}
		
			//**********************************
			void setSmsAttente(unsigned short smsNum)
			{
				m_nextSms = smsNum;
			}
			//***************************************
			void setTimeLastSms(time_t& time)
			{
				 m_timeLastSms = time;
			}
			//**************************************
			void addSms(infosSMS sms)
			{
				for(size_t i=0; i<m_infosSms.size(); ++i)
				{
					if( sms.numSMS == m_infosSms[i].numSMS )
						return;
				}
				m_infosSms.push_back(sms);
			}
			//********************************
			unsigned short getFirstSmsToSend()
			{
				m_firstReceive = false;
				unsigned short numSms=1;

				if(m_infosSms.size() != 0)
				{
					numSms = atoi(m_infosSms[0].numSMS.c_str());
					for(size_t i=0; i < m_infosSms.size(); ++i)
					{
						if( atoi(m_infosSms[i].numSMS.c_str()) < numSms )
							numSms = atoi(m_infosSms[i].numSMS.c_str());
					}
				}
				
				return numSms;
			}

			std::vector<infosSMS> getListSms() const { return m_infosSms;}
			time_t getTimeLastSms() const {return  m_timeLastSms;}
			unsigned short getNextSms() const {return m_nextSms;}
			bool getFirstReceive() const { return m_firstReceive; }
			void setFirstReceive( bool bFirst ) { m_firstReceive = bFirst; }

			//*********************************
			waitSMS& operator+=(unsigned short const &numSms)
			{
				m_nextSms += numSms;
				if( m_nextSms > MAX_NUMSMS)
				{
					m_nextSms = m_nextSms%MAX_NUMSMS;
				}
				return *this;
			}
			void traceSms(std::string Tag, std::string &numSMS, std::string &smsPdu, std::string &numSite)
			{
				if( Tag == TAG_SMS_SAVED )
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n SMS Number : %s , <<%s>> in  Equipment :(%s)\n SMS == (%s) ") %numSMS  %Tag %numSite %smsPdu ;
				}
				else if( Tag == TAG_SMS_DELETED)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n SMS Number : %s , <<%s>> in  Equipment :(%s)\n SMS == (%s)") %numSMS  %Tag %numSite %smsPdu;
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n SMS Number : %s , <<%s>> in  Equipment :(%s)\n SMS == (%s)") %numSMS  %Tag %numSite %smsPdu;
				}
			}

		private:
			std::vector<infosSMS> m_infosSms;
			unsigned short m_nextSms;
			time_t m_timeLastSms;
			bool m_firstReceive;
	};
	#endif
//***********************************************************************************
	class Interface
	{
		public:
			
		Interface();

		/// @brief Fonction principale appelée par ::main
		VOID main(INT Argc, CHAR *Argv[]);

		static Interface & global()
			{ return *pInterface; }

		const std::string & serverName() const
			{ return m_szServerName; }

		const std::string & internalName() const
			{ return m_szInternalName; }

		const std::string & binPath() const
			{ return m_binPath; }

		const std::string & dataBasePath() const
			{ return m_dataBasePath; }

		const BOOL & isIHDC() const
			{ return m_bIHDC; }

		ULONG defaultTimeout() const
			{ return m_defaultTimeout; }

		USHORT defaultMaxRetry() const
		{ return m_defaultMaxRetry; }

		BOOL isSetTimeToWait() const
		{ return m_bTimeToWaitSms; }

		BOOL isSetSendLateSms() const
		{ return m_bSendLateSms; }

		BOOL oldSummary() const
		{ return m_oldSummary; }

		
		BOOL histoLastValue() const
		{ return m_hlv; }

		ULONG getTimeToWait() const
		{ return m_timeToWaitSms*1000; }

		enum Parameters
		{
			ParamIeServer,					///< Nom du serveur Devio
			ParamIeName,					///< Nom de l'IE
			ParamIeHandle,					///< Handle de l'IE
			ParamIeNumber,					///< Numéro de l'IE
			ParamIeLog,						///< Indicateur de journalisation
			ParamIeItemHistoricalDataCreate,	///< Flag de création bloc histo
			ParamIeTimeToWait,
			ParamIeSendLateSms,
			ParamIeOldSummary,
			ParamIeHistLastValue,
			ParamEqType, //Type équipement pour autodécouverte Xilog
			ParamLast
		};

		void timerTimeout(const DevIOTimerEvent & event);
		void startTimer(unsigned long delay);
		void stopTimer();

		size_t calculNbrLine();

		DevIOParameters parameters;					///< Liste des paramètres formels

		volatile EventManager eventManager;

		void tokenize( std::vector<std::string> &output, std::string line, std::string & delim );
		ULONG getLocalTime(time_t timeT);

		static PCSTR m_szVersion;							///< Version de l'IE

		class InitError {};

		Equipments equipments;

#ifndef SMS_XILOG
		typedef std::map<std::string, waitSMS> MapWaitSms;
		void readFileSavedSMS(std::string fileName);
		void writeFileSavedSMS(std::string nameFile);
		void rechercheNextSms(std::map<std::string, waitSMS> &waitSmsMap);
        std::string readFirstLineFileSavedSMS(std::string fileName);
		void setWaitingSMS(MapWaitSms smsWait)
		{
			m_waitingSMS.clear();
			m_waitingSMS = smsWait;
		}

		MapWaitSms getWaitingSMS() const {return m_waitingSMS;}	

		bool AddOrUpdateToHistoMap(unsigned short numSite, Data &data)
		{
			HLVMap::iterator it;
			it = m_hlvMap.find(numSite);

			if( it != m_hlvMap.end() )
			{
				bool foundData = false;
				std::vector<Data> vData = (*it).second;

				for(size_t i=0; i<(*it).second.size(); i++ )
				{
					if( (*it).second[i].address == data.address ) 
					{
						foundData = true;

						if( (*it).second[i].time < data.time )
						{
							(*it).second[i] = data;
							return true;
						}
					}
				}

				if( !foundData )
				{
					(*it).second.push_back(data);
					return true;
				}
			}
			else
			{
				std::vector<Data> vData;
				vData.push_back(data);
				m_hlvMap[numSite] = vData;
				return true;
			}

			return false;
		}

		bool getDataFromHistoMap(unsigned short numSite, std::vector<Data> &vData)
		{
			HLVMap::iterator it;
			it = m_hlvMap.find(numSite);

			if( it != m_hlvMap.end() )
			{
				vData = (*it).second;
				return true;
			}

			return false;
		}
#endif
	private:

		VOID setupBinPath();
		VOID setup( DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest );
		void connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
		DWORD channelProcessing(LPVOID unused);
		volatile DevIO::kit::Thread m_channelProcessingThread;
		volatile bool m_stopChannelProcessing;
		static DevIOParameterDescription m_parametersDescription[];
		static Interface * pInterface;		///< Objet statique principal

		std::string m_szServerName;
		std::string m_szInternalName;
		std::string m_binPath;
		std::string m_dataBasePath;
		USHORT m_usNumber;
		USHORT m_timeToWaitSms;
		USHORT m_defaultMaxRetry;
		BOOL m_bLog;
		BOOL m_bIHDC;
		BOOL m_bSendLateSms;
		LONG m_startRecordTime;
		ULONG m_defaultTimeout;
		BOOL m_bTimeToWaitSms;
		BOOL m_oldSummary;
		BOOL m_hlv;
		std::auto_ptr<DevIOTimer> m_timer;

		#ifndef SMS_XILOG	
		HLVMap  m_hlvMap;
		MapWaitSms m_waitingSMS;
		#endif

		class Initializer
		{
			public:
				Initializer(const std::string & szInternalName, const std::string & szServerName);
				~Initializer();
		};
};

}}

#endif
