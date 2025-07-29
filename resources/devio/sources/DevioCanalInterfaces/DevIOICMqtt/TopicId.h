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

#ifndef _icmqtt_TopicId_h_
#define _icmqtt_TopicId_h_

#include "stdafx.h"

namespace DevIO { namespace ICMqtt
{

	class TopicId
	{
		public:
	public:
		TopicId(
			const std::string & aCallAddress,
			const std::string & aTopicName,
			const std::string & aTopicMode,
			const std::string & aQos
		);

		TopicId(
			const unsigned char * aCallAddress,
			const std::string & aTopicName,
			const std::string & aTopicMode,
			const std::string & aQos
		);

		bool operator<(const TopicId & rhs) const;
		bool operator==(const TopicId & rhs) const;

		std::string callAddress;
		std::string topicName;
		std::string topicMode;
		std::string qos;

		friend std::ostream & operator<<(std::ostream & os, const TopicId & rhs);
	};

} }

#endif // _icmqtt_TopicId_h_
