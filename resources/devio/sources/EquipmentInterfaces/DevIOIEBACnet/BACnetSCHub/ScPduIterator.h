//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2023					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _bacnetschub_ScPduIterator_h_
#define _bacnetschub_ScPduIterator_h_

#include <ServError.h>

namespace DevIO { namespace BACnetSCHub {

	class ErrorEndOfScPdu : public ServNT::ErrorMessage<ErrorEndOfScPdu> {};

	class ScPduIterator
	{
		public:
			ScPduIterator();
			explicit ScPduIterator(const std::string& pdu);
			ScPduIterator(const std::string::const_iterator& first, const std::string::const_iterator& last);

			ScPduIterator& operator++();
			ScPduIterator operator++(int);
			unsigned char operator*() const;
			ScPduIterator advance(int o);
			bool endOfPdu() const;

			std::string::const_iterator first;
			std::string::const_iterator last;

		private:
			void throwErrorEndOfPdu() const;
	};
}}
#endif // _bacnetschub_ScPduIterator_h_
