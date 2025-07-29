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

#ifndef _null_equipment_h_
#define _null_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "DevIoKitTime.h"
#include "EventChannel.h"


#include <queue>
#include <map>
#include <list>
#include <string>


using namespace std;

namespace DevIO { namespace IENull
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

		void processEvent(const EventChannel & event);
		void processEvent(const EventTimerEquipment & event);
	
		bool connected() const;
		void setConnected(bool connected, bool stop = true);

		bool disconnectionWaiting() const;
		void wantToStop();

		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

		void startTimer(unsigned long delay);
		void stopTimer();
		bool isRunning();

		void startAction(Action * pAction);
		bool isUnneeded() const;

		const EquipmentId id;

		

	private:
		void startNextAction();
			
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);


		bool m_connected;
		bool m_wantToStop;
		DevIOTimer m_timer;
		std::string m_equipmentParameters;
		ActionQueue m_actions;
		std::string m_address;
		
	};

} }

#endif // _trsiiie_equipment_h_
