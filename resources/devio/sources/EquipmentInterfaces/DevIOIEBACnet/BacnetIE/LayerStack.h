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

#ifndef _bacnetie_LayerStack_h_
#define _bacnetie_LayerStack_h_

#include "BACnetIE/LayerStackId.h"
#include "DevIoKitMemory.h"

namespace DevIO { namespace BACnetIE
{

	class PendingConfirmedRequests;
	class ApplicationLayer;
	class NetworkLayer;
	class DataLinkLayer;

	class LayerStack
	{
		public:
			typedef DevIOSharedPtr<LayerStack> Ptr;

			LayerStack(const LayerStackId& aId);
			~LayerStack();

			PendingConfirmedRequests & pendingConfirmedRequests();
			ApplicationLayer & applicationLayer();
			NetworkLayer & networkLayer();
			DataLinkLayer & dataLinkLayer();

			const LayerStackId id;

		private:
			PendingConfirmedRequests * m_pendingConfirmedRequests;
			ApplicationLayer * m_applicationLayer;
			NetworkLayer * m_networkLayer;
			DataLinkLayer * m_dataLinkLayer;
			std::string m_hubEndpoint;
	};

} }

#endif // _bacnetie_LayerStack_h_
