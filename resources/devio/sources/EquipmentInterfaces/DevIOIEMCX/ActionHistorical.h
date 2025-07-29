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
#ifndef _MCXIE_ActionHistorical_h_
#define _MCXIE_ActionHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

#define INDEX		"LastDateTime"
namespace DevIO { namespace MCXIE
{

	class ActionHistorical : public Action
	{
		public:
			ActionHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);
			~ActionHistorical();
			struct Datehist
			{
				std::string m_date;
			};
			struct DateList
			{
				std::string m_dateL;
			};
			Datehist HistoDate;
			std::vector< std::string> m_histValue;
			std::vector< std::string> m_histDate;
			typedef std::pair<std::string,std::vector< std::string>> Elems_Pair;
			typedef std::map<std::string,std::vector< std::string>> m_histvalues;
			std::string m_Query;
			struct Values
			{
				 m_histvalues vals;
			};

			Values m_response;
		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			void setState(USHORT usState);
			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool ValuesDecoder(std::string xmldata);
			USHORT recordSamples();
			
		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			HANDLE m_historicalHandle;
			USHORT m_numberOfHistoricalRecord;
			std::string m_endt;
			unsigned int m_samplenumber;
			std::string prefix;
	};
}}

#endif