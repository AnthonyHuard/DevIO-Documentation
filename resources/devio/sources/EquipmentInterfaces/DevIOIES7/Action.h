//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifndef _S7_Action_h_
#define _S7_Action_h_

namespace DevIO { namespace S7IE
{
	class Equipment;
	class EventTimerEquipment;
	class EventCompletion;
	class EventEndSubAction;

	class TraceFunction {
	public:
		TraceFunction(const std::string& id, const std::string& f, const std::string& s, const std::string& e);
		~TraceFunction();
		std::string m_id, m_function, m_ending;
	};

	class Action
	{
		public:
			typedef DevIOSharedPtr<Action> Ptr;

			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

			virtual ~Action();

			Result doStart();

			void cleanSubAction();

			void traceStart() const;
			void traceEnd(Result result) const;

			virtual void setClient(S7Object client) {  }

			template<class Event>
			Result processEventBySubAction(const Event & event)
			{
				if ( !m_subAction.get() )
				{
					// Pas de sous-action en cours. L'action traite l'événement.
					return processEvent( event );
				}

				// Poursuivre la sous-action
				Result result = m_subAction->processEventBySubAction( event );
				if ( result == StillActive )
				{
					// La sous-action se poursuivra à la réception du prochain évenement
					return StillActive;
				}

				// La sous-action est terminée.
				m_subAction->traceEnd( result );
				m_subAction.reset();

				EventEndSubAction endSubAction( result );
				return processEvent( endSubAction );
			}

		protected:
			Action(Equipment & equipment);

			virtual std::string traceName() const = 0;
			virtual std::string getId() const = 0;
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventTimerEquipment & event) { return Completed; };
			virtual Result processEvent(const EventCompletion & event) { return Completed; };

			bool checkEquipmentConnected();
			Result startSubAction(Action * pAction);
			Result startSubAction(Action::Ptr action);

			Equipment & m_equipment;
			std::string id;

		private:
			Action::Ptr m_subAction;
	};
	class EventEndSubAction
	{
		public:
			EventEndSubAction(Action::Result aResult);
			const Action::Result result;
	};
} }

#endif //_S7_Action_h_
