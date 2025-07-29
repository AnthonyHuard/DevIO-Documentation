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

#ifndef _focas_Equipment_h_
#define _focas_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include <DevIoKitTime.h>
#include <DevIoKitMutex.h>

#include <map>
#include <set>
#include <vector>

namespace DevIO { namespace Focas
{

	class EventTimerEquipment;
	class EventFocas;
	class EventReadWriteData;
	class EventWindowsMessage;
	class ActionConnect;
	class ActionDisconnect;
	class ActionFocas;

	class Equipment
	{
		public:

			class IdManager 
			{
			public:
				IdManager( short m ) : m_maxId(m) { m_freeIds.insert(Interval(1, m)); }

				short allocateId();
				short freeId(short id);

				class Interval {
				public:
					Interval() : m_lower(0), m_upper(0) {}
					Interval(short l) : m_lower(l), m_upper(l+1) {}
					Interval(short l, short u) : m_lower(l), m_upper(u) {}

					bool operator<(const Interval& rhs) const { return m_lower < rhs.m_lower && m_upper <= rhs.m_lower; }

					short lower() const { return m_lower; }
					short upper() const { return m_upper; }


				private:
					short m_lower;
					short m_upper;

				friend std::ostream & operator<<(std::ostream & os, const Interval & rhs);
				};

			private:
				typedef std::set<Interval> IntervalSet;
				IntervalSet m_freeIds;

				short m_maxId;

			friend std::ostream & operator<<(std::ostream & os, const IdManager & rhs);
			};


			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::map<long, Action::Ptr> ActionMap;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected, bool stop = true);
			void connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			bool disconnectionWaiting() const;
			void wantToStop();


			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			const std::string & equipmentCallAddress() const;
			bool setEquipmentCallAddress(PUCHAR pszCallAddress);

			void updateEquipmentAddress( const std::string &address );

			void setStatus( USHORT s );

			void startAction(ActionConnect * pAction);
			void startAction(ActionDisconnect * pAction);
			void startAction(ActionFocas * pAction);
			bool isUnneeded() const;

			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventFocas & event);
			void processEvent(const EventReadWriteData & event);
			bool processUnsolicited(const EventWindowsMessage & event);

			bool incomingConnection() const { return m_incomingConnection; }
			void incomingConnection( bool );

			const std::string& hostName() const { return m_hostName; }
			unsigned short port() const { return m_port; }
			unsigned long timeout() const { return m_timeout; }

			unsigned short getHandle() const { return m_handle; }
			unsigned short getBill() const { return m_bill; }
			void setHandles(unsigned short h, short b) { m_handle = h; m_bill = b; }

			bool binaryMacroType() const { return m_binaryMacroType; }
			void binaryMacroType(bool t) { m_binaryMacroType = t; }

			short axisCount() const { return m_axisCount; }
			void axisCount(short c) { m_axisCount = c; }

			short controlledAxisCount() const { return m_controlledAxisCount; }
			void controlledAxisCount(short c) { m_controlledAxisCount = c; }

			short spindleCount() const { return m_maxSpindle; }
			void spindleCount(short c) { m_maxSpindle = c; }

			short controlledSpindleCount() const { return m_controlledSpindle; }
			void controlledSpindleCount(short c) { m_controlledSpindle = c; }

			unsigned short cncType() const { return m_cncType; }
			void cncType(short t) { m_cncType = t; }

			bool iseries() const { return m_iseries; }
			void iseries(bool i) { m_iseries = i; }

			char model() const { return m_model; }
			void model(char m) { m_model = m; }

			DWORD getThreadAffinity() const { return m_threadAffinity; }
			void setThreadAffinity(DWORD a) { m_threadAffinity = a; }

			const EquipmentId id;

			static void tokenize( std::vector<std::string> &output, std::string input, char delim );
			static std::string join( const std::vector<std::string>::const_iterator &begin, const std::vector<std::string>::const_iterator &end, std::string delim );

			bool unsolicited() const { return m_unsolicited; }
			short allocateId();
			void freeId();

		private:
			typedef ActionMap::iterator ActionIterator;
			typedef std::pair<ActionIterator, bool> ActionInsertResult;

			void timerConnect(const DevIOTimerEvent & event);
			void doStartActionDisconnect();
			void startAllPendingActions();

			bool m_connected;
			bool m_incomingConnection;
			bool m_wantToStop;
			bool m_unsolicited;
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			DevIOTimer m_timerConnect;

			std::string m_hostName;
			unsigned short m_port;
			unsigned long m_timeout;
			unsigned short m_handle;
			short m_bill;
			DWORD m_threadAffinity;
			short m_messageId;
			bool m_binaryMacroType;
			short m_axisCount;
			short m_controlledAxisCount;  
			short m_maxSpindle;
			short m_controlledSpindle;
			unsigned short m_cncType;
			bool m_iseries;
			char m_model;
			USHORT m_status;

			ActionMap m_actions;
			Action::Ptr m_actionConnect;
			Action::Ptr m_actionDisconnect;

			template<class Evt>
			void processEventForConnectAction(const Evt &event)
			{
				try
				{
					Action::Result result = m_actionConnect->processEvent( event );
					if ( result == Action::StillActive )
					{
						return;
					}

					m_actionConnect->traceEnd( result );
				}
				catch ( ServNT::Error & e )
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
						% id
						% e;

					// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
					m_actionConnect->cleanAction();
				}

				m_actionConnect.reset();

				startAllPendingActions();
			}

			static IdManager m_idManager;
	};

} }

#endif // _focas_Equipment_h_
