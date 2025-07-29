#pragma once

#include "Event.h"
#include "EquipmentId.h"

#include <string>

namespace DevIO {
	namespace EDUIE {

		class EventProcessFile : public Event {
		public:
			virtual ~EventProcessFile() {}
			static EventProcessFile* create(const std::string& fileType, const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak);

		protected:
			EventProcessFile(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak);

			static double convertToDouble(std::string s);

			std::string m_fileName;
			std::string m_tempName;
			bool m_backup;
			EquipmentId m_id;
		};

	}
}