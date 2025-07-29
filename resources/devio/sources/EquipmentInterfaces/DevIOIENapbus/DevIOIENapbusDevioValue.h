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

#ifndef DevIOIENapbusDevioValue_h
#define DevIOIENapbusDevioValue_h

#define INCL_BASE
#include <windows.h>	      

#include "DevIO.h"

#include <string>

//-----------------------------------------------------------------------------
/// @brief Wrapper C++ de la structure _DEVIO_VALUE
class DevIOIENapbusDevioValue
{
	public:
		DevIOIENapbusDevioValue();
		DevIOIENapbusDevioValue(e_DEVIO_Objects type);
		DevIOIENapbusDevioValue(e_DEVIO_Objects type, const _DEVIO_VALUE & value);
		DevIOIENapbusDevioValue(const DevIOIENapbusDevioValue & rhs);
		~DevIOIENapbusDevioValue();

		DevIOIENapbusDevioValue & operator=(const DevIOIENapbusDevioValue & rhs);
		DevIOIENapbusDevioValue & set(e_DEVIO_Objects type, const _DEVIO_VALUE & value);

		const _DEVIO_VALUE * operator->() const;
		const _DEVIO_VALUE & operator*() const;

		DevIOIENapbusDevioValue & operator=(const std::string & rhs);

		e_DEVIO_Objects type() const;

	private:
		void clean();
		void copyBuffer();

		e_DEVIO_Objects m_type;
		_DEVIO_VALUE m_value;
};

#endif // DevIOIENapbusDevioValue_h
