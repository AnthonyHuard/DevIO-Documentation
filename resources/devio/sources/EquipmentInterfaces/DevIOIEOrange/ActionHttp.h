//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _orangeie_ActionHttp_h_
#define _orangeie_ActionHttp_h_

#include "Action.h"
#include "EventHttpResponse.h"
#include "Equipment.h"

namespace DevIO { namespace OrangeIE {

	class ActionHttp : public Action
	{
		public:
			virtual Result processEvent(const EventHttpResponse & event);
				
			std::exception_ptr error() const { return m_error; }
			long httpStatus() const { return m_httpStatus; }
			json_spirit::mValue responseValue() const { return m_responseValue; }
			DEVICE_INFO deviceInfo() const {return m_deviceInfo;}

		protected:
			ActionHttp(Equipment & equipment, const std::string &url, DEVICE_INFO deviceInfo);

			virtual std::string traceName() const;

			std::string m_url;
			DEVICE_INFO m_deviceInfo;
			std::exception_ptr m_error;
			long m_httpStatus;
			json_spirit::mValue m_responseValue;
			INT m_retry;
	};

	class ActionHttpGet : public ActionHttp
	{
		public:
			ActionHttpGet(Equipment & equipment, const std::string &url, DEVICE_INFO deviceInfo = DEVICE_INFO());

		protected:
			virtual Result start();
	};

	class ActionHttpPost : public ActionHttp
	{
		public:
			ActionHttpPost(Equipment & equipment, const std::string &url, const json_spirit::mValue& value, DEVICE_INFO deviceInfo = DEVICE_INFO());

		protected:
			virtual Result start();

		private:
			json_spirit::mValue m_postValue;
	};

	class ActionHttpPatch : public ActionHttp
	{
		public:
			ActionHttpPatch(Equipment & equipment, const std::string &url, const json_spirit::mValue& value, DEVICE_INFO deviceInfo = DEVICE_INFO());

		protected:
			virtual Result start();

		private:
			json_spirit::mValue m_patchValue;
	};

	class ActionHttpDelete : public ActionHttp
	{
		public:
			ActionHttpDelete(Equipment & equipment, const std::string &url, DEVICE_INFO deviceInfo = DEVICE_INFO());

		protected:
			virtual Result start();
	};
} }

#endif