
#ifndef _triiie_actionressl_h_
#define _triiie_actionressl_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE
{
	class ActionReadRessL : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionReadRessL> Ptr;

			ActionReadRessL(Equipment & equipment, std::map<std::string, std::string>& ressClass, std::string const& typeRessource);
			std::string typeResource() const { return m_typeResource; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string & trame);

		private:
			std::string m_typeResource;
			std::map<std::string, std::string>& m_RessClass;
	};

}}

#endif