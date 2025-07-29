//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _nexcapie_ActionHttp_h_
#define _nexcapie_ActionHttp_h_

#include "Action.h"
#include "EventHttpResponse.h"

namespace DevIO { namespace nexcapIE
{

	class ActionHttp : public Action
	{
		public:
			virtual Result processEvent(const EventHttpResponse & event);
			
			std::exception_ptr error() const { return m_error; }
			long httpStatus() const { return m_httpStatus; }
			std::string responseValue() const { return m_responseValue; }

		protected:
			ActionHttp(Equipment & equipment, const std::string &url);

			virtual std::string traceName() const;

			std::string m_url;
			std::exception_ptr m_error;
			long m_httpStatus;
			std::string m_responseValue;
			INT m_retry;
	};

	class ActionHttpGet : public ActionHttp
	{
		public:
			ActionHttpGet(Equipment & equipment, const std::string &url, const std::string &signature);

		protected:
			virtual Result start();

		private:
			std::string  m_signature;
	};

	class ActionHttpPost : public ActionHttp
	{
		public:
			ActionHttpPost(Equipment & equipment, const std::string &url, const json_spirit::mObject& value, const std::string &signature);

		protected:
			virtual Result start();

		private:
			json_spirit::mObject m_postValue;
			std::string m_signature;
	};

	class ActionHttpPut : public ActionHttp
	{
		public:
			ActionHttpPut(Equipment & equipment, const std::string &url, const json_spirit::mObject& value, const std::string &signature);

		protected:
			virtual Result start();

		private:
			json_spirit::mObject m_putValue;
			std::string m_signature;
	};
} }

#endif