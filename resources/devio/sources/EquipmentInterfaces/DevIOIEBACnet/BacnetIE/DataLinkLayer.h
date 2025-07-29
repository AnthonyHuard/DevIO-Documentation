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

#ifndef _bacnetie_DataLinkLayer_h_
#define _bacnetie_DataLinkLayer_h_

#include <string>

namespace DevIO { namespace BACnetIE
{
	class EventChannelIP;
	class EventChannelSC;
	class LayerStack;

	class DataLinkLayer
	{
		public:
			virtual ~DataLinkLayer();

			virtual void UNITDATA_request(	const std::string & destination,
											const std::string & npdu );

			void UNITDATA_indication(	const std::string & source,
										bool multicastOrBroadcast,
										const std::string & npdu );

			virtual void processEvent(const EventChannelIP & event);
			virtual void processEvent(const EventChannelSC & event);

			static const char * const broadcastAddress;

			LayerStack & layerStack;

		protected:
			DataLinkLayer(LayerStack & layerStack);
	};

} }

#endif // _bacnetie_DataLinkLayer_h_
