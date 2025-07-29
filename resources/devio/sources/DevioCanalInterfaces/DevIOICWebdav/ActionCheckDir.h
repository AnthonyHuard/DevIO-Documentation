#ifndef _ActChkdir_EventSend_h
#define _ActChkdir_EventSend_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include <vector>
namespace DevIO { namespace ICWebd
{

	class ActionCheckDir : public Action
	{
	public:
		int parseParameters(PDEVIO_SRV_CNX request);
		int connectDrv();
		bool CheckDir(PDEVIO_SRV_CNX request);
		ActionCheckDir(Webdavdrv & webdrv, DevIOAutoRequest<DEVIO_SRV_CNX> ckdRequest);
	private:
		std::string m_strPaddr ;
		std::string m_WebdrvPath;
		std::string m_WebdrvUser;
		std::string m_WebdrvPwd;
		std::vector<std::string> m_strvCnxParams;
		bool m_isAvalidWebdrv;

	protected:
		virtual std::string traceName() const;
		virtual void clean();
		virtual Result start();
		DevIOAutoRequest<DEVIO_SRV_CNX> m_ckdRequest;
	
	};
}}
#endif