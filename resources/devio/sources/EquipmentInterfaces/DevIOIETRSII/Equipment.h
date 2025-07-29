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

#ifndef _trsiiie_equipment_h_
#define _trsiiie_equipment_h_
#include "AdressTrsii.h"
#include "EquipmentId.h"
#include "Action.h"
#include "DevIoKitTime.h"
#include "EventChannel.h"
#include "EventRetry.h"
#include "Data.h"
#include <sstream>
#include <queue>
#include <map>
#include <list>
#include <string>

#include "CreateTrame.h"

using namespace std;

namespace DevIO { namespace TrsIIIE
{
	
	class Equipment
	{
	public:		
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef queue<Action::Ptr> ActionQueue;

		Equipment(const EquipmentId & aId, string separateur, string finTrame, bool checkSum, 
						 string requeteEmise, string requeteEnAttente);
		Equipment(const EquipmentId &);

		~Equipment();

		string getSeparateur()const;
		void setSeparateur(string sep){m_separateur=sep;}

		bool getCheckSum() const { return m_checkSum; }

		bool isCheckSum()const;
		void setCheckSum(bool ck){m_checkSum=ck;}

		void setFinTrame(string finTrame){m_finTrame=finTrame;}
		string getFinTrame()const;

		string getFinTrameEqu()const;

		string getRequeteE()const{return m_requeteEmise;}
		void setRequeteE(string req){m_requeteEmise=req;}

		string getRequeteEnAttente()const{return m_requeteEnAttente;}
		void setRequeteEnAttente(string req){m_requeteEnAttente=req;}

		string getTypeEquipement()const{return m_typeEquip;}
		void setTypeEquipement(string typeEquip){m_typeEquip=typeEquip;}

		std::string getUcTypeEquip() const {return m_ucTypeEquip;}
		void setUcTypeEquip(std::string typeEquip){m_ucTypeEquip=typeEquip;}

		std::string getVersion() const {return m_version;}
		void setVersion(std::string version){m_version=version;}

		string getCode()const{return m_code;}

		void updateEquipmentAddress(const std::string &address);

		const std::string & equipmentCallAddress() const;
		bool setEquipmentCallAddress(PUCHAR pszCallAddress);
		bool setEquipmentCallAddress(std::string const& callAddress) { return setEquipmentCallAddress((PUCHAR)callAddress.c_str()); }

		unsigned long equipmentControlFlag() const { return m_ulControlFlag; }
		void setEquipmentControlFlag(unsigned long aControlFlag) { m_ulControlFlag = aControlFlag; }
		

		unsigned short retryNumberMax() const
			{ return m_retryNumberMax; }

		ULONG timeout() const
			{ return m_timeout; }
		void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{ m_retryNumberMax = retry; m_timeout = timeout; }

		void processEvent(const EventChannel & event);
		void processEvent(const EventTimerEquipment & event);
		void processEvent(const EventRetry & event);

		bool connected() const;
		void setConnected(bool connected, bool stop = true);

		bool disconnectionWaiting() const;
		void wantToStop();
		void setWantToStopOrStopped( bool wantToStop) { m_testStop = wantToStop ;}
		bool getWantToStopOrStopped () const { return m_testStop; }

		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(PUCHAR pszEquipmentParameters, PUCHAR pszEquipmentPassword);

		void startTimer(unsigned long delay);
		void stopTimer();
		bool isRunning();

		bool retry();
		void resetRetry() { m_retry = 0; }
		void retry( const EventChannel & event );

		void startAction(Action * pAction);
		bool isUnneeded() const;

		bool codeEIsInList(std::string code);

		const EquipmentId id;
		EquipmentId newId;
		CreateTrame m_createTrame;

		bool getSetTime() const { return m_setTime;}
		bool getFastConnect() const { return m_fastConnect; }
		bool isAlarmHistoryBool() const { return m_bAlarmHistoryBool;}
		void resetNbreRessource(unsigned short a) { m_nbrRessource=a;}

		unsigned short getNbreRessource() const { return m_nbrRessource;} 
		unsigned short getAddressInfoMax() const{return m_addressInfoMax; }
		unsigned short getAdressInfoMin()const {return m_addressInfoMin; }
		unsigned short getNombreTrace() const  {return m_nombreTrace;}
		unsigned short getDirectionNumber() const {return m_directionNumber;}
		std::string getAckJ() const { return m_AckJ; }
		unsigned short getNbrNextTrace() const {return m_nbrNextTrace;}
		bool yearWithCentury() const { return m_yearWithCentury; }
		void setYearWithCentury(bool bAAAA) { m_yearWithCentury = bAAAA; }
		time_t getEqTime() const { return m_ulTime; }
		void setEqTime(time_t ulTime) { m_ulTime = ulTime; }
		static std::string printTrame(std::string &trame);

		void setMaxAddress(short nbtr) {
			if (m_typeEquip == EQU_DOMINNO)
			{
				m_nbrRessource = 1;
				m_addressInfoMax = 255;
				m_addressInfoMin = 0;
				m_nbrNextTrace = nbtr == 0 ? 1 : nbtr;
			}
			else if (m_typeEquip == EQU_CLIP)
			{
				m_addressInfoMax = 254;
				m_addressInfoMin = 0;
				m_nombreTrace = 80;
				m_nbrNextTrace = nbtr == 0 ? 10 : nbtr;
			}
			else if (m_typeEquip == EQU_FORCE)
			{
				m_addressInfoMax = 127;
				m_addressInfoMin = 0;
				m_nombreTrace = 26;
				m_nbrNextTrace = nbtr == 0 ? 1 : nbtr;
			}
			else if (m_typeEquip == EQU_EASY)
			{
				m_addressInfoMax = 999;
				m_addressInfoMin = 0;
				m_nombreTrace = 999;
				m_nbrNextTrace = nbtr == 0 ? 1 : nbtr;
			}
		}
		void setMaxAddressNano()
		{
			m_addressInfoMax=39;
			m_addressInfoMin=0;
			m_nombreTrace=12;
			m_nbrNextTrace = 1;
		}

		bool renamed() const { return m_renamed; }
		void renameTo(const EquipmentId& id);
		void renameOk();

		bool hasActions() const { return !m_actions.empty(); }

		void keepAlive(bool start);
		void resetKeepAlive() { m_keepAliveCounter = 0; }
		USHORT incrementKeepAlive() { return m_keepAliveCounter += 1; }
		USHORT keepAliveCounter() const { return m_keepAliveCounter; }

	private:
		void startNextAction();
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);

		bool m_checkSum;
		bool m_setTime;
		bool m_fastConnect;
		bool m_ihdc;
		bool m_bAlarmHistoryBool;
		bool m_connected;
		bool m_wantToStop;
		bool m_testStop;
		string m_separateur;
		string m_finTrame;
		string m_finTrameEqu;
		string m_requeteEmise;
		string m_requeteEnAttente;
		string m_typeEquip;
		std::string m_ucTypeEquip;
		std::string m_version;
		std::string m_equipmentParameters;
		std::string m_trame;
		std::string m_code;
		std::string m_address;
		std::string m_equipmentCallAddress;
		unsigned long m_ulControlFlag;
		bool m_renamed;
		ULONG m_timeout;
		unsigned short m_retry;
		unsigned short m_retryNumberMax;
		unsigned short m_nbrRessource;
		unsigned short m_addressInfoMax;
		unsigned short m_addressInfoMin;
		unsigned short m_nombreTrace;
		unsigned short m_nbrNextTrace;
		unsigned short m_directionNumber;
		unsigned short m_keepAliveCounter;
		std::string m_AckJ;
		time_t m_ulTime; // heure du transmetteur obtenue avec D?
		bool  m_yearWithCentury;	//année sur 4 caractère.
		DevIOTimer m_timer;
		DevIOTimer m_timerConnect;	
		ActionQueue m_actions;
		
	};

} }

#endif // _trsiiie_equipment_h_
