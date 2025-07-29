//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _bacnetie_ActionGetTopology_h_
#define _bacnetie_ActionGetTopology_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/Address.h"

#include <map>

namespace DevIO { namespace BACnetIE
{

	class ActionGetTopology;

	class ActionEnumDevices : public Action
	{
		public:
			ActionEnumDevices(Equipment & equipment, ActionGetTopology & getTopology);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventUnconfServIndication & event);

			ActionGetTopology & m_getTopology;
	};

	class ActionGetDeviceName : public Action
	{
		public:
			ActionGetDeviceName(Equipment & equipment, ActionGetTopology & getTopology);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & event);
			virtual Result processEvent(const EventUnconfServIndication & event);

			ActionGetTopology & m_getTopology;
	};

	class ActionGetTopology : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionGetTopology> Ptr;

			ActionGetTopology(Equipment & equipment, const char * topologyFileName);

			USHORT status() const;

			typedef unsigned long InstanceNumber;

			struct DeviceObject
			{
				Address address;
				std::string name;
			};

			typedef std::map<InstanceNumber, DeviceObject> DeviceObjects;
			DeviceObjects deviceObjects;
			DeviceObjects::iterator currentDeviceObject;

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionEnumDevicesCompleted(Result subActionResult, ActionEnumDevices & subAction);
			Result getNextDeviceName();
			Result subActionGetDeviceNameCompleted(Result subActionResult, ActionGetDeviceName & subAction);
			Result writeTopologyFile();

			const std::string m_topologyFileName;
			USHORT m_status;
	};

} }

#endif // _bacnetie_ActionGetTopology_h_
