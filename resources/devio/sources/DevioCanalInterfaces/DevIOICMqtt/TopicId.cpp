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
   #pragma warning( disable : 4786 4275 4251)
#endif
#include "TopicId.h"

namespace DevIO { namespace ICMqtt {

TopicId::TopicId(
	const std::string & aCallAddress,
	const std::string & aTopicName,
	const std::string & aTopicMode,
	const std::string & aQos
)
	: callAddress(aCallAddress)
	, topicName(aTopicName)
	, topicMode(aTopicMode)
	, qos(aQos)
{
}

TopicId::TopicId(
	const unsigned char * aCallAddress,
	const std::string & aTopicName,
	const std::string & aTopicMode,
	const std::string & aQos
)
	: callAddress(reinterpret_cast<const char *>(aCallAddress))
	, topicName(aTopicName)
	, topicMode(aTopicMode)
	, qos(aQos)
{
}

bool TopicId::operator<(const TopicId & rhs) const
{
	int compare = topicName.compare(rhs.topicName);
	if (compare < 0) return true;
	if (compare > 0) return false;

	compare = topicMode.compare(rhs.topicMode);
	if (compare < 0) return true;
	if (compare > 0) return false;

	compare = _stricmp(callAddress.c_str(), rhs.callAddress.c_str());
	if (compare < 0) return true;

return false;
}

bool TopicId::operator==(const TopicId & rhs) const
{
	return (callAddress == rhs.callAddress && topicName == rhs.topicName && topicMode == rhs.topicMode);
}

std::ostream & operator<<(std::ostream & os, const TopicId & rhs)
{
	if (rhs.callAddress.empty())
		os << "<" << rhs.topicName << ">]";
	else
		os << "[<" << rhs.callAddress << ">" << "<" << rhs.topicName << ">]";

	return os;
}

} }


