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

#ifndef _lacbusie_ActionIncomingCallLacbus_h_
#define _lacbusie_ActionIncomingCallLacbus_h_

#include "Action.h"
#include "UIParser.h"
#include "DevIoKitAutoRequest.h"
#include "ActionSendUI_F.h"

#include <boost/scoped_ptr.hpp>

namespace DevIO { namespace LacbusIE
{
	class ActionIncomingCallLacbus : public Action
	{
		public:
			enum {
				CONTROL_TABLE_ADDRESS = 6000,
				CONTROL_TABLE_ADDRESS_ACK = 6100,
				CONTROL_TABLE_WORD_LENGTH = 8,
				CONTROL_TABLE_BYTE_LENGTH = 16,
				SERVICES_SUPPORTED = 1,
				SERVICES_ADDRESS = 850,
				SERVICES_WORD_LENGTH = 9,
				SERVICES_BYTE_LENGTH = 18,
				PROTOCOL_VERSION = 0
			};

			ActionIncomingCallLacbus(Equipment & equipment, ULONG s);
			~ActionIncomingCallLacbus();

			static const char *UnknownAddress;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);
			virtual Result processEvent(const EventTimerEquipment & event);

			Result processIncomingUI( ModbusSender &mRecv );
			void processUI_V( USHORT modbusAddress, UIParser::BlockList &blocks, bool callback );
			Result processRequest( ModbusSender &mRecv );
			void setupHistoricalRequest();
			void sendHistoricalRecord(bool analog, bool output, USHORT number, DevIOTime time, double value) const;
			USHORT connectModbus();

			void sendAck( ModbusSender &mRecv, BYTE error, USHORT address = 0, USHORT length = 0 );

			boost::scoped_ptr<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			boost::scoped_ptr<UIParser> m_uiParser;

			std::string m_equipmentAddress;
			HANDLE m_historicalHandle;
			bool m_signaled;
			bool m_callback;
			ULONG m_connectSocket;

			ActionSendUI_F::Ptr m_actionSendUI_F;
	};

} }

#endif // _lacbusie_ActionIncomingCallSofbus_h_
