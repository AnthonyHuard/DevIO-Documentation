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
#ifndef _sigfoxie_EventCallBack_h
#define _sigfoxie_EventCallBack_h

#include "Event.h"

namespace DevIO { namespace SigFoxIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement d'auto-découverte
	class EventCallBack : public Event
	{
		public:
			EventCallBack(unsigned long receptionNumber, std::string data, std::string model, bool Misc=false);
			bool oneDevice() const;
		protected:
			virtual void process();

		private:
			std::string  m_data;
			std::string  m_model;
			bool m_Misc;
			bool m_BiDir;
			bool m_Ack;
			bool m_Acknowledge;
			bool m_OneDevice;
			unsigned long m_receptionNumber;
	};

} }

#endif