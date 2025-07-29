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

#ifndef _lacbusie_ActionReadUI_h_
#define _lacbusie_ActionReadUI_h_

#include "Action.h"
#include "UIParser.h"

namespace DevIO { namespace LacbusIE
{

	class ActionReadUI : public Action
	{
		public:
			ActionReadUI(Equipment & equipment, const char *allowedBlocks, BYTE uiType, USHORT address, USHORT len);
			USHORT status() const { return m_status; }
			void restart( USHORT address, USHORT len );

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventModbus & event);

			virtual Result askSingleFrame();
			virtual void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks ) = 0;

			USHORT m_status;

			USHORT m_lengthRemaining;
			USHORT m_address;
			BYTE m_uiType;

			UIParser m_uiParser;
	};

} }

#endif // _lacbusie_ActionReadUI_h_
