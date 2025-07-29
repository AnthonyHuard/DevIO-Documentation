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

#include "BACnetIE/LayerStacks.h"


namespace DevIO { namespace BACnetIE {

LayerStack::Ptr LayerStacks::findOrCreate(const LayerStackId & id)
{
	typedef std::pair<LayerStackMap::iterator, bool> InsertResult;

	InsertResult result = m_layerStacks.insert( LayerStackMap::value_type( id, LayerStack::Ptr() ) );
		
	if ( result.second )
	{
		// Si le LayerStack n'existe pas, on l'ajoute
		result.first->second.reset( new LayerStack(id) );
	}
	
	return result.first->second;
}

LayerStack::Ptr LayerStacks::find(const LayerStackId & id) const
{
	LayerStackMap::const_iterator it = m_layerStacks.find(id);
	if ( it != m_layerStacks.end() )
	{
		return it->second;
	}
	return LayerStack::Ptr();
}

void LayerStacks::clear()
{
	m_layerStacks.clear();
}

} }
