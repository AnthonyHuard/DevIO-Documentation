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

#ifndef SmsPdu_h
#define SmsPdu_h

#include "ServError.h"
#include <string>

namespace DevIO { namespace ICModem {

	class PduIterator;

	class SemiOctetPair
	{
		public:
			enum { Padding = 'F' };

			void decode(PduIterator & pduIterator);
			static std::string decodeString(PduIterator & pduIterator, size_t nbDigit);

			char mostSignificantDigit;
			char lessSignificantDigit;

		private:
			static char binToAscii(unsigned char binDigit);
	};

	class TypeOfAddress
	{
		public:
			void decode(PduIterator & pduIterator);

			enum TypeOfNumber
			{
				UnknownTypeOfNumber = 0,
				InternationalNumber = 1,
				NationalNumber = 2,
				NetworkSpecificNumber = 3,
				SubscriberNumber = 4,
				Alphanumeric = 5,
				AbbreviatedNumber = 6,
			};

			enum NumberingPlanIdentification
			{
				UnknownNumberingPlan = 0,
				IsdnOrTelephoneNumberingPlan = 1,
				DataNumberingPlan = 3,
				TelexNumberingPlan = 4,
				NationalNumberingPlan = 8,
				PrivateNumberingPlan = 9,
				ErmesNumberingPlan = 10,
			};

			TypeOfNumber typeOfNumber;
			NumberingPlanIdentification numberingPlanIdentification;
	};

	class SmsRLAddress
	{
		public:
			void decode(PduIterator & pduIterator);
	};

	class SmsTLAddress
	{
		public:
			class UnsupportedTypeOfNumberError : public ServNT::ErrorMessage<UnsupportedTypeOfNumberError> {};
			class BadLengthError : public ServNT::ErrorMessage<BadLengthError> {};

			void decode(PduIterator & pduIterator);

			TypeOfAddress typeOfAddress;
			std::string value;

			static unsigned short maxLength;
	};

	class TpDataCodingScheme
	{
		public:
			enum Alphabet
			{
				DefaultAlphabet,
				EightBitData,
				UCS2,
				ReservedAlphabet
			};

			void decode(PduIterator & pduIterator);

			bool isGeneralDataCodingIndication() const;
			Alphabet alphabet() const;

			unsigned char value;
	};

	class TpServiceCentreTimeStamp
	{
		public:
			void decode(PduIterator & pduIterator);

			SemiOctetPair year;
			SemiOctetPair month;
			SemiOctetPair day;
			SemiOctetPair hour;
			SemiOctetPair minute;
			SemiOctetPair second;
			SemiOctetPair timeZone;
	};
	

	class SmsDeliverPdu
	{
		public:
			void decode(const std::string & pdu);

			SmsRLAddress rpOriginatingAddress;

			struct Flags
			{
				unsigned char tpMessageTypeIndicator : 2;
				unsigned char tpMoreMessagesToSend : 1;
				unsigned char : 2;
				unsigned char tpStatusReportIndication : 1;
				unsigned char tpUserDataHeaderIndicator : 1;
				unsigned char tpReplyPath : 1;
			};

			Flags flags;

			SmsTLAddress tpOriginatingAddress;
			unsigned char tpProtocolIdentifier;
			TpDataCodingScheme tpDataCodingScheme;
			TpServiceCentreTimeStamp tpServiceCentreTimeStamp;
			unsigned char tpUserDataLength;
			unsigned char tpUserHeaderLength;
			unsigned short padding;
			std::string tpUserData;

			std::string userDataDecodeAscii7() const;
			void userDataDecode();

	};

} }

#endif // SmsPdu_h
