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

#ifndef _null_ActionIncomingCall_h_
#define _null_ActionIncomingCall_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "EventTimerEquipment.h"


namespace DevIO { namespace IENull
{
	class InfoIncomingCall
	{
		public:
			std::string typeLiaison; // 1 champ (RTC,  TCP)
			std::string channelAdress; // 2 champ
			std::string ChannelInterface; // 3 champ
			std::string EquipmentAdress; // 4 champ
			int Periode; // Nombre d'appels entrants par simulation
			int Gamme;  
			int MinGamme;// temps aléatoire à attendre pour l'appel entrant suivant entre MinGamme et MinGamme+Gamme
			
	};

	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment & equipment, InfoIncomingCall & mapIncomingcall, bool connected);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment  & event);

			InfoIncomingCall  m_infosIncomingcall;
			bool m_connected;

	};

} }

#endif
