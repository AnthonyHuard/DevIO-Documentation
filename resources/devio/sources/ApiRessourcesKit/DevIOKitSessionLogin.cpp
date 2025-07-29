#define _WIN32_WINNT 0x0400

#pragma warning( disable : 4251 4786 4275 )

#define _DEVIO_KIT_

#include "DevIOKitSessionLogin.h"
#include "DevIOKitScrambleText.h"
#include "DevIOKitBase64.h"
#include "DevIOKitTrace.h"
#include <boost/format.hpp>
#include <sstream>
#include <iomanip>

#include <Lm.h>
#include <boost/scoped_ptr.hpp>


namespace DevIO { namespace kit {

namespace AutoHandleDetail {
	template <class Handle> void swapper(Handle & lhs, Handle & rhs)
	{
		Handle tmp = rhs;
		rhs = lhs;
		lhs = tmp;
	};

	template <class Handle> class BaseDeallocatorInvocator
	{
	public:
		virtual ~BaseDeallocatorInvocator() {}
		virtual BaseDeallocatorInvocator * clone() const = 0;
		virtual void deallocate(Handle & handle) = 0;
	};

	template <class Handle, class Deallocator> class DeallocatorInvocator : public BaseDeallocatorInvocator<Handle>
	{
	public:
		DeallocatorInvocator(Deallocator deallocator)
			: m_deallocator(deallocator) {}

		virtual BaseDeallocatorInvocator<Handle> * clone() const
			{ return new DeallocatorInvocator(m_deallocator); }

		virtual void deallocate(Handle & handle)
			{ m_deallocator(handle); }

	private:
		Deallocator m_deallocator;
	};

	template <class Handle> struct Swapper
	{
		typedef void (*Fct)( Handle & lhs,  Handle & rhs);
	};

	template <class Handle> void swapper(Handle & lhs, Handle & rhs);
}

#if _MSC_VER >= 1600
#define TYPENAME typename
#else
#define TYPENAME
#endif

template <class Handle, TYPENAME AutoHandleDetail::Swapper<Handle>::Fct swapper = AutoHandleDetail::swapper<Handle> >
class ScopedHandle;

template <class Handle, TYPENAME AutoHandleDetail::Swapper<Handle>::Fct swapper = AutoHandleDetail::swapper<Handle> >
class SharedHandle;

template <class Handle, TYPENAME AutoHandleDetail::Swapper<Handle>::Fct swapper>
class AutoHandle
{
	public:
		typedef Handle Handle_type;

		template <class Deallocator>
		AutoHandle(Deallocator deallocator, Handle aNullHandle)
				: m_handle( aNullHandle )
				, m_nullHandle( aNullHandle )
				, m_deallocatorInvocator( new AutoHandleDetail::DeallocatorInvocator<Handle, Deallocator>(deallocator) )
		{}

		template <class Deallocator>
		AutoHandle(Handle handle, Deallocator deallocator, Handle aNullHandle)
				: m_handle( handle )
				, m_nullHandle( aNullHandle )
				, m_deallocatorInvocator( new AutoHandleDetail::DeallocatorInvocator<Handle, Deallocator>(deallocator) )
		{}

		AutoHandle(AutoHandle<Handle, swapper> & rhs)
				: m_handle( rhs.release() )
				, m_nullHandle( rhs.m_nullHandle )
				, m_deallocatorInvocator( rhs.m_deallocatorInvocator->clone() )
		{}

		~AutoHandle()
		{
			if ( m_handle != m_nullHandle ) m_deallocatorInvocator->deallocate(m_handle);
		}

		AutoHandle & operator=(AutoHandle<Handle, swapper> & rhs)
		{
			if ( m_handle != m_nullHandle ) m_deallocatorInvocator->deallocate(m_handle);
			m_handle = rhs.release();
			m_nullHandle = rhs.m_nullHandle;
			m_deallocatorInvocator.reset( rhs.m_deallocatorInvocator->clone() );
			return *this;
		}

		void reset()
		{
			reset(m_nullHandle);
		}

		void reset(Handle handle)
		{
			if ( m_handle != handle )
			{
				if ( m_handle != m_nullHandle ) m_deallocatorInvocator->deallocate(m_handle);
				m_handle = handle;
			}
		}

		template <class Deallocator> void reset(Handle handle, Deallocator deallocator, Handle aNullHandle)
		{
			if ( m_handle != m_nullHandle ) m_deallocatorInvocator->deallocate(m_handle);
			m_handle = handle;
			m_nullHandle = aNullHandle;
			m_deallocatorInvocator.reset( new AutoHandleDetail::DeallocatorInvocator<Handle, Deallocator>(deallocator) );
		}

		void swap(AutoHandle<Handle, swapper> & rhs)
		{
			swapper(m_handle, rhs.m_handle);
			swapper(m_nullHandle, rhs.m_nullHandle);
			m_deallocatorInvocator.swap(rhs.m_deallocatorInvocator);
		}

		Handle & put()
		{
			if ( m_handle != m_nullHandle )
			{
				m_deallocatorInvocator->deallocate(m_handle);
				m_handle = m_nullHandle;
			}
			return m_handle;
		}

		const Handle & get() const
			{ return m_handle; }

		const Handle & nullHandle() const
			{ return m_nullHandle; }

		Handle release()
		{
			Handle result = m_nullHandle;
			swapper(m_handle, result);
			return result;
		}

	private:
		AutoHandle(Handle handle, const AutoHandle<Handle, swapper> & rhs)
				: m_handle( handle )
				, m_nullHandle( rhs.m_nullHandle )
				, m_deallocatorInvocator( rhs.m_deallocatorInvocator->clone() )
		{}

		AutoHandle(ScopedHandle<Handle, swapper> & rhs);
		AutoHandle & operator=(ScopedHandle<Handle, swapper> & rhs);

		Handle m_handle;
		Handle m_nullHandle;
		boost::scoped_ptr<AutoHandleDetail::BaseDeallocatorInvocator<Handle> > m_deallocatorInvocator;

		friend ScopedHandle<Handle, swapper>;
		friend SharedHandle<Handle, swapper>;
};

template <class Handle, TYPENAME AutoHandleDetail::Swapper<Handle>::Fct swapper>
void swap(AutoHandle<Handle, swapper> & lhs, AutoHandle<Handle, swapper> & rhs)
{
	lhs.swap(rhs);
}

template <class Handle, TYPENAME AutoHandleDetail::Swapper<Handle>::Fct swapper>
class ScopedHandle : public AutoHandle<Handle, swapper>
{
	private:
		typedef AutoHandle<Handle, swapper> ScopedHandleBase;

	public:
		typedef Handle Handle_type;

		template <class Deallocator>
		ScopedHandle(Deallocator deallocator, Handle aNullHandle)
				: ScopedHandleBase(deallocator, aNullHandle)
		{}

		template <class Deallocator>
		ScopedHandle(Handle handle, Deallocator deallocator, Handle aNullHandle)
				: ScopedHandleBase(handle, deallocator, aNullHandle)
		{}

		explicit ScopedHandle(ScopedHandleBase & rhs)
				: ScopedHandleBase(rhs)
		{}

		ScopedHandle & operator=(ScopedHandleBase & rhs)
		{
			ScopedHandleBase::operator=(rhs);
			return *this;
		}

	private:
		ScopedHandle(ScopedHandle<Handle, swapper> & rhs);
		ScopedHandle & operator=(ScopedHandle<Handle, swapper> & rhs);
		Handle release();
};



// class Session
Session::Session()
	: _connected(false)
	, _netUseAdded(false)
	, _defaultUser(false)
{
}

Session::~Session()
{
	try
	{
		disconnect();
	}
	catch (const ServNT::Error & e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Session::~Session: disconnect error : %s")
			% e;
	}
}

void Session::connect(const SessionLogin & login, bool forceNewLogin)
{
	if ( !_connected ||
		forceNewLogin && (
			_defaultUser != login.defaultUser() ||
			_remoteResource != login.remoteResource() ||
			_userName != login.userName() ||
			_domain != login.domain() ||
			_password != login.password() ) )
	{
		disconnect();

		if ( !login.defaultUser() )
		{
			std::wstring wRemoteResource = stringToWString( login.remoteResource() );
			std::wstring wUserName = stringToWString( login.userName() );
			std::wstring wDomain = stringToWString( login.domain() );
			std::wstring wClearPassword;

			std::string password = login.password();
			std::string decodedText;
			DevIO::kit::Base64Mime::decode(password.begin(), password.end(), std::inserter( decodedText, decodedText.end() ));
			wClearPassword = stringToWString( unscrambleText( decodedText ) );

			//USE_INFO_2 useInfo2;
			//useInfo2.ui2_local = 0;
			//useInfo2.ui2_remote = const_cast<wchar_t *>( wRemoteResource.c_str() );
			//useInfo2.ui2_password = const_cast<wchar_t *>( wClearPassword.c_str() );
			//useInfo2.ui2_status = 0;
			//useInfo2.ui2_asg_type = USE_WILDCARD;
			//useInfo2.ui2_refcount = 0;
			//useInfo2.ui2_usecount = 0;
			//useInfo2.ui2_username = const_cast<wchar_t *>( wUserName.c_str() );
			//useInfo2.ui2_domainname = const_cast<wchar_t *>( wDomain.c_str() );

			//DWORD paramError;
			//NET_API_STATUS netApiStatus = NetUseAdd(0, 2, reinterpret_cast<LPBYTE>(&useInfo2), &paramError);
			//if ( netApiStatus != NERR_Success )
			//{
				//if ( netApiStatus == ERROR_INVALID_PARAMETER )
				//{
				//	const char * paramName = "unknown";
				//	switch ( paramError )
				//	{
				//		case USE_LOCAL_PARMNUM: { paramName = "local"; break; }
				//		case USE_REMOTE_PARMNUM: { paramName = "remote"; break; }
				//		case USE_PASSWORD_PARMNUM: { paramName = "password"; break; }
				//		case USE_ASGTYPE_PARMNUM: { paramName = "asg_type"; break; }
				//		case USE_USERNAME_PARMNUM: { paramName = "username"; break; }
				//		case USE_DOMAINNAME_PARMNUM: { paramName = "domainname"; break; }
				//	}

				//	throw SessionError::create( DevIO::kit::FormatedString( "NetUseAdd : Invalid \"%s\" parameter ") % paramName );
				//}
				//else
				//{
				//	throw SessionSystemError::create(netApiStatus, "NetUseAdd");
				//}
			//}

			NETRESOURCEW netResource;
			memset(&netResource, 0, sizeof netResource);
			netResource.lpRemoteName = (LPWSTR)wRemoteResource.c_str();
			netResource.dwType = RESOURCETYPE_DISK;

			DWORD ret = WNetAddConnection2W(&netResource, wClearPassword.c_str(), wUserName.c_str(), CONNECT_TEMPORARY);
			if (ret != NO_ERROR)
				throw SessionSystemError::create(ret, "WNetAddConnection2W");

			_netUseAdded = true;
		}

		_connected = true;
		_defaultUser = login.defaultUser();
		_remoteResource = login.remoteResource();
		_userName = login.userName();
		_domain = login.domain();
		_password = login.password();
	}
}

void Session::disconnect()
{
	if ( _connected )
	{
		std::wstring wRemoteResource = stringToWString(_remoteResource);

		_connected = false;
		_defaultUser = false;
		_remoteResource = "";
		_userName = "";
		_domain = "";
		_password = "";

		if ( _netUseAdded )
		{
			//NET_API_STATUS netApiStatus = NetUseDel(0,
			//										const_cast<wchar_t *>( wRemoteResource.c_str() ),
			//										USE_LOTS_OF_FORCE);
			//_netUseAdded = false;
			//if ( netApiStatus != NERR_Success )
			//{
			//	throw SessionSystemError::create( netApiStatus, "NetUseDel" );
			//}
			DWORD ret = WNetCancelConnection2W(const_cast<wchar_t *>(wRemoteResource.c_str()), 0, TRUE);
			_netUseAdded = false;
			if (ret != NO_ERROR)
			{
				throw SessionSystemError::create( ret, "WNetCancelConnection2" );
			}
		}
	}
}

std::wstring Session::stringToWString(std::string s)
{
   size_t size = s.size() + 1U;
   std::auto_ptr<wchar_t> buffer( new wchar_t[size] );
   mbstowcs( buffer.get(), s.c_str(), size );
   std::wstring result( buffer.get() );
   return result;
}


// class SessionLogin
SessionLogin::SessionLogin()
{
}


SessionLogin::~SessionLogin()
{
}

void SessionLogin::checkDirectoryAccess() const
{
	if ( !defaultUser() )
	{
		std::string remoteDir = remoteResource() + "\\*";
		WIN32_FIND_DATA findData;
		ScopedHandle<HANDLE> findHandle(FindFirstFile(remoteDir.c_str(), &findData), FindClose, INVALID_HANDLE_VALUE);
		if ( findHandle.get() == INVALID_HANDLE_VALUE )
		{
			throw LoginSystemError::create(GetLastError(), "FindFirstFile");
		}
	}
}

void SessionLogin::login(Session & session, LoginMode loginMode)
{
	SessionGuard guard(session);
	session.connect(*this, loginMode == ForceNewLogin);
}

} }
