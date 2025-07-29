//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_actiondiscovery_h_
#define _opcuaclient_actiondiscovery_h_

#include "Action.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"

#define Attributes_UserAccessLevel 0x00
#define Attributes_DataType 0x01
#define Attributes_Historizing 0x02
#define Attributes_ValueRank 0x03
#define Attributes_ArrayDimensions 0x04
#define Attributes_Value 0x05

using namespace System;
using namespace System::Collections::Generic;

namespace DevIO { namespace OPCUAClientIE {

	ref struct s_VARIABLE_ATTRIBUTE {

		s_VARIABLE_ATTRIBUTE() { historizing = false; isArray = false; isEvt = false; userAccessLevel = 0; identifier = 0; }
		String^ name;
		String^ address;
		byte userAccessLevel;
		unsigned int identifier;
		bool historizing;
		bool isArray;
		bool isEvt;
		Variant^ variant;
	};

	ref struct s_ATTRIBUTE
	{
		s_ATTRIBUTE() { variableAttribute = gcnew s_VARIABLE_ATTRIBUTE(); methodAttribute = gcnew List<s_VARIABLE_ATTRIBUTE^>(); }
		s_VARIABLE_ATTRIBUTE ^ variableAttribute;
		List<s_VARIABLE_ATTRIBUTE^> ^methodAttribute;
	};

	struct s_BLOC_INFO {
		s_BLOC_INFO() { isMethod = false; isEvt = false; counter = 0; index = 0; browseCounter = 0; }
		std::string blocAddress;
		std::string blocName;
		std::string blocIndex;
		std::string blocNodeName;
		std::string blocParameters;
		std::string addressId;
		int counter;
		int index;
		unsigned long browseCounter;
		bool isMethod;
		bool isEvt;
		DevIO::kit::DiscoveredBloc bloc;
		DevIO::kit::DiscoveredBloc blocHistorique;
	};

	ref struct s_NODE_INFO {

		String ^ displayName;
		String ^ parent;
		String ^ nodeName;
		NodeId ^ nodeId;
		NodeId ^ typeDefinition;
		USHORT namespaceIndex;
		int nodeClass;
		byte eventNotifiers;
		s_ATTRIBUTE attribute;
	};

	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			bool discovery(std::string equipmentBranch);
			bool opcToDevioIOType(byte userAccessLevel, USHORT& usIOType);
			bool insertDiscoveredData(s_VARIABLE_ATTRIBUTE^ dataAttribute, DevIO::kit::DiscoveredData& discoveredData, s_BLOC_INFO* blocInfo, std::string& dataParameters);
			bool opcToDevioType(s_VARIABLE_ATTRIBUTE^ dataAttribute, e_DEVIO_Objects& devioType, std::string& dataParameters, USHORT& usLengthMax);
			bool readVariableAttributes(ICollection<s_NODE_INFO^>^ %data, s_BLOC_INFO& blocInfo);
			
			void insertBlocData(ICollection<s_NODE_INFO^> ^data, s_BLOC_INFO* blocInfo);
			void insertMethodArguments(s_NODE_INFO^ item, s_BLOC_INFO* blocInfo);
			void browseWithNodeClass(String ^parent, s_NODE_INFO^ item, List<s_NODE_INFO^> ^%result, List<s_NODE_INFO^> ^%blocResult, byte eventNotifiers, unsigned long& browseCounter);
			void browseChildren(String ^parent, s_NODE_INFO^ item, List<s_NODE_INFO^> ^%result, List<s_NODE_INFO^> ^%blocResult, byte eventNotifiers, unsigned long& browseCounter);
			void variableAttributes(s_NODE_INFO^ %item, DataValueCollection^ results, s_BLOC_INFO& blocInfo, unsigned long index);
			void argumentAttributes(s_NODE_INFO^ %item, DataValueCollection^ results, s_BLOC_INFO& blocInfo, unsigned long index);
			void readMethodAttributes(String ^nodeName, DataValueCollection ^%results);
			void readBlocAttributes(ICollection<s_NODE_INFO^>^% blocs);
			void discoveryDefaultBloc(String^ equipmentNode, List<s_NODE_INFO^> ^defaultBloc);
			void discoveryMethodBloc(String^ equipmentNode, List<s_NODE_INFO^> ^MethodBloc, int& counter, const std::string& equipmentAddress);
			void discoveryBloc(std::string& equipmentBranch, ICollection<s_NODE_INFO^> ^blocs, List<s_NODE_INFO^> ^%defaultBloc, List<s_NODE_INFO^> ^%methodBloc, int& counter);

			ICollection<s_NODE_INFO^> ^browseRecursively(String ^parent, unsigned long& browseCounter, List<s_NODE_INFO^> ^%blocResult = gcnew List<s_NODE_INFO^>(), byte eventNotifiers = 0);
			ICollection<s_NODE_INFO^> ^browse(String ^parent, bool includeComponents = true, bool includeSubfolders = true, bool includeProperties = false, bool includeEventSource = false);

			std::string equipmentNodeName(const std::string& equipmentAddress);
			std::string nodeName(const std::string& address, unsigned short namespaceIndex);
			std::string getBlocAddress(s_NODE_INFO^ nodeInfo);
			std::string getItemNodeName(s_NODE_INFO^ nodeInfo);


			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
			USHORT m_counter;

			static const std::set<std::string> eventNames;
	};
}}
#endif
