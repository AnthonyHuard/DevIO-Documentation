//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionWriteData_h_
#define _opcuaclient_ActionWriteData_h_

#include "ActionReadWriteData.h"

using namespace System;
using namespace Opc::Ua::Client;
namespace DevIO { namespace OPCUAClientIE {

	class ActionCallMethod;
	class ActionWriteData : public ActionReadWriteData
	{
		public:
			ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result writeData(const std::string& blocAddress, const std::string& blocParameters);
			Result callMethod(const std::string& blocAddress, const std::string& blocParameters);
			Result subActionCallMethodCompleted(Result subActionResult, ActionCallMethod & subAction);

		private:
			void WriteData(String ^nodeName, Variant ^value);
			void WriteData(WriteValueCollection ^values);
	};

}}

#endif
