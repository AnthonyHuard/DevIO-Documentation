//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LoRaWANIE_ActionWriteData_h_
#define _LoRaWANIE_ActionWriteData_h_

#include "ActionReadWriteData.h"

namespace DevIO { namespace LoRaWANIE
{
	class ActionHttp;

	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result subActionCreateDataDownCompleted(Result subActionResult, ActionHttp & subAction);

		private:
			bool findAddress(PDEVIO_SRV_READWRITE pRequest, std::string address, PUSHORT pusIndexfound);
	};

} }

#endif