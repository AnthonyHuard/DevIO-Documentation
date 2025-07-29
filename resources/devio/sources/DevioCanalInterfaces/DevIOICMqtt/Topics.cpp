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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "Topics.h"

namespace DevIO { namespace ICMqtt {


// class TopicInListPtr

TopicInListPtr::TopicInListPtr(Topics & aList, Topic::Ptr topic)
	: BaseClass( topic )
	, list( aList )
{
}

void TopicInListPtr::operator=(TopicInListPtr &rhs)
{
	list = rhs.list;
	this->BaseClass::operator=( rhs );
}


// class Topics

TopicInListPtr Topics::findOrCreate(const TopicId & id)
{	
	typedef std::pair<TopicMap::iterator, bool> InsertResult;

	InsertResult result = m_topics.insert( TopicMap::value_type( id, Topic::Ptr()));		
	if (result.second)
	{
		result.first->second.reset(new Topic(id));
	}
	
	return TopicInListPtr( *this, result.first->second );
}

TopicInListPtr Topics::find(const TopicId & id)
{
	TopicMap::const_iterator it = m_topics.find(id);
	if ( it != m_topics.end() )
	{
		return TopicInListPtr( *this, it->second );
	}
	return TopicInListPtr( *this, Topic::Ptr() );
}
TopicInListPtr Topics::find(const std::string & topicName, const std::string & topicMode)
{
	for (TopicMap::const_iterator it = m_topics.begin(); it != m_topics.end(); it++)
	{
		std::string topic = it->first.topicName;
		if ((topic == topicName) && (it->first.topicMode == topicMode))
		{
			return TopicInListPtr(*this, it->second);
		}

		std::size_t foundMulti = topic.rfind("#");
		if (foundMulti != std::string::npos)
		{
			std::size_t foundTopic = topicName.find(topic.substr(0, foundMulti));
			if((foundTopic != std::string::npos) && (it->first.topicMode == topicMode))
				return TopicInListPtr(*this, it->second);
		}
	
		std::ostringstream oss;
		int foundSingle = topic.find("+");
		while (foundSingle != std::string::npos)
		{
			std::string strSingle = topic.substr(0, foundSingle);
			if (!strSingle.empty())
				replaceAll(strSingle, "/", "[/]");

			topic = topic.erase(0,foundSingle+1);
			foundSingle = topic.find("+");
			oss << strSingle << "(.*)";
		}

		if (!oss.str().empty())
		{
			if(!topic.empty())
				oss << topic;

			boost::regex re(oss.str());
			boost::cmatch mr;
			if (boost::regex_search((PSZ)topicName.c_str(), mr, re) && !mr.empty())
				return TopicInListPtr(*this, it->second);
		}
		oss.clear();
	}
	return TopicInListPtr(*this, Topic::Ptr());
}
void Topics::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}
void Topics::erase(const TopicId & id)
{
	m_topics.erase( id );
}

void Topics::clear()
{
	m_topics.clear();
}

TopicInListPtr Topics::rename(const TopicId & id1, const TopicId & id2)
{
	TopicMap::const_iterator it = m_topics.find(id1);
	if ( it != m_topics.end() )
	{
		Topic::Ptr eq = it->second;
		m_topics.erase( id1 );
		typedef std::pair<TopicMap::iterator, bool> InsertResult;
		InsertResult result = m_topics.insert( TopicMap::value_type( id2, eq ) );
		return TopicInListPtr( *this, result.first->second );
	}
	return TopicInListPtr( *this, Topic::Ptr() );
}

Topics::iterator Topics::begin()
{
	return m_topics.begin();
}

Topics::iterator Topics::end()
{
	return m_topics.end();
}


// class TopicAutoErasePtr

TopicAutoErasePtr::TopicAutoErasePtr(TopicInListPtr topic)
	: m_topic( topic )
{
}

TopicAutoErasePtr::~TopicAutoErasePtr()
{
	if ( !m_topic.get() ) return;

	if ( m_topic->isUnneeded() )
	{
		m_topic.list.erase( m_topic->id);
	}
}

TopicAutoErasePtr::operator bool() const
{
	return m_topic.get() != 0;
}

Topic & TopicAutoErasePtr::operator*() const
{
	return *m_topic;
}

Topic * TopicAutoErasePtr::operator->() const
{
	return m_topic.get();
}

void TopicAutoErasePtr::operator=(TopicInListPtr topic)
{
	m_topic = topic;
}

} }
