//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AutoRequest_h
#define _AutoRequest_h

#include "DevioIEDLLUtw.h"		// include propre au protocole UTW toute liaison confondue
#include <boost/shared_ptr.hpp>

template <class RequestType>
class AutoRequest
{
	public:
		AutoRequest() {}
		AutoRequest(RequestType* request)
			: m_request( new RequestType(*request) ) {}
		AutoRequest(const AutoRequest &r)
			: m_request(r.m_request) {}
		~AutoRequest() {}

		AutoRequest& operator=(const AutoRequest &r) {
			m_request = r.m_request;
			return *this;
		}

		RequestType* operator->() { return m_request.get(); }
		operator RequestType*() { return m_request.get(); }

	private:
		typedef boost::shared_ptr<RequestType> RequestPtr;
		RequestPtr m_request;
};

#endif // _AutoRequest_h
