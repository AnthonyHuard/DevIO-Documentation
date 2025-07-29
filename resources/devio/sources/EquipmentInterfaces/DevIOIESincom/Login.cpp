
#pragma warning( disable : 4251 4275 4786 )

#include "Login.h"

#include <DevIOKitTrace.h>

#include <boost/format.hpp>

namespace DevIO { namespace Sincom
{

Login::Login(const std::string & machineName, LogInfo & loginfo)
	:	m_machineName(machineName)
	,	m_loginfo(loginfo)
{
}

void Login::connect(DevIO::kit::Session & session, LoginMode loginMode)
{
	try
	{
		login(session, loginMode);
	}
	catch (const ServNT::Error & e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::connect: connect error : %s")
			% e;
		if ( defaultUser() )
		{
			throw LoginError::create( DevIO::kit::FormatedString( "Unable to connect to machine \"%1$s\" as the default user" ) % m_machineName );
		}
		else
		{
			throw LoginError::create( DevIO::kit::FormatedString( "Unable to connect to machine \"%1$s\" as user \"%2$s\\%3$s\"" ) % m_machineName % domain() % userName());
		}
	}
}

void Login::checkDirectoryAccess() const
{
	try
	{
		SessionLogin::checkDirectoryAccess();
	}
	catch (const ServNT::Error & e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::checkDirectoryAccess: connect error : %s")
			% e;
		if ( defaultUser() )
		{
			throw LoginError::create( DevIO::kit::FormatedString( "Unable to connect to machine \"%1$s\" as the default user" ) % m_machineName );
		}
		else
		{
			throw LoginError::create( DevIO::kit::FormatedString( "Unable to connect to machine \"%1$s\" as user \"%2$s\\%3$s\"" ) % m_machineName % domain() % userName());
		}
	}
}

bool Login::defaultUser() const
{
   return m_loginfo.loginDefault;
}

std::string Login::remoteResource() const
{
   return m_loginfo.sharedDirectory;
}

std::string Login::userName() const
{
   return m_loginfo.userName;
}

std::string Login::domain() const
{
   return m_loginfo.domain;
}

std::string Login::password() const
{
   return m_loginfo.passwordBase64;
}

} }
