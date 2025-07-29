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

#ifndef _opcclient_equipment_h_
#define _opcclient_equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "DevIoKitTime.h"
#include "OverLoad.h"

#include <queue>
#include <map>
#include <list>
#include <string>
#include <set>
#include <boost/weak_ptr.hpp>

#define DEFAULT_EQUIP_ID		"##"

using namespace std;

namespace DevIO { namespace IEOpcClient
{
	typedef SOCmnList<Group> pGroupList;
	class EventUnsollicitedRead;

	class Equipment
	{
	public:		
		typedef DevIOSharedPtr<Equipment> Ptr;
		typedef queue<Action::Ptr> ActionQueue;

		Equipment(const EquipmentId &);

		~Equipment();

		void setEquipmentAdress( PUCHAR  pszAddress );
		std::string getFullAddress() const{ return m_address;}

		std::string getAddress() const
		{ 
			size_t found =  m_address.find(DEFAULT_EQUIP_ID);

			if( found != std::string::npos )
				return m_address.substr( 0, found );

			return m_address;
		}

		void processEvent(const EventTimerEquipment & event);
		void processEvent(EventUnsollicitedRead & event);

		bool serverConnected();	
		bool connected();
		void setConnected(bool connected, bool stop = true);

		void cancelAllActions();

		bool disconnectionWaiting() const;
		void wantToStop(bool bWantToStop);

		const std::string & equipmentParameters() const;
		bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

		void startTimer(unsigned long delay);
		void stopTimer();
		bool isRunning();

		void startAction(Action * pAction);
		bool isUnneeded() const;

		pGroupList& getGroupObject() { return m_vGroup; }

		void addGroup(SOCmnPointer<Group>& pGroup)
			{ m_vGroup.add(pGroup); }

		void setAllGroups(pGroupList vGroup)
			{ m_vGroup = vGroup; }

		void setBranchEquip(SOCmnPointer<SOCltBrowseObject>& pObject )
		{ m_branchEquipment = pObject; }

		SOCmnPointer<SOCltBrowseObject>& getBranchEquip() { return m_branchEquipment; }

		const EquipmentId id;

		void eraseAllGroups();
		void disconnectAllGroups();

		typedef boost::shared_ptr<DEVIO_SRV_READ> ReadRequestPtr;
		typedef std::set<USHORT> DataPresence;
		struct BlocDesc {
			USHORT totalNumberOfData;
			ULONG totalAdditionalLength;
		};
		typedef boost::shared_ptr<BlocDesc> BlocDescPtr;
		typedef boost::weak_ptr<BlocDesc> BlocDescWeakPtr;
		struct Bloc {
			BlocDescWeakPtr blocDesc;
			ReadRequestPtr request;
			ULONG currentAdditionalLength;
			DataPresence presence;
		};
		typedef boost::shared_ptr<Bloc> BlocPtr;
		typedef std::vector<BlocDescPtr> BlocDescList;
		typedef std::map<size_t, BlocPtr> BlocList;
		typedef std::map<EquipmentId, BlocList> AllBlocList;

		size_t registerBloc(PDEVIO_SRV_READ readRequest);
		static void getAllBlocList(AllBlocList& newList);
		static bool sendBloc(BlocPtr bloc);
		static bool setObjectValue(DEVIO_SRV_OBJECT& object, EventUnsollicitedRead & evnt, PCHAR requestTail, ULONG& currentAdditionalLength);

	private:
		void startNextAction();	
		void timerTimeout(const DevIOTimerEvent & event);
		void timerConnect(const DevIOTimerEvent & event);


		bool m_connected;
		bool m_wantToStop;
		DevIOTimer m_timer;
		std::string m_equipmentParameters;
		std::string m_address;
		ActionQueue m_actions;
		pGroupList m_vGroup;
		SOCmnPointer<SOCltBrowseObject> m_branchEquipment;

		BlocDescList m_blocList;
		DevIOMutex m_blocListMutex;

		static AllBlocList m_allBlocList;
		static DevIOMutex m_allBlocListMutex;
	};

} }

#endif
