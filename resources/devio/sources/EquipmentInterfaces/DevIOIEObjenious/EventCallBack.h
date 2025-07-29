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
#ifndef _ObjeniousIE_EventCallBack_h
#define _ObjeniousIE_EventCallBack_h

#include "Event.h"

namespace DevIO { namespace ObjeniousIE
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement d'auto-découverte
	class EventCallBack : public Event
	{
		public:
			EventCallBack(unsigned long receptionNumber, std::string data, std::string model);
		protected:
			virtual void process();

		private:
			std::string  m_model;
			std::string  m_data;
			unsigned long m_receptionNumber;
	};

} }

#endif