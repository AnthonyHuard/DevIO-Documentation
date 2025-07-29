//----------------------------------------------------------------------------|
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
#ifndef _qowisio_ActionReadData_h_
#define _qowisio_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace QowisioIE 
{

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
			~ActionReadData();

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result startReadSubAction();
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
		private:
			int m_index;
			BOOL m_udcnxReadData;
			std::string m_eqAdr;
	};

} }

#endif