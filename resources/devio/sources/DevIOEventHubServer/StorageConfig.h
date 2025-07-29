#pragma once

#include <memory>
#include <map>
#include <unordered_set>

namespace DevIO { namespace EventHubServer {

	struct StorageConfig {
		typedef std::shared_ptr<StorageConfig> Ptr;

		StorageConfig() {}
		StorageConfig(const std::string& e, const std::string& s, const std::string& c) : equipmentName(e), storageContainerName(s), consumerGroup(c) {}
		std::string equipmentName;
		std::string storageContainerName;
		std::string consumerGroup;
		std::string eventHubName;
	};
}}
