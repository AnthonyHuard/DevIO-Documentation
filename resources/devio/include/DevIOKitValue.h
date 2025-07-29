//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef DevIOKitValue_h
#define DevIOKitValue_h

#include "DevIOKit.h"
#include <string>
#include <vector>

namespace DevIO { namespace kit
{

	class DEVIO_KIT ConstValue
	{
		public:
			const _DEVIO_VALUE & value() const;
			void copyTo(_DEVIO_VALUE & destination) const;

			const e_DEVIO_Objects type;

			static void arrayDelimiters(const std::string st, const std::string se, const std::string en);

			static std::string arrayStart;
			static std::string arraySeparator;
			static std::string arrayEnd;

		protected:
			ConstValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue);

			const _DEVIO_VALUE & m_value;
	};


	class DEVIO_KIT Value : public ConstValue
	{
		public:
			_DEVIO_VALUE & value();
			void reset();

		protected:
			Value(e_DEVIO_Objects aType, _DEVIO_VALUE & aValue);
	};


	class DEVIO_KIT AutoValue : public Value
	{
		public:
			AutoValue(e_DEVIO_Objects aType, USHORT bufferNbElementMax = 0, e_DEVIO_Objects bufferType = DEVIO_DATA_USHORT);
			AutoValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue);
			AutoValue(const AutoValue & rhs);
			~AutoValue();
			AutoValue & operator=(const AutoValue & rhs);

			static USHORT typeSize(e_DEVIO_Objects aType);
			static USHORT typeSize(USHORT aType);

		protected:
			void initBuffer(USHORT bufferLengthMax, e_DEVIO_Objects bufferType);

			_DEVIO_VALUE m_value;
	};


	class DEVIO_KIT RefValue : public Value
	{
		public:
			RefValue(e_DEVIO_Objects aType, _DEVIO_VALUE & aValue);
			RefValue & operator=(const Value & rhs);
};


	class DEVIO_KIT ConstRefValue : public ConstValue
	{
		public:
			ConstRefValue(e_DEVIO_Objects aType, const _DEVIO_VALUE & aValue);
	};


	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, bool & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, char & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, signed char & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, unsigned char & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, short & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, unsigned short & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, int & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, unsigned int & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, long & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, unsigned long & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, long long & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, unsigned long long & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, float & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, double & rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::string & rhs);

	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<AutoValue> & rhs);

	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<bool>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<char>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<short>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<long>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<long long>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<int>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<float>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<double>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<unsigned short>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<unsigned int>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<unsigned long>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<unsigned long long>& rhs);
	DEVIO_KIT USHORT operator>>(const ConstValue & lhs, std::vector<byte>& rhs);

	DEVIO_KIT USHORT operator<<(Value & lhs, bool rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, char rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, signed char rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, unsigned char rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, short rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, unsigned short rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, int rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, unsigned int rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, long rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, unsigned long rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, long long rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, unsigned long long rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, float rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, double rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const char * rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const signed char * rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const unsigned char * rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const std::string & rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const VARIANT & rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, const Value & rhs);

	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<bool> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<char> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<short> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<long> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<long long> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<int> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<float> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<double> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<unsigned short> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<unsigned int> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<unsigned long> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<unsigned long long> rhs);
	DEVIO_KIT USHORT operator<<(Value & lhs, std::vector<byte> rhs);
} }

#endif // DevIOKitValue_h
