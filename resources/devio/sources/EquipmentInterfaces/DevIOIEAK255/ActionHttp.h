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

#ifndef _sigfoxie_ActionHttp_h_
#define _sigfoxie_ActionHttp_h_

#include "Action.h"
#include "EventHttpResponse.h"

namespace DevIO { namespace AK255IE
{

	class ActionHttp : public Action
	{
		public:
			virtual Result processEvent(const EventHttpResponse & event);
			
			
			std::exception_ptr error() const { return m_error; }
			long httpStatus() const { return m_httpStatus; }
			std::string xmlResponse() const { return m_xmlResponse; }

		protected:
			ActionHttp(Equipment & equipment, const std::string &url);

			virtual std::string traceName() const;

			std::string m_xmlResponse;
			std::string m_url;
			std::exception_ptr m_error;
			long m_httpStatus;
			INT m_retry;
	};

	class ActionHttpGet : public ActionHttp
	{
	public:
		ActionHttpGet(Equipment & equipment, const std::string &url);

	protected:
		virtual Result start();
	};

	class ActionHttpPost : public ActionHttp
	{
	public:
		ActionHttpPost(Equipment & equipment, const std::string &url, const std::string &postXml);

	protected:
		virtual Result start();

	protected:
		std::string m_postXml;
	};

	class ActionHttpPostAuth : public ActionHttpPost
	{
	public:
		ActionHttpPostAuth(Equipment & equipment, const std::string &url, const std::string &postXml);

	protected:
		virtual Result start();

	};
} }

#endif
