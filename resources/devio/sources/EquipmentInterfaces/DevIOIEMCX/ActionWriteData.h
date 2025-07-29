//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _MCXIE_ActionWriteData_h_
#define _MCXIE_ActionWriteData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace MCXIE
{
	
	class ActionWriteData : public ActionReadWriteData
	{
		
		public:
			//parametersList
			struct Elem
			{
				std::string addr;
				std::string err;
			};
			typedef std::map<std::string,Elem>::iterator iElems;
			typedef std::pair<std::string,Elem> Elems_Pair;
			typedef std::map<std::string,Elem> Elems;
			struct Values
			{
				 Elems elems;
			};

			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionHttp(Result subActionResult, ActionHttp & subAction);
			bool ValuesDecoder(std::string xmldata);
			
			Values m_response;
	};

} }

#endif
