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

#ifndef _bacnetie_LayerStacks_h_
#define _bacnetie_LayerStacks_h_

#include "BACnetIE/LayerStack.h"
#include "DevIoKitMemory.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class LayerStacks
	{
		public:
			LayerStack::Ptr findOrCreate(const LayerStackId& id);
			LayerStack::Ptr find(const LayerStackId & id) const;
			void clear();

		private:
			typedef std::map<LayerStackId, LayerStack::Ptr> LayerStackMap;
			LayerStackMap m_layerStacks;
	};

} }

#endif // _bacnetie_LayerStacks_h_
