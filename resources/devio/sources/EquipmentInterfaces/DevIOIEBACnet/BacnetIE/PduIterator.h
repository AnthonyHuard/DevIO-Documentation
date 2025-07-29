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

#ifndef _bacnetie_PduIterator_h_
#define _bacnetie_PduIterator_h_

#include "BACnetIE/Error.h"

namespace DevIO { namespace BACnetIE
{

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorEndOfPdu )

	class PduIterator
	{
		public:
			PduIterator();
			explicit PduIterator(const std::string & pdu);
			PduIterator(const std::string::const_iterator & first, const std::string::const_iterator & last);

			PduIterator & operator++();
			PduIterator operator++(int);
			unsigned char operator*() const;
			bool endOfPdu() const;

			std::string::const_iterator first;
			std::string::const_iterator last;

		private:
			void throwErrorEndOfPdu() const;

	};

} }

#endif // _bacnetie_PduIterator_h_
