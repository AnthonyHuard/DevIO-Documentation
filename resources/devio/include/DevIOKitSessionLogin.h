#ifndef SESSIONLOGIN_HPP
#define SESSIONLOGIN_HPP

#include "DevIOKit.h"

#include <windows.h>

#include "DevIoKitMutex.h"
#include "DevIoKitError.h"

#include "string"

namespace DevIO { namespace kit {

class DEVIO_KIT SessionLogin;

class DEVIO_KIT Session
{
	public:
		Session();
		~Session();

		class SessionError : public ServNT::ErrorMessage<SessionError> {};
		class SessionSystemError : public ServNT::ErrorSystem<SessionSystemError> {};

		void connect(const SessionLogin & login, bool forceNewLogin);

	private:
		void disconnect();
		static std::wstring stringToWString(std::string s);

		DevIOMutex _mutex;
		bool _connected;
		bool _netUseAdded;
		bool _defaultUser;
		std::string _remoteResource;
		std::string _userName;
		std::string _domain;
		std::string _password;

	friend class SessionGuard;
};

class SessionGuard : private DevIOScopedLock
{
	public:
		SessionGuard(Session & session)
				: DevIOScopedLock(session._mutex) {}
};

class DEVIO_KIT SessionLogin
{
	public:
		enum LoginMode { ForceNewLogin, KeepLastLogin };

		class LoginError : public ServNT::ErrorMessage<LoginError> {};
		class LoginSystemError : public ServNT::ErrorSystem<LoginSystemError> {};

		virtual ~SessionLogin();
		virtual void checkDirectoryAccess() const;

	protected:
		SessionLogin();
		void login(Session & session, LoginMode loginMode);

	private:
		virtual bool defaultUser() const = 0;
		virtual std::string remoteResource() const = 0;
		virtual std::string userName() const = 0;
		virtual std::string domain() const = 0;
		virtual std::string password() const = 0;

	friend class Session;
};

} }

#endif // SESSIONLOGIN_HPP
