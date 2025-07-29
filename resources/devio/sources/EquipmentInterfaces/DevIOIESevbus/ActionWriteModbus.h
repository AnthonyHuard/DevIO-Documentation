//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#ifndef _SevbusIE_ActionWriteModbus_h_
#define _SevbusIE_ActionWriteModbus_h_

#include "Action.h"
#include "UIParser.h"
#include "ModbusSender.h"

namespace DevIO { namespace SevbusIE
{

	class ActionWriteModbus : public Action
	{
		public:
			ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, bool d);
			ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, USHORT d);
			ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, ULONG d);
			ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, float d);
			ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, const std::string& d);
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);
			virtual Result onError( ModbusSender &mRecv ) { m_status = DEVIO_NO_OK; return Failed; }

			USHORT m_status;

			ModbusSender m_sender;
			std::string m_type;
	};

} }

#endif // _SevbusIE_ActionWriteModbus_h_
