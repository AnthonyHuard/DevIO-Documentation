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

#ifndef _bacnetie_EventConfServConfirm_h
#define _bacnetie_EventConfServConfirm_h

#include "BACnetIE/Event.h"
#include "BACnetIE/LayerStackId.h"
#include "BACnetIE/ApplicationLayerTsm.h"

namespace DevIO { namespace BACnetIE
{

	class Equipment;

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_confirm
	class EventConfServConfirm : public Event
	{
		public:
			const LayerStackId layerStackId;
			const ApplicationLayerTsm::Id tsmId;

		protected:
			EventConfServConfirm(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId
				);

			virtual void process();
			virtual void trace() = 0;
			virtual void processOnEquipment(Equipment & equipment) = 0;
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_confirm positif
	class EventConfServConfirmPositive : public EventConfServConfirm
	{
		public:
			EventConfServConfirmPositive(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId
				);

			EventConfServConfirmPositive(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				ASN::BACnetConfirmedServiceChoice::ValueType aServiceChoice,
				const std::string & aServiceAck
				);

			const ASN::BACnetConfirmedServiceChoice & serviceChoice() const;
			const std::string serviceAck;

		protected:
			virtual void trace();
			virtual void processOnEquipment(Equipment & equipment);

		private:
			ASN::BACnetConfirmedServiceChoice m_serviceChoice;
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_confirm negatif
	class EventConfServConfirmNegative : public EventConfServConfirm
	{
		public:
			e_DEVIO_Status status() const;

		protected:
			EventConfServConfirmNegative(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId
				);
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_confirm negatif avec erreur
	class EventConfServConfirmNegativeError : public EventConfServConfirmNegative
	{
		public:
			EventConfServConfirmNegativeError(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				const BACnetErrorPdu & errorPdu
				);

			const ASN::BACnetConfirmedServiceChoice::ValueType errorChoice;
			const std::string error;

		protected:
			virtual void trace();
			virtual void processOnEquipment(Equipment & equipment);
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement CONF_SERV_confirm negatif avec status DevIO
	class EventConfServConfirmNegativeStatus : public EventConfServConfirmNegative
	{
		public:
			EventConfServConfirmNegativeStatus(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				e_DEVIO_Status aStatus
				);

			e_DEVIO_Status status() const;

		protected:
			virtual void trace();
			virtual void processOnEquipment(Equipment & equipment);

			const e_DEVIO_Status m_status;
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement REJECT_indication
	class EventRejectIndication : public EventConfServConfirmNegative
	{
		public:
			EventRejectIndication(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				ASN::BACnetRejectReason::ValueType aRejectReason
				);

			const ASN::BACnetRejectReason::ValueType rejectReason;

		protected:
			virtual void trace();
			virtual void processOnEquipment(Equipment & equipment);
	};

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement ABORT_indication
	class EventAbortIndication : public EventConfServConfirmNegative
	{
		public:
			EventAbortIndication(
				const LayerStackId & aLayerStackId,
				const ApplicationLayerTsm::Id & aTsmId,
				ASN::BACnetAbortReason::ValueType aAbortReason
				);

			const ASN::BACnetAbortReason::ValueType abortReason;

		protected:
			virtual void trace();
			virtual void processOnEquipment(Equipment & equipment);
	};

} }

#endif // _bacnetie_EventConfServConfirm_h
