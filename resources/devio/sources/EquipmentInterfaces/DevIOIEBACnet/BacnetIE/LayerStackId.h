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

#ifndef _bacnetie_LayerStackId_h_
#define _bacnetie_LayerStackId_h_

#include <string>

namespace DevIO { namespace BACnetIE
{

	class LayerStackId
	{
		public:
			LayerStackId(const std::string & aNatAddress, std::string urlEndpoint = "");
		
			bool operator<(const LayerStackId & rhs) const;
			bool operator==(const LayerStackId & rhs) const;
			bool operator!=(const LayerStackId & rhs) const;

			const std::string & natAddress() const
				{ return m_natAddress; }

			const std::string& urlEndpoint() const
				{ return m_urlEndpoint; }

			static LayerStackId Local;

		private:
			std::string m_natAddress;
			std::string m_urlEndpoint;

		friend std::ostream & operator<<(std::ostream & os, const LayerStackId & rhs);
	};

} }

#endif // _bacnetie_LayerStackId_h_
