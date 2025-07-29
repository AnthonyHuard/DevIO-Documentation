
#ifndef _triiie_actioneress_h_
#define _triiie_actioneress_h_

#include "ActionTRSII.h"
#include "EventChannel.h"
#include "Data.h"
#include "DevIOKitXmlTimeZone.h"

namespace DevIO { namespace TrsIIIE
{

	class ActionReadEress : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionReadEress> Ptr;

			ActionReadEress(Equipment & equipment, std::string numRess, std::string numClass, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);
			virtual Result decodeTrame(std::string & trame);
			virtual void decodePlanningDayEasy(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, DevIO::kit::TimeZone::DayAutoPtr &dayPtr, 
												int hDebut,int mDebut,int hFin,int mFin, std::string index , int jour);
			virtual std::string rechercheIndex(std::vector<std::string> & output,  std::string & index);


		private:
			std::string m_numRess;
			std::string m_numClass;
			DevIO::kit::TimeZone::FileOrderAutoPtr &m_fileOrder;
	};


	class ActionWriteEress : public ActionTRSII
	{
		public:
			typedef DevIOSharedPtr<ActionWriteEress> Ptr;

			ActionWriteEress(Equipment & equipment, std::string &trame);
		
		protected:

			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel & event);

		private:
			std::string m_trame;
	
	};

}}

#endif