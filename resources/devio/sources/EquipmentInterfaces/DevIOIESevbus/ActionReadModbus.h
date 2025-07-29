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

#ifndef _SevbusIE_ActionReadModbus_h_
#define _SevbusIE_ActionReadModbus_h_

#include "Action.h"
#include "UIParser.h"
#include "ModbusSender.h"

namespace DevIO { namespace SevbusIE
{

	class ActionReadModbus : public Action
	{
		public:
			class Decoder {
			public:
				virtual bool decodeRaw() const { return false; }
				virtual void operator()( std::vector<bool> &data ) {}
				virtual void operator()( std::vector<USHORT> &data ) {}
				virtual void operator()( std::vector<BYTE> &data ) {}
			};

			ActionReadModbus(Equipment & equipment, ModbusSender::Function function, USHORT address = 0, USHORT len = 0, Decoder& decoder = Decoder());
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			virtual Result askSingleFrame();
			virtual bool decodeRaw() const { return m_decoder.decodeRaw(); }
			virtual void decodeUI( std::vector<bool> &data ) { m_decoder(data); }
			virtual void decodeUI( std::vector<USHORT> &data ) { m_decoder(data); }
			virtual void decodeUI( std::vector<BYTE> &data ) { m_decoder(data); }
			virtual Result onError( ModbusSender &mRecv ) { m_status = DEVIO_NO_OK; return Failed; }

			USHORT m_status;

			ModbusSender::Function m_function;
			int m_lengthRemaining;
			USHORT m_address;
			USHORT m_maxLengthByFrame;
			Decoder& m_decoder;

			std::vector<bool> boolData;
			std::vector<USHORT> USHORTData;
			std::vector<BYTE> rawData;

		private:
			USHORT m_lengthRequested;
	};

} }

#endif // _SevbusIE_ActionReadModbus_h_
