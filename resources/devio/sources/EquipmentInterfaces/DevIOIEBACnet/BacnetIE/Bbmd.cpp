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
#include "BACnetIE/ChannelIP.h"
#include "BACnetIE/Bbmd.h"
#include "BACnetIE/DataLinkLayer.h"
#include "BACnetIE/Logger.h"
#include <fstream>

namespace DevIO { namespace BACnetIE {


// class Bbmd

Bbmd::Bbmd()
	: m_configured( false )
{
}

unsigned short Bbmd::setup(const std::string & dataBasePath, const std::string & internalName)
{
	bdtEntries.clear();

	std::string bbmdFileName = dataBasePath + "\\" + internalName.substr(8) + ".BBMD.ini";

	std::ifstream file( bbmdFileName.c_str() );
	if ( !file )
	{
		LoggerDataLinkLayer(DEVIO_SCR_RED, "\n Warning: Can't read file %s. Creating an empty broadcast distribution table instead.")
			% bbmdFileName;
	}
	else
	{
		unsigned int lineIndex = 1;
		std::string line;
		while ( std::getline(file, line) )
		{
			try
			{
				BroadcastDistributionTableEntry bdtEntry;
				bdtEntry.address = Address::makeFromIpAndPort( line ).adr;
				bdtEntry.mask = BroadcastDistributionTableEntry::twoHopMask;
				bdtEntries.push_back( bdtEntry );
			}
			catch ( ErrorBadIpAddress & e )
			{
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n %s in %s at line %d")
					% e
					% bbmdFileName
					% lineIndex;
				return DEVIO_BAD_PARAMETERS;
			}

			++lineIndex;
		}
	}

	m_configured = true;

	return DEVIO_OK;
}

void Bbmd::broadcastToAllBbmdAndForeignDevices(const std::string & npdu)
{
	if ( !m_configured )
		return;

	removeExpiredFdtEntries();

	if ( bdtEntries.empty() && fdtEntries.empty() )
		return;

	IpLpduForwardedNpdu forwardedNpdu( Interface::global().publicIP(), npdu );
	std::string lpdu = forwardedNpdu.lpdu();

	// Broadcast vers les BBMD
	for ( BdtEntries::const_iterator bdtIt = bdtEntries.begin(); bdtIt != bdtEntries.end(); ++bdtIt )
	{
		const BroadcastDistributionTableEntry & bdtEntry = *bdtIt;
		Interface::global().channelIP().sendTo( LayerStackId::Local, bdtEntry.address, lpdu );
	}

	// Broadcast vers les Foreign Devices
	for ( FdtEntries::const_iterator fdtIt = fdtEntries.begin(); fdtIt != fdtEntries.end(); ++fdtIt )
	{
		const ForeignDeviceTableEntry & fdtEntry = fdtIt->second;
		Interface::global().channelIP().sendTo( LayerStackId::Local, fdtEntry.address, lpdu );
	}
}

void Bbmd::processForwardedNpdu(IpLpduForwardedNpdu & forwardedNpdu)
{
	if ( !m_configured )
		return;

	removeExpiredFdtEntries();

	std::string lpdu = forwardedNpdu.lpdu();

	// Propager le broadcast vers le réseau local
	Interface::global().channelIP().sendTo( LayerStackId::Local, DataLinkLayer::broadcastAddress, lpdu );

	// Propager le broadcast vers les Foreign Devices
	for ( FdtEntries::const_iterator fdtIt = fdtEntries.begin(); fdtIt != fdtEntries.end(); ++fdtIt )
	{
		const ForeignDeviceTableEntry & fdtEntry = fdtIt->second;
		Interface::global().channelIP().sendTo( LayerStackId::Local, fdtEntry.address, lpdu );
	}
}

bool Bbmd::processRegisterForeignDevice(const std::string & source, IpLpduRegisterForeignDevice & registerForeignDevice)
{
	if ( !m_configured )
		return false;

	fdtEntries[ source ].registerForeignDevice( source, registerForeignDevice.timeToLive() );
	removeExpiredFdtEntries();

	return true;
}

bool Bbmd::processDeleteForeignDeviceTableEntry(IpLpduDeleteForeignDeviceTableEntry & deleteForeignDeviceTableEntry)
{
	if ( !m_configured )
		return false;

	removeExpiredFdtEntries();

	return fdtEntries.erase( deleteForeignDeviceTableEntry.foreignDeviceAddress() ) > 0;
}

bool Bbmd::processDistributeBroadcastToNetwork(const std::string & source, IpLpduDistributeBroadcastToNetwork & distributeBroadcastToNetwork)
{
	if ( !m_configured )
		return false;

	removeExpiredFdtEntries();

	IpLpduForwardedNpdu forwardedNpdu( source, distributeBroadcastToNetwork.npdu() );
	std::string lpdu = forwardedNpdu.lpdu();

	// Propager le broadcast vers le réseau local
	Interface::global().channelIP().sendTo( LayerStackId::Local, DataLinkLayer::broadcastAddress, lpdu );

	// Propager le broadcast vers les BBMD
	for ( BdtEntries::const_iterator bdtIt = bdtEntries.begin(); bdtIt != bdtEntries.end(); ++bdtIt )
	{
		const BroadcastDistributionTableEntry & bdtEntry = *bdtIt;
		Interface::global().channelIP().sendTo( LayerStackId::Local, bdtEntry.address, lpdu );
	}

	// Propager le broadcast vers les Foreign Devices sauf celui qui est à l'origine du message
	for ( FdtEntries::const_iterator fdtIt = fdtEntries.begin(); fdtIt != fdtEntries.end(); ++fdtIt )
	{
		const ForeignDeviceTableEntry & fdtEntry = fdtIt->second;

		if ( fdtEntry.address != source )
		{
			Interface::global().channelIP().sendTo( LayerStackId::Local, fdtEntry.address, lpdu );
		}
	}

	return true;
}

void Bbmd::processOriginalBroadcastNpdu(const std::string & source, IpLpduOriginalBroadcastNpdu & originalBroadcastNpdu)
{
	if ( !m_configured )
		return;

	removeExpiredFdtEntries();

	IpLpduForwardedNpdu forwardedNpdu( source, originalBroadcastNpdu.npdu() );
	std::string lpdu = forwardedNpdu.lpdu();

	// Broadcast vers les BBMD
	for ( BdtEntries::const_iterator bdtIt = bdtEntries.begin(); bdtIt != bdtEntries.end(); ++bdtIt )
	{
		const BroadcastDistributionTableEntry & bdtEntry = *bdtIt;
		Interface::global().channelIP().sendTo( LayerStackId::Local, bdtEntry.address, lpdu );
	}

	// Broadcast vers les Foreign Devices
	for ( FdtEntries::const_iterator fdtIt = fdtEntries.begin(); fdtIt != fdtEntries.end(); ++fdtIt )
	{
		const ForeignDeviceTableEntry & fdtEntry = fdtIt->second;
		Interface::global().channelIP().sendTo( LayerStackId::Local, fdtEntry.address, lpdu );
	}
}

void Bbmd::removeExpiredFdtEntries()
{
	FdtEntries::iterator fdtIt = fdtEntries.begin();
	while ( fdtIt != fdtEntries.end() )
	{
		ForeignDeviceTableEntry & fdtEntry = fdtIt->second;

		if ( fdtEntry.expired() )
		{
			LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: ForeignDevice table entry expired for %s")
				% LayerStackId::Local
				% Address::adrToText(fdtEntry.address);

			fdtIt = fdtEntries.erase( fdtIt );
		}
		else
		{
			++fdtIt;
		}
	}
}


} }
