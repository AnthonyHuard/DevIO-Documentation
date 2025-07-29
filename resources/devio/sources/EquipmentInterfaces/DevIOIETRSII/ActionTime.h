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

#ifndef _triiie_actionTime_h_
#define _triiie_actionTime_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionReadTime : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionReadTime> Ptr;

			ActionReadTime(Equipment & equipment, std::string &time);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
				std::string &m_time;
	};

	class ActionWriteTime : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWriteTime> Ptr;

			ActionWriteTime(Equipment & equipment, std::string time);
			

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string m_time;
	};

	class ActionReadDateTime : public ActionTRSII
	{
	public:
		typedef DevIOSharedPtr<ActionReadDateTime> Ptr;

		ActionReadDateTime(Equipment & equipment);

	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & event);

	private:
		std::string m_Date;
		std::string m_time;
	};

	class ActionWriteDateTime : public ActionTRSII
	{
	public:
		typedef DevIOSharedPtr<ActionWriteDateTime> Ptr;

		ActionWriteDateTime(Equipment & equipment);


	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result processEvent(const EventChannel & event);

	private:
		std::string m_time;
	};

} }

#endif
