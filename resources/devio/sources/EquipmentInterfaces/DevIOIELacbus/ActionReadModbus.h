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

#ifndef _lacbusie_ActionReadModbus_h_
#define _lacbusie_ActionReadModbus_h_

#include "Action.h"
#include "UIParser.h"
#include "ModbusSender.h"

namespace DevIO { namespace LacbusIE
{

	class ActionReadModbus : public Action
	{
		public:
			ActionReadModbus(Equipment & equipment, ModbusSender::Function function);
			USHORT status() const { return m_status; }

		protected:
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			virtual Result askSingleFrame();
			virtual bool decodeRaw() const { return false; }
			virtual void decodeUI( std::vector<bool> &data ) {}
			virtual void decodeUI( std::vector<USHORT> &data ) {}
			virtual void decodeUI( std::vector<BYTE> &data ) {}
			virtual Result onError( ModbusSender &mRecv ) { m_status = DEVIO_NO_OK; return Failed; }

			USHORT m_status;

			ModbusSender::Function m_function;
			int m_lengthRemaining;
			USHORT m_address;
			USHORT m_maxLengthByFrame;

			std::vector<bool> boolData;
			std::vector<USHORT> USHORTData;
			std::vector<BYTE> rawData;

		private:
			USHORT m_lengthRequested;
	};

} }

#endif // _lacbusie_ActionReadModbus_h_
