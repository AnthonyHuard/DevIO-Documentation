//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _IESMS_equipment_h
#define _IESMS_equipment_h

#include "EquipmentId.h"
#include "Action.h"
#include "DevIoKitTime.h"
#include "EventChannel.h"
#include <sstream>
#include <queue>
#include <map>
#include <list>
#include <string>


#define EQU_XILOG_1F	"XILOG+1F"
#define EQU_XILOG_1P	"XILOG+1P"
#define EQU_XILOG_2		"XILOG+2"
#define EQU_XILOG_2I	"XILOG+2I"
#define EQU_XILOG_3I	"XILOG+3I"
#define EQU_XILOG_9		"XILOG+9"


using namespace std;

namespace DevIO { namespace IESMS
{
	
	class Equipment
	{
	public:		
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef queue<Action::Ptr> ActionQueue;

		Equipment(const EquipmentId &,string,string,bool,string,string,string);
		Equipment(const EquipmentId &);

		~Equipment();

		void setEquipmentAdress( PUCHAR  pszAddress );
		std::string getAddress()const{ return m_address;}

		const std::string & equipmentCallAddress() const;
		bool setEquipmentCallAddress(PUCHAR pszCallAddress);

		std::string		getTypeEquipXilog() const {return m_typeEquipXilog ;}
		void setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

		USHORT retryNumberMax() const
			{ return m_retryNumberMax; }
		ULONG timeout() const
			{ return m_timeout; }
		void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{ m_retryNumberMax = retry; m_timeout = timeout; }

		void processEvent(const EventChannel & event);
		void processEvent(const EventTimerEquipment & event);

		bool isGoodParameterXilog() const { return m_goodParameterXilog; }

		bool connected() const;
		void setConnected(bool connected, bool stop = true);

		bool disconnectionWaiting() const;
		void wantToStop();

		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

		unsigned short getNumberDigitalChannel() const
			{ return m_numberDigitalChannel;}
		unsigned short getNumberAnalogChannel() const
			{ return m_numberAnalogChannel;}

		bool isRunning();

		void startAction(Action * pAction);
		bool isUnneeded() const;

		bool codeEIsInList(std::string code);

		const EquipmentId id;

		void timerBegining(const DevIOTimerEvent & event);
		void timerWaitSms(const DevIOTimerEvent & event);
		void timerResetCounter(const DevIOTimerEvent & event);
		void startTimerBegininig(unsigned long delay);
		void startTimerWaitSms(unsigned long delay);
		void startTimerResetCounter(unsigned long delay);
		void stopTimer();
		
		

	private:
		void startNextAction();
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);

		
		bool m_ihdc;
		bool m_connected;
		bool m_wantToStop;
		bool m_goodParameterXilog;
		DevIOTimer m_timer;
		std::string m_equipmentParameters;
		ActionQueue m_actions;
		std::string m_address;
		std::string m_equipmentCallAddress;
		std::string m_typeEquipXilog;
		USHORT m_retryNumberMax;
		ULONG m_timeout;
		unsigned short m_numberDigitalChannel;
		unsigned short m_numberAnalogChannel;

		DevIOTimer m_timerBegining;
		DevIOTimer m_timerWaitSms;
		DevIOTimer m_timerResetCounter;

	};


} }

#endif
