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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/DataLinkLayerIP.h"
#include "BACnetIE/ChannelIP.h"
#include "BACnetIE/EventChannelIP.h"
#include "BACnetIE/IpLpdu.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE
{


//-----------------------------------------------------------------------------
// class DataLinkLayerIP

DataLinkLayerIP::DataLinkLayerIP(LayerStack & layerStack)
	: DataLinkLayer( layerStack )
{
}

DataLinkLayerIP::~DataLinkLayerIP()
{
}

void DataLinkLayerIP::UNITDATA_request(
	const std::string & destination,
	const std::string & npdu )
{
	DataLinkLayer::UNITDATA_request( destination, npdu );

	if ( destination.empty() )
	{
		if ( Interface::global().layerStackMode() == Interface::DirectMode )
		{
			// Broadcast vers le réseau local
			IpLpduOriginalBroadcastNpdu originalBroadcastNpdu( npdu );
			Interface::global().channelIP().sendTo( layerStack.id, broadcastAddress, originalBroadcastNpdu.lpdu() );

			// Broadcast vers les BBMD et les Foreign Devices
			Interface::global().bbmd.broadcastToAllBbmdAndForeignDevices( npdu );
		}
		else // Interface::NatMode
		{
			// Broadcast vers le BBMD ou le Foreign Device correspondant au LayerStackId
			IpLpduForwardedNpdu forwardedNpdu( Interface::global().natMap.getPublicIP( layerStack.id.natAddress() ), npdu );
			Interface::global().channelIP().sendTo( layerStack.id, layerStack.id.natAddress(), forwardedNpdu.lpdu() );
		}
	}
	else
	{
		IpLpduOriginalUnicastNpdu originalUnicastNpdu( npdu );
		Interface::global().channelIP().sendTo( layerStack.id, destination, originalUnicastNpdu.lpdu() );
	}
}

void DataLinkLayerIP::processEvent(const EventChannelIP & event)
{
	PduIterator pduIt( event.data );
	IpLpdu lpdu( pduIt );

	if ( lpdu.isBvlcType() )
	{
		switch ( lpdu.bvlcFunction )
		{
			case IpLpdu::WriteBroadcastDistributionTable:
			{
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: WriteBroadcastDistributionTable is not supported")
					% layerStack.id;
				IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::WriteBroadcastDistributionTableNack );
				Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
				break;
			}

			case IpLpdu::ReadBroadcastDistributionTable:
			{
				// TODO: IpLpdu::ReadBroadcastDistributionTable
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: ReadBroadcastDistributionTable is not supported")
					% layerStack.id;
				IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::ReadBroadcastDistributionTableNack );
				Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
				break;
			}

			case IpLpdu::ForwardedNpdu:
			{
				IpLpduForwardedNpdu forwardedNpdu( lpdu );

				if ( Interface::global().layerStackMode() == Interface::DirectMode )
				{
					// Propager le broadcast vers le réseau local et vers les Foreign Devices
					LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: ForwardedNpdu")
						% layerStack.id;
					Interface::global().bbmd.processForwardedNpdu( forwardedNpdu );
				}

				UNITDATA_indication( forwardedNpdu.originatingAddress(), true, forwardedNpdu.originatingNpdu() );
				break;
			}

			case IpLpdu::RegisterForeignDevice:
			{
				IpLpduRegisterForeignDevice registerForeignDevice( lpdu );

				if ( Interface::global().layerStackMode() == Interface::DirectMode )
				{
					if ( !Interface::global().bbmd.processRegisterForeignDevice( event.source, registerForeignDevice ) )
					{
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: Can't process RegisterForeignDevice(%s)")
							% layerStack.id
							% Address::adrToText( event.source );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::RegisterForeignDeviceNack );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
					else
					{
						LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: RegisterForeignDevice(%s)")
							% layerStack.id
							% Address::adrToText(event.source);
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::SuccessfullCompletion );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
				}
				else // Interface::NatMode
				{
					LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: RegisterForeignDevice(%s)")
						% layerStack.id
						% Address::adrToText(event.source);
					IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::SuccessfullCompletion );
					Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
				}
				break;
			}

			case IpLpdu::ReadForeignDeviceTable:
			{
				// TODO: IpLpdu::ReadForeignDeviceTable
				LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: ReadForeignDeviceTable is not supported")
					% layerStack.id;
				IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::ReadForeignDeviceTableNack );
				Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
				break;
			}

			case IpLpdu::DeleteForeignDeviceTableEntry:
			{
				IpLpduDeleteForeignDeviceTableEntry deleteForeignDeviceTableEntry( lpdu );

				if ( Interface::global().layerStackMode() == Interface::DirectMode )
				{
					if ( !Interface::global().bbmd.processDeleteForeignDeviceTableEntry( deleteForeignDeviceTableEntry ) )
					{
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: Can't process DeleteForeignDeviceTableEntry(%s)")
							% layerStack.id
							% Address::adrToText( deleteForeignDeviceTableEntry.foreignDeviceAddress() );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::DeleteForeignDeviceTableEntryNack );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
					else
					{
						LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: DeleteForeignDeviceTableEntry(%s)")
							% layerStack.id
							% Address::adrToText( deleteForeignDeviceTableEntry.foreignDeviceAddress() );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::SuccessfullCompletion );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
				}
				else // Interface::NatMode
				{
					if ( deleteForeignDeviceTableEntry.foreignDeviceAddress() != layerStack.id.natAddress() )
					{
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: DeleteForeignDeviceTableEntry(%s) is only supported for %s")
							% layerStack.id
							% Address::adrToText( deleteForeignDeviceTableEntry.foreignDeviceAddress() )
							% Address::adrToText( layerStack.id.natAddress() );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::DeleteForeignDeviceTableEntryNack );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
					else
					{
						LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: DeleteForeignDeviceTableEntry(%s)")
							% layerStack.id
							% Address::adrToText( deleteForeignDeviceTableEntry.foreignDeviceAddress() );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::SuccessfullCompletion );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
				}
				break;
			}

			case IpLpdu::DistributeBroadcastToNetwork:
			{
				IpLpduDistributeBroadcastToNetwork distributeBroadcastToNetwork( lpdu );

				if ( Interface::global().layerStackMode() == Interface::DirectMode )
				{
					// Propager le broadcast vers le réseau local et vers les BBMD et les Foreign Devices sauf celui qui est à l'origine du message
					LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n DataLinkLayerIP(%s): BBMD: DistributeBroadcastToNetwork from %s")
						% layerStack.id
						% Address::adrToText( event.source );
					if ( !Interface::global().bbmd.processDistributeBroadcastToNetwork( event.source, distributeBroadcastToNetwork ) )
					{
						LoggerDataLinkLayer(DEVIO_SCR_RED, "\n DataLinkLayerIP(%s): BBMD: Can't process DistributeBroadcastToNetwork from %s")
							% layerStack.id
							% Address::adrToText( event.source );
						IpLpduBvlcResult bvlcResult( IpLpduBvlcResult::DistributeBroadcastToNetworkNack );
						Interface::global().channelIP().sendTo( layerStack.id, event.source, bvlcResult.lpdu() );
					}
				}

				UNITDATA_indication( event.source, true, distributeBroadcastToNetwork.npdu() );
				break;
			}

			case IpLpdu::OriginalUnicastNpdu:
			{
				IpLpduOriginalUnicastNpdu originalUnicastNpdu( lpdu );
				UNITDATA_indication( event.source, false, originalUnicastNpdu.npdu() );
				break;
			}

			case IpLpdu::OriginalBroadcastNpdu:
			{
				IpLpduOriginalBroadcastNpdu originalBroadcastNpdu( lpdu );

				// Propager le broadcast vers les BBMD et les Foreign Devices
				Interface::global().bbmd.processOriginalBroadcastNpdu( event.source, originalBroadcastNpdu );

				UNITDATA_indication( event.source, true, originalBroadcastNpdu.npdu() );
				break;
			}
		}
	}
}


} }
