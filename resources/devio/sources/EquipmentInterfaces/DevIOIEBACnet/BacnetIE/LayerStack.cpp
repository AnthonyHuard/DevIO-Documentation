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
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include <winsock2.h> // must be included before windows.h
#include "BACnetIE/LayerStack.h"
#include "BACnetIE/PendingConfirmedRequests.h"
#include "BACnetIE/ApplicationLayer.h"
#include "BACnetIE/NetworkLayer.h"
#include "BACnetIE/DataLinkLayerIP.h"
#include "BACnetIE/DataLinkLayerSC.h"

namespace DevIO { namespace BACnetIE
{

LayerStack::LayerStack(const LayerStackId & aId)
	: id( aId )
	, m_networkLayer( 0 )
	, m_dataLinkLayer( 0 )
{
	m_pendingConfirmedRequests = new PendingConfirmedRequests();
	m_applicationLayer = new ApplicationLayer( *this );
	m_networkLayer = new NetworkLayer( *this );

	if(!id.urlEndpoint().empty())
		m_dataLinkLayer = new DataLinkLayerSC( *this );
	else
		m_dataLinkLayer = new DataLinkLayerIP( *this );
}

LayerStack::~LayerStack()
{
	delete m_dataLinkLayer;
	delete m_networkLayer;
	delete m_applicationLayer;
	delete m_pendingConfirmedRequests;
}

PendingConfirmedRequests & LayerStack::pendingConfirmedRequests()
{
	return *m_pendingConfirmedRequests;
}

ApplicationLayer & LayerStack::applicationLayer()
{
	return *m_applicationLayer;
}

NetworkLayer & LayerStack::networkLayer()
{
	return *m_networkLayer;
}

DataLinkLayer & LayerStack::dataLinkLayer()
{
	return *m_dataLinkLayer;
}

} }
