#ifdef TECH_WIN32
   #pragma warning( disable : 4251 4786 )
#endif

#include "SoftwareVersion.h"
#include <boost/tokenizer.hpp>
#include <sstream>

namespace DevIO { namespace Sincom {

SoftwareVersion::SoftwareVersion()
{
}

SoftwareVersion::SoftwareVersion(const std::string & version)
{
	typedef boost::tokenizer<boost::char_separator<char> > VersionTokenizer;
	VersionTokenizer versionTokens( version, boost::char_separator<char>(".") );

	for ( VersionTokenizer::iterator it = versionTokens.begin(); it != versionTokens.end(); ++it )
	{
		std::istringstream tokenStr(*it);
		Tokens::value_type token;
		tokenStr >> token;
		if ( !tokenStr ) break;
		tokens_.push_back(token);
	}
}

bool SoftwareVersion::operator<(const SoftwareVersion & rhs) const
{
	Tokens::const_iterator lhsIt = tokens_.begin();
	Tokens::const_iterator rhsIt = rhs.tokens_.begin();

	while ( lhsIt != tokens_.end() && rhsIt != rhs.tokens_.end() )
	{
		if ( *lhsIt < *rhsIt ) return true;
		if ( *lhsIt > *rhsIt ) return false;
		++lhsIt;
		++rhsIt;
	}

	while ( rhsIt != rhs.tokens_.end() )
	{
		if ( *rhsIt != 0 ) return true;
		++rhsIt;
	}

	return false;
}

const SoftwareVersion::Tokens & SoftwareVersion::tokens() const
{
   return tokens_;
}

std::ostream & operator<<(std::ostream & os, const SoftwareVersion & v)
{
	bool addSeparator = false;
	for ( SoftwareVersion::Tokens::const_iterator it = v.tokens_.begin(); it != v.tokens_.end(); ++it )
	{
		if ( addSeparator )
		{
			os << ".";
		}
		else
		{
			addSeparator = true;
		}
		os << *it;
	}
	return os;
}

} }
