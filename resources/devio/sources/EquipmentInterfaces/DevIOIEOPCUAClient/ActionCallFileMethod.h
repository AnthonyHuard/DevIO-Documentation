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

#ifndef _opcuaclient_ActionCallFileMethod_h_
#define _opcuaclient_ActionCallFileMethod_h_

#include "stdafx.h"
#include "Action.h"
#include "ActionReadWriteFile.h"
#include <gcroot.h>

using namespace Opc::Ua;
using namespace System::Collections::Generic;
namespace DevIO { namespace OPCUAClientIE {

	class ActionCallFileMethod : public Action
	{
		public:
			ActionCallFileMethod(Equipment & equipment, fileMethods& fileMethod, VariantCollection ^inputArguments, const std::string& blocParameters,
				const std::string& source, const std::string& destination, const std::string& file, const std::string& objectNodeName, UINT fileHandle = 0);
			gcroot<VariantCollection^> outputVariantArguments() const { return m_outputVariantArguments; }
			USHORT failureReason() const { return m_failureReason; }
			UINT fileHandle() const { return m_fileHandle; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			NodeId ^GetMethodParent(NodeId ^methodNodeId);

			gcroot<StatusCode^> m_statusCode;
			gcroot<VariantCollection^> m_inputArguments;
			gcroot<VariantCollection^> m_outputVariantArguments;
			fileMethods m_fileMethod;
			std::string m_blocParameters;
			std::string m_source;
			std::string m_destination;
			std::string m_file;
			std::string m_objectNodeName;
			USHORT m_failureReason;
			UINT m_fileHandle;
	};
}}

#endif
