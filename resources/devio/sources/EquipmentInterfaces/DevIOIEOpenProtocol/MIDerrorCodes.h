
#ifndef _MIDerrorCodes_h
#define _MIDerrorCodes_h

#include <string>
#include <map>
#include <boost/assign/list_inserter.hpp>
#include <boost/assert.hpp>

namespace DevIO { namespace IEOpPr {

	void createErrList();
	std::string getMidErrorMessage(int idxMsg);
	std::map<int, std::string> opErrMessages;
	std::map<int, std::string> opSystMessages;

} }

#endif _MIDerrorCodes_h