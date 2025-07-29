#ifndef _sincom_Login_h
#define _sincom_Login_h

#include <DevIOKitSessionLogin.h>

namespace DevIO { namespace Sincom
{
	struct LogInfo {
		bool loginDefault;
		std::string sharedDirectory;
		std::string userName;
		std::string domain;
		std::string passwordBase64;
	};

	class Login : public DevIO::kit::SessionLogin
	{
		public:
			Login(const std::string & machineName, LogInfo & loginfo);
			void connect(DevIO::kit::Session & session, LoginMode loginMode = KeepLastLogin);
			virtual void checkDirectoryAccess() const;

		private:
			virtual bool defaultUser() const;
			virtual std::string remoteResource() const;
			virtual std::string userName() const;
			virtual std::string domain() const;
			virtual std::string password() const;

			std::string m_machineName;
			LogInfo & m_loginfo;
	};

} }

#endif
