#pragma once

#include "EventProcessFile.h"
#include "EquipmentId.h"

#include <string>

namespace DevIO { namespace EDUIE {

	class EventProcessFileSetitec : public EventProcessFile {
	public:
		static EventProcessFile* create(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak) {
			return new EventProcessFileSetitec(id, fileName, tempName, bak);
		}
	protected:
		EventProcessFileSetitec(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak);
		void process() override;
	};

} }