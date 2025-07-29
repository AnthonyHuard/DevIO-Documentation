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

#ifdef _MSC_VER
	#pragma warning( disable : 4275 4786)
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/NatMap.h"
#include "BACnetIE/Address.h"
#include "BACnetIE/Logger.h"
#include <boost/regex.hpp>
#include <fstream>

namespace DevIO { namespace BACnetIE {


NatMap::NatMap()
	: m_configured(false)
{
}

unsigned short NatMap::setup(const std::string & dataBasePath, const std::string & internalName)
{
	natEntries.clear();

	std::string natMapFileName = dataBasePath + "\\" + internalName.substr(8) + "_NatMap.dvo";

	std::ifstream file(natMapFileName.c_str());
	if (!file)
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n Warning: Can't read file %s. Creating an empty nat map instead.")
			% natMapFileName;
	}
	else
	{
		const boost::regex natEntryFilter("(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)/(\\d+)\\s?=\\s?(.+)");

		unsigned int lineIndex = 1;
		std::string line;
		while (std::getline(file, line))
		{
			if (!line.empty())
			{
				try
				{
					NatEntry natEntry;

					boost::smatch what;
					if (!boost::regex_match(line, what, natEntryFilter))
						throw ErrorBadIpAddress("Error: bad nat entry: %s") % line;

					natEntry.filter = (static_cast<unsigned long>(Address::ipComponentToInt(what[1], 0xFF)) << 24)
						+ (static_cast<unsigned long>(Address::ipComponentToInt(what[2], 0xFF)) << 16)
						+ (static_cast<unsigned long>(Address::ipComponentToInt(what[3], 0xFF)) << 8)
						+ (static_cast<unsigned long>(Address::ipComponentToInt(what[4], 0xFF)));

					unsigned short maskBitCount = Address::ipComponentToInt(what[5], 32);
					natEntry.mask = 0;
					for (unsigned short bitIndex = 32 - maskBitCount; bitIndex < 32; ++bitIndex)
						natEntry.mask |= 1 << bitIndex;

					natEntry.publicIP = Address::makeFromIpAndPort(what[6]).adr;

					natEntries.push_back(natEntry);
				}
				catch (ErrorBadIpAddress & e)
				{
					LoggerDataLinkLayer(DEVIO_SCR_RED, "\n %s in %s at line %d")
						% e
						% natMapFileName
						% lineIndex;
					return DEVIO_BAD_PARAMETERS;
				}
			}

			++lineIndex;
		}
	}

	m_configured = true;

	return DEVIO_OK;
}

const std::string & NatMap::getPublicIP(const std::string & destination) const
{
	if (m_configured)
	{
		if (destination.size() == 6)
		{
			unsigned long address	= ( static_cast<unsigned char>( destination[0] ) << 24 )
									+ ( static_cast<unsigned char>( destination[1] ) << 16 )
									+ ( static_cast<unsigned char>( destination[2] ) << 8 )
									+ ( static_cast<unsigned char>( destination[3] ) );

			for (NatEntries::const_iterator natIt = natEntries.begin(); natIt != natEntries.end(); ++natIt)
			{
				const NatEntry & natEntry = *natIt;

				if ( (address & natEntry.mask) == (natEntry.filter & natEntry.mask))
					return natEntry.publicIP;
			}
		}
	}

	return Interface::global().publicIP();
}


} }
