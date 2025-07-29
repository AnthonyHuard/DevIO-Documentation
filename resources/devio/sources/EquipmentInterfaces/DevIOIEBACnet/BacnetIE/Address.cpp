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
   #pragma warning( disable : 4786 4275 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/Address.h"
#include <boost/regex.hpp>
#include <sstream>

namespace DevIO { namespace BACnetIE
{

const Address::Net Address::broadcast = 0xFFFF;

Address::Address()
	: m_local( true )
{
}

bool Address::operator<(const Address & rhs) const
{
	if ( m_local && !rhs.m_local ) return true;
	if ( !m_local && rhs.m_local ) return false;

	if ( !m_local )
	{
		if ( m_net < rhs.m_net ) return true;
		if ( m_net > rhs.m_net ) return false;
	}

	int compare = adr.compare( rhs.adr );
	if ( compare < 0 ) return true;
	return false;
}

bool Address::operator==(const Address & rhs) const
{
	if ( m_local != rhs.m_local ) return false;

	if ( !m_local )
	{
		if ( m_net != rhs.m_net ) return false;
	}

	int compare = adr.compare( rhs.adr );
	if ( compare != 0 ) return false;
	return true;
}

bool Address::operator!=(const Address & rhs) const
{
	return !(*this == rhs);
}

bool Address::isLocal() const
{
	return m_local;
}

Address::Net Address::net() const
{
	return m_net;
}

void Address::setNet(Local aLocal)
{
	m_local = true;
}

void Address::setNet(Net value)
{
	m_local = false;
	m_net = value;
}

void Address::writeAdrTo(std::ostream & os, const std::string & adr)
{
	if ( adr.empty() )
	{
		os << "broadcast";
	}
	else
	{
		os << std::dec;
		bool first = true;

		for ( std::string::const_iterator it = adr.begin(); it != adr.end(); ++it )
		{
			if ( first )
			{
				first = false;
			}
			else
			{
				os << ".";
			}

			os << static_cast<unsigned int>( static_cast<unsigned char>( *it ) );
		}
	}
}

void Address::writeAdrTo(std::ostream& os, const std::vector<BYTE>& adr)
{
	if (adr.empty())
	{
		os << "broadcast";
	}
	else
	{
		os << std::dec;
		bool first = true;

		for (auto it = adr.begin(); it != adr.end(); ++it)
		{
			if (first)
			{
				first = false;
			}
			else
			{
				os << ".";
			}

			os << static_cast<unsigned int>(static_cast<unsigned char>(*it));
		}
	}
}

std::string Address::adrToText(const std::string & adr)
{
	std::ostringstream os;
	Address::writeAdrTo( os, adr );
	return os.str();
}

std::string Address::adrToText(const std::vector<BYTE>& adr)
{
	std::ostringstream os;
	Address::writeAdrTo(os, adr);
	return os.str();
}

std::ostream & operator<<(std::ostream & os, const Address & rhs)
{
	if ( rhs.m_local )
	{
		os << "local/";
	}
	else
	{
		if ( rhs.m_net == Address::broadcast )
		{
			os << "broadcast/";
		}
		else
		{
			os << std::dec << rhs.m_net << "/";
		}
	}

	Address::writeAdrTo( os, rhs.adr );

	return os;
}

Address Address::makeFromUrlEndpoint(const std::string& urlEndpoint, const std::string& certName,
	bool currentUser, bool acceptUntrusted)
{
	Address address;	
	address.urlEndpoint = urlEndpoint;
	address.certName = certName;
	address.currentUser = currentUser;
	address.acceptUntrusted = acceptUntrusted;

	const boost::regex urlEndpointFilter("((\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+))(?::(?:([0-9][0-9]+)|0[xX]([0-9A-Fa-f]+)))?(\\/.*)?");

	boost::smatch what;
	if (!boost::regex_match(urlEndpoint, what, urlEndpointFilter))
		throw ErrorBadIpAddress("Error: bad urlEndpoint address: %s") % urlEndpoint;

	address.bscIP = what[1].str();

	unsigned short port = 0x01BB;
	if (what[6].matched) port = ipComponentToInt(what[6], 0xFFFF);
	else if (what[7].matched) port = ipComponentToInt(what[7], 0xFFFF, true);
	address.bscPort = port;

	if (what[8].matched)
		address.bscPath = what[8].str();

	return address;
}

Address Address::makeFromIpAndPort(const std::string & ipAndPort)
{
	return makeFromIpAndPort( ipAndPort, Interface::global().udpPort() );
}

Address Address::makeFromVMAC(const std::string& vmac)
{
	Address address;

	const boost::regex vmacFilter("(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)");

	boost::smatch what;
	if (!boost::regex_match(vmac, what, vmacFilter))
		throw ErrorBadIpAddress("Error: bad VMAC address: %s") % vmac;

	address.adr += static_cast<char>(ipComponentToInt(what[1], 0xFF));
	address.adr += static_cast<char>(ipComponentToInt(what[2], 0xFF));
	address.adr += static_cast<char>(ipComponentToInt(what[3], 0xFF));
	address.adr += static_cast<char>(ipComponentToInt(what[4], 0xFF));
	address.adr += static_cast<char>(ipComponentToInt(what[5], 0xFF));
	address.adr += static_cast<char>(ipComponentToInt(what[6], 0xFF));

	return address;

}

Address Address::makeFromIpAndPort(const std::string & ipAndPort, unsigned short defaultPort)
{
	Address address;

	const boost::regex ipAndPortFilter("(\\d+)\\.(\\d+)\\.(\\d+)\\.(\\d+)(?::(?:(\\d+)|0[xX]([0-9A-Fa-f]+)))?");

	boost::smatch what;
	if ( !boost::regex_match(ipAndPort, what, ipAndPortFilter) )
		throw ErrorBadIpAddress("Error: bad IP address: %s") % ipAndPort;

	address.adr += static_cast<char>(ipComponentToInt( what[1], 0xFF ));
	address.adr += static_cast<char>(ipComponentToInt( what[2], 0xFF ));
	address.adr += static_cast<char>(ipComponentToInt( what[3], 0xFF ));
	address.adr += static_cast<char>(ipComponentToInt( what[4], 0xFF ));

	unsigned short port = defaultPort;
	if ( what[5].matched ) port = ipComponentToInt( what[5], 0xFFFF );
	else if ( what[6].matched ) port = ipComponentToInt( what[6], 0xFFFF, true );
	address.adr += static_cast<unsigned char>( port >> 8 & 0xFF );
	address.adr += static_cast<unsigned char>( port & 0xFF );

	return address;
}

unsigned short Address::ipComponentToInt(const std::string & asciiNumber, unsigned short maxValue, bool hex)
{
	std::stringstream ss;
	ss << asciiNumber;

	if ( hex )
		ss >> std::hex;

	unsigned short binNumber;
	ss >> binNumber;

	if ( !ss )
		throw ErrorBadIpAddress("Error: bad IP address");

	if ( binNumber > maxValue )
		throw ErrorBadIpAddress("Error: bad IP address");

	return binNumber;
}

} }
