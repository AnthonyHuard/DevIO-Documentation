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

#ifndef _lacbusie_ActionWriteData_h_
#define _lacbusie_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionSendUI.h"
#include "UISerializer.h"

namespace DevIO { namespace LacbusIE
{

	class ActionWriteUI_CR : public Action {
		public:
			typedef DevIOSharedPtr<ActionWriteUI_CR> Ptr;

			ActionWriteUI_CR(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			USHORT status() const { return m_status; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			void processCommand( USHORT i, USHORT num );

			USHORT m_status;
			UISerializer m_uiSerializer;
			DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;

			ActionSendUI::Ptr m_actionSendUI;
	};

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			ActionWriteUI_CR::Ptr m_actionWriteUI_CR;
	};

} }

#endif // _lacbusie_ActionWriteData_h_
