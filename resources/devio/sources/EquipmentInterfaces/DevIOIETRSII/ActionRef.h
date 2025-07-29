#ifndef _triiie_actionref_h_
#define _triiie_actionref_h_

#include "ActionTRSII.h"
#include "EventChannel.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionRef : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionRef> Ptr;

			ActionRef(Equipment & equipment);

			enum Version
			{
				Commerciale,
				Demonstration,
				Beta
			};

			enum Agrement
			{
				France,
				Suisse,
				Italie,
				Belgique
			};

			enum Langue
			{
				French,
				Italien,
				Deutch
			};

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result processEvent(const EventRetry & event);

		private:
			std::string  m_typeAppRef;
			std::string  m_typeLogicileRef;
			std::string  m_versionLog;
			Langue	m_typeLangue;
			Agrement m_typeAgrement;
			Version  m_typeVersion;
	};

} }

#endif // _triiie_ActionRef_h_
