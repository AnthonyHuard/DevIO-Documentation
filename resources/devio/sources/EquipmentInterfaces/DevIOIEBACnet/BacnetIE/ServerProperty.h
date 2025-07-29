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

#ifndef _bacnetie_ServerProperty_h_
#define _bacnetie_ServerProperty_h_

#include "BACnetIE/DataTypes.h"

namespace DevIO { namespace BACnetIE
{

	class ServerPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ServerPropertyBase> Ptr;

			virtual ~ServerPropertyBase();

			virtual AnyTag getValue(const UnsignedIntegerTag & propertyArrayIndex) = 0;

			const bool optional;

		protected:
			ServerPropertyBase(bool aOptional);
	};

	template <class T>
	class ServerPropertyScalar : public ServerPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ServerPropertyScalar> Ptr;

			ServerPropertyScalar(const T & aTag, bool aOptional)
				: ServerPropertyBase( aOptional )
				, tag( aTag )
			{
			}

			virtual AnyTag getValue(const UnsignedIntegerTag & propertyArrayIndex)
			{
				if ( propertyArrayIndex.hasValue() )
				{
					ASN::Error error;
					error.errorClass = ASN::Error::ErrorClass::Property;
					error.errorCode = ASN::Error::ErrorCode::PropertyIsNotAnArray;
					throw error;
				}

				AnyTag anyValue;
				anyValue = tag;
				return anyValue;
			}

			const T & tag;
	};

	template <class T>
	class ServerPropertyArray : public ServerPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ServerPropertyArray> Ptr;

			ServerPropertyArray(const SequenceOf<T> & aTagArray, bool aOptional)
				: ServerPropertyBase( aOptional )
				, tagArray( aTagArray )
			{
			}

			virtual AnyTag getValue(const UnsignedIntegerTag & propertyArrayIndex)
			{
				if ( !propertyArrayIndex.hasValue() )
				{
					AnyTag anyValue;
					anyValue = tagArray;
					return anyValue;
				}
				else if ( propertyArrayIndex == 0 )
				{
					UnsignedIntegerTag arraySize;
					arraySize = tagArray.size();
					AnyTag anyValue;
					anyValue = arraySize;
					return anyValue;
				}
				else if ( propertyArrayIndex <= tagArray.size() )
				{
					SequenceOf<T>::const_iterator tagIt = tagArray.begin();
					for ( unsigned long index = propertyArrayIndex; index > 1; --index )
						++tagIt;
					AnyTag anyValue;
					anyValue = *tagIt;
					return anyValue;
				}
				else
				{
					ASN::Error error;
					error.errorClass = ASN::Error::ErrorClass::Property;
					error.errorCode = ASN::Error::ErrorCode::InvalidArrayIndex;
					throw error;
				}
			}

			const SequenceOf<T> & tagArray;
	};

} }

#endif // _bacnetie_ServerProperty_h_
