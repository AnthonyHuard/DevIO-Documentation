//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _amdp_EventChannel_h
#define _amdp_EventChannel_h

#include "Event.h"
#include <DevIoKitAutoRequest.h>
#include "EquipmentId.h"
#include "Equipment.h"

namespace DevIO { namespace AMDPIE {

//-----------------------------------------------------------------------------
/// @brief Représente un évenement en provenance d'un canal
class EventChannel : public Event
{
	public:
		EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData);
		
		USHORT channelStatus() const;
		Equipment::s_msgInfo  m_msgInfo;
		
		const DevIOAutoRequest<DEVIO_SRV_SEND> data;

	protected:
		virtual void process();

		template<typename T>
		static void StringToValue(const char* string, T& value)
		{
			std::istringstream ss(string);
			ss.imbue(std::locale::classic());
			ss >> value;
		}

	private:
		bool isNotification();
		bool decodeChannelData();
		bool getmsgInfos();
		bool getEquipmentAddress();
		
		std::string m_equipmentAddress;
		void sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string& msg);
};

}}

#endif