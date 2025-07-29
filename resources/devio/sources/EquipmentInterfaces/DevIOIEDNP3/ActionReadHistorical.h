//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_ActionReadHistorical_h
#define _dnp3_ActionReadHistorical_h

#include "Action.h"
#include "ActionTimer.h"

namespace DevIO { namespace DNP3IE {

	class ActionReadHistorical : public Action
	{
		public:
			typedef std::unordered_map<std::string, DNPDEFS_OBJ_GROUP_ID> mapOfObjectGroup;

			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();


		private:
			Result subActionTimer(Result subActionResult, ActionTimer& subAction);
			void setState(USHORT usState);
			bool dataPointNumber(const std::string& dataAddress, DNPDEFS_OBJ_GROUP_ID& objectGroup, USHORT& pointNumber);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			static const mapOfObjectGroup objectGroups;
	};
}}
#endif // _dnp3_ActionReadHistorical_h
