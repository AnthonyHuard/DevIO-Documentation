//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_Action_h_
#define _opcuaclient_Action_h_

#define DEFAULT_BLOC_NAME_ADDRESS	"BlocD"
namespace DevIO { namespace OPCUAClientIE {

	class Equipment;
	class EventTimerEquipment;
	class EventOnReverseConnectCallback;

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
			completedSubAction->subAction().traceEnd(result);
			return completedSubAction->notifyCompletion(result);
		}

	protected:
		Action(Equipment & equipment);

		virtual std::string traceName() const = 0;
		virtual void clean() {};
		virtual Result start() = 0;

		virtual Result processEvent(const EventTimerEquipment & event) { return StillActive; };
		virtual Result processEvent(const EventOnReverseConnectCallback & event) { return Failed; };

		bool checkEquipmentConnected();
		void replaceAll(std::string& str, const std::string& from, const std::string& to);

		std::string getNodeName(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters);
		std::string getNodeNameDefaultBloc(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters);
		std::string getNodeNameUABloc(DEVIO_SRV_OBJECT& object, const std::string& dataAddress, const std::string& blocAddress, const std::string& blocParameters);
		std::string blocNodeName(const std::string& blocAddress, const std::string& blocParameters, std::string& blocIndex);
		std::string equipmentNodeName();

		template<typename T>
		bool StringToValue(const char* string, T& value)
		{
			std::istringstream ss(string);
			ss.imbue(std::locale::classic());
			if (ss >> value)
				return true;
			return false;
		}

		template<typename T>
		std::string ValueToString(T& value)
		{
			std::ostringstream ss;
			ss.imbue(std::locale::classic());
			ss << value;
			return ss.str();
		}

		template <class SubAction>
		Result startSubAction(SubAction * pSubAction)
		{
			DevIOSharedPtr<SubAction> subAction(pSubAction);
			return startSubAction(subAction);
		}

		template <class SubAction>
		Result startSubAction(DevIOSharedPtr<SubAction> subAction)
		{
			return startSubActionImpl(new PendingSubActionWithoutNotification<SubAction>(subAction));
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
			return startSubActionImpl(new PendingSubActionWithNotification<SubAction, DerivedAction, CompletionCallBack>(subAction, derivedAction, completionCallBack));
		}

		Equipment & m_equipment;

	private:
		Result startSubActionImpl(PendingSubActionBase * pendingSubAction);

		PendingSubActionBase::Ptr m_pendingSubAction;
	};

}}
#endif
