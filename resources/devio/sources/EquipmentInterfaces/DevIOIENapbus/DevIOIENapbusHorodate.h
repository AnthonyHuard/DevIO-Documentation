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

#ifndef DevIOIENapbusHorodate_h
#define DevIOIENapbusHorodate_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
}

#include <iosfwd>

//-----------------------------------------------------------------------------
/// @brief Représente un horodatage dans un équipement Napac
class DevIOIENapbusHorodate
{
	public:
		enum { Year, Month, Day, Hour, Minute, Second, HorodateSize };

		DevIOIENapbusHorodate();
		DevIOIENapbusHorodate(const _DEVIO_TIME & time);
		DevIOIENapbusHorodate & operator=(const _DEVIO_TIME & time);

		operator _DEVIO_TIME() const;

		bool operator<(const DevIOIENapbusHorodate & rhs) const;

		USHORT decode(BYTE * pduFirst, BYTE * pduLast);
		USHORT encode(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const;

		friend std::ostream & operator<<(std::ostream & os, const DevIOIENapbusHorodate & horodate);
		friend std::istream & operator>>(std::istream & is, DevIOIENapbusHorodate & horodate);

	private:
		VOID initToDefault();

		_DEVIO_TIME m_time;
};

#endif // DevIOIENapbusHorodate_h
