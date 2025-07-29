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

#ifndef _bacnetie_ActionReadDataProperty_h_
#define _bacnetie_ActionReadDataProperty_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadData.h"
#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/ActionReadPropertyMultiple.h"
#include "BACnetIE/DataDevIO.h"

namespace DevIO { namespace BACnetIE
{

	template <class T>
	class ActionReadDataProperty : public ActionReadDataPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ActionReadDataProperty> Ptr;

			ActionReadDataProperty(	Equipment & equipment,
									const BACnetObjectIdentifierTag & objectIdentifier,
									const ASN::BACnetPropertyIdentifier & propertyIdentifier,
									const UnsignedIntegerTag & propertyArrayIndex )
				: ActionReadDataPropertyBase( equipment )
				, m_actionReadProperty( new ActionReadProperty<T>(equipment, objectIdentifier, propertyIdentifier, propertyArrayIndex) )
			{
			}

			virtual USHORT status() const
			{
				return m_actionReadProperty->status();
			}

			virtual bool getData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) const
			{
				DEVIO_SRV_OBJECT & data = readWriteRequest->sObject[0];
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(data.usType), data.sValue);

				data.usState = devioValue << m_actionReadProperty->value();
				data.sTime = DevIOTime::now();

				if ( data.usState == DEVIO_BAD_CONFIG )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data type")
						% m_equipment.id
						% m_equipment.layerStack()->id;
				}
				else if ( data.usState != DEVIO_OK )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad data")
						% m_equipment.id
						% m_equipment.layerStack()->id;
				}

				return data.usState == DEVIO_OK;
			}

		protected:
			virtual Result start()
			{
				return startSubAction( m_actionReadProperty );
			}

			typename ActionReadProperty<T>::Ptr m_actionReadProperty;
	};

	template <class T>
	class ActionReadDataPropertyWithReliability : public ActionReadDataPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ActionReadDataPropertyWithReliability> Ptr;

			ActionReadDataPropertyWithReliability(	Equipment & equipment,
													const BACnetObjectIdentifierTag & objectIdentifier,
													const ASN::BACnetPropertyIdentifier & propertyIdentifier,
													const UnsignedIntegerTag & propertyArrayIndex )
				: ActionReadDataPropertyBase( equipment )
				, m_actionReadPropertyMultiple( new ActionReadPropertyMultiple(equipment) )
			{
				(*m_actionReadPropertyMultiple)[objectIdentifier].add(m_valueTag, m_valueStatus, propertyIdentifier, propertyArrayIndex);
				(*m_actionReadPropertyMultiple)[objectIdentifier].add(m_reliabilityTag, m_reliabilityStatus, ASN::BACnetPropertyIdentifier::Reliability);
			}

			virtual USHORT status() const
			{
				return m_actionReadPropertyMultiple->status();
			}

			virtual bool getData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) const
			{
				DEVIO_SRV_OBJECT & data = readWriteRequest->sObject[0];
				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(data.usType), data.sValue);

				if ( m_valueStatus != DEVIO_OK )
				{
					data.usState = m_valueStatus;
				}
				else
				{
					data.usState = devioValue << m_valueTag;

					if ( data.usState == DEVIO_BAD_CONFIG )
					{
						LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data type")
							% m_equipment.id
							% m_equipment.layerStack()->id;
					}
					else if ( data.usState != DEVIO_OK )
					{
						LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad data")
							% m_equipment.id
							% m_equipment.layerStack()->id;
					}
					else
					{
						if ( m_reliabilityStatus != DEVIO_OK )
						{
							LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Can't read the reliability property")
								% m_equipment.id
								% m_equipment.layerStack()->id;
							data.usState = m_reliabilityStatus;
						}
						else
						{
							if ( m_reliabilityTag != ASN::BACnetReliability::NoFaultDetected )
							{
								data.usState = DEVIO_DATA_ERROR;
							}
						}
					}
				}

				data.sTime = DevIOTime::now();

				return data.usState == DEVIO_OK;
			}

		protected:
			virtual Result start()
			{
				return startSubAction( m_actionReadPropertyMultiple );
			}

			T m_valueTag;
			USHORT m_valueStatus;
			ASN::BACnetReliability m_reliabilityTag;
			USHORT m_reliabilityStatus;

			ActionReadPropertyMultiple::Ptr m_actionReadPropertyMultiple;
	};

	class ActionReadDataPropertyInBloc : public ActionReadDataPropertyBase
	{
		public:
			typedef DevIOSharedPtr<ActionReadDataPropertyInBloc> Ptr;

			ActionReadDataPropertyInBloc(Equipment & equipment);

			void setup(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			virtual USHORT status() const;
			virtual bool getData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest) const;

		protected:
			class DataInfoAny
			{
				public:
					typedef DevIOSharedPtr<DataInfoAny> Ptr;

					DataInfoAny(const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex);
					virtual ~DataInfoAny();
					virtual void addTo(ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple) = 0;
					virtual bool getData(Equipment & equipment, DEVIO_SRV_OBJECT & data) = 0;

					const USHORT m_dataIndex;
					const BACnetObjectIdentifierTag m_objectIdentifier;
					const ASN::BACnetPropertyIdentifier m_propertyIdentifier;
					const UnsignedIntegerTag m_propertyArrayIndex;
			};

			template <class T>
			class DataInfo : public DataInfoAny
			{
				public:
					typedef DevIOSharedPtr<DataInfo> Ptr;

					DataInfo(const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
						: DataInfoAny(dataIndex, objectIdentifier, propertyIdentifier, propertyArrayIndex)
					{
					}

					virtual void addTo(ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple)
					{
						(*actionReadPropertyMultiple)[m_objectIdentifier].add(m_valueTag, m_valueStatus, m_propertyIdentifier, m_propertyArrayIndex);
					}

					virtual bool getData(Equipment & equipment, DEVIO_SRV_OBJECT & data)
					{
						if (m_valueStatus != DEVIO_OK)
						{
							data.usState = m_valueStatus;
						}
						else
						{
							DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(data.usType), data.sValue);

							data.usState = devioValue << m_valueTag;

							if (data.usState == DEVIO_BAD_CONFIG)
							{
								LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Bad DevIO data type")
									% equipment.id
									% equipment.layerStack()->id
									% m_dataIndex;
							}
							else if (data.usState != DEVIO_OK)
							{
								LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Bad data")
									% equipment.id
									% equipment.layerStack()->id
									% m_dataIndex;
							}
						}

						data.sTime = DevIOTime::now();

						return data.usState == DEVIO_OK;
					}

					T m_valueTag;
					USHORT m_valueStatus;
			};

			template <class T>
			class DataInfoWithReliability : public DataInfo<T>
			{
				public:
					typedef DevIOSharedPtr<DataInfoWithReliability> Ptr;

					DataInfoWithReliability(const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex)
						: DataInfo<T>(dataIndex, objectIdentifier, propertyIdentifier, propertyArrayIndex)
					{
					}

					virtual void addTo(ActionReadPropertyMultiple::Ptr actionReadPropertyMultiple)
					{
						DataInfo<T>::addTo(actionReadPropertyMultiple);
						(*actionReadPropertyMultiple)[m_objectIdentifier].add(m_reliabilityTag, m_reliabilityStatus, ASN::BACnetPropertyIdentifier::Reliability);
					}

					virtual bool getData(Equipment & equipment, DEVIO_SRV_OBJECT & data)
					{
						bool success = DataInfo<T>::getData(equipment, data);

						if (success)
						{
							if (m_reliabilityStatus != DEVIO_OK)
							{
								LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s, Data(%d): Can't read the reliability property")
									% equipment.id
									% equipment.layerStack()->id
									% m_dataIndex;
								data.usState = m_reliabilityStatus;
								success = false;
							}
							else
							{
								if (m_reliabilityTag != ASN::BACnetReliability::NoFaultDetected)
								{
									data.usState = DEVIO_DATA_ERROR;
									success = false;
								}
							}
						}

						return success;
					}

					ASN::BACnetReliability m_reliabilityTag;
					USHORT m_reliabilityStatus;
			};

			typedef std::list<DataInfoAny::Ptr> DataInfos;

			virtual Result start();
			Result startSubActionReadPropertyMultiple();
			Result subActionReadPropertyMultipleCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction);
			DataInfoAny::Ptr createDataInfo(DEVIO_SRV_OBJECT & data, const USHORT & dataIndex, const BACnetObjectIdentifierTag & objectIdentifier, const ASN::BACnetPropertyIdentifier & propertyIdentifier, const UnsignedIntegerTag & propertyArrayIndex, const std::string & propertyType, const bool & readReliability);

			bool m_success;
			DataInfos m_dataInfos;
			DataInfos::const_iterator m_currentDataInfoStartIt;
			DataInfos::const_iterator m_currentDataInfoEndIt;
			ActionReadPropertyMultiple::Ptr m_actionReadPropertyMultiple;
	};

} }

#endif // _bacnetie_ActionReadDataProperty_h_
