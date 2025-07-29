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

#ifndef _IESMS_pduIterator_h
#define _IESMS_pduIterator_h

#include "Error.h"

namespace DevIO { namespace IESMS {

	//-----------------------------------------------------------------------------
	///

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorEndOfPdu )

	class PduBitIterator
	{
		public:
			PduBitIterator();
			explicit PduBitIterator(const std::string & pdu);
			PduBitIterator(const std::string::const_iterator & first, const std::string::const_iterator & last);

			PduBitIterator & operator++();
			bool operator*() const;
			bool endOfPdu() const;
			size_t remainingSize() const;

		protected:
			void throwErrorEndOfPdu() const;

			std::string::const_iterator m_first;
			std::string::const_iterator m_last;
			size_t m_nbBitsLu;
			size_t m_pduSize;
	};

	class PduIterator
	{
		public:
			PduIterator();
			explicit PduIterator(const std::string & pdu);
			PduIterator(const std::string::const_iterator & first, const std::string::const_iterator & last);

			template <class Type>
			void get( Type & type, size_t nbBits )
			{
				type = static_cast<Type>( getImpl(nbBits) );
			}

			template <>
			void get( float & type, size_t nbBits )
			{
				unsigned long value = getImpl(32);
				type = *reinterpret_cast<float *>( &value );
			}
		
			void get( long & type, size_t nbBits )
			{
				long value = getImpl2(nbBits);
				type = *reinterpret_cast<long *>( &value );
			}
			void decal( size_t nbBits );
			size_t getRemainingSize();
			bool endOfPdu();
		protected:
			unsigned long getImpl( size_t nbBits );
			long getImpl2( size_t nbBits );

			PduBitIterator m_pduBitIterator;
	};

}}

#endif
