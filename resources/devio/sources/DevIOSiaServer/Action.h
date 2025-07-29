//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_Action_h_
#define _mopcs_Action_h_

#include <winsock2.h>

#include <DevIoKitMemory.h>
namespace DevIO { namespace SiaServer {

	class EventTimer;
	class EventAcknowledgement;
	class Action
	{
		public:
			enum Result
			{
				StillActive,
				Completed,
				Failed
			};
			typedef DevIOSharedPtr<Action> Ptr;

			Action();
			virtual ~Action();

			Result doStart();
			void cleanRecursively();

			template<class Event>
			Result processEventBySubAction(const Event & event)
			{
				if (!m_pendingSubAction.get())
				{
					// Pas de sous-action en cours. L'action traite l'événement.
					return processEvent(event);
				}

				// Poursuivre la sous-action
				Result result = m_pendingSubAction->subAction().processEventBySubAction(event);
				if (result == StillActive)
				{
					// La sous-action se poursuivra à la réception du prochain évenement
					return StillActive;
				}

				// La sous-action est terminée.
				PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
				m_pendingSubAction.reset();
				return completedSubAction->notifyCompletion(result);
			}

		protected:
			virtual void clean() {};
			virtual Result start() = 0;
			
			virtual Result processEvent(const EventTimer & event) { return Failed; };
			virtual Result processEvent(const EventAcknowledgement & event) { return Failed; };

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
						: m_subAction(subAction)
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
						: m_subAction(subAction)
						, m_derivedAction(derivedAction)
						, m_completionCallBack(completionCallBack)
					{
					}

					virtual Action & subAction()
					{
						return *m_subAction;
					}

					virtual Result notifyCompletion(Result subActionResult)
					{
						return (m_derivedAction->*m_completionCallBack)(subActionResult, *m_subAction);
					}

				private:
					DevIOSharedPtr<SubAction> m_subAction;
					DerivedAction * m_derivedAction;
					CompletionCallBack m_completionCallBack;
			};

			PendingSubActionBase::Ptr m_pendingSubAction;
	};
}}
#endif
