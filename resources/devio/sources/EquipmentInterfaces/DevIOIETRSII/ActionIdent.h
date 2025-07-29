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

#ifndef _triiie_actionident_h_
#define _triiie_actionident_h_

#include "EventChannel.h"
#include "ActionTRSII.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionIdent : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionIdent> Ptr;

			ActionIdent(Equipment & equipment, bool incomingCall = false);
			std::string getTypeAppNom() { return m_typeAppNom; }
			std::string getIdentApp() { return m_identApp; }
			static std::string cleanEndSpace(std::string const& id);

			void keepAlive()
			{
				m_equipment.incrementKeepAlive();
			}

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			Result decodeTrame(const std::string & trame);		
			
			std::string m_identApp;
			std::string m_versLog;
			std::string m_typeApp;
			std::string m_typeAppNom;
			bool m_incomingCall;
	};

} }

#endif // _triiie_ActionIdent_h_
