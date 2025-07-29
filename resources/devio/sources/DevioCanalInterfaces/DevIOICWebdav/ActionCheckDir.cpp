#ifdef _MSC_VER
#pragma warning( disable :4715 4786 4275 4503 4251 4482)
#endif


#include "EventWebDrv.h"
#include "Action.h"
#include "ActionCheckDir.h"
#include <regex>
#include <vector>
#include <Winnetwk.h>
#include "DevIOKit.h"
#include "DevIOKitTrace.h"
#include "EventDeconnect.h"
#include "Interface.h"
#include <DevIOKitScrambleText.h>


#pragma comment(lib, "mpr.lib")

namespace DevIO { namespace ICWebd {


ActionCheckDir::ActionCheckDir(Webdavdrv& webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> ckdRequest)
	: Action(webdrv)
	, m_ckdRequest(ckdRequest)
{
}

std::string ActionCheckDir::traceName() const
{
	return "WebDriveChk";
}

void ActionCheckDir::clean()
{
}

Action::Result ActionCheckDir::start()
{
	if (this->CheckDir(m_ckdRequest.data())) {
		Interface::global().StartPollWdrv(m_strvCnxParams);
		return Result::Completed;
	}
	else {
		return Result::Failed;
	}
}

bool ActionCheckDir::CheckDir(PDEVIO_SRV_CNX request)
{
	//check if is a valid WebDav path and user + pwd ok
	if (this->parseParameters(request) == NO_ERROR)
	{
		if (this->connectDrv() == NO_ERROR) { return true; }
		else { return false; }
	}
	else {
		return false;
	}
}

int ActionCheckDir::parseParameters(PDEVIO_SRV_CNX request)
{
	USHORT usError = NO_ERROR;
	std::string rawStrParam = std::string((PCSTR)request->aucEquipmentParameters) + "-";
	std::smatch match1, match4;
	std::string strCaddr = (PCSTR)request->aucEquipmentCallAddress;

	int brn = strCaddr.length() - 7;
	strCaddr += "\\\\" + strCaddr.substr(7, brn);

	size_t found = strCaddr.rfind(" ");
	if (found != std::string::npos)
		strCaddr.erase(found);


	std::regex re("-PATH (.*?)(-)");
	if (std::regex_search(rawStrParam, match1, re) && match1.size() > 1)
	{
		m_WebdrvPath += strCaddr;
		m_WebdrvPath += match1.str(1);
		m_WebdrvPath.erase(remove(m_WebdrvPath.begin(), m_WebdrvPath.end(), ' '), m_WebdrvPath.end());

		found = m_WebdrvPath.rfind("\\");
		if (found == m_WebdrvPath.length() - 1)
			m_WebdrvPath.erase(found);

		m_strvCnxParams.push_back(m_WebdrvPath);//[0]---> chemin réseau du drive
	}
	else
	{
		usError = ERROR_INVALID_PARAMETER;
	}
	
	m_WebdrvUser = (PCSTR)request->aucEquipmentUser;
	std::string passwd = (PCSTR)request->aucEquipmentPassword;
	char pwd[DEVIO_LEN_PASSWORD + 1];
	// Test pour traiter le cas des password deja encodes
	if (DevIOKitUnscrambleText64(passwd.c_str(), pwd, DEVIO_LEN_PASSWORD) == DEVIO_OK)
		m_WebdrvPwd = pwd;
	else
	{
		usError = ERROR_INVALID_PARAMETER;
	}

	m_strvCnxParams.push_back(m_WebdrvUser);//[1]---> UserName
	m_strvCnxParams.push_back(m_WebdrvPwd);//[2]---> password
	m_strvCnxParams.push_back((PCSTR)request->aucEquipmentCallAddress);//[3]---> CallAddress Equipment

	return usError;
}

int ActionCheckDir::connectDrv()
{
	DWORD dwRetValcreate, dwRetValdelete;
	NETRESOURCE nr; DWORD dwFlags;
	USHORT usError = NO_ERROR;
	memset(&nr, 0, sizeof(NETRESOURCE));
	LPSTR srpath = const_cast<char *>(m_WebdrvPath.c_str());
	nr.lpLocalName = "";
	nr.lpRemoteName = srpath;
	nr.lpProvider = NULL;
	nr.dwType = RESOURCETYPE_DISK;
	dwFlags = CONNECT_TEMPORARY;

	dwRetValcreate = WNetAddConnection2(&nr, m_WebdrvPwd.c_str(), m_WebdrvUser.c_str(), dwFlags);

	if (dwRetValcreate == ERROR_BAD_NETPATH)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> INVALID_PARAMETERS - NETWORK ERROR-> Unable to connect WebDav drive %s \n") % srpath;
		usError = ERROR_BAD_NETPATH;
	}
	if (dwRetValcreate == ERROR_ALREADY_ASSIGNED)
	{
		dwRetValdelete = WNetCancelConnection2(nr.lpRemoteName, 0, true);
		if (dwRetValdelete == NO_ERROR)
		{
			dwRetValcreate = WNetAddConnection2(&nr, m_WebdrvPwd.c_str(), m_WebdrvUser.c_str(), dwFlags);
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> Connection to WebDav drive %s OK \n") % srpath;
			dwRetValdelete = WNetCancelConnection2(nr.lpRemoteName, 0, true);
			usError = NO_ERROR;
		}
	}
	else
	{
		if (dwRetValcreate != NO_ERROR)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -> INVALID_PARAMETERS-> Unable to connect WebDav drive %s \n") % srpath;
			usError = ERROR_INVALID_PARAMETER;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n -> Connection to WebDav drive %s OK \n") % srpath;
			dwRetValdelete = WNetCancelConnection2(nr.lpRemoteName, 0, true);
			usError = NO_ERROR;
		}
	}
	return usError;
}

} }