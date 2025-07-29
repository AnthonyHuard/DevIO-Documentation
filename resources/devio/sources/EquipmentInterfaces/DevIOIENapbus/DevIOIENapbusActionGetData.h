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

#ifndef DevIOIENapbusActionGetData_h
#define DevIOIENapbusActionGetData_h

#include "DevIOIENapbusActionGetPutData.h"
#include "DevIOIENapbusActionReadData.h"

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture de données (sans requête DevIO)
class DevIOIENapbusActionGetData	: public DevIOIENapbusActionGetPutData
									, public DevIOIENapbusActionReadData
{
	public:
		DevIOIENapbusActionGetData(USHORT usNumberOfData);

		/// @brief Retourne la valeur de la donnée usDataIndex
		const _DEVIO_VALUE & getValue(USHORT usDataIndex) const;

		VOID setCompatibleDataType(USHORT usDataIndex, const std::string &, USHORT usLengthMax);
		VOID getValue(USHORT usDataIndex, std::string & value) const;

		#define DEVIOIE_NAPBUS_DECLARE_GETVALUE( DataType ) \
			VOID setCompatibleDataType(USHORT usDataIndex, const DataType &); \
			VOID getValue(USHORT usDataIndex, DataType & value) const;

			DEVIOIE_NAPBUS_DECLARE_GETVALUE(BYTE)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(CHAR)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(USHORT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(SHORT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(UINT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(INT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(ULONG)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(LONG)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(FLOAT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(DOUBLE)

		#undef DEVIOIE_NAPBUS_DECLARE_GETVALUE
};

#endif // DevIOIENapbusActionGetData_h
