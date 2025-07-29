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

#ifndef DevIOIENapbusActionPutData_h
#define DevIOIENapbusActionPutData_h

#include "DevIOIENapbusActionGetPutData.h"
#include "DevIOIENapbusActionWriteData.h"
#include "DevIOIENapbusDevioValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture de données (sans requête DevIO)
class DevIOIENapbusActionPutData	: public DevIOIENapbusActionGetPutData
									, public DevIOIENapbusActionWriteData
{
	public:
		DevIOIENapbusActionPutData(USHORT usNumberOfData);

		/// @brief Retourne la valeur de la donnée usDataIndex
		_DEVIO_VALUE & value(USHORT usDataIndex);

		/// @brief Spécifie la valeur de la donnée usDataIndex
		VOID setValue(USHORT usDataIndex, const DevIOIENapbusDevioValue & aValue);

		VOID setValue(USHORT usDataIndex, const std::string & aValue);

		#define DEVIOIE_NAPBUS_DECLARE_SETVALUE( DataType ) \
			VOID setValue(USHORT usDataIndex, const DataType & aValue);

			DEVIOIE_NAPBUS_DECLARE_SETVALUE(BYTE)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(CHAR)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(USHORT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(SHORT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(UINT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(INT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(ULONG)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(LONG)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(FLOAT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(DOUBLE)

		#undef DEVIOIE_NAPBUS_DECLARE_SETVALUE
};

#endif // DevIOIENapbusActionPutData_h
