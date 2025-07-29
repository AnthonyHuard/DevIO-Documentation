//----------------------------------------------------------------------------+
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//----------------------------------------------------------------------------+

#ifndef _SevbusIE_ActionReadWriteParams_h_
#define _SevbusIE_ActionReadWriteParams_h_

#include "ActionReadModbus.h"
#include "ActionWriteModbus.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace SevbusIE
{

	class ActionReadWriteParams : public Action
	{
		public:
			ActionReadWriteParams(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool write);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result startNextObject(bool forceRead = false);

			class Decoder : public ActionReadModbus::Decoder {
			public:
				virtual bool decodeRaw() const { return true; }
				virtual void operator()( std::vector<BYTE> &data ) { rawData.reserve(rawData.size() + data.size()); rawData.insert(rawData.end(), data.begin(), data.end()); }
				std::vector<BYTE> rawData;
			};

			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
			bool m_write;
			int m_index;
			ActionReadModbus::Ptr m_actionReadModbus;
			ActionWriteModbus::Ptr m_actionWriteModbus;
			Decoder m_decoder;
	};

} }

#endif // _SevbusIE_ActionReadWriteParams_h_
