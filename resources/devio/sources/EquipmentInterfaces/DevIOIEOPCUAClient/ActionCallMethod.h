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

#ifndef _opcuaclient_ActionCallMethod_h_
#define _opcuaclient_ActionCallMethod_h_

#include "stdafx.h"
#include "Action.h"
#include <gcroot.h>

using namespace Opc::Ua;
using namespace System::Collections::Generic;
namespace DevIO { namespace OPCUAClientIE {
		
	class ActionCallMethod : public Action
	{
		public:
			ActionCallMethod(Equipment & equipment, const std::string& methodName, const std::string& blocParameters, VariantCollection ^inputArguments);
			USHORT failureReason() const { return m_failureReason; };
			gcroot<StatusCode^> statusCode() const { return m_statusCode; };
			gcroot<VariantCollection^> outputVariantArguments() const { return m_outputVariantArguments; };

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			std::string m_methodName;
			std::string m_blocParameters;
			USHORT m_failureReason;
			gcroot<StatusCode^> m_statusCode;
			gcroot<VariantCollection^> m_inputArguments;
			gcroot<VariantCollection^> m_outputVariantArguments;	
	};

}}

#endif
