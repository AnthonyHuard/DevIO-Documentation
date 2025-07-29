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

#ifndef _icmqtt_EventIncomingCallDestination_h
#define _icmqtt_EventIncomingCallDestination_h

#include "stdafx.h"
#include "Event.h"

#define XML_TOPICS	"Topics"
#define XML_TOPIC	"Topic"
#define XML_MODEL	"Model"
#define XML_DEVICES	"Device"
#define XML_ATTRIBUT_MODEL			"model"
#define XML_ATTRIBUT_MODEL_NAME		"name"
#define XML_ATTRIBUT_CALL_ADDRESS	"callAddress"
#define XML_ATTRIBUT_QOS			"qos"
#define TMP_BUF_SIZE 256


namespace DevIO { namespace ICMqtt{
//-----------------------------------------------------------------------------
/// @brief Représente un évenement de mise à jour des destinations d'appel entrant
	class EventIncomingCallDestination : public Event
	{
		public:
			struct s_topicInfo
			{
				std::string ieName;
				std::string callAddress;
				std::string name;
				std::string qos;
			};

			typedef std::vector < s_topicInfo > topicInfoList;
			EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest);

		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> m_incomingCallDestinationRequest;

		private:
			static void libxmlError(void *ctx, const char *msg, ...);

			typedef std::map<std::string, std::map<std::string, std::vector<std::string>>> devicemap;
			typedef std::map<std::string, std::map<std::string, std::vector<std::string>>>::iterator idevicemap;
			typedef std::pair<std::string, std::map<std::string, std::vector<std::string>>> devicemap_pair;

			typedef std::map<std::string, std::vector<std::string>> propertymap;
			typedef std::map<std::string, std::vector<std::string>>::iterator ipropertymap;
			typedef std::pair<std::string, std::vector<std::string>> propertymap_pair;

			typedef std::map < std::string, topicInfoList> topicInfomap;
			typedef std::map < std::string, topicInfoList>::iterator itopicInfomap;
			typedef std::pair< std::string, topicInfoList> topicInfomap_pair;


			bool xmlError(xmlDocPtr pXmlDoc, const std::string & topicsPath);
			bool xmlExtract(std::map<std::string, xmlDocPtr> xmlDocPtrMap, topicInfoList& topicInfoList);
			void xmlExtractDeviceMap(xmlNode *modelNode, devicemap & modelMap, propertymap& propertyMap);
			void xmlExtractModelMap(xmlNode *modelNode, const std::string & equipmentInterfaceNamestination, topicInfomap& topicInfoMap);
			bool xmlReplace(topicInfomap topicInfoMap, devicemap deviceMap,topicInfoList & topicInfoList);
			void replace(std::string& str, const std::string& first, const std::vector<std::string>& second, std::vector<std::string>& vectaddr);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);

	};

}}

#endif // _icmqtt_EventIncomingCallDestination_h
