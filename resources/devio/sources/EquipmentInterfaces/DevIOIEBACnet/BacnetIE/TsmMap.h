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

#ifndef _bacnetie_TsmMap_h_
#define _bacnetie_TsmMap_h_

#include "DevIoKitMemory.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	template <class Layer, class Tsm> class Tsms;

	template <class Layer, class Tsm>
	class TsmAutoErasePtr
	{
		private:
			typedef Tsms<Layer, Tsm> Tsms;
			typedef DevIOSharedPtr<Tsm> TsmPtr;

		public:
			TsmAutoErasePtr( Tsms & tsms, TsmPtr & tsm )
				: m_tsms( tsms )
				, m_tsm( tsm )
				, m_owner( true )
			{
			}

			TsmAutoErasePtr( const TsmAutoErasePtr & rhs )
				: m_tsms( rhs.tsms )
				, m_tsm( rhs.m_tsm )
				, m_owner( true )
			{
				rhs.m_owner = false;
			}

			~TsmAutoErasePtr()
			{
				if ( m_owner && m_tsm.get() && m_tsm->state() == Tsm::Idle )
				{
					m_tsms.erase( m_tsm->id );
				}
			}

			operator bool() const
			{
				return m_tsm.get() != 0;
			}

			Tsm * operator->() const
			{
				return m_tsm.get();
			}

		private:
			TsmAutoErasePtr & operator=( const TsmAutoErasePtr & rhs );

			Tsms & m_tsms;
			TsmPtr m_tsm;
			mutable bool m_owner;
	};

	template <class Layer, class Tsm>
	class Tsms
	{
		public:
			typedef TsmAutoErasePtr<Layer, Tsm> TsmAutoErasePtr;

			Tsms()
				: m_layer( 0 )
			{
			}

			void setLayer(Layer * layer)
			{
				m_layer = layer;
			}

			TsmAutoErasePtr findOrCreate( const typename Tsm::Id & id )
			{
				typedef std::pair<TsmMap::iterator, bool> InsertResult;

				InsertResult result = m_tsmMap.insert( TsmMap::value_type( id, TsmPtr() ) );
					
				if ( result.second )
				{
					// Si la Tsm n'existe pas, on l'ajoute
					result.first->second.reset( new Tsm( *m_layer, id ) );
				}
				
				return TsmAutoErasePtr( *this, result.first->second );
			}

			TsmAutoErasePtr find( const typename Tsm::Id & id )
			{
				TsmMap::iterator it = m_tsmMap.find( id );
				if ( it != m_tsmMap.end() )
				{
					return TsmAutoErasePtr( *this, it->second );
				}
				else
				{
					return TsmAutoErasePtr( *this, TsmPtr() );
				}
			}

			virtual void erase( const typename Tsm::Id & id )
			{
				m_tsmMap.erase( id );
			}

		protected:
			Layer * m_layer;

			typedef DevIOSharedPtr<Tsm> TsmPtr;
			typedef std::map<typename Tsm::Id, TsmPtr> TsmMap;
			TsmMap m_tsmMap;
	};

} }

#endif // _bacnetie_TsmMap_h_
