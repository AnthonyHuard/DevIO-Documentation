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

#ifndef _sincom_EventRpc_h
#define _sincom_EventRpc_h

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include "Event.h"
#include <string>

namespace DevIO { namespace Sincom
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement en provenance des RPC
	class EventRpc : public Event
	{
		public:
			enum Kind {
				Report,
				EndOfUpload,
				EndOfRead,
				MachineStatus,
				EndOfCopy,
				EndOfDelete
			};

			EventRpc(const char *hostName, const char *machine, long orderNum, long type, long number[10], long time[10], char flag[10]);
			EventRpc(const char *hostName, const char *machine, long orderNum, const char *remoteFullFileName, const char *localFullFileName, long fileDate);
			EventRpc(const char *hostName, const char *machine, long orderNum, long varMode, const char *varSet, const char *varDescription, const char *varData);
			EventRpc(const char *hostName, const char *machine, long orderNum, long machineStatus);
			EventRpc(const std::string& hostName, const std::string& machine, long orderNum, bool error);
			EventRpc(const std::string& hostName, const std::string& machine);
			bool isUnsolicited() const;

			Kind m_kind;
			std::string m_hostname;
			std::string m_machine;
			long m_orderNum;
			long m_reportType;
			long m_machineStatus;
			bool m_copyError;
			std::string m_remoteFullFileName, m_localFullFileName;
			long m_fileDate;
			long m_varMode;
			std::string m_varSet, m_varDescription, m_varData;
			long m_number[10];
			long m_time[10];
			char m_flag[10];

		protected:
			virtual void process();
	};

} }

#endif // _sincom_EventRpc_h
