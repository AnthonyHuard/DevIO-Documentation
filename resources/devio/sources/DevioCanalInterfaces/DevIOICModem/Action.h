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

#ifndef Action_h
#define Action_h

#include <boost/shared_ptr.hpp>
#include <string>

namespace DevIO { namespace ICModem {

	class ActionResult
	{
		public:
			enum Type
			{
				Propagate,
				StillActive,
				Completed,
				Failed
			};

			ActionResult(Type aValue = StillActive) : m_value( aValue ) {}
			ActionResult & operator=(Type aValue) { m_value = aValue; return *this; }

			operator Type&() { return m_value; }
			operator Type() const { return m_value; }

		private:
			Type m_value;
	};


	class EventDispatchable;
	class EventInitInterface;
	class EventIncomingCallDestination;
	class EventWaitCommEventResult;
	class EventReadResult;
	class EventWriteResult;
	class EventComError;
	class EventModemResponse;
	class EventModemData;
	class EventRestartModemResponseEcho;
	class EventTimerModemResponse;
	class EventTimerGeneralPurpose;

	class Action
	{
		private:
			class PendingSubActionBase
			{
				public:
					typedef boost::shared_ptr<PendingSubActionBase> Ptr;

					virtual ~PendingSubActionBase() {}

					virtual Action & subAction() = 0;
					virtual ActionResult notifyCompletion(ActionResult subActionResult) = 0;

				protected:
					PendingSubActionBase() {}
			};

			template <class SubAction, class DerivedAction, typename CompletionCallBack>
			class PendingSubAction : public PendingSubActionBase
			{
				public:
					PendingSubAction(SubAction * subAction, DerivedAction * derivedAction, CompletionCallBack completionCallBack)
						: m_subAction( subAction )
						, m_derivedAction( derivedAction )
						, m_completionCallBack( completionCallBack )
					{
					}

					virtual Action & subAction()
					{
						return *m_subAction;
					}

					virtual ActionResult notifyCompletion(ActionResult subActionResult)
					{
						return (m_derivedAction->*m_completionCallBack)( subActionResult, *m_subAction );
					}

				private:
					boost::shared_ptr<SubAction> m_subAction;
					DerivedAction * m_derivedAction;
					CompletionCallBack m_completionCallBack;
			};

		public:
			typedef boost::shared_ptr<Action> Ptr;

			virtual ~Action() {}

			virtual void trace(const std::string & text) const;
			void traceInLog(const std::string & text) const;
			void traceStarted() const;
			void traceEnded(ActionResult result) const;
			void traceAborted() const;
			std::string traceFullName() const;

			void cleanRecursively();
			ActionResult processRecursively(EventDispatchable & event);

			virtual std::string traceName() const = 0;
			virtual void clean() {}
			virtual ActionResult start() = 0;
			virtual ActionResult processEventDispatchable(EventDispatchable & event);
			virtual ActionResult processEventInitInterface(EventInitInterface & event);
			virtual ActionResult processEventIncomingCallDestination(EventIncomingCallDestination & event);
			virtual ActionResult processEventWaitCommEventResult(EventWaitCommEventResult & event);
			virtual ActionResult processEventReadResult(EventReadResult & event);
			virtual ActionResult processEventWriteResult(EventWriteResult & event);
			virtual ActionResult processEventComError(EventComError & event);
			virtual ActionResult processEventModemResponse(EventModemResponse & event);
			virtual ActionResult processEventModemData(EventModemData & event);
			virtual ActionResult processEventRestartModemResponseEcho(EventRestartModemResponseEcho & event);
			virtual ActionResult processEventTimerModemResponse(EventTimerModemResponse & event);
			virtual ActionResult processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event);

		protected:
			Action();

			template <class SubAction, class DerivedAction, typename CompletionCallBack>
			ActionResult startSubAction(SubAction * subAction, DerivedAction * derivedAction, CompletionCallBack completionCallBack)
			{
				return startSubActionImpl( new PendingSubAction<SubAction, DerivedAction, CompletionCallBack>(subAction, derivedAction, completionCallBack) );
			}

		private:
			ActionResult startSubActionImpl(PendingSubActionBase * pendingSubAction);

			PendingSubActionBase::Ptr m_pendingSubAction;
			Action * m_parentAction;
	};

} }

#endif // Action_h
