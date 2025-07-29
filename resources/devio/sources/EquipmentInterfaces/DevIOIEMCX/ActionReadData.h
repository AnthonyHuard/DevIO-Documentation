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

#ifndef _MCXIE_ActionReadData_h_
#define _MCXIE_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace MCXIE
{
	class ActionReadStatistics;
	

	class ActionReadData : public ActionReadWriteData
	{
		public:
			struct bits 
			{
				union {
					struct {
						unsigned int	reserve00: 1;
						unsigned int    reserve01: 1;
						unsigned int    reserve02: 1;
						unsigned int    reserve03: 1;
						unsigned int    reserve04: 1;
						unsigned int    reserve05: 1;
						unsigned int    reserve06: 1;
						unsigned int    reserve07: 1;
						unsigned int    reserve08: 1;
						unsigned int    reserve09: 1;
						unsigned int    reserve10: 1;
						unsigned int    reserve11: 1;
						unsigned int    reserve12: 1;
						unsigned int    reserve13: 1;
						unsigned int    reserve14: 1;
						unsigned int    reserve15: 1;
						unsigned int	Bit00: 1;
						unsigned int    Bit01: 1;
						unsigned int    Bit02: 1;
						unsigned int    Bit03: 1;
						unsigned int    Bit04: 1;
						unsigned int    Bit05: 1;
						unsigned int    Bit06: 1;
						unsigned int    Bit07: 1;
						unsigned int    Bit08: 1;
						unsigned int    Bit09: 1;
						unsigned int    Bit10: 1;
						unsigned int    Bit11: 1;
						unsigned int    Bit12: 1;
						unsigned int    Bit13: 1;
						unsigned int    Bit14: 1;
						unsigned int    Bit15: 1;
					};
					unsigned int monUInt;
				};
			};
			//parametersList
			struct Elem
			{
				std::string addr;
				std::string val;
				std::string err;
			};
			typedef std::map<std::string,Elem>::iterator iElems;
			typedef std::pair<std::string,Elem> Elems_Pair;
			typedef std::map<std::string,Elem> Elems;
			struct Values
			{
				 Elems elems;
			};
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionHttp(Result subActionResult, ActionHttp & subAction);
			virtual Result subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction);
			bool ValuesDecoder(std::string xmldata);	
			Values m_response;
	};

} }

#endif
