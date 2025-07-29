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

#ifndef _bacnetie_DataDevIO_h_
#define _bacnetie_DataDevIO_h_

#include "BACnetIE/DataTypes.h"
#include "DevIOKitValue.h"

namespace DevIO { namespace BACnetIE
{

	USHORT localTimeToDevioTime(const ASN::BACnetDateTime & localTime, _DEVIO_TIME & devioTime, bool noDst = false);
	USHORT utcTimeToDevioTime(const ASN::BACnetDateTime & utcTime, _DEVIO_TIME & devioTime);
	USHORT devioTimeToLocalTime(const _DEVIO_TIME & devioTime, ASN::BACnetDateTime & localTime);
	USHORT devioTimeToUtcTime(const _DEVIO_TIME & devioTime, ASN::BACnetDateTime & utcTime);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, BooleanTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const BooleanTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, UnsignedIntegerTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const UnsignedIntegerTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, SignedIntegerTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const SignedIntegerTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, RealTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const RealTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, DoubleTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const DoubleTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, CharacterStringTag & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const CharacterStringTag & rhs);

	USHORT operator>>(const DevIO::kit::ConstValue & lhs, EnumeratedTagBase & rhs);
	USHORT operator<<(DevIO::kit::Value & lhs, const EnumeratedTagBase & rhs);


	#define DUMMY_BACNET_CONVERSION_OPERATORS_FOR_TEST( Type ) \
		inline USHORT operator>>(const DevIO::kit::ConstValue & lhs, Type & rhs) { return DEVIO_NOT_SUPPORTED; } \
		inline USHORT operator<<(DevIO::kit::Value & lhs, const Type & rhs) { return DEVIO_NOT_SUPPORTED; }

	DUMMY_BACNET_CONVERSION_OPERATORS_FOR_TEST( BACnetObjectIdentifierTag )
	DUMMY_BACNET_CONVERSION_OPERATORS_FOR_TEST( AnyTag )
	DUMMY_BACNET_CONVERSION_OPERATORS_FOR_TEST( ASN::BACnetPriorityArray )
	DUMMY_BACNET_CONVERSION_OPERATORS_FOR_TEST( ASN::BACnetDeviceObjectPropertyReference )


	#define DO_MACRO_FOR_BACNET_TAG( doMacro, Type ) \
		doMacro( #Type, Type##Tag )

	#define DO_MACRO_FOR_BACNET_ASN( doMacro, Type ) \
		doMacro( #Type, ASN::Type )

	#define FOR_EACH_BACNET_TYPE( doMacro ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, Boolean ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, UnsignedInteger ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, SignedInteger ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, Real ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, Double ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, CharacterString ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetBinaryPV ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetEventState ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetLifeSafetyState ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetLifeSafetyMode ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetProgramState ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetProgramRequest ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetProgramError ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, BACnetObjectIdentifier ) \
		DO_MACRO_FOR_BACNET_TAG( doMacro, Any ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetPriorityArray ) \
		DO_MACRO_FOR_BACNET_ASN( doMacro, BACnetDeviceObjectPropertyReference ) \

} }

#endif // _bacnetie_DataDevIO_h_
