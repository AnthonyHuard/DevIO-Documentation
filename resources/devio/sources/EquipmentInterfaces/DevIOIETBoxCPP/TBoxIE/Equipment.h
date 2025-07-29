//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _TBoxie_Equipment_h_
#define _TBoxie_Equipment_h_
#include "DevIoKitMemory.h"

#include "TBoxIE/EquipmentId.h"
#include "TBoxIE/Action.h"
#include "TComm.h"
#include <set>

#define MAX_CHAR_USER_NAME 8;


#include <queue>

namespace DevIO { namespace TBoxIE
{

	class EventEndFunction;
	class EventTCommDownloadDB2MSec;
	class EventTCommDownloadAlerts;
	class EventTCommReadMultipleAlerts;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

			void startAction(Action * pAction);
			bool isUnneeded() const;

			void processEvent(const EventEndFunction & event);
			void processEvent(const EventTCommDownloadDB2MSec & event);
			void processEvent(const EventTCommDownloadAlerts & event);
			void processEvent(const EventTCommReadMultipleAlerts & event);

			void traceTboxINFO();

			const EquipmentId id;
			TCOMMINFOEX TboxINFO;
			BOOL bPSTN;
			std::string strUserName;
			USHORT nPassword;
			int nStation;

			//Slave Modbus
			std::string EqAddWhenSlave;
			std::set <DEVIO_SRV_READ> m_UnsollDatas;
			void sendUnsollData(DEVIO_SRV_READ aUnsollData);
			std::string m_UnsollBuffer;

		private:
			
			void startNextAction();

			bool m_connected;
			std::string m_equipmentParameters;
		

			ActionQueue m_actions;
	};

} }

#endif // _TBoxie_Equipment_h_
