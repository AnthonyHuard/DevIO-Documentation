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

#ifndef _bacnetie_Action_h_
#define _bacnetie_Action_h_

#include "DevIoKitMemory.h"
#include <string>

namespace DevIO { namespace BACnetIE
{

	class Equipment;
	class EventTimerEquipment;
	class EventUnconfServIndication;
	class EventConfServConfirmPositive;
	class EventConfServConfirmNegative;
	class EventConfServConfirmNegativeError;
	class EventConfServConfirmNegativeStatus;
	class EventRejectIndication;
	class EventAbortIndication;
	class EventRequestChannelSC;

	class Action
	{
		public:
			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

		private:
			class PendingSubActionBase
			{
				public:
					typedef DevIOSharedPtr<PendingSubActionBase> Ptr;

					virtual ~PendingSubActionBase() {}

					virtual Action & subAction() = 0;
					virtual Result notifyCompletion(Result subActionResult) = 0;

				protected:
					PendingSubActionBase() {}
			};

			template <class SubAction>
			class PendingSubActionWithoutNotification : public PendingSubActionBase
			{
				public:
					PendingSubActionWithoutNotification(DevIOSharedPtr<SubAction> subAction)
						: m_subAction( subAction )
					{
					}

					virtual Action & subAction()
					{
						return *m_subAction;
					}

					virtual Result notifyCompletion(Result subActionResult)
					{
						return subActionResult;
					}

				private:
					DevIOSharedPtr<SubAction> m_subAction;
			};

			template <class SubAction, class DerivedAction, typename CompletionCallBack>
			class PendingSubActionWithNotification : public PendingSubActionBase
			{
				public:
					PendingSubActionWithNotification(DevIOSharedPtr<SubAction> subAction, DerivedAction * derivedAction, CompletionCallBack completionCallBack)
						: m_subAction( subAction )
						, m_derivedAction( derivedAction )
						, m_completionCallBack( completionCallBack )
					{
					}

					virtual Action & subAction()
					{
						return *m_subAction;
					}

					virtual Result notifyCompletion(Result subActionResult)
					{
						return (m_derivedAction->*m_completionCallBack)( subActionResult, *m_subAction );
					}

				private:
					DevIOSharedPtr<SubAction> m_subAction;
					DerivedAction * m_derivedAction;
					CompletionCallBack m_completionCallBack;
			};

		public:
			typedef DevIOSharedPtr<Action> Ptr;

			virtual ~Action();

			Result doStart();

			void cleanRecursively();

			void traceStart() const;
			void traceEnd(Result result) const;

			template<class Event>
			Result processEventBySubAction(const Event & event)
			{
				if ( !m_pendingSubAction.get() )
				{
					// Pas de sous-action en cours. L'action traite l'événement.
					return processEvent( event );
				}

				// Poursuivre la sous-action
				Result result = m_pendingSubAction->subAction().processEventBySubAction( event );
				if ( result == StillActive )
				{
					// La sous-action se poursuivra à la réception du prochain évenement
					return StillActive;
				}

				// La sous-action est terminée.
				PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
				m_pendingSubAction.reset();
				completedSubAction->subAction().traceEnd( result );
				return completedSubAction->notifyCompletion( result );
			}

		protected:
			Action(Equipment & equipment);

			virtual std::string traceName() const = 0;
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventTimerEquipment & event) { return Completed; };
			virtual Result processEvent(const EventUnconfServIndication & event) { return Completed; };
			virtual Result processEvent(const EventConfServConfirmPositive & event) { return Completed; };
			virtual Result processEvent(const EventConfServConfirmNegative & event) { return Completed; };
			virtual Result processEvent(const EventRequestChannelSC& event) { return Completed; };
			virtual Result processEvent(const EventConfServConfirmNegativeError & event);
			virtual Result processEvent(const EventConfServConfirmNegativeStatus & event);
			virtual Result processEvent(const EventRejectIndication & event);
			virtual Result processEvent(const EventAbortIndication & event);

			bool checkEquipmentConnected();

			template <class SubAction>
			Result startSubAction(SubAction * pSubAction)
			{
				DevIOSharedPtr<SubAction> subAction(pSubAction);
				return startSubAction(subAction);
			}

			template <class SubAction>
			Result startSubAction(DevIOSharedPtr<SubAction> subAction)
			{
				return startSubActionImpl( new PendingSubActionWithoutNotification<SubAction>(subAction) );
			}

			template <class SubAction, class DerivedAction, typename CompletionCallBack>
			Result startSubAction(SubAction * pSubAction, DerivedAction * derivedAction, CompletionCallBack completionCallBack)
			{
				DevIOSharedPtr<SubAction> subAction(pSubAction);
				return startSubAction(subAction, derivedAction, completionCallBack);
			}

			template <class SubAction, class DerivedAction, typename CompletionCallBack>
			Result startSubAction(DevIOSharedPtr<SubAction> subAction, DerivedAction * derivedAction, CompletionCallBack completionCallBack)
			{
				return startSubActionImpl( new PendingSubActionWithNotification<SubAction, DerivedAction, CompletionCallBack>(subAction, derivedAction, completionCallBack) );
			}

			Equipment & m_equipment;

		private:
			Result startSubActionImpl(PendingSubActionBase * pendingSubAction);

			PendingSubActionBase::Ptr m_pendingSubAction;
	};

} }

#endif // _bacnetie_Action_h_
