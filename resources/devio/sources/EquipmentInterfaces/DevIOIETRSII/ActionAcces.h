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

#ifndef _triiie_acces_h_
#define _triiie_acces_h_

#include "EventChannel.h"
#include "ActionTRSII.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionAcces : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionAcces> Ptr;

			ActionAcces(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			Result decodeTrame(const std::string &trame);

		private:
			std::string m_codeResult;
			std::string m_strResult;
			std::string m_niveau;
			std::string m_zones;
	};

} }

#endif
