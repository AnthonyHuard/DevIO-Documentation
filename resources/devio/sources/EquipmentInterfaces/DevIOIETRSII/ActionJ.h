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

#ifndef _triiie_actionj_h_
#define _triiie_actionj_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionAckJ : public ActionTRSII
	{
	public:
		typedef DevIOSharedPtr<ActionAckJ> Ptr;

		ActionAckJ(Equipment & equipment, std::string index);
		Action::Result decodeTrame(std::string &trame);
		bool checkFinJ() const { return m_finJ; }

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & event);

	private:
		std::string	m_argument;	
		bool m_finJ;
	};

	class ActionJ : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionJ> Ptr;

			ActionJ(Equipment & equipment, std::string index, bool bindex);
			Action::Result decodeTrame(std::string &trame);
			std::list<DataJ> getDataJ() const { return m_data;}
			bool checkFinJ() const { return m_finJ;}
			std::string getRecentDateJ() const { return m_recentDate;}
			std::string getRecentIndexJ() const { return m_recentIndex;}

			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:

			std::string	m_argument;
			std::string m_recentDate;
			std::string m_recentIndex;
			bool m_bindex;
			bool m_finJ;
			std::list<DataJ> m_data;

			
	};

} }

#endif
