//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icmqtt_Topics_h_
#define _icmqtt_Topics_h_

#include "stdafx.h"
#include "Topic.h"

namespace DevIO { namespace ICMqtt
{

	class Topics;

	class TopicInListPtr : public Topic::Ptr
	{
		typedef Topic::Ptr BaseClass;

		public:
			TopicInListPtr(Topics & aList, Topic::Ptr Topic);
			void operator=(TopicInListPtr &rhs);

			Topics & list;
	};

	class Topics
	{
		private:

			typedef std::map<TopicId, Topic::Ptr> TopicMap;
		
		public:
			typedef TopicMap::iterator iterator;

			TopicInListPtr findOrCreate(const TopicId & id);
			TopicInListPtr find(const TopicId & id);
			TopicInListPtr find(const std::string & topicName, const std::string & topicMode);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			void erase(const TopicId & id);
			void clear();
			TopicInListPtr rename(const TopicId & id1, const TopicId & id2);
			iterator begin();
			iterator end();

		private:
			TopicMap m_topics;

	};

	class TopicAutoErasePtr : private DevIONonCopiable
	{
		public:
			TopicAutoErasePtr(TopicInListPtr topic);
			~TopicAutoErasePtr();

			operator bool() const;
			Topic & operator*() const;
			Topic * operator->() const;
			void operator=(TopicInListPtr topic);

		private:
			TopicInListPtr m_topic;
	};

} }

#endif // _icmqtt_Topics_h_