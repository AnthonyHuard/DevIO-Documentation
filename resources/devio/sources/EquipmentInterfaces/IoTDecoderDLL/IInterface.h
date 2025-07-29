#ifndef _IInterface_h
#define _IInterface_h

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

namespace DevIO { namespace IoT
{
	class CommonMsg;
	class IDecoder;
	class IInterface
	{
		public:
			virtual ~IInterface() {}
			virtual bool PrepareDecode(json_spirit::mObject& obj, IDecoder *pDecoder, CommonMsg & commonMsg) = 0;
			virtual bool canStoreStates() { return false; }
			virtual json_spirit::mValue retrieveStates(const std::string& deviceId) { return json_spirit::mValue(); }
			virtual void storeStates(const std::string& deviceId, const json_spirit::mValue& states) {}
	};

}}

#endif