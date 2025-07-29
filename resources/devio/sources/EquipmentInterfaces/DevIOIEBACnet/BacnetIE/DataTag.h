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

#ifndef _bacnetie_DataTag_h_
#define _bacnetie_DataTag_h_

#include "BACnetIE/PduIterator.h"
#include <list>
#include <vector>
#include <ostream>
#include <boost/operators.hpp>

namespace DevIO { namespace BACnetIE
{

	enum OptionMode
	{
		Required,
		Optional
	};

	enum EmptyValueType
	{
		EmptyValue
	};

	enum NullValueType
	{
		NullValue
	};

	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorNoValue )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorTooManyValues )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorBadPdu )
	DEFINE_ERROR_MESSAGE_EXCEPTION( ErrorUnsupportedCharacterSet )

	class AnyTag;
	class AnyPrimitiveTag;

	#define DEFINE_TAG_AFFECTATION_FROM_ANY( ClassName ) \
		ClassName & operator=(const AnyTag & rhs) \
		{ \
			decodeFromAny( rhs ); \
			return *this; \
		}

	#define DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( ClassName ) \
		DEFINE_TAG_AFFECTATION_FROM_ANY( ClassName ) \
		ClassName & operator=(const AnyPrimitiveTag & rhs) \
		{ \
			decodeFromAnyPrimitive( rhs ); \
			return *this; \
		}


	class Tag
	{
		public:
			Tag();
			Tag(const Tag & rhs);
			virtual ~Tag();
			Tag & operator=(const Tag & rhs);

			virtual bool hasValue() const = 0;
			virtual void clear() = 0;

			std::string encode() const;
			bool encode(std::ostream & os) const;

			void decode(const std::string & pdu);
			void decode(PduIterator & pduIterator);

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const = 0;

		protected:
			enum { NoContext = 0xFF };

			enum ConstructedType
			{
				OpeningType = 6,
				ClosingType = 7
			};

			/// Spec 20.2.1.2
			struct InitialOctet
			{
				unsigned char tagNumber;
				bool tagClass;
				unsigned char lengthOrValueOrType;

				void encode(std::ostream & os);
				void decode(PduIterator & pduIterator);
			};

			class OptionModeCache
			{
				public:
					OptionModeCache(Tag * tag);
					~OptionModeCache();
					const OptionMode & original() const;
					OptionMode & actual() const;

				private:
					Tag * m_tag;
					OptionMode m_optionMode;
			};

			virtual void doEncode(std::ostream & os) const = 0;
			virtual bool doDecode(PduIterator & pduIterator) = 0;

			void decodeFromAny(const AnyTag & rhs);

			static bool decodeTag(Tag * tag, PduIterator & pduIterator);

			OptionMode m_optionMode;
			unsigned char m_context;

		friend class OptionModeCache;
		friend class ConstructedData;
	};

	std::ostream & operator<<(std::ostream & os, const Tag & rhs);

	class PrimitiveTag : public Tag
	{
		public:
			// Spec 20.2.1.4
			enum ApplicationType
			{
				NullType,
				BooleanType,
				UnsignedIntegerType,
				SignedIntegerType,
				RealType,
				DoubleType,
				OctetStringType,
				CharacterStringType,
				BitStringType,
				EnumeratedType,
				DateType,
				TimeType,
				BACnetObjectIdentifierType
			};

			virtual unsigned char dataType() const = 0;

			virtual bool hasValue() const;
			virtual void clear();

		protected:
			PrimitiveTag();

			void encodeInitialOctets(std::ostream & os, unsigned char dataType, unsigned long lengthOrValueOrType) const;
			bool decodeInitialOctets(PduIterator & pduIterator, unsigned char dataType, unsigned long & lengthOrValueOrType) const;

			void decodeFromAnyPrimitive(const AnyPrimitiveTag & rhs);

			bool m_hasValue;

		private:
			bool throwErrorBadPdu(const char * message) const;
	};

	/// Spec 20.2.2
	class NullTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( NullTag )

			virtual unsigned char dataType() const;

			NullTag & operator=(const NullValueType &);

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
	};

	/// Spec 20.2.3
	class BooleanTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( BooleanTag )

			virtual unsigned char dataType() const;

			BooleanTag & operator=(const bool & rhs);
			operator const bool &() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			bool m_value;
	};

	/// Spec 20.2.4 et Spec 20.2.11
	class UnsignedIntegerTagBase : public PrimitiveTag, public boost::equality_comparable< UnsignedIntegerTagBase >
	{
		public:
			bool operator==(const UnsignedIntegerTagBase & rhs) const;

		protected:
			UnsignedIntegerTagBase() {}

			unsigned long m_value;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
	};

	/// Spec 20.2.4
	class UnsignedIntegerTag : public UnsignedIntegerTagBase
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( UnsignedIntegerTag )

			virtual unsigned char dataType() const;

			UnsignedIntegerTag & operator=(const unsigned long & rhs);
			operator const unsigned long &() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;
	};

	/// Spec 20.2.5
	class SignedIntegerTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( SignedIntegerTag )

			virtual unsigned char dataType() const;

			SignedIntegerTag & operator=(const long & rhs);
			operator const long &() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			long m_value;
	};

	/// Spec 20.2.6 et 20.2.7
	template <class T, PrimitiveTag::ApplicationType applicationType>
	class FloatingPointTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( FloatingPointTag )

			virtual unsigned char dataType() const
			{
				return applicationType;
			}


			FloatingPointTag & operator=(const T & rhs)
			{
				m_value.f = rhs;
				m_hasValue = true;
				return *this;
			}

			operator const T &() const
			{
				return m_value.f;
			}

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const
			{
				if ( m_hasValue )
				{
					os << m_value.f;
				}
				else
				{
					os << "Real or Double with no value";
				}
			}

		private:
			virtual void doEncode(std::ostream & os) const
			{
				encodeInitialOctets( os, applicationType, sizeof( T ) );

				for ( int i = 1; i <= sizeof( T ); ++i )
				{
					os << m_value.c[ sizeof( T ) - i ];
				}
			}

			virtual bool doDecode(PduIterator & pduIterator)
			{
				unsigned long length;
				if ( !decodeInitialOctets(pduIterator, applicationType, length) ) return false;

				if ( length != sizeof( T ) )
					throw ErrorBadPdu("Error: bad PDU tag length");

				for ( int i = 1; i <= sizeof( T ); ++i )
				{
					m_value.c[ sizeof( T ) - i ] = *pduIterator++;
				}

				m_hasValue = true;
				return true;
			}

			union
			{
				T f;
				unsigned char c[ sizeof( T ) ];
			} m_value;
	};

	/// Spec 20.2.6
	typedef FloatingPointTag<float, PrimitiveTag::RealType> RealTag;

	/// Spec 20.2.7
	typedef FloatingPointTag<double, PrimitiveTag::DoubleType> DoubleTag;

	/// Spec 20.2.8
	class OctetStringTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( OctetStringTag )

			virtual unsigned char dataType() const;

			OctetStringTag & operator=(const std::string & rhs);
			operator const std::string &() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			std::string m_value;
	};

	/// Spec 20.2.9
	class CharacterStringTag : public PrimitiveTag
	{
		public:
			#define FOR_EACH_CHARACTER_SET( doMacro ) \
				doMacro( ANSI_X3_4,				0 ) \
				doMacro( IBM_MICROSOFT_DBCS,	1 ) \
				doMacro( JIS_C_6226,			2 ) \
				doMacro( UCS_4,					3 ) \
				doMacro( UCS_2,					4 ) \
				doMacro( ISO_8859_1,			5 ) \

			#define DECLARE_CHARACTER_SET( name, value ) name = value,
			enum CharacterSet
			{
				FOR_EACH_CHARACTER_SET( DECLARE_CHARACTER_SET )
			};
			#undef DECLARE_CHARACTER_SET

			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( CharacterStringTag )

			virtual unsigned char dataType() const;

			CharacterStringTag & setAnsiX34(const std::string & rhs);
			CharacterStringTag & setIso88591(const std::string & rhs);
			const std::string & asAnsiX34() const;
			const std::string & asIso88591() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;
			const char * characterSetAsText() const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			CharacterSet m_characterSet;
			unsigned short m_codePage;
			std::string m_value;
	};

	/// Spec 20.2.10
	class BitStringTagBase : public PrimitiveTag
	{
		public:
			virtual unsigned char dataType() const;

			void traceBitStringTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const;
			virtual const char * indexTypeToText(const int & index) const = 0;

		protected:
			BitStringTagBase( std::vector<bool>::size_type size );

			std::vector<bool> m_value;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
	};

	class BitStringTagWithAccessor : public BitStringTagBase
	{
		public:
			class Bit
			{
				public:
					Bit(BitStringTagWithAccessor & bitStringTag, std::vector<bool>::reference value);

					Bit & operator=(const bool & rhs);
					operator bool() const;

				private:
					BitStringTagWithAccessor & m_bitStringTag;
					std::vector<bool>::reference m_value;
			};

			virtual void clear();
			void setAllTo(bool value);

		protected:
			BitStringTagWithAccessor( std::vector<bool>::size_type size );

		private:
			void setHasValue();

		friend Bit;
	};

	class BitStringTag : public BitStringTagBase
	{
		public:
			BitStringTag();

			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( BitStringTag )

			virtual const char * indexTypeToText(const int & index) const;
			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual bool doDecode(PduIterator & pduIterator);
	};

	#define ASN_BIT_STRING( ClassName, indexMax ) \
		struct ClassName; \
		class BitStringBase##ClassName : public BitStringTagWithAccessor \
		{ \
			protected: \
				typedef ClassName ActualClass; \
				BitStringBase##ClassName() : BitStringTagWithAccessor( indexMax ) , m_className( #ClassName ) {} \
				const char * m_className; \
		}; \
		struct ClassName : public BitStringBase##ClassName

	#define DECLARE_BIT_STRING_INDEX( name, value ) name = value,
	#define RETURN_BIT_STRING_INDEX_AS_TEXT( name, value ) case value: return #name;

	#define SET_TAG_INDEXES \
		DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( ActualClass ) \
		enum IndexType \
		{ \
			TAG_INDEXES( DECLARE_BIT_STRING_INDEX ) \
		}; \
		ActualClass & operator=(bool value) \
		{ \
			setAllTo( value ); \
			return *this; \
		} \
		Bit operator[](const IndexType & index) \
		{ \
			return Bit( *this, m_value[ index ] ); \
		} \
		std::vector<bool>::const_reference operator[](const IndexType & index) const \
		{ \
			return m_value[ index ]; \
		} \
		virtual const char * indexTypeToText(const int & index) const \
		{ \
			switch (index) \
			{ \
				TAG_INDEXES( RETURN_BIT_STRING_INDEX_AS_TEXT ) \
				default: return "?"; \
			} \
		} \
		virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const \
		{ \
			traceBitStringTo(os, m_className, indent, addIndent); \
		}


	/// Spec 20.2.11
	class EnumeratedTagBase : public UnsignedIntegerTagBase
	{
		public:
			virtual unsigned char dataType() const;

			void traceEnumeratedTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const;
			virtual bool setNumeric(unsigned long numericValue) = 0;
			virtual bool setText(const std::string & textValue) = 0;
			unsigned long asNumeric() const;
			const char * asText() const;
			virtual const char * valueTypeToText(unsigned long numericValue) const = 0;
	};

	class EnumeratedTag : public EnumeratedTagBase
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( EnumeratedTag )

			virtual bool setNumeric(unsigned long numericValue);
			virtual bool setText(const std::string & textValue);
			virtual const char * valueTypeToText(unsigned long numericValue) const;
			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;
	};

	#define ASN_ENUMERATED( ClassName ) \
		struct ClassName; \
		class EnumeratedBase##ClassName : public EnumeratedTagBase \
		{ \
			protected: \
				typedef ClassName ActualClass; \
				EnumeratedBase##ClassName() : m_className( #ClassName ) {} \
				const char * m_className; \
		}; \
		struct ClassName : public EnumeratedBase##ClassName

	#define DECLARE_ENUMERATED_VALUE( name, value ) name = value,
	#define SET_ENUMERATED_VALUE_AS_NUMERIC( name, value ) case value: m_value = value; m_hasValue = true; return true;
	#define SET_ENUMERATED_VALUE_AS_TEXT( name, value ) if ( textValue == #name ) { m_value = value; m_hasValue = true; return true; }
	#define RETURN_ENUMERATED_VALUE_AS_TEXT( name, value ) case value: return #name;

	#define SET_TAG_VALUES \
		DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( ActualClass ) \
		enum ValueType \
		{ \
			TAG_VALUES( DECLARE_ENUMERATED_VALUE ) \
		}; \
		ActualClass() {} \
		ActualClass(const ValueType & rhs) \
		{ \
			m_value = rhs; \
			m_hasValue = true; \
		} \
		ActualClass & operator=(const ValueType & rhs) \
		{ \
			m_value = rhs; \
			m_hasValue = true; \
			return *this; \
		} \
		operator ValueType() const \
		{ \
			return static_cast<ValueType>(m_value); \
		} \
		virtual bool setNumeric(unsigned long numericValue) \
		{ \
			switch (numericValue) \
			{ \
				TAG_VALUES( SET_ENUMERATED_VALUE_AS_NUMERIC ) \
				default: return false; \
			} \
		} \
		virtual bool setText(const std::string & textValue) \
		{ \
			TAG_VALUES( SET_ENUMERATED_VALUE_AS_TEXT ) \
			return false; \
		} \
		virtual const char * valueTypeToText(unsigned long numericValue) const \
		{ \
			switch (numericValue) \
			{ \
				TAG_VALUES( RETURN_ENUMERATED_VALUE_AS_TEXT ) \
				default: return "?"; \
			} \
		} \
		virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const \
		{ \
			traceEnumeratedTo(os, m_className, indent, addIndent); \
		}


	/// Spec 20.2.12
	class DateTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( DateTag )

			enum
			{
				OddMonths = 13,
				EvenMonths = 14,
				LastDayOfMonth = 32,
				Unspecified = 0xFF
			};

			virtual unsigned char dataType() const;

			void setYear(unsigned char year);
			void setMonth(unsigned char month);
			void setMonthDay(unsigned char monthDay);
			void setWeekDay(unsigned char weekDay);
			void setUnspecified();

			unsigned char getYear() const;
			unsigned char getMonth() const;
			unsigned char getMonthDay() const;
			unsigned char getWeekDay() const;
			bool isUnspecified() const;
			bool isValid() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			struct
			{
				unsigned char year;
				unsigned char month;
				unsigned char monthDay;
				unsigned char weekDay;
			} m_value;
	};

	/// Spec 20.2.13
	class TimeTag : public PrimitiveTag
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( TimeTag )

			enum { Unspecified = 0xFF };

			virtual unsigned char dataType() const;

			void setHour(unsigned char hour);
			void setMinute(unsigned char minute);
			void setSecond(unsigned char second);
			void setHundredthsOfSecond(unsigned char hundredthsOfSecond);
			void setUnspecified();

			unsigned char getHour() const;
			unsigned char getMinute() const;
			unsigned char getSecond() const;
			unsigned char getHundredthsOfSecond() const;
			bool isUnspecified() const;
			bool isValid() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			struct
			{
				unsigned char hour;
				unsigned char minute;
				unsigned char second;
				unsigned char hundredthsOfSecond;
			} m_value;
	};

	/// Spec 20.2.14
	class BACnetObjectIdentifierTag : public PrimitiveTag, public boost::totally_ordered< BACnetObjectIdentifierTag >
	{
		public:
			DEFINE_PRIMITIVE_TAG_AFFECTATION_FROM_ANY( BACnetObjectIdentifierTag )

			BACnetObjectIdentifierTag();
			BACnetObjectIdentifierTag(unsigned long objectType, unsigned long instanceNumber);
			explicit BACnetObjectIdentifierTag(unsigned long compositeValue);

			virtual unsigned char dataType() const;

			void setValue(unsigned long objectType, unsigned long instanceNumber);
			void setValue(unsigned long compositeValue);
			unsigned long getObjectType() const;
			unsigned long getInstanceNumber() const;
			unsigned long getCompositeValue() const;

			bool operator<(const BACnetObjectIdentifierTag & rhs) const;
			bool operator==(const BACnetObjectIdentifierTag & rhs) const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			union
			{
				struct
				{
					unsigned long instanceNumber : 22;
					unsigned long objectType : 10;
				} s;
				unsigned long ul;
			} m_value;
	};

	class ConstructedData : public Tag
	{
		protected:
			ConstructedData() {}
			void encodeConstructedTag(std::ostream & os, ConstructedType constructedType) const;
			bool decodeConstructedTag(PduIterator & pduIterator, ConstructedType constructedType);

			static void setTagOption(Tag & tag, OptionMode optionMode);
			static void setTagOption(Tag & tag, OptionMode optionMode, unsigned char context);

		private:
			bool throwErrorBadPdu(ConstructedType constructedType, const char * message) const;
	};

	class ConstructedFields : public ConstructedData
	{
		public:
			virtual bool hasValue() const;
			virtual void clear();

		protected:
			ConstructedFields() {}
			ConstructedFields(const ConstructedFields & rhs);
			ConstructedFields & operator=(const ConstructedFields & rhs);

			typedef std::list<Tag *> Fields;
			Fields m_fields;

			typedef std::list<const char *> FieldNames;
			FieldNames m_fieldNames;
	};

	class SequenceEmpty : public ConstructedFields
	{
		public:
			virtual bool hasValue() const;
			virtual void clear();

		protected:
			SequenceEmpty();
			void setEmpty();

		private:
			// Indique qu'une Sequence a une valeur, bien qu'elle ne contienne
			// que des champs optionnels dont aucun n'a de valeur.
			bool m_hasEmptyValue;
	};

	/// Spec 20.2.16
	class Sequence : public SequenceEmpty
	{
		protected:
			void addApplicationTag(Tag & tag, const char * name, OptionMode optionMode);
			void addContextTag(unsigned char context, Tag & tag, const char * name, OptionMode optionMode);
			void traceConstructedFieldsTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
	};

	#define ASN_SEQUENCE( ClassName ) \
		struct ClassName; \
		class SequenceBase##ClassName : public Sequence \
		{ \
			protected: \
				typedef ClassName ActualClass; \
				SequenceBase##ClassName() : m_className( #ClassName ) {} \
				const char * m_className; \
		}; \
		struct ClassName : public SequenceBase##ClassName

	/// Spec 20.2.17
	template <class T>
	class SequenceOf : public ConstructedData, public std::list<T>
	{
		public:
			DEFINE_TAG_AFFECTATION_FROM_ANY( SequenceOf )

			SequenceOf()
				: m_hasEmptyValue( false )
			{
			}

			virtual bool hasValue() const
			{
				return m_hasEmptyValue || !empty();
			}

			virtual void clear()
			{
				m_hasEmptyValue = false;
				BaseType::clear();
			}

			SequenceOf & operator=(const EmptyValueType &)
			{
				m_hasEmptyValue = true;
				BaseType::clear();
				return *this;
			}

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const
			{
				if ( hasValue() )
				{
					if ( empty() )
					{
						os << "Empty SequenceOf";
					}
					else
					{
						os	<< "SequenceOf"
							<< std::endl << indent << addIndent << "[";

						size_t index = 0;

						for ( BaseType::const_iterator it = begin(); it != end(); ++it, ++index )
						{
							os << std::endl << indent << addIndent << "<" << std::dec << index << "> = ";
							it->traceTo(os, indent + addIndent, addIndent);
						}

						os << std::endl << indent << addIndent << "]";
					}
				}
				else
				{
					os << "SequenceOf with no value";
				}
			}

		private:
			typedef std::list<T> BaseType;

			virtual void doEncode(std::ostream & os) const
			{
				encodeConstructedTag( os, OpeningType );

				for ( BaseType::const_iterator it = begin(); it != end(); ++it )
				{
					it->encode( os );
				}

				encodeConstructedTag( os, ClosingType );
			}

			virtual bool doDecode(PduIterator & pduIterator)
			{
				if ( !decodeConstructedTag( pduIterator, OpeningType ) ) return false;

				PduIterator beforeItemIterator = pduIterator;
				T tag;

				while ( true )
				{
					setTagOption( tag, Optional );

					if ( !decodeTag(&tag, pduIterator) ) break;

					setTagOption( tag, Required );
					push_back( tag );
					tag.clear();
					beforeItemIterator = pduIterator;
				}

				if ( empty() )
				{
					if ( m_optionMode == Optional && m_context == NoContext ) return false;
					m_hasEmptyValue = true;
				}

				pduIterator = beforeItemIterator;

				decodeConstructedTag( pduIterator, ClosingType );

				return true;
			}

			bool m_hasEmptyValue;
	};

	/// Spec 20.2.18
	class Choice : public ConstructedFields
	{
		protected:
			void addApplicationTag(Tag & tag, const char * name);
			void addContextTag(unsigned char context, Tag & tag, const char * name);
			void traceConstructedFieldsTo(std::ostream & os, const char * className, std::string indent, std::string addIndent) const;

			void setEmpty(); // Not implemented (Déclaré ici pour permettre SET_TAG_FIELDS_OF sur les Choice)

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
	};

	#define ASN_CHOICE( ClassName ) \
		struct ClassName; \
		class ChoiceBase##ClassName : public Choice \
		{ \
			protected: \
				typedef ClassName ActualClass; \
				ChoiceBase##ClassName() : m_className( #ClassName ) {} \
				const char * m_className; \
		}; \
		struct ClassName : public ChoiceBase##ClassName

	/// Permet de définir les champs des Sequence et des Choice
	#define SET_TAG_FIELDS \
		DEFINE_TAG_AFFECTATION_FROM_ANY( ActualClass ) \
		ActualClass() \
		{ \
			setFields(); \
		} \
		ActualClass(const ActualClass & rhs) \
		{ \
			setFields(); \
			*this = rhs; \
		} \
		ActualClass & operator=(const EmptyValueType &) \
		{ \
			setEmpty(); \
			return *this; \
		} \
		virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const \
		{ \
			traceConstructedFieldsTo(os, m_className, indent, addIndent); \
		} \
		void setFields()

	#define ADD_APPLICATION_TAG_REQUIRED( tag ) \
		addApplicationTag( tag, #tag, Required )

	#define ADD_APPLICATION_TAG_OPTIONAL( tag ) \
		addApplicationTag( tag, #tag, Optional )

	#define ADD_APPLICATION_TAG( tag ) \
		addApplicationTag( tag, #tag )

	#define ADD_CONTEXT_TAG_REQUIRED( context, tag ) \
		addContextTag( context, tag, #tag, Required )

	#define ADD_CONTEXT_TAG_OPTIONAL( context, tag ) \
		addContextTag( context, tag, #tag, Optional )

	#define ADD_CONTEXT_TAG( context, tag ) \
		addContextTag( context, tag, #tag )


	/// Spec 20.2.19
	class AnyTag : public ConstructedData
	{
		public:
			AnyTag();

			virtual bool hasValue() const;
			virtual void clear();

			AnyTag & operator=(const Tag & rhs);
			const std::string & subPdu() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);

			bool m_hasValue;
			std::string m_subPdu;
	};

	class AnyPrimitiveTag : public Tag
	{
		public:
			DEFINE_TAG_AFFECTATION_FROM_ANY( AnyPrimitiveTag )

			AnyPrimitiveTag();

			virtual bool hasValue() const;
			virtual void clear();

			AnyPrimitiveTag & operator=(const PrimitiveTag & rhs);
			const std::string & subPdu() const;
			unsigned char dataType() const;

			virtual void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;

		private:
			virtual void doEncode(std::ostream & os) const;
			virtual bool doDecode(PduIterator & pduIterator);
			bool throwErrorBadPdu(const char * message) const;

			bool m_hasValue;
			std::string m_subPdu;
			unsigned char m_dataType;
	};

} }

#endif // _bacnetie_DataTag_h_
