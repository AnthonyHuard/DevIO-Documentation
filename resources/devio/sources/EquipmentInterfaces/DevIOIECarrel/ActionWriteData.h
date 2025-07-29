//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _carelie_ActionWriteData_h_
#define _carelie_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace CarelIE
{
	
	class ActionWriteData : public ActionReadWriteData
	{
		
		public:
			struct Variable
			{	
				std::string id;
				std::string state;
			};
			typedef std::map< std::string,Variable>::iterator iVariables;
			typedef std::pair<std::string,Variable> Variables_Pair;
			typedef std::map< std::string,Variable> Variables;

			struct ParserResponse
			{
				 std::string type;
				 bool	error;
				 Variables Variables;
			};
			//ST2
			struct V
			{	
				std::string uuid;
				std::string state;
			};
			typedef std::map< std::string,V>::iterator iVs;
			typedef std::pair<std::string,V> Vs_Pair;
			typedef std::map< std::string,V> Vs;
			struct ParserResponse2
			{
				 std::string type;
				 std::string t;
				 Vs vs;
			};

			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionHttpSetParameters(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpST2(Result subActionResult, ActionHttp & subAction);
			bool ResponseSetParametersDecoder(std::string xmldata);
			bool ResponseST2Decoder(std::string xmldata);
			ParserResponse m_response;
			ParserResponse2 m_response2;
	};

} }

#endif
