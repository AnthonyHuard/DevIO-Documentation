
#include "EventProcessFileLuebbering.h"
#include "EventProcessFileSetitec.h"
#include <boost/lexical_cast.hpp>
#include <map>

namespace DevIO { namespace EDUIE {

const std::map<std::string, EventProcessFile* (*)(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak)> fileTypeRegistry = {
	{ "SETI", &EventProcessFileSetitec::create },
	{ "LUE", &EventProcessFileLuebbering::create },
};

EventProcessFile::EventProcessFile(const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak)
	: m_id(id)
	, m_fileName(fileName)
	, m_tempName(tempName)
	, m_backup(bak)
{
}

EventProcessFile* EventProcessFile::create(const std::string& fileType, const EquipmentId& id, const std::string& fileName, const std::string& tempName, bool bak)
{
	auto entry = fileTypeRegistry.find(fileType);
	if (entry != fileTypeRegistry.end())
		return entry->second(id, fileName, tempName, bak);
	return nullptr;
}

double EventProcessFile::convertToDouble(std::string s)
{
	std::string::size_type p;
	if ((p = s.find(',')) != std::string::npos)
		s[p] = '.';
	return boost::lexical_cast<double>(s);
}

} }