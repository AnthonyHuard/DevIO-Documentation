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

#ifndef _bacnetie_ActionDiscovery_h_
#define _bacnetie_ActionDiscovery_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/ActionReadArrayProperty.h"
#include "BACnetIE/ActionReadPropertyMultiple.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"
#include <set>


namespace DevIO { namespace BACnetIE
{

	class PropertyVariableBase
	{
		public:
			typedef DevIOSharedPtr<PropertyVariableBase> Ptr;

			PropertyVariableBase(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, bool optional);
			virtual ~PropertyVariableBase();

			virtual void addTo(ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple) = 0;
			USHORT status() const;

		protected:
			const BACnetObjectIdentifierTag m_objectIdentifier;
			const ASN::BACnetPropertyIdentifier m_propertyIdentifier;
			bool m_optional;
			USHORT m_variableStatus;
	};

	template <class T>
	class PropertyVariable : public PropertyVariableBase
	{
		public:
			typedef DevIOSharedPtr<PropertyVariable> Ptr;

			PropertyVariable(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, bool optional, T & variable)
				: PropertyVariableBase(objectIdentifier, propertyIdentifier, optional)
				, m_variable(variable)
			{
			}

			virtual void addTo(ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple)
			{
				(*actionReadPropertyMultiple)[m_objectIdentifier].add(m_variable, m_variableStatus, m_propertyIdentifier);
			}

		protected:
			T & m_variable;
	};

	class ActionDiscovery;

	class DevioEntityLinkInfo
	{
		public:
			DevioEntityLinkInfo();
			DevioEntityLinkInfo(std::string aValueName, std::string aValueBACnetType, bool aValueIsAlarm, bool aValueHasReliability, DevIO::kit::DiscoveredData *apDataEntityLnkHisto, std::string aAlarmName = "", DevIO::kit::DiscoveredData *apAlarmEntityLnkHisto = NULL);

			bool isValid() const;

			std::string valueName;
			std::string valueBacnetType;
			bool valueIsAlarm;
			bool valueHasReliability;
			DevIO::kit::DiscoveredData *pDataEntityLnkHisto;
			std::string alarmName;
			DevIO::kit::DiscoveredData *pAlarmEntityLnkHisto;
			

	};

	class BACnetObject
	{
		public:
			typedef DevIOSharedPtr<BACnetObject> Ptr;

			virtual ~BACnetObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual void createUnsolicitedHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, ASN::BACnetNotifyType::ValueType notifyType) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			BACnetObjectIdentifierTag objectIdentifier;
			CharacterStringTag objectName;
			CharacterStringTag description;

			mutable std::map<ASN::BACnetPropertyIdentifier::ValueType, DevIO::kit::DiscoveredData> dataEntityLnkHistos;


		protected:
			BACnetObject();

			void fillAddressWithObjectIdentifier(std::ostream & address) const;
			void fillParametersWithPriority16(std::ostream & parameters) const;
			std::string getEntityName(const std::string & nameSuffix) const;
			std::string getEntityDescription(const std::string & nameSuffix) const;
			void createDevioDataEntity(ActionDiscovery & actionDiscovery, const std::string & nameSuffix, ASN::BACnetPropertyIdentifier::ValueType propertyIdentifier, const std::string & bacnetType, e_DEVIO_Objects devioType, e_DEVIO_IOType ioType, bool readReliability) const;
			virtual bool hasReliability() const;

			enum OptionMode
			{
				Required,
				Optional
			};

			template <class T>
			void addProperty(ActionDiscovery & actionDiscovery, ASN::BACnetPropertyIdentifier::ValueType identifier, T & variable, OptionMode optionMode = Required)
			{
				ASN::BACnetPropertyIdentifier propertyIdentifier;
				propertyIdentifier = identifier;
				actionDiscovery.addPropertyVariable(objectIdentifier, propertyIdentifier, optionMode == Optional, variable);
			}

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			mutable bool m_createUnsolicitedHistoricalLinkEntitiesDone[3];
	};

	class ObjectWithPresentValue : virtual public BACnetObject
	{
		public:
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

		protected:
			ObjectWithPresentValue();

			void createPresentValueEntity(ActionDiscovery & actionDiscovery) const;
			virtual e_DEVIO_IOType getPresentValueIOType() const = 0;
			virtual std::string getPresentValueBACnetType() const = 0;
			virtual e_DEVIO_Objects getPresentValueDevioType() const = 0;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;

			static const char * m_nameSuffix;

		private:
			mutable bool m_createDevioEntitiesDone;
	};

	class ObjectWithEventState : virtual public BACnetObject
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual void createUnsolicitedHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, ASN::BACnetNotifyType::ValueType notifyType) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

		protected:
			ObjectWithEventState();
			void createEventStateEntity(ActionDiscovery & actionDiscovery, const std::string & nameSuffix, bool readReliability) const;

			static const char * m_nameSuffix;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			mutable bool m_createUnsolicitedHistoricalLinkEntitiesDone[3];
			ASN::BACnetEventTransitionBits m_eventEnable;
			ASN::BACnetNotifyType m_notifyType;
	};

	class ObjectWithInputPresentValue : virtual public ObjectWithPresentValue
	{
		protected:
			ObjectWithInputPresentValue() {}

			virtual e_DEVIO_IOType getPresentValueIOType() const;
	};

	class ObjectWithOutputPresentValue : virtual public ObjectWithPresentValue
	{
		protected:
			ObjectWithOutputPresentValue() {}

			virtual e_DEVIO_IOType getPresentValueIOType() const;
	};

	class ObjectWithInputOrOutputPresentValue : virtual public ObjectWithPresentValue
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);

		protected:
			ObjectWithInputOrOutputPresentValue();

			virtual e_DEVIO_IOType getPresentValueIOType() const;

		private:
			bool m_populatePropertyListDone;
			AnyTag m_relinquishDefault;
	};

	class AccumulatorObject : virtual public ObjectWithInputPresentValue, virtual public ObjectWithEventState
	{
		public:
			AccumulatorObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			ASN::BACnetEngineeringUnits units;
			UnsignedIntegerTag maxPresValue;

		protected:
			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class Analog : virtual public ObjectWithPresentValue, virtual public ObjectWithEventState
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			ASN::BACnetEngineeringUnits units;

		protected:
			Analog();

			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class AnalogPhysical : virtual public Analog
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);

			RealTag minPresValue;
			RealTag maxPresValue;

		protected:
			AnalogPhysical();

			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;

		private:
			bool m_populatePropertyListDone;
	};

	class AnalogInputObject : virtual public AnalogPhysical, virtual public ObjectWithInputPresentValue
	{
	};

	class AnalogOutputObject : virtual public AnalogPhysical, virtual public ObjectWithOutputPresentValue
	{
	};

	class AnalogValueObject : virtual public Analog, virtual public ObjectWithInputOrOutputPresentValue
	{
		public:
			AnalogValueObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);

		private:
			bool m_populatePropertyListDone;
	};

	class AveragingObject : virtual public BACnetObject
	{
		public:
			AveragingObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			RealTag varianceValue;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
	};

	class Binary : virtual public ObjectWithPresentValue, virtual public ObjectWithEventState
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			CharacterStringTag activeText;
			CharacterStringTag inactiveText;

		protected:
			Binary();

			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class BinaryInputObject : virtual public Binary, virtual public ObjectWithInputPresentValue
	{
	};

	class BinaryOutputObject : virtual public Binary, virtual public ObjectWithOutputPresentValue
	{
	};

	class BinaryValueObject : virtual public Binary, virtual public ObjectWithInputOrOutputPresentValue
	{
		public:
			BinaryValueObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);

		private:
			bool m_populatePropertyListDone;
	};

	class CalendarObject : virtual public ObjectWithInputPresentValue
	{
		protected:
			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
	};

	class CommandObject : virtual public ObjectWithOutputPresentValue
	{
		public:
			CommandObject();

			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

		protected:
			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;

		private:
			mutable bool m_createDevioEntitiesDone;
	};

	class EventEnrollmentObject : virtual public ObjectWithEventState
	{
	};

	class LifeSafety : virtual public ObjectWithInputPresentValue, virtual public ObjectWithEventState
	{
		public:
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

		protected:
			LifeSafety();

			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual bool hasReliability() const;

		private:
			mutable bool m_createDevioEntitiesDone;
	};

	class LifeSafetyPointObject : virtual public LifeSafety
	{
	};

	class LifeSafetyZoneObject : virtual public LifeSafety
	{
	};

	class LoopObject : virtual public ObjectWithInputPresentValue, virtual public ObjectWithEventState
	{
		public:
			LoopObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

		protected:
			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class MultiState : virtual public ObjectWithPresentValue, virtual public ObjectWithEventState
	{
		public:
			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			typedef SequenceOf<CharacterStringTag> CharacterStringArray;
			CharacterStringArray stateText;

		protected:
			MultiState();

			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class MultiStateInputObject : virtual public MultiState, virtual public ObjectWithInputPresentValue
	{
	};

	class MultiStateOutputObject : virtual public MultiState, virtual public ObjectWithOutputPresentValue
	{
	};

	class MultiStateValueObject : virtual public MultiState, virtual public ObjectWithInputOrOutputPresentValue
	{
		public:
			MultiStateValueObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);

		private:
			bool m_populatePropertyListDone;
	};

	class ProgramObject : virtual public BACnetObject
	{
		public:
			ProgramObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			ASN::BACnetProgramError reasonForHalt;
			CharacterStringTag descriptionOfHalt;
			CharacterStringTag programLocation;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class PulseConverterObject : virtual public ObjectWithInputPresentValue, virtual public ObjectWithEventState
	{
		public:
			PulseConverterObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;
			virtual DevioEntityLinkInfo getDevioEntityLinkInfoFor(const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);

			ASN::BACnetEngineeringUnits units;

		protected:
			virtual std::string getPresentValueBACnetType() const;
			virtual e_DEVIO_Objects getPresentValueDevioType() const;
			virtual void setPresentValueEntityOthersParameters(DevIO::kit::DiscoveredData & presentValueEntity) const;
			virtual bool hasReliability() const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
			ASN::BACnetReliability m_reliability;
	};

	class TrendLogObject : virtual public ObjectWithEventState
	{
		public:
			TrendLogObject();

			virtual void populatePropertyList(ActionDiscovery & actionDiscovery);
			virtual void createDevioEntities(ActionDiscovery & actionDiscovery) const;

			ASN::BACnetDeviceObjectPropertyReference logDeviceObjectProperty;

		protected:
			USHORT createHistoricalEntity(ActionDiscovery & actionDiscovery) const;
			USHORT createHistoricalLinkEntities(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, bool & containsAlarm) const;
			void fillHistoricalLinkValueEntityAddress(std::ostream & address, const DevioEntityLinkInfo & linkInfo) const;
			USHORT createHistoricalLinkExternal(ActionDiscovery & actionDiscovery, DevIO::kit::DiscoveredHistorical & discoveredHistorical, bool & containsAlarm) const;

		private:
			bool m_populatePropertyListDone;
			mutable bool m_createDevioEntitiesDone;
	};

	typedef std::map<BACnetObjectIdentifierTag, BACnetObject::Ptr> BACnetObjects;

	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			template <class T>
			void addPropertyVariable(const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, bool optional, T & variable)
			{
				PropertyVariable<T>::Ptr propertyVariable(new PropertyVariable<T>(objectIdentifier, propertyIdentifier, optional, variable));
				m_propertyVariables.push_back( castDevIOSharedPtr( propertyVariable ) );
			};

			DevIO::kit::DiscoveredEquipment discoveredEquipment;
			DevIO::kit::DiscoveredBloc discoveredBlocR;
			DevIO::kit::DiscoveredBloc discoveredBlocH;
			BACnetObjects bacnetObjects;
			std::set< DevIO::kit::DiscoveredData > ihdcDatas;

		protected:
			typedef ActionReadProperty<CharacterStringTag> ActionReadPropertyString;
			typedef SequenceOf<BACnetObjectIdentifierTag> ObjectIdentifierArray;
			typedef ActionReadArrayProperty<BACnetObjectIdentifierTag> ActionReadPropertyObjectIdentifiers;
			typedef std::list<PropertyVariableBase::Ptr> PropertyVariables;

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			Result subActionReadModelNameCompleted(Result subActionResult, ActionReadPropertyString & subAction);
			Result subActionReadFirmwareRevisionCompleted(Result subActionResult, ActionReadPropertyString & subAction);
			Result subActionReadObjectListCompleted(Result subActionResult, ActionReadPropertyObjectIdentifiers & subAction);
			Result createBACnetObjects(const ObjectIdentifierArray & objectIdentifiers);
			Result readPropertyVariables();
			Result readNextPropertyVariables();
			Result subActionReadNextPropertyVariablesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction);
			Result discoverObjects();
			bool skipUnknownObjectTypes(const BACnetObjectIdentifierTag & objectIdentifier);
			bool fail(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			std::string m_modelName;
			std::string m_firmwareRevision;
			PropertyVariables m_propertyVariables;
			PropertyVariables::const_iterator m_currentPropertyVariableStartIt;
			PropertyVariables::const_iterator m_currentPropertyVariableEndIt;

			static const char * m_blocAddressR;
			static const char * m_blocAddressH;
	};

} }

#endif // _bacnetie_ActionDiscovery_h_
