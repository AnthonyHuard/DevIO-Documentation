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

#ifndef IESintonyActionReadWriteData_h
#define IESintonyActionReadWriteData_h

#include "IESintonyAction.h"
#include "DevIoKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture/écriture de données
class IESintonyActionReadWriteData : public IESintonyAction
{
	public:
		IESintonyActionReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
	protected:
		virtual bool active();
		virtual void clean();
		void setAllDataState(e_DEVIO_Status usState);

		bool m_active;
		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
};

#endif // IESintonyActionReadData_h
