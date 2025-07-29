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

#ifndef _bacnetie_ActionReadPropertyMultiple_h_
#define _bacnetie_ActionReadPropertyMultiple_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/DataTypes.h"
#include "BACnetIE/ApplicationLayerTsm.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class ActionReadPropertyMultiple : public Action
	{
		protected:
			class PropertyAny
			{
				public:
					typedef DevIOSharedPtr<PropertyAny> Ptr;

					virtual ~PropertyAny();

					virtual void setValue(const AnyTag & value) = 0;

					void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;
					virtual void traceValueTo(std::ostream & os, std::string indent, std::string addIndent) const = 0;

					USHORT & status;
					const ASN::BACnetPropertyIdentifier propertyIdentifier;
					const UnsignedIntegerTag propertyArrayIndex;

				protected:
					PropertyAny(	USHORT & aStatus,
									const ASN::BACnetPropertyIdentifier & aPropertyIdentifier,
									const UnsignedIntegerTag & aPropertyArrayIndex );
			};

			template <class T>
			class Property : public PropertyAny
			{
				public:
					typedef DevIOSharedPtr<Property> Ptr;

					Property(	T & aTag,
								USHORT & aStatus,
								const ASN::BACnetPropertyIdentifier & aPropertyIdentifier,
								const UnsignedIntegerTag & aPropertyArrayIndex )
						: PropertyAny( aStatus, aPropertyIdentifier, aPropertyArrayIndex )
						, tag( aTag )
					{
					}

					virtual void setValue(const AnyTag & value)
					{
						tag = value;
					}

					virtual void traceValueTo(std::ostream & os, std::string indent, std::string addIndent) const
					{
						tag.traceTo(os, indent, addIndent);
					}

					T & tag;
			};

		public:
			typedef DevIOSharedPtr<ActionReadPropertyMultiple> Ptr;

			class Properties : private std::list<PropertyAny::Ptr>
			{
				friend ActionReadPropertyMultiple;

				public:
					template <class T>
					void add(	T & aTag,
								USHORT & aStatus,
								const ASN::BACnetPropertyIdentifier & aPropertyIdentifier,
								const UnsignedIntegerTag & aPropertyArrayIndex = UnsignedIntegerTag() )
					{
						push_back( PropertyAny::Ptr( new Property<T>(aTag, aStatus, aPropertyIdentifier, aPropertyArrayIndex) ) );
					}

				private:
					void populateListOfReadAccessSpecs(ASN::ReadAccessSpecification::ListOfPropertyReferences & listOfPropertyReferences) const;
					void setStatus(USHORT status);
					bool setValues(const ASN::ReadAccessResult::ListOfResults & listOfResults);
					void traceTo(std::ostream & os, std::string indent, std::string addIndent) const;
			};

			ActionReadPropertyMultiple(Equipment & equipment);

			Properties & operator[](const BACnetObjectIdentifierTag & objectIdentifier);

			USHORT status() const;

			struct ValuesTracer
			{
				ValuesTracer( const ActionReadPropertyMultiple & aActionReadPropertyMultiple );

				const ActionReadPropertyMultiple & actionReadPropertyMultiple;
			};

			ValuesTracer traceValues();
			void traceObjectsValuesTo(std::ostream & os, std::string indent, std::string addIndent) const;

		protected:
			typedef std::map<BACnetObjectIdentifierTag, Properties> ObjectsProperties;

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventConfServConfirmPositive & event);
			virtual Result processEvent(const EventConfServConfirmNegative & event);
			virtual Result processEvent(const EventConfServConfirmNegativeError & event);

			void setObjectsPropertiesStatus(USHORT status);
			void traceObjectValuesTo(std::ostream & os, std::string indent, std::string addIndent, ObjectsProperties::const_iterator objectsPropertiesIt) const;

			USHORT m_status;

			ObjectsProperties m_objectsProperties;

			bool m_requestPending;
			ApplicationLayerTsm::Id m_tsmId;
	};

	std::ostream & operator<<(std::ostream & os, const ActionReadPropertyMultiple::ValuesTracer & rhs);

} }

#endif // _bacnetie_ActionReadPropertyMultiple_h_
